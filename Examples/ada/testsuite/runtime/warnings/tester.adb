with
     warnings.Binding,
     warnings.later_seed,
     warnings.later_fn_pointer,
     warnings.Meter,
     warnings.Sampler,
     warnings.Gauged,
     warnings.Looped,
     warnings.Looped_named,
     warnings.looped_t,
     warnings.Looped_row,
     warnings.Looped_near,
     warnings.Looped_far,
     warnings.Twice_first,
     warnings.Twice_second,
     warnings.Maker,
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

   --  What no compiler takes. 'Looped' would hold an object of itself as it is written, 'Looped_named' through a
   --  typedef, 'Looped_row' in an array, and 'Looped_far' through a member of 'Looped_near', which holds one of it. The
   --  member is left out, and each is a class which C++ alone makes, whose other members are reached by a function.
   --  (Until 2026-12-26 each ended the run.)
   --
   Classes_which_would_hold_themselves :
   declare
      package Looped       renames Standard.warnings.Looped;
      package Looped_named renames Standard.warnings.Looped_named;
      package Looped_row   renames Standard.warnings.Looped_row;
      package Looped_near  renames Standard.warnings.Looped_near;
      package Looped_far   renames Standard.warnings.Looped_far;

      the_Looped : constant Looped      .Pointer := Looped      .new_Item;
      the_Named  : constant Looped_named.Pointer := Looped_named.new_Item;
      the_Row    : constant Looped_row  .Pointer := Looped_row  .new_Item;
      the_Near   : constant Looped_near .Pointer := Looped_near .new_Item;
      the_Far    : constant Looped_far  .Pointer := Looped_far  .new_Item;
   begin
      Looped      .count (the_Looped).all                 := 5;
      Looped_named.count (the_Named) .all                 := 6;
      Looped_row  .count (the_Row)   .all                 := 7;
      Looped_near .count (the_Near)  .all                 := 10;
      Looped_far  .count (Looped_near.far (the_Near)).all := 20;
      Looped_far  .count (the_Far)   .all                 := 4;

      check (count_of_looped (the_Looped) = 5,     "a class which would hold an object of itself is bound without that member");
      check (count_of_named  (Standard.warnings.looped_t.Pointer (the_Named)) = 7,
                                                   "and so is one which would hold itself through a typedef");
      check (count_of_row    (the_Row)    = 9,     "and one which would hold an array of itself");
      check (count_of_near   (the_Near)   = 30,    "a class which holds one that would hold it in turn keeps its member");
      check (count_of_far    (the_Far)    = 7,     "and the other is bound without its own");

      Looped      .delete (the_Looped);
      Looped_named.delete (the_Named);
      Looped_row  .delete (the_Row);
      Looped_near .delete (the_Near);
      Looped_far  .delete (the_Far);
   end Classes_which_would_hold_themselves;

   --  'Twice' is defined a second time, as 'Twice_second', which holds the first by its typedef: the later definition
   --  is left out, and 'Twice_second' is a name of the first. (Until 2026-12-26 this ended the run.)
   --
   A_Structure_which_is_defined_again :
   declare
      the_First  : aliased Standard.warnings.Twice_first .Item := (a => 8);
      the_Second : aliased Standard.warnings.Twice_second.Item := (a => 9);
   begin
      check (first_of_twice  (the_First 'unchecked_Access) = 8,      "a structure which is defined again by its tag is bound as it is defined first");
      check (second_of_twice (the_Second'unchecked_Access) = 10,     "and the name of the later definition is one of the first");
      check (after_those = 17,                                       "and what follows them is bound");
   end A_Structure_which_is_defined_again;

   --  'Unmade' is an enumeration which is declared and never defined, and names no underlying type: 'take_unmade',
   --  'give_unmade' and 'Maker::put' take or return one, and are left out with their functions of the wrapper. 'Made'
   --  names its type by being scoped, and is whole but for its literals. (Until 2026-12-26 the three were bound, and
   --  the wrapper file did not compile.)
   --
   beside_an_Enumeration_which_is_never_defined :
   declare
      use type Standard.warnings.Made;
      the_Maker : constant Standard.warnings.Maker.Item := Standard.warnings.Maker.construct;
   begin
      check (beside_unmade = 29,                                 "a function is bound beside those which take or return an enumeration that is declared and never defined");
      check (Standard.warnings.Maker.kept (the_Maker) = 3,       "and a member function beside one which takes it");
      check (Standard.warnings.Maker.same (the_Maker, Standard.warnings.nil) = Standard.warnings.Made'(Standard.warnings.nil),
                                                                 "and one which takes and returns an enumeration that is declared with its type");
   end beside_an_Enumeration_which_is_never_defined;

   --  'reach_t' is a typedef of 'socklen_t', which the interface file does not show the tool ('%include
   --  <sys_socket.i>' does), and which the typedef is the first to name. (Until 2026-12-27 it was a class which is
   --  declared and not defined, an address: 'reach_after' was bound, and gave the address of a copy of the number,
   --  and the wrapper stopped at 'reach_fn'. Each is now left out, as 'reach_ahead' is, with the warning which names
   --  the file.)
   --
   check (reach_twice (20) = 40,             "a function is bound beside those which name a typedef of a type of the sockets that a library file declares");

   finish;
end Tester;
