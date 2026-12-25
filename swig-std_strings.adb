with
     ada.unchecked_Conversion,
     System;

package body swig.std_Strings
is

   function to_Ada (Self : in std_String) return String
   is
      use type C.size_t;

      function to_Address is new ada.unchecked_Conversion (C.Strings.chars_ptr, System.Address);

      Count : constant C.size_t := Length (Self);
   begin
      if Count = 0
      then
         return "";
      end if;

      declare
         the_Characters : C.char_array (0 .. Count - 1);     -- The characters themselves, where C++ has them.
         for the_Characters'Address use to_Address (c_str (Self));
         pragma Import (Ada, the_Characters);
      begin
         return C.to_Ada (the_Characters, trim_Nul => False);
      end;
   end to_Ada;



   overriding
   procedure finalize (Self : in out Guard)
   is
   begin
      destruct (Self.Target.all);
   end finalize;

end swig.std_Strings;
