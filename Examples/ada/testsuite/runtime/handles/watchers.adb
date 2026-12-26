package body Watchers
is

   overriding
   function count (Self : access Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 2;
   end count;

end Watchers;
