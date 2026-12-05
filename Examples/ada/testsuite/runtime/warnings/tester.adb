with
     warnings.Binding,
     warnings.Meter,
     interfaces.C,
     Checks;


procedure Tester
--
--  The binding of declarations which are warned of. What can be bound is bound; the launcher
--  compares the warnings themselves with the 'expected-warnings' file of this case.
--
is
   use Standard.warnings.Binding,
       interfaces.C,
       Checks;
begin
   check (kept (41) = 42,     "a function with nothing to warn of is bound, beside those which are left out");

   --  'per_thread' and 'Tallied::tally' are variables of which each thread has its own. (Until 2026-11-29 each was
   --  imported by its name, as a variable of one address is, and a program which read it did not link. Found by
   --  'hooks::context' of RE2.)
   --
   check (per_thread_sum = 7,    "a function which reads a variable of each thread is bound, where the variable itself is left out");

   --  'scale_span' takes a 'Scale' which the interface does not declare, and 'Meter' has an enumeration of that name.
   --  (Until 2026-12-05 the function was bound as one which takes a pointer to that enumeration, with no warning.)
   --
   check (meter_scale (Standard.warnings.Meter.Coarse) = 2,    "a function which takes an enumeration of a class is bound, where one which takes a type of that name that is not declared is left out");

   finish;
end Tester;
