package body Lamps
is

   overriding
   function glow (Self : access Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 103;
   end glow;



   overriding
   function glow (Self : access Bright) return int
   is
      pragma Unreferenced (Self);
   begin
      return 200;
   end glow;



   overriding
   function lit (Self : access Sooty) return Flame.Pointer
   is
   begin
      Count := Count + 1;
      return Smoky.lit (Smoky.Item (Self.all)'Access);
   end lit;

end Lamps;
