with
     leveldb_thick.Binding,
     leveldb_thick.Slice,
     leveldb_thick.Status,
     leveldb_thick.Options,
     leveldb_thick.ReadOptions,
     leveldb_thick.WriteOptions,
     leveldb_thick.WriteBatch,
     leveldb_thick.Iterator,
     leveldb_thick.Comparator,
     leveldb_thick.DB,

     Reversed,

     swig,
     interfaces.C.Strings,
     ada.Strings.unbounded,

     Checks;


procedure Tester
--
--  A binding to LevelDB which is generated with '-thicken', and whose interface file says that a slice is the view of
--  a string. A database is made in a folder of its own, written, read and walked with keys and values which are
--  strings of Ada, bytes with nuls among them, by the forms of the library's functions: a key is given as a 'String',
--  a value is read into an unbounded string, and an iterator returns each as a 'String'.
--
is
   use leveldb_thick,
       leveldb_thick.Binding,
       ada.Strings.unbounded,
       interfaces.C,
       Checks;

   use type swig.bool,
            DB.Pointer,
            Comparator.Pointer;

   package Slices renames leveldb_thick.Slice;     -- 'Slice' alone is hidden: the package of unbounded strings has a function of the name.

   Nul : constant Character := Character'Val (0);


   function Keys_of (the_DB : in DB.Pointer) return String
   --
   --  The keys of a database, in the order in which an iterator gives them.
   --
   is
      the_Options : aliased  ReadOptions.Item := ReadOptions.construct;
      Cursor      : constant Iterator.Pointer := the_DB.NewIterator (the_Options'unchecked_Access);
      Keys        :          unbounded_String;
   begin
      Cursor.SeekToFirst;

      while Cursor.Valid
      loop
         append (Keys, String'(Cursor.key) & " ");
         Cursor.Next;
      end loop;

      Iterator.destruct (Cursor.all);     -- The iterator was made by C++, with 'new'.
      return to_String (Keys);
   end Keys_of;


   Folder : constant String := scratch_folder;     -- A string of C++ which a function returns by value.

begin
   check (Folder'Length > 0 and then Folder (Folder'First) = '/',   "the name of a folder is returned as a string of Ada");

   --  A slice which a function takes is a string of Ada, and so is one which a function of a slice takes. The slice
   --  itself is made by its constructor, of characters which the tester keeps: it holds a pointer to them.
   --
   some_Slices :
   declare
      use interfaces.C.Strings;

      Hello : aliased char_array := to_C ("hello");
      Bytes : aliased char_array := to_C ("ab" & Nul & "cd");

      a     : constant Slices.Item := Slices.construct (to_chars_ptr (Hello'unchecked_Access));
      Part  : constant Slices.Item := Slices.construct (to_chars_ptr (Hello'unchecked_Access), 2);
      Whole : constant Slices.Item := Slices.construct (to_chars_ptr (Bytes'unchecked_Access, nul_Check => False), 5);
   begin
      check (Slices.ToString (a) = "hello" and Slices.ToString (Part) = "he",
                                                                    "a slice gives its characters as a string of Ada, as many as it counts");
      check (Slices.data (Part) = "he" and String'(Value (chars_ptr'(Slices.data (Part)))) = "hello",
                                                                    "the form of the function which returns its pointer reads as many, and the function itself gives the pointer");
      check (Slices.ToString (Whole) = "ab" & Nul & "cd" and Slices.data (Whole) = "ab" & Nul & "cd",
                                                                    "a nul among the characters of a slice is one of them");
      check (Slices.compare (a, "help") < 0 and Slices.compare (a, "hello") = 0 and Slices.compare (a, "hell") > 0,
                                                                    "a slice is compared with a string of Ada, which is given as a slice");
      check (Boolean (Slices.starts_with (a, "hel")) and not Boolean (Slices.starts_with (a, "help")) and Boolean (Slices.starts_with (a, "")),
                                                                    "and asked whether it begins with one, the string of no characters among them");
      check (Slices.compare (Whole, "ab" & Nul & "cd") = 0 and Slices.compare (Whole, "ab") > 0,
                                                                    "a string with a nul is given whole, as a slice of all its characters");
   end some_Slices;

   --  A status is made of one message or two, each a slice.
   --
   statuses :
   declare
      Good : aliased Status.Item;
      Bad  : aliased Status.Item;
   begin
      check (Boolean (Status.ok (Good)) and Status.ToString (Good) = "OK",
                                                                    "a status which Ada declares is that of success, and says so in a string of Ada");

      Status.NotFound (msg => "no such key",   Result => Bad'unchecked_Access);
      check (Boolean (Status.IsNotFound (Bad)) and Status.ToString (Bad) = "NotFound: no such key",
                                                                    "a status is made of a message which is a string of Ada");

      Status.Corruption ("a bad block", "in the seventh table", Bad'unchecked_Access);
      check (Boolean (Status.IsCorruption (Bad)) and Status.ToString (Bad) = "Corruption: a bad block: in the seventh table",
                                                                    "and of two");
      Status.destruct (Bad);
      Status.destruct (Good);
   end statuses;

   a_database :
   declare
      the_Options : aliased Options.Item      := Options.construct;
      Writing     : aliased WriteOptions.Item := WriteOptions.construct;
      Reading     : aliased ReadOptions.Item  := ReadOptions.construct;
      the_DB      : aliased DB.Pointer;
      Outcome     : aliased Status.Item;

      procedure put (Key : in String;   Value : in String)
      is
      begin
         the_DB.Put (Writing'unchecked_Access, Key, Value, Outcome'unchecked_Access);
      end put;

      function get (Key : in String) return String
      is
         Found : unbounded_String := to_unbounded_String ("what the string held");
      begin
         the_DB.Get (Reading'unchecked_Access, Key, Found, Outcome'unchecked_Access);

         return (if Status.ok (Outcome) then to_String (Found)
                                             else "<" & Status.ToString (Outcome) & "> " & to_String (Found));
      end get;

      a_Key      : constant String := "bin" & Nul & "key";
      a_Value    : constant String := Nul & "a value" & Nul & Nul;
      long_Value : constant String := [1 .. 200_000 => 'v'];

   begin
      the_Options.create_if_missing := True;

      DB.Open (the_Options'unchecked_Access, Folder, the_DB'unchecked_Access, Outcome'unchecked_Access);
      check (Boolean (Status.ok (Outcome)) and the_DB /= null,      "a database is opened by its name, a string of Ada: " & Status.ToString (Outcome));

      put ("cherry", "red");
      check (Boolean (Status.ok (Outcome)),                         "a key and its value are written, each a string of Ada which is given as a slice");
      put ("apple",  "green");
      put ("banana", "yellow");

      check (get ("apple") = "green" and get ("cherry") = "red",    "a value is read into an unbounded string");
      check (get ("durian") = "<NotFound: > what the string held",  "a key which is not there leaves the unbounded string as it was");

      put ("empty", "");
      check (get ("empty") = "",                                    "a value of no characters is written, and read as the empty string");

      put (a_Key, a_Value);
      check (get (a_Key) = a_Value,                                 "a key and a value with nuls among their characters are written and read whole");
      check (get ("bin") = "<NotFound: > what the string held",     "and the key is all of its characters, not those up to its nul");

      put ("long", long_Value);
      check (get ("long") = long_Value,                             "a value of two hundred thousand characters is written and read");

      --  A batch of changes, whose keys and values are slices too.
      --
      a_write_Batch :
      declare
         the_Batch : aliased WriteBatch.Item;
      begin
         WriteBatch.Delete (the_Batch, "apple");
         WriteBatch.Delete (the_Batch, "long");
         WriteBatch.Put    (the_Batch, "elderberry", "black");

         the_DB.Write (Writing'unchecked_Access, the_Batch'unchecked_Access, Outcome'unchecked_Access);
         check (Boolean (Status.ok (Outcome)),                      "a batch of changes is written");
         check (get ("apple") = "<NotFound: > what the string held" and get ("elderberry") = "black",
                                                                    "each of which is made");
         WriteBatch.destruct (the_Batch);
      end a_write_Batch;

      the_DB.Delete (Writing'unchecked_Access, "empty", Outcome'unchecked_Access);
      check (Boolean (Status.ok (Outcome)) and get ("empty") = "<NotFound: > what the string held",
                                                                    "a key is deleted");

      --  An iterator returns each key and each value as a slice, by value.
      --
      check (Keys_of (the_DB) = "banana " & a_Key & " cherry elderberry ",
                                                                    "an iterator gives each key as a string of Ada, in their order, the one with a nul whole");
      declare
         Cursor : constant Iterator.Pointer := the_DB.NewIterator (Reading'unchecked_Access);
      begin
         Cursor.Seek ("c");
         check (Boolean (Cursor.Valid) and then (Cursor.key = "cherry" and Cursor.value = "red"),
                                                                    "it is moved to the first key from a string of Ada, and gives the value there");
         Cursor.Seek ("bin");
         check (Boolean (Cursor.Valid) and then (Cursor.key = a_Key and Cursor.value = a_Value),
                                                                    "and a value with nuls, whole");
         Cursor.Seek ("zebra");
         check (not Boolean (Cursor.Valid),                         "and beyond the last");

         Iterator.destruct (Cursor.all);
      end;

      --  What the database says of itself, into an unbounded string.
      --
      declare
         Said : unbounded_String;
      begin
         check (Boolean (the_DB.GetProperty ("leveldb.stats", Said)) and Length (Said) > 0,
                                                                    "a property is asked for by its name, and read into an unbounded string");
         check (not Boolean (the_DB.GetProperty ("leveldb.nothing", Said)) and Length (Said) = 0,
                                                                    "one which there is none of gives the string as LevelDB leaves it, which empties it first");
      end;

      DB.destruct (the_DB.all);     -- Closes the database, which was made by C++ with 'new'.

      DestroyDB (Folder, the_Options'unchecked_Access, Outcome'unchecked_Access);
      check (Boolean (Status.ok (Outcome)),                         "the database is removed, by its name");

      Status.destruct (Outcome);
   end a_database;

   --  The comparator of the library, each of whose functions has a form.
   --
   the_comparator_of_the_Library :
   declare
      the_Order : constant Comparator.Pointer := BytewiseComparator;
      Start     :          unbounded_String   := to_unbounded_String ("abcdefg");
      Key       :          unbounded_String   := to_unbounded_String ("abc");
   begin
      check (the_Order /= null and then the_Order.Name = "leveldb.BytewiseComparator",
                                                                    "the comparator of the library gives its name, by the form of a virtual function");
      check (the_Order.Compare ("apple", "banana") < 0 and the_Order.Compare ("b", "b") = 0 and the_Order.Compare ("b" & Nul, "b") > 0,
                                                                    "and compares two strings of Ada, each given as a slice");

      the_Order.FindShortestSeparator (Start, "abzzz");
      check (Start = "abd",                                         "it shortens a key which is an unbounded string, with a limit which is a slice");

      the_Order.FindShortSuccessor (Key);
      check (Key = "b",                                             "and finds a short key after one");
   end the_comparator_of_the_Library;

   --  A comparator which is declared in Ada: LevelDB calls what it overrides, and so do the forms.
   --
   a_comparator_declared_in_Ada :
   declare
      the_Order   : aliased Reversed.Item;     -- Its abstract parent is constructed by C++.
      the_Options : aliased Options.Item      := Options.construct;
      Writing     : aliased WriteOptions.Item := WriteOptions.construct;
      the_DB      : aliased DB.Pointer;
      Outcome     : aliased Status.Item;
      Key         :         unbounded_String  := to_unbounded_String ("abc");
   begin
      check (Comparator.Name (the_Order'unchecked_Access) = "swig4ada.Reversed",
                                                                    "the form of a function which a type of Ada overrides reaches the override");
      check (Comparator.Compare (the_Order'unchecked_Access, "apple", "banana") > 0 and the_Order.Calls = 1,
                                                                    "with strings of Ada which the override is given as slices");

      Comparator.FindShortSuccessor (the_Order, Key);
      check (Key = "abc",                                           "and an unbounded string which the override leaves as it was");

      the_Options.create_if_missing := True;
      the_Options.comparator        := Comparator.Item (the_Order)'unchecked_Access;

      DB.Open (the_Options'unchecked_Access, Folder, the_DB'unchecked_Access, Outcome'unchecked_Access);
      check (Boolean (Status.ok (Outcome)) and the_DB /= null,      "a database is opened with a comparator which is declared in Ada: " & Status.ToString (Outcome));

      for Each of String'("bdac")
      loop
         the_DB.Put (Writing'unchecked_Access, [1 => Each], [1 => Each], Outcome'unchecked_Access);
      end loop;

      check (Keys_of (the_DB) = "d c b a ",                         "whose order the iterator follows");
      check (the_Order.Calls > 1,                                   "as LevelDB has called the function of Ada to compare");

      DB.destruct (the_DB.all);

      DestroyDB (Folder, the_Options'unchecked_Access, Outcome'unchecked_Access);
      Status.destruct (Outcome);
      Comparator.destruct_0 (Comparator.Item (the_Order));
   end a_comparator_declared_in_Ada;

   remove_folder (Folder);

   finish;
end Tester;
