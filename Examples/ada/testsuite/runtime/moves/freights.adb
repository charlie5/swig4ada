package body Freights
is

   overriding
   function load (Self : access Item) return int
   is
   begin
      return Self.weight + 100;
   end load;

end Freights;
