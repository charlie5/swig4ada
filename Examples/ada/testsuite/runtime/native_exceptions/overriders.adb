with
     native_exceptions.Failure.Guards,
     ada_Functions,
     interfaces.C.Strings;

package body Overriders
is

   Why : aliased char_array := to_C ("thrown by an override");


   procedure refuse (the_Code : in int)
     with No_Return;
   --
   --  Throws a 'Failure' of that code, which is made here: its guard destructs it as the exception leaves.


   procedure refuse (the_Code : in int)
   is
      the_Watch   :         ada_Functions.Watch with Unreferenced;
      the_Failure : aliased Failure.Item := Failure.construct (Strings.to_chars_ptr (Why'Access), the_Code);
      the_Guard   :         Failure.Guards.Guard (the_Failure'Access) with Unreferenced;
   begin
      Failure.throw (the_Failure);
   end refuse;



   overriding
   function visit (Self : access Refuser;   the_Value : in int) return int
   is
      pragma Unreferenced (Self);
   begin
      if the_Value < 0
      then
         refuse (the_Code => -the_Value);
      end if;

      return the_Value * 2;
   end visit;



   overriding
   function weigh (Self : access Balance;   the_Status : in Status.Item) return int
   is
      pragma Unreferenced (Self);
   begin
      if the_Status.code < 0
      then
         refuse (the_Code => -the_Status.code);
      end if;

      return the_Status.code * the_Status.detail;
   end weigh;

end Overriders;
