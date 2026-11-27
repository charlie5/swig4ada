package body Seals
is

   overriding
   function joined (Self : access Item;   other : in Ring.Item'Class) return int
   is
      pragma Unreferenced (Self);
   begin
      return 300 + other.n;
   end joined;



   overriding
   function last (Self : access Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 999;
   end last;

end Seals;
