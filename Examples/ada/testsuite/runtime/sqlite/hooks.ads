with
     sqlite.Pointers,
     sqlite.pointer_Pointers,

     swig.Pointers,
     interfaces.C;


package Hooks
--
-- Subprograms of Ada which SQLite calls: one for each row of the result of a query, and one for each use, in a
-- statement of SQL, of a function which the tester adds. They are at library level, as C calls them.
--
is
   use interfaces.C;

   Rows  : Natural := 0;     -- The rows which SQLite has given 'count_Row'.
   Total : Integer := 0;     -- The sum of their first columns.
   Uses  : Natural := 0;     -- The times which SQLite has called 'doubled'.


   function  count_Row (the_Data : in swig.void_ptr;
                        Columns  : in int;
                        Values   : in swig.Pointers.chars_ptr_Pointer;
                        Names    : in swig.Pointers.chars_ptr_Pointer) return int
     with Convention => C;
   --
   -- The callback of 'sqlite3_exec'.


   procedure doubled (the_Context : in sqlite.Pointers.sqlite3_context_Pointer;
                      Count       : in int;
                      Arguments   : in sqlite.pointer_Pointers.sqlite3_value_Pointer_Pointer)
     with Convention => C;
   --
   -- A function of SQL, 'doubled (x)', which gives twice its argument.

end Hooks;
