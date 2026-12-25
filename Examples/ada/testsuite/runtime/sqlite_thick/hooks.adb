with
     sqlite_thick.Binding,
     interfaces.C.Strings,
     ada.Characters.handling;


package body Hooks
is
   use sqlite_thick.Binding,
       ada.Strings.unbounded;


   function note_Row (the_Data : in swig.void_ptr;
                      Columns  : in int;
                      Values   : in swig.Pointers.chars_ptr_Pointer;
                      Names    : in swig.Pointers.chars_ptr_Pointer) return int
   is
      pragma Unreferenced (the_Data);

      use interfaces.C.Strings;

      the_Values : constant swig.Pointers.chars_ptr_array := swig.Pointers.C_chars_ptr_Pointers.Value (Values, ptrdiff_t (Columns));
      the_Names  : constant swig.Pointers.chars_ptr_array := swig.Pointers.C_chars_ptr_Pointers.Value (Names,  ptrdiff_t (Columns));
   begin
      Rows := Rows + 1;

      for i in the_Values'Range
      loop
         append (Seen,   Value (the_Names (i))
                       & "="
                       & (if the_Values (i) = null_Ptr then "<null>"     -- A null pointer is asked first: 'Value' of one raises.
                                                       else Value (the_Values (i)))
                       & ";");
      end loop;

      return 0;     -- Which asks for the next row.
   end note_Row;



   procedure shouted (the_Context : in sqlite_thick.Pointers.sqlite3_context_Pointer;
                      Count       : in int;
                      Arguments   : in sqlite_thick.pointer_Pointers.sqlite3_value_Pointer_Pointer)
   is
      pragma Unreferenced (Count);

      the_Text : constant String := sqlite3_value_text (Arguments.all);     -- The form: the empty string for a value which is null.
   begin
      Uses := Uses + 1;
      sqlite3_result_text (the_Context,  ada.Characters.handling.to_Upper (the_Text),  -1,  Transient);
   end shouted;

end Hooks;
