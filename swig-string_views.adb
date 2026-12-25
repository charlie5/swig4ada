with
     ada.unchecked_Conversion,
     System;

package body swig.string_Views
is

   function to_Ada (the_Characters : in C.Strings.chars_ptr;
                    Count          : in C.size_t) return String
   is
      use type C.size_t,
               C.Strings.chars_ptr;

      function to_Address is new ada.unchecked_Conversion (C.Strings.chars_ptr, System.Address);
   begin
      if Count = 0
      then
         return "";
      end if;

      if the_Characters = C.Strings.null_Ptr
      then
         raise C.Strings.Dereference_Error;
      end if;

      declare
         the_Array : C.char_array (0 .. Count - 1);     -- The characters themselves, where C++ has them.
         for the_Array'Address use to_Address (the_Characters);
         pragma Import (Ada, the_Array);
      begin
         return C.to_Ada (the_Array, trim_Nul => False);
      end;
   end to_Ada;

end swig.string_Views;
