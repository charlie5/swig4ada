with
     warnings.Binding,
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

   finish;
end Tester;
