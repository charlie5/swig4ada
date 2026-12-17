package body Screens
is

   overriding
   function sift (Self : access Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 100;
   end sift;

end Screens;
