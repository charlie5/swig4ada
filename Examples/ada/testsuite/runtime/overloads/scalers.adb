package body Scalers
is

   overriding
   function scale (Self : access Item;   arg_1 : in double) return int
   is
      pragma Unreferenced (Self, arg_1);
   begin
      return 22;
   end scale;


   overriding
   function scale (Self : access Item;   arg_1 : in long_double) return int
   is
      pragma Unreferenced (Self, arg_1);
   begin
      return 23;
   end scale;


   overriding
   function mark (Self : access Item;   arg_1 : in wchar_t) return int
   is
      pragma Unreferenced (Self, arg_1);
   begin
      return 24;
   end mark;


   overriding
   function mark (Self : access Item;   arg_1 : in char16_t) return int
   is
      pragma Unreferenced (Self, arg_1);
   begin
      return 25;
   end mark;

end Scalers;
