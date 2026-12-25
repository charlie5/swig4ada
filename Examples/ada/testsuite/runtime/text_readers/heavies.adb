package body Heavies
is

   overriding
   function weight (Self : access Heavy) return int
   is
   begin
      return Self.Load;
   end weight;

end Heavies;
