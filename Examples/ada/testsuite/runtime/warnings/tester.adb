with
     warnings.Binding,
     warnings.later_seed,
     warnings.later_fn_pointer,
     warnings.Meter,
     warnings.Sampler,
     warnings.Gauged,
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
   --  'hooks::context' of RE2. Until 2026-12-20 each was left out, with a warning.)
   --
   check (per_thread_sum = 7 and per_thread.all = 3,    "a variable of each thread is bound by a function, and draws no warning");

   --  'scale_span' takes a 'Scale' which the interface does not declare, and 'Meter' has an enumeration of that name.
   --  (Until 2026-12-05 the function was bound as one which takes a pointer to that enumeration, with no warning.)
   --
   check (meter_scale (Standard.warnings.Meter.Coarse) = 2,    "a function which takes an enumeration of a class is bound, where one which takes a type of that name that is not declared is left out");

   --  'Gauged' has a member of a structure with no name, which points to that 'Scale'. (Until 2026-12-05 it was bound
   --  as a pointer to the enumeration of 'Meter'.) It reserves its storage, so the record has the size of its class.
   --
   check (Standard.warnings.Gauged.Item'Object_Size / 8 = Integer (size_of_gauged),
                                             "a class with a member of a nested type that points to a type which is not declared has its size");

   --  'Sealed' is named by its keyword alone, in the four functions which use it. (Until 2026-12-05 it was a type
   --  which is not known, and each of the four was left out: 'sealed_made', which returns one, and 'sealed_sum', which
   --  takes one, still are.)
   --
   check (sealed_first (sealed_at) = 1,      "a function which takes a pointer to a class that its keyword alone declares is bound, where one which takes the class itself is left out");

   --  'place_t' is a typedef of 'off_t', which the interface file does not show the tool ('%include <sys_types.i>'
   --  does). (Until 2026-12-18 the typedef was a class which is declared and not defined, an address, with nothing
   --  said: 'place_after' was bound, and gave a number where Ada took an address. It is now left out, as
   --  'place_ahead' is, with the warning which names the file.)
   --
   check (place_twice (20) = 40,             "a function is bound beside those which name a typedef of a type of the C library that a library file declares");

   --  'seeded_fn' is a function type with a parameter of a type which is not known: it is left out, with the pointer
   --  to it and 'seeded_by', which takes one. 'later_fn' names a structure which is declared after it, and is bound.
   --  (Until 2026-12-18 the first ended the run.)
   --
   a_function_Type_beside_one_which_is_left_out :
   declare
      the_Seed     : aliased  warnings.later_seed.Item       := (seed => 6);
      the_Function : constant warnings.later_fn_pointer.Item := later_default;
   begin
      check (later_by (the_Function, the_Seed'unchecked_Access, 3) = 19,
                                             "a function type is bound beside one which is left out for a type that is not known");
   end a_function_Type_beside_one_which_is_left_out;

   --  'sampled', 'seeded', a constructor of 'Sampler' and its 'put' take a type which the tool is not shown: each is
   --  left out, and so is its function of the wrapper file, which could not name the type. What is bound beside them
   --  is called here. (Until 2026-12-18 the wrapper file of this case did not compile.)
   --
   beside_Functions_which_have_no_wrapper_Function :
   declare
      the_Sampler : constant Standard.warnings.Sampler.Item := Standard.warnings.Sampler.construct;
   begin
      check (unsampled (3) = 4,              "a function is bound beside two which are left out, with their wrapper functions");
      check (Standard.warnings.Sampler.count (the_Sampler) = 2,
                                             "and a constructor beside one which is left out, with its construction function");
   end beside_Functions_which_have_no_wrapper_Function;

   finish;
end Tester;
