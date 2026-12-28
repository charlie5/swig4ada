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



   function to_Ada (the_Text : in swig.Pointers.wchar_t_Pointer;   Count : in C.size_t) return Wide_String
   is
      use swig.Pointers.c_wchar_t_Pointers;
      use type C.size_t;
   begin
      if Count = 0
      then
         return "";
      end if;

      declare
         the_Characters : constant C.wchar_array := Value (the_Text, C.ptrdiff_t (Count));     -- Each of them, whatever it is.
      begin
         for Each of the_Characters
         loop
            if not Each'Valid
            then
               raise Constraint_Error with "a 'wchar_t' which is beyond the characters of 'Wide_Character'";
            end if;
         end loop;

         return C.to_Ada (the_Characters, trim_Nul => False);
      end;
   end to_Ada;



   function to_Ada (the_Text : in swig.Pointers.char16_t_Pointer;   Count : in C.size_t) return Wide_String
   is
      use swig.Pointers.c_char16_t_Pointers;
      use type C.size_t;
   begin
      if Count = 0
      then
         return "";
      end if;

      return C.to_Ada (Value (the_Text, C.ptrdiff_t (Count)), trim_Nul => False);
   end to_Ada;



   function to_Ada (the_Text : in swig.Pointers.char32_t_Pointer;   Count : in C.size_t) return Wide_Wide_String
   is
      use swig.Pointers.c_char32_t_Pointers;
      use type C.size_t;
   begin
      if Count = 0
      then
         return "";
      end if;

      declare
         the_Characters : constant C.char32_array := Value (the_Text, C.ptrdiff_t (Count));     -- Each of them, whatever it is.
      begin
         for Each of the_Characters
         loop
            if not Each'Valid
            then
               raise Constraint_Error with "a 'char32_t' which is beyond the characters of 'Wide_Wide_Character'";
            end if;
         end loop;

         return C.to_Ada (the_Characters, trim_Nul => False);
      end;
   end to_Ada;



   function to_Ada (the_Text : in C.wchar_array) return Wide_String
   is
      use type C.size_t,
               C.wchar_t;

      Count : Natural := 0;     -- Of the characters ahead of the nul.
   begin
      for Each of the_Text
      loop
         exit when Each = C.wide_nul;

         if not Each'Valid
         then
            raise Constraint_Error with "a 'wchar_t' which is beyond the characters of 'Wide_Character'";
         end if;

         Count := Count + 1;
      end loop;

      return Result : Wide_String (1 .. Count)
      do
         for Index in Result'Range
         loop
            Result (Index) := C.to_Ada (the_Text (the_Text'First + C.size_t (Index - 1)));
         end loop;
      end return;
   end to_Ada;



   function to_Ada (the_Text : in C.char16_array) return Wide_String
   is
      use type C.size_t,
               C.char16_t;

      Count : Natural := 0;
   begin
      for Each of the_Text
      loop
         exit when Each = C.char16_nul;
         Count := Count + 1;
      end loop;

      return Result : Wide_String (1 .. Count)
      do
         for Index in Result'Range
         loop
            Result (Index) := C.to_Ada (the_Text (the_Text'First + C.size_t (Index - 1)));
         end loop;
      end return;
   end to_Ada;



   function to_Ada (the_Text : in C.char32_array) return Wide_Wide_String
   is
      use type C.size_t,
               C.char32_t;

      Count : Natural := 0;
   begin
      for Each of the_Text
      loop
         exit when Each = C.char32_nul;

         if not Each'Valid
         then
            raise Constraint_Error with "a 'char32_t' which is beyond the characters of 'Wide_Wide_Character'";
         end if;

         Count := Count + 1;
      end loop;

      return Result : Wide_Wide_String (1 .. Count)
      do
         for Index in Result'Range
         loop
            Result (Index) := C.to_Ada (the_Text (the_Text'First + C.size_t (Index - 1)));
         end loop;
      end return;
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
