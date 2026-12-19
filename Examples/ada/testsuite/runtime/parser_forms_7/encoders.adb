package body Encoders
is
   use type interfaces.C.int;

   overriding
   function encode (Self : access Item;   arg_1 : in interfaces.C.int) return interfaces.C.int
   is
      pragma Unreferenced (Self);
   begin
      return arg_1 * 2;
   end encode;

end Encoders;
