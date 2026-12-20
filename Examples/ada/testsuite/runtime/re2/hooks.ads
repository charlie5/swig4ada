with
     re2.DFAStateCacheReset,
     re2.DFASearchFailure,
     interfaces.C;


package Hooks
--
-- The procedures which RE2 calls when its automaton runs out of room, and what they were told.
--
is
   Resets   : Natural := 0;
   Failures : Natural := 0;
   Budget   : interfaces.Integer_64 := 0;     -- The room which the automaton had, as RE2 gave it at the last reset.
   is_Told  : Boolean := False;               -- RE2 said, at the last reset, for which expression it calls.

   procedure on_Reset   (the_Reset   : in re2.DFAStateCacheReset.Pointer)   with Convention => C;
   procedure on_Failure (the_Failure : in re2.DFASearchFailure  .Pointer)   with Convention => C;

end Hooks;
