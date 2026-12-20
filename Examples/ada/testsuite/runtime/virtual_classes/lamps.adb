package body Lamps
is

   overriding
   function glow (Self : access Item) return int
   is
   begin
      return 100 + Hooded.glow (Hooded.Item (Self.all)'Access);
   end glow;



   overriding
   function glow (Self : access Bright) return int
   is
      pragma Unreferenced (Self);
   begin
      return 200;
   end glow;

end Lamps;
