package body Boxes
is

   overriding
   function area (Self : access Item) return double
   is
   begin
      return 10.0 * Self.sides (0) * Self.sides (1);     -- The members of its parent, in their places.
   end area;

end Boxes;
