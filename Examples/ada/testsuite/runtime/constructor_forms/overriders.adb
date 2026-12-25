package body Overriders
is

   overriding
   function weight (Self : access Heavy) return int
   is
   begin
      return Self.Load;
   end weight;


   overriding
   function rank (Self : access Raised) return int
   is
   begin
      return Self.level + 10;
   end rank;

end Overriders;
