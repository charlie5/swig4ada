with
     sqlite_thick.Pointers,
     sqlite_thick.pointer_Pointers,

     swig.Pointers,
     interfaces.C,
     System.Storage_Elements,
     ada.Strings.unbounded,
     ada.unchecked_Conversion;


package Hooks
--
-- Subprograms of Ada which SQLite calls: one for each row of the result of a query, and one for each use, in a
-- statement of SQL, of a function which the tester adds. They are at library level, as C calls them.
--
-- A callback takes its strings as C passes them, with '-thicken' as without it, and reads each itself; what it asks
-- of SQLite and gives it, it asks and gives by the forms.
--
is
   use interfaces.C;

   Rows : Natural := 0;                                 -- The rows which SQLite has given 'note_Row'.
   Seen : ada.Strings.unbounded.unbounded_String;       -- What they held: 'name=value;' for each column.
   Uses : Natural := 0;                                 -- The times which SQLite has called 'shouted'.


   function  note_Row (the_Data : in swig.void_ptr;
                       Columns  : in int;
                       Values   : in swig.Pointers.chars_ptr_Pointer;
                       Names    : in swig.Pointers.chars_ptr_Pointer) return int
     with Convention => C;
   --
   -- The callback of 'sqlite3_exec'. A value which is null in SQL is a null pointer, and is noted as '<null>'.


   procedure shouted (the_Context : in sqlite_thick.Pointers.sqlite3_context_Pointer;
                      Count       : in int;
                      Arguments   : in sqlite_thick.pointer_Pointers.sqlite3_value_Pointer_Pointer)
     with Convention => C;
   --
   -- A function of SQL, 'shouted (x)', which gives the text of its argument in capitals.


   function to_Destructor is new ada.unchecked_Conversion (System.Address, sqlite_thick.p_f_p_void_ret_void);

   Transient : constant sqlite_thick.p_f_p_void_ret_void
     := to_Destructor (System.Storage_Elements.to_Address (System.Storage_Elements.integer_Address'Last));
   --
   -- 'SQLITE_TRANSIENT' of the header, a cast of -1 to a pointer to a function, which is no constant of a binding. It
   -- has SQLite copy a text which it is given, as it must where the text is given by a form: the form gives SQLite a
   -- copy of its string of Ada which lasts for the call alone, and SQLite would keep the pointer ('SQLITE_STATIC',
   -- which is null).

end Hooks;
