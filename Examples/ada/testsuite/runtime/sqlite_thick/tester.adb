with
     sqlite_thick.Binding,
     sqlite_thick.Pointers,
     sqlite_thick.sqlite3_vfs,

     Hooks,

     swig.Pointers,
     interfaces.C.Strings,
     System,
     ada.Strings.unbounded,
     ada.Characters.handling,
     ada.unchecked_Conversion;

with Checks;


procedure Tester
--
--  A binding to SQLite which is generated with '-thicken'. A database is made in memory, filled and asked by the forms
--  of the library's functions: its statements, its names and its patterns are strings of Ada, and so are its messages,
--  the names and the texts of its columns, and the strings which it makes for its caller, each of which the form frees
--  as the interface file says. What SQLite calls back is in 'Hooks', and takes its strings as C passes them.
--
--  What must be called by the subprogram itself is called so: a null pointer, and a message which is given through a
--  pointer to a pointer.
--
is
   use sqlite_thick,
       sqlite_thick.Binding,
       ada.Strings.unbounded,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type sqlite_thick.Pointers.sqlite3_Pointer,
            sqlite_thick.sqlite3_vfs.Pointer;

   function to_Address is new ada.unchecked_Conversion (chars_ptr, System.Address);

   Nul           : constant Character := Character'Val (0);

   function lower (the_Text : in String) return String     -- SQLite gives the name of a type of its own in capitals, whatever the statement had.
     renames ada.Characters.handling.to_Lower;

   the_Database  : aliased sqlite_thick.Pointers.sqlite3_Pointer;
   the_Statement : aliased sqlite_thick.Pointers.sqlite3_stmt_Pointer;
   the_Message   : aliased chars_ptr;


   function run (the_SQL : in String) return int
   --
   --  Runs a statement whole, with 'note_Row' of the hooks called for each row of its result.
   --
   is
   begin
      Hooks.Rows := 0;
      Hooks.Seen := null_unbounded_String;

      return sqlite3_exec (the_Database, the_SQL, Hooks.note_Row'Access, System.null_Address, the_Message'unchecked_Access);
   end run;


   function prepared (the_SQL : in String) return int
   --
   --  Prepares a statement, which is then 'the_Statement'. The tail of the text is not asked for: SQLite would give a
   --  pointer into the copy which the form gave it, which is gone when the form returns.
   --
   is (sqlite3_prepare_v2 (the_Database, the_SQL, -1, the_Statement'unchecked_Access, null));

begin
   --  Strings which the library returns, and the constants of the header beside them.
   --
   check (sqlite3_libversion = sqlite_thick.Text.SQLITE_VERSION,    "the version which the library gives is that of its header, each a string of Ada");
   check (sqlite3_sourceid   = sqlite_thick.Text.SQLITE_SOURCE_ID,  "and so is what it was made from, a longer one");
   check (Value (chars_ptr'(sqlite3_libversion)) = String'(sqlite3_libversion),
                                                                    "the function itself, which returns the pointer, is beside its form");
   check (sqlite3_errstr (SQLITE_OK) = "not an error" and sqlite3_errstr (SQLITE_BUSY) = "database is locked",
                                                                    "the text of a status is read");

   --  Strings which the library is given.
   --
   check (sqlite3_open (":memory:", the_Database'unchecked_Access) = SQLITE_OK and the_Database /= null,
                                                                    "a database is opened by its name, a string of Ada");
   check (sqlite3_complete ("select 1;") /= 0 and sqlite3_complete ("select 1") = 0,
                                                                    "a statement is told from a part of one");
   check (    sqlite3_stricmp  ("Parts", "PARTS")        = 0
          and sqlite3_strnicmp ("partition", "PARTS", 4) = 0
          and sqlite3_strglob  ("p*s", "parts")          = 0
          and sqlite3_strglob  ("p*x", "parts")         /= 0
          and sqlite3_strlike  ("P_RTS", "parts", 0)     = 0,       "two strings are given to one function, and compared as SQLite compares");
   check (sqlite3_keyword_check ("select", 6) /= 0 and sqlite3_keyword_check ("selection", 6) /= 0 and sqlite3_keyword_check ("selection", 9) = 0,
                                                                    "a string is given with the number of its characters which are meant");

   --  Statements which are run whole.
   --
   check (run ("create table parts (number integer primary key, name text not null, note text);") = SQLITE_OK,
                                                                    "a table is made, by a statement which is a string of Ada");
   check (run ("insert into parts values (1, 'one', 'the first'), (2, 'two', null);") = SQLITE_OK and sqlite3_changes (the_Database) = 2,
                                                                    "and filled with two rows");
   check (run ("select number, name, note from parts order by number;") = SQLITE_OK and Hooks.Rows = 2,
                                                                    "a query is run, with a function of Ada for its rows");
   check (Hooks.Seen = "number=1;name=one;note=the first;number=2;name=two;note=<null>;",
                                                                    "which reads the names and the values as C passes them, a null pointer among them");

   check (run ("select name from nowhere;") /= SQLITE_OK,           "a statement which is wrong is refused");
   check (sqlite3_errmsg (the_Database) = "no such table: nowhere", "the message of the database is read as a string of Ada");
   check (the_Message /= null_Ptr and then Value (the_Message) = sqlite3_errmsg (the_Database),
                                                                    "and is the one which is given through a pointer to a pointer, which is read as it is without the option");
   sqlite3_free (to_Address (the_Message));     -- The message is SQLite's, which frees it.

   --  A statement which is prepared and bound: SQLite is told to copy each text, as the form's copy lasts for the
   --  call alone.
   --
   check (prepared ("insert into parts values (:number, :name, :note);") = SQLITE_OK,
                                                                    "a statement is prepared from a string of Ada");
   check (sqlite3_sql (the_Statement) = "insert into parts values (:number, :name, :note);",
                                                                    "whose text SQLite has kept a copy of, which is read back");
   check (sqlite3_bind_parameter_index (the_Statement, ":name") = 2 and sqlite3_bind_parameter_index (the_Statement, ":nothing") = 0,
                                                                    "a parameter is found by its name");
   check (sqlite3_bind_parameter_name (the_Statement, 3) = ":note", "and named by its number");
   check (sqlite3_bind_parameter_name (the_Statement, 9) = "" and chars_ptr'(sqlite3_bind_parameter_name (the_Statement, 9)) = null_Ptr,
                                                                    "a name which there is none of is the empty string, and a null pointer by the function itself");

   check (    sqlite3_bind_int  (the_Statement, 1, 3)                                          = SQLITE_OK
          and sqlite3_bind_text (the_Statement, 2, "three", -1, Hooks.Transient)               = SQLITE_OK
          and sqlite3_bind_text (the_Statement, 3, "a note, and more",  6, Hooks.Transient)    = SQLITE_OK,
                                                                    "its parameters are bound: a text to its nul, and one by a number of its characters");
   check (sqlite3_expanded_sql (the_Statement) = "insert into parts values (3, 'three', 'a note');",
                                                                    "the statement with its values is a string which SQLite makes, and which the form frees by SQLite's own function");
   check (sqlite3_step (the_Statement) = SQLITE_DONE and sqlite3_reset (the_Statement) = SQLITE_OK,
                                                                    "it is stepped to its end, with the texts which SQLite copied");

   check (    sqlite3_bind_int  (the_Statement, 1, 4)                                          = SQLITE_OK
          and sqlite3_bind_text (the_Statement, 2, "thirty", -1, Hooks.Transient)              = SQLITE_OK
          and sqlite3_bind_text (the_Statement, 3, "cut" & Nul & "here", 8, Hooks.Transient)   = SQLITE_OK
          and sqlite3_step      (the_Statement)                                                = SQLITE_DONE,
                                                                    "and bound and stepped again, with a text which has a nul among the characters which are counted");
   check (sqlite3_finalize (the_Statement) = SQLITE_OK,             "it is freed");

   --  A query which is prepared: the names and the texts of its columns.
   --
   check (         prepared ("select number, name, note, upper (name) as loud from parts where name like :pattern order by number;") = SQLITE_OK
          and then sqlite3_bind_text (the_Statement, 1, "t%", -1, Hooks.Transient) = SQLITE_OK,
                                                                    "a query is prepared, and given a pattern");
   check (sqlite3_column_name (the_Statement, 1) = "name" and sqlite3_column_name (the_Statement, 3) = "loud",
                                                                    "the names of its columns are read");
   check (lower (sqlite3_column_decltype (the_Statement, 2)) = "text" and sqlite3_column_decltype (the_Statement, 3) = "",
                                                                    "and the type which each was declared with, the empty string for one which is worked out");

   check (sqlite3_step (the_Statement) = SQLITE_ROW,                "it is stepped to its first row");
   check (sqlite3_column_text (the_Statement, 1) = "two" and sqlite3_column_text (the_Statement, 3) = "TWO",
                                                                    "whose texts are read by the form of a function which the interface file declares to return a string");
   check (sqlite3_column_text (the_Statement, 2) = "" and chars_ptr'(sqlite3_column_text (the_Statement, 2)) = null_Ptr,
                                                                    "a text which is null in SQL is the empty string, and a null pointer by the function itself");

   check (sqlite3_step (the_Statement) = SQLITE_ROW,                "and to its second, which the statement before it added");
   check (sqlite3_column_text (the_Statement, 1) = "three" and sqlite3_column_text (the_Statement, 2) = "a note",
                                                                    "with the text which was bound by the number of its characters");

   check (sqlite3_step (the_Statement) = SQLITE_ROW,                "and to its third");
   check (sqlite3_column_bytes (the_Statement, 2) = 8 and sqlite3_column_text (the_Statement, 2) = "cut",
                                                                    "SQLite was given each character which was counted, the nul among them, and a string of C is read up to it");
   check (sqlite3_step (the_Statement) = SQLITE_DONE and sqlite3_finalize (the_Statement) = SQLITE_OK,
                                                                    "it is stepped to its end and freed");

   --  A function of SQL which is a procedure of Ada, added by its name: it asks SQLite for the text of its argument
   --  and gives its result by forms.
   --
   check (sqlite3_create_function (the_Database, "shouted", 1, SQLITE_UTF8, System.null_Address, Hooks.shouted'Access, null, null) = SQLITE_OK,
                                                                    "a function of SQL is added by its name, a string of Ada");
   check (run ("select shouted (name) as loud, shouted (note) as louder from parts where number < 3 order by number;") = SQLITE_OK and Hooks.Uses = 4,
                                                                    "a query uses it, and SQLite calls it for each value");
   check (Hooks.Seen = "loud=ONE;louder=THE FIRST;loud=TWO;louder=;",
                                                                    "it has read each text by a form, the empty string for a null, and given a text which SQLite copied");

   --  What is known of a column, given three names and read through pointers to pointers.
   --
   declare
      the_Type      : aliased chars_ptr;
      the_Collation : aliased chars_ptr;
      not_Null      : aliased int := -1;
      is_the_Key    : aliased int := -1;
      is_Counted    : aliased int := -1;
   begin
      check (sqlite3_table_column_metadata (the_Database, "main", "parts", "name",
                                            the_Type'unchecked_Access, the_Collation'unchecked_Access,
                                            not_Null'unchecked_Access, is_the_Key'unchecked_Access, is_Counted'unchecked_Access) = SQLITE_OK,
                                                                    "a column is asked of by the names of its database, its table and itself");
      check (lower (Value (the_Type)) = "text" and String'(Value (the_Collation)) = "BINARY" and not_Null = 1 and is_the_Key = 0,
                                                                    "and what is known of it is given through pointers");
   end;

   --  A whole result as an array of strings of C, which SQLite makes and frees.
   --
   declare
      the_Table : aliased swig.Pointers.chars_ptr_Pointer;
      Rows      : aliased int := 0;
      Columns   : aliased int := 0;
   begin
      check (sqlite3_get_table (the_Database, "select name from parts order by number;",
                                the_Table'unchecked_Access, Rows'unchecked_Access, Columns'unchecked_Access, null) = SQLITE_OK
             and Rows = 4 and Columns = 1,                          "a query is run to a table of strings");
      declare
         the_Texts : constant swig.Pointers.chars_ptr_array := swig.Pointers.C_chars_ptr_Pointers.Value (the_Table, 5);
      begin
         check (String'(Value (the_Texts (0))) = "name" and String'(Value (the_Texts (1))) = "one" and String'(Value (the_Texts (4))) = "thirty",
                                                                    "whose first row is the names of the columns");
      end;
      sqlite3_free_table (the_Table);
   end;

   --  A string which SQLite builds: text is appended whole and by a number of its characters, read where it is, and
   --  handed over as a string which the caller owns.
   --
   declare
      the_Text : constant sqlite_thick.Pointers.sqlite3_str_Pointer := sqlite3_str_new (the_Database);
   begin
      sqlite3_str_appendall (the_Text, "parts: ");
      sqlite3_str_append    (the_Text, "one, two, three", 8);

      check (sqlite3_str_length (the_Text) = 15 and sqlite3_str_value (the_Text) = "parts: one, two",
                                                                    "a string of SQLite is appended to, and read where it is");
      check (sqlite3_str_finish (the_Text) = "parts: one, two",     "and handed over, as a string which the form frees");
   end;

   check (sqlite3_mprintf ("made by SQLite") = "made by SQLite",    "a string which SQLite allocates is read and freed");
   check (sqlite3_snprintf (16, [1 .. 16 => '#'], "into a buffer") = "into a buffer",
                                                                    "a function which returns the buffer which it fills gives what it wrote there by its form");

   --  The names of the database.
   --
   check (sqlite3_db_name (the_Database, 0) = "main" and sqlite3_db_name (the_Database, 7) = "",
                                                                    "a database is named by its number, with the empty string where there is none");
   check (sqlite3_db_readonly (the_Database, "main") = 0 and sqlite3_db_readonly (the_Database, "nowhere") = -1,
                                                                    "and asked of by its name");
   check (sqlite3_db_filename (the_Database, "main") = "",          "one which is in memory has no file");

   declare
      the_Option : constant String := sqlite3_compileoption_get (0);
   begin
      check (the_Option'Length > 0 and then sqlite3_compileoption_used (the_Option) /= 0,
                                                                    "an option which the library was built with is read, and given back");
   end;

   --  The table of the functions by which SQLite reaches the system, found by its name; its own name is a member
   --  which holds a string.
   --
   declare
      the_System : constant sqlite_thick.sqlite3_vfs.Pointer := sqlite3_vfs_find ("unix");
   begin
      check (the_System /= null and then sqlite_thick.sqlite3_vfs.Text.zName (the_System.all) = "unix",
                                                                    "a table of the system is found by its name, and its member which holds a string is read as one");
      check (sqlite3_vfs_find ("no such system") = null,            "a name which there is none of finds nothing");
      check (sqlite3_vfs_find (null_Ptr) /= null,                   "the null pointer, which asks for the default, is given by the function itself");
   end;

   check (sqlite3_close (the_Database) = SQLITE_OK,                 "the database is closed");

   finish;
end Tester;
