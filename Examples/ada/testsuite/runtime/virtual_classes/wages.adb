package body Wages
is

   overriding
   function pay (Self : access Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 101;
   end pay;



   overriding
   function the_Pay (Self : access Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 102;
   end the_Pay;

end Wages;
