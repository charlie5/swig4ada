package body Tunings
is

   overriding
   function the_Pitch (Self : access Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 103;
   end the_Pitch;

end Tunings;
