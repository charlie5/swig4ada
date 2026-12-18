package body Readings
is

   overriding
   function scaled (Self : access Item) return int
   is
   begin
      return Self.level * Self.Factor;
   end scaled;

end Readings;
