package body Criers
is
   --  What the functions return, which lasts as long as the program, as what those of the class return does.
   --
   the_Motto : aliased wchar_array  := to_C (Wide_String'     ("cried " & Wide_Character'Val (16#20AC#)));
   the_Seal  : aliased char32_array := to_C (Wide_Wide_String'("wax "   & Wide_Wide_Character'Val (16#1F600#)));


   overriding
   function motto (Self : access Crier) return swig.Pointers.wchar_t_Pointer
   is
      pragma Unreferenced (Self);
   begin
      return the_Motto (the_Motto'First)'Access;
   end motto;


   overriding
   function weigh (Self : access Crier;   words : in swig.Pointers.wchar_t_Pointer) return int
   is
      pragma Unreferenced (Self);
   begin
      return 2 * int (swig.Pointers.c_wchar_t_Pointers.Value (words)'Length - 1);     -- Less the nul.
   end weigh;


   overriding
   function seal (Self : access Crier) return swig.Pointers.char32_t_Pointer
   is
      pragma Unreferenced (Self);
   begin
      return the_Seal (the_Seal'First)'Access;
   end seal;

end Criers;
