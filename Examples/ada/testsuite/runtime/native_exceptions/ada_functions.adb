with
     native_exceptions.Binding,
     native_exceptions.Failure.Guards,
     swig.cpp_Exceptions,
     interfaces.C.Strings;

package body ada_Functions
is

   overriding
   procedure finalize (Self : in out Watch)
   is
      pragma Unreferenced (Self);
   begin
      Finalized := Finalized + 1;
   end finalize;



   Why : aliased char_array := to_C ("thrown for Ada");


   procedure throws_a_Failure (the_Value : in int)
   is
      the_Watch : Watch with Unreferenced;
   begin
      native_exceptions.Binding.throw_failure (Strings.to_chars_ptr (Why'Access), the_Value);
   end throws_a_Failure;



   procedure raises_Refused (the_Value : in int)
   is
      the_Watch : Watch with Unreferenced;
   begin
      raise Refused with "refused" & the_Value'Image;
   end raises_Refused;



   procedure throws_by_Ada (the_Value : in int)
   is
      use native_exceptions;

      the_Watch   :         Watch with Unreferenced;
      the_Failure : aliased Failure.Item := Failure.construct (Strings.to_chars_ptr (Why'Access), the_Value);
      the_Guard   :         Failure.Guards.Guard (the_Failure'Access) with Unreferenced;
   begin
      Failure.throw (the_Failure);
   end throws_by_Ada;



   procedure asks_and_passes_on (the_Value : in int)
   is
      use swig.cpp_Exceptions;

      the_Watch : Watch with Unreferenced;
   begin
      native_exceptions.Binding.throw_failure (Strings.to_chars_ptr (Why'Access), the_Value);
   exception
      when the_Occurrence : others =>
         Learnt :=          thrown_Name    (the_Occurrence) = "Failure"
                   and then thrown_Message (the_Occurrence) = "thrown for Ada";
         raise;
   end asks_and_passes_on;

end ada_Functions;
