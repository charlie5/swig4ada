package body swig.wide_Strings
is

   function to_Ada (the_Text : in swig.Pointers.wchar_t_Pointer) return Wide_String
   is
      use swig.Pointers.c_wchar_t_Pointers;
   begin
      if the_Text = null
      then
         return "";
      end if;

      declare
         the_Characters : constant C.wchar_array := Value (the_Text);     -- With their nul.
      begin
         for Each of the_Characters
         loop
            if not Each'Valid
            then
               raise Constraint_Error with "a 'wchar_t' which is beyond the characters of 'Wide_Character'";
            end if;
         end loop;

         return C.to_Ada (the_Characters);
      end;
   end to_Ada;



   function to_Ada (the_Text : in swig.Pointers.char16_t_Pointer) return Wide_String
   is
      use swig.Pointers.c_char16_t_Pointers;
   begin
      if the_Text = null
      then
         return "";
      end if;

      return C.to_Ada (Value (the_Text));
   end to_Ada;



   function to_Ada (the_Text : in swig.Pointers.char32_t_Pointer) return Wide_Wide_String
   is
      use swig.Pointers.c_char32_t_Pointers;
   begin
      if the_Text = null
      then
         return "";
      end if;

      declare
         the_Characters : constant C.char32_array := Value (the_Text);     -- With their nul.
      begin
         for Each of the_Characters
         loop
            if not Each'Valid
            then
               raise Constraint_Error with "a 'char32_t' which is beyond the characters of 'Wide_Wide_Character'";
            end if;
         end loop;

         return C.to_Ada (the_Characters);
      end;
   end to_Ada;



   package body Guards
   is
      overriding
      procedure finalize (Self : in out Guard)
      is
      begin
         destruct (Self.Target.all);
      end finalize;
   end Guards;

end swig.wide_Strings;
