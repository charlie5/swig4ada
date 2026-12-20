with
     re2.Binding,
     re2.c_RE2;


package body Hooks
is
   use type re2.c_RE2.Pointer;


   procedure on_Reset (the_Reset : in re2.DFAStateCacheReset.Pointer)
   is
   begin
      Resets := Resets + 1;
      Budget := the_Reset.state_budget;

      --  RE2 keeps the expression in a variable of which each thread has its own, for the time of the call.
      --
      is_Told := re2.Binding.context.all /= null;
   end on_Reset;


   procedure on_Failure (the_Failure : in re2.DFASearchFailure.Pointer)
   is
      pragma Unreferenced (the_Failure);
   begin
      Failures := Failures + 1;
   end on_Failure;

end Hooks;
