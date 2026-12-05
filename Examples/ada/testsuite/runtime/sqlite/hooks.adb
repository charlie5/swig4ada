with
     sqlite.Binding,
     interfaces.C.Strings;


package body Hooks
is
   use sqlite.Binding;


   function count_Row (the_Data : in swig.void_ptr;
                       Columns  : in int;
                       Values   : in swig.Pointers.chars_ptr_Pointer;
                       Names    : in swig.Pointers.chars_ptr_Pointer) return int
   is
      pragma Unreferenced (the_Data, Names);

      the_Values : constant swig.Pointers.chars_ptr_array
        := swig.Pointers.C_chars_ptr_Pointers.Value (Values, ptrdiff_t (Columns));
   begin
      Rows  := Rows  + 1;
      Total := Total + Integer'Value (interfaces.C.Strings.Value (the_Values (the_Values'First)));

      return 0;     -- Which asks for the next row.
   end count_Row;



   procedure doubled (the_Context : in sqlite.Pointers.sqlite3_context_Pointer;
                      Count       : in int;
                      Arguments   : in sqlite.pointer_Pointers.sqlite3_value_Pointer_Pointer)
   is
      pragma Unreferenced (Count);
   begin
      Uses := Uses + 1;
      sqlite3_result_int (the_Context,  2 * sqlite3_value_int (Arguments.all));
   end doubled;

end Hooks;
