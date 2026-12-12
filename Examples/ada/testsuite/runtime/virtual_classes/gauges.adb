package body Gauges
is

   overriding
   function reading (Self : access Own) return int
   is
      pragma Unreferenced (Self);
   begin
      return 22;
   end reading;



   overriding
   function ticks (Self : access Own) return int
   is
      pragma Unreferenced (Self);
   begin
      return 33;
   end ticks;

end Gauges;
