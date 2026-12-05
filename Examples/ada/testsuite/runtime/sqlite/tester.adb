with
     sqlite.Binding,
     sqlite.Pointers,
     sqlite.sqlite3_vfs,
     sqlite.p_f_p_void_int_p_p_char_p_p_char_ret_int,
     sqlite.p_f_p_sqlite3_vfs_sqlite3_filename_p_sqlite3_file_int_p_int_ret_int,
     sqlite.p_f_p_sqlite3_vfs_p_void_p_char_ret_p_f_void_ret_void,
     sqlite.p_f_p_sqlite3_vfs_p_double_ret_int,

     Hooks,

     swig.Pointers,
     interfaces.C.Strings,
     System,
     ada.unchecked_Conversion,

     Checks;


procedure Tester
--
--  A binding to SQLite, made from its own header. A database is made in memory, filled and asked, through statements
--  which are run whole, with a function of Ada called for each row, and through statements which are prepared, bound
--  and stepped; a function of SQL is added which is a procedure of Ada; and the table of the functions by which SQLite
--  reaches the files of the system is read.
--
is
   use sqlite,
       sqlite.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type sqlite.Pointers.sqlite3_Pointer,
            sqlite.Pointers.sqlite3_stmt_Pointer,
            sqlite.sqlite3_vfs.Pointer,
            sqlite.sqlite3_int64,
            sqlite.p_f_p_sqlite3_vfs_sqlite3_filename_p_sqlite3_file_int_p_int_ret_int.Item,
            sqlite.p_f_p_sqlite3_vfs_p_void_p_char_ret_p_f_void_ret_void.Item,
            sqlite.p_f_p_sqlite3_vfs_p_double_ret_int.Item,
            System.Address;

   function to_Address is new ada.unchecked_Conversion (chars_ptr, System.Address);

   the_Database  : aliased sqlite.Pointers.sqlite3_Pointer;
   the_Statement : aliased sqlite.Pointers.sqlite3_stmt_Pointer;

   the_Message   : aliased chars_ptr;


   function run (the_SQL  : in String;
                 Each_Row : in sqlite.p_f_p_void_int_p_p_char_p_p_char_ret_int.Item := null) return int
   --
   --  Runs a statement whole, with a function which SQLite calls for each row of its result.
   --
   is
      the_Text   : chars_ptr    := new_String (the_SQL);
      the_Result : constant int := sqlite3_exec (the_Database, the_Text, Each_Row, System.null_Address, the_Message'unchecked_Access);
   begin
      free (the_Text);
      return the_Result;
   end run;


   function prepared (the_SQL : in String) return int
   --
   --  Prepares a statement, which is then 'the_Statement'.
   --
   is
      the_Text   : chars_ptr    := new_String (the_SQL);
      the_Tail   : aliased chars_ptr;
      the_Result : constant int := sqlite3_prepare_v2 (the_Database, the_Text, -1, the_Statement'unchecked_Access, the_Tail'unchecked_Access);
   begin
      free (the_Text);
      return the_Result;
   end prepared;

   the_Name      : aliased char_array := to_C ("three");
   in_Memory     : aliased char_array := to_C (":memory:");
   Doubled_Name  : aliased char_array := to_C ("doubled");

begin
   check (String'(Value (sqlite3_libversion)) = String'(Value (SQLITE_VERSION)),
                                                                    "the version which the library gives is that of its header, a constant which is a string");
   check (sqlite3_libversion_number = SQLITE_VERSION_NUMBER,        "and so is its number");

   --  A handle is a structure which is declared and never shown: Ada has a pointer to one, which a function fills.
   --
   check (sqlite3_open (to_chars_ptr (in_Memory'unchecked_Access), the_Database'unchecked_Access) = SQLITE_OK,
                                                                    "a database is opened, through a pointer to the pointer which is its handle");
   check (the_Database /= null,                                     "which is then set");

   --  Statements which are run whole, with a function of Ada which is called for each row.
   --
   check (run ("create table parts (number integer primary key, name text, weight real);") = SQLITE_OK,
                                                                    "a table is made, by a statement with no callback");
   check (run ("insert into parts values (1, 'one', 1.5), (2, 'two', 2.5);") = SQLITE_OK,
                                                                    "and filled");
   check (sqlite3_changes (the_Database) = 2,                       "with two rows");
   check (sqlite3_last_insert_rowid (the_Database) = 2,             "the last of which is the second, a number of 64 bits");

   check (run ("select number, name from parts order by number;", Hooks.count_Row'Access) = SQLITE_OK,
                                                                    "a query is run with a function of Ada for its rows");
   check (Hooks.Rows = 2 and Hooks.Total = 3,                       "which SQLite calls for each, with the columns as an array of strings");

   check (run ("select name from nowhere;") /= SQLITE_OK,
                                                                    "a statement which is wrong is refused");
   check (the_Message /= null_Ptr and then String'(Value (the_Message)) = "no such table: nowhere",
                                                                    "with a message, which is given through a pointer to a string");
   sqlite3_free (to_Address (the_Message));     -- The message is SQLite's, which frees it.

   --  A statement which is prepared, bound and stepped.
   --
   check (prepared ("insert into parts values (?, ?, ?);") = SQLITE_OK,
                                                                    "a statement is prepared, through a pointer to its handle");
   check (    sqlite3_bind_int    (the_Statement, 1, 3)   = SQLITE_OK
          and sqlite3_bind_text   (the_Statement, 2, to_chars_ptr (the_Name'unchecked_Access), -1, null) = SQLITE_OK
          and sqlite3_bind_double (the_Statement, 3, 3.5) = SQLITE_OK,
                                                                    "its parameters are bound: an integer, a string and a real");
   check (sqlite3_step (the_Statement) = SQLITE_DONE,               "it is stepped to its end");
   check (sqlite3_finalize (the_Statement) = SQLITE_OK,             "and freed");

   check (prepared ("select number, name, weight from parts where number > ? order by number;") = SQLITE_OK,
                                                                    "a query is prepared");
   check (sqlite3_bind_int (the_Statement, 1, 1) = SQLITE_OK and sqlite3_column_count (the_Statement) = 3,
                                                                    "which has three columns");
   check (sqlite3_step (the_Statement) = SQLITE_ROW,                "it is stepped to its first row");
   check (    sqlite3_column_int    (the_Statement, 0) = 2
          and sqlite3_column_double (the_Statement, 2) = 2.5,       "whose columns are read: an integer and a real");
   check (String'(Value (sqlite3_column_name (the_Statement, 1))) = "name",
                                                                    "the name of a column");

   check (sqlite3_step (the_Statement) = SQLITE_ROW,                "and to its second, which the statement before it added");
   declare
      use swig.Pointers.C_unsigned_char_Pointers;
      the_Text : constant swig.unsigned_char_Array := Value (Ref => sqlite3_column_text (the_Statement, 1),   Length => 5);
   begin
      check (    sqlite3_column_int (the_Statement, 0) = 3
             and Character'Val (the_Text (0)) = 't' and Character'Val (the_Text (4)) = 'e',
                                                                    "whose text is read through a pointer to bytes");
   end;
   check (sqlite3_step (the_Statement) = SQLITE_DONE,               "and to its end");
   check (sqlite3_finalize (the_Statement) = SQLITE_OK,             "it is freed");

   --  A function of SQL which is a procedure of Ada: SQLite calls it with its context and a pointer to the pointers
   --  to its arguments, and it calls SQLite for the value of the first and to give its result.
   --
   check (sqlite3_create_function (the_Database, to_chars_ptr (Doubled_Name'unchecked_Access), 1, SQLITE_UTF8, System.null_Address,
                                   Hooks.doubled'Access, null, null) = SQLITE_OK,
                                                                    "a function of SQL is added, which is a procedure of Ada");
   check (         prepared ("select sum (doubled (number)) from parts;") = SQLITE_OK
          and then sqlite3_step (the_Statement) = SQLITE_ROW,       "a query uses it");
   check (sqlite3_column_int (the_Statement, 0) = 12 and Hooks.Uses = 3,
                                                                    "and SQLite has called it for each row, with a pointer to a pointer to each argument");
   check (sqlite3_finalize (the_Statement) = SQLITE_OK,             "the query is freed");

   --  The table of the functions by which SQLite reaches the system: a structure of pointers to functions, one of
   --  which returns a pointer to a function. (Until 2026-12-05 that one was a type which cannot be bound, as its
   --  result is first named further on in the header: the member was left out, and the structure was one whose
   --  layout is not known.)
   --
   declare
      the_System : constant sqlite.sqlite3_vfs.Pointer := sqlite3_vfs_find (null_Ptr);
   begin
      check (the_System /= null,                                    "the table of the functions of the system is found");
      check (the_System.iVersion >= 1 and the_System.mxPathname > 0, "its first members are read");
      check (the_System.zName /= null_Ptr and then String'(Value (the_System.zName))'Length > 0,
                                                                    "it has a name");
      check (    the_System.xOpen           /= null
             and the_System.xDlSym          /= null
             and the_System.xCurrentTime    /= null,                "and its functions are where C has them: the first, one which returns a pointer to a function, and one after it");
   end;

   check (sqlite3_close (the_Database) = SQLITE_OK,                 "the database is closed");

   finish;
end Tester;
