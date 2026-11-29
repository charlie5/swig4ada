package body Hooks
is

   procedure on_Reset (the_Reset : in re2.DFAStateCacheReset.Pointer)
   is
   begin
      Resets := Resets + 1;
      Budget := the_Reset.state_budget;
   end on_Reset;


   procedure on_Failure (the_Failure : in re2.DFASearchFailure.Pointer)
   is
      pragma Unreferenced (the_Failure);
   begin
      Failures := Failures + 1;
   end on_Failure;

end Hooks;
