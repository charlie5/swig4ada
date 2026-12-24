with
     native_exceptions.Binding,
     native_exceptions.Failure.Guards,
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

end ada_Functions;
