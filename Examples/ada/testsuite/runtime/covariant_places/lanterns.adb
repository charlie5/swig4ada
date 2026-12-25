package body Lanterns
is
   --  Each function calls that of its parent, and makes what that returns hotter by a number of its own, so that the
   --  function which was called is told by the heat.

   procedure warm (the_Flare : in Flare.Pointer;   by : in int)
   is
   begin
      the_Flare.heat := the_Flare.heat + by;
   end warm;



   overriding
   function lit (Self : access Bright) return Flare.Pointer
   is
      Result : constant Flare.Pointer := Veiled.lit (Veiled.Item (Self.all)'Access);
   begin
      as_Flare := as_Flare + 1;
      warm (Result, by => 100);

      return Result;
   end lit;



   overriding
   function lit (Self : access Bright) return Beam.Pointer
   is
      Result : constant Beam.Pointer := Veiled.lit (Veiled.Item (Self.all)'Access);
   begin
      as_Beam := as_Beam + 1;
      warm (Beam.as_Flare (Result), by => 200);

      return Result;
   end lit;



   overriding
   function veil (Self : access Bright) return int
   is
   begin
      return Veiled.veil (Veiled.Item (Self.all)'Access) + 1;
   end veil;



   overriding
   function lit (Self : access Half) return Beam.Pointer
   is
      Result : constant Beam.Pointer := Veiled.lit (Veiled.Item (Self.all)'Access);
   begin
      as_Beam := as_Beam + 1;
      warm (Beam.as_Flare (Result), by => 200);

      return Result;
   end lit;



   overriding
   function lit (Self : access Staged) return Flare.Pointer
   is
      Result : constant Flare.Pointer := Arena.lit (Arena.Item (Self.all)'Access);
   begin
      as_Flare := as_Flare + 1;
      warm (Result, by => 100);

      return Result;
   end lit;



   overriding
   function lit (Self : access Staged) return Beam.Pointer
   is
      Result : constant Beam.Pointer := Arena.lit (Arena.Item (Self.all)'Access);
   begin
      as_Beam := as_Beam + 1;
      warm (Beam.as_Flare (Result), by => 200);

      return Result;
   end lit;



   overriding
   function lit (Self : access Staged) return Spot.Pointer
   is
      Result : constant Spot.Pointer := Arena.lit (Arena.Item (Self.all)'Access);
   begin
      as_Spot := as_Spot + 1;
      warm (Beam.as_Flare (Spot.as_Beam (Result)), by => 300);

      return Result;
   end lit;



   overriding
   function seats (Self : access Staged) return int
   is
   begin
      return Arena.seats (Arena.Item (Self.all)'Access) + 1;
   end seats;

end Lanterns;
