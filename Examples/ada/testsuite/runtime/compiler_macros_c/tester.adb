with
     compiler_macros_c.Binding,
     compiler_macros_c.cc_chosen,
     compiler_macros_c.cc_counted,

     interfaces.C,

     Checks;


procedure Tester
--
--  A header of C which asks whether GCC compiles it, generated with '-compiler-macros'.
--
is
   use compiler_macros_c,
       compiler_macros_c.Binding,
       interfaces.C,
       Checks;

   the_Chosen  : aliased cc_chosen .Item;
   the_Counted : aliased cc_counted.Item;
begin
   check (CC_IS_CPP = 0 and compiled_is_cpp = 0,                         "what GCC defines for C++ alone is not told of in C");

   the_Chosen.wide      := 30;
   the_Chosen.bytes (2) := 20;
   the_Chosen.after     := char'Val (6);

   check (cc_chosen.Item'Object_Size / 8 = Integer (size_of_chosen),     "a structure whose members GCC's own words choose");
   check (chosen_sum (the_Chosen'unchecked_Access) = 56,                 "and C reads its members where Ada wrote them");
   check (cc_scan (4) = 5,                                               "a function which has another name for the linker");
   check (after_the_scan = 98,                                           "and what follows it is bound");

   check (CC_ATOMIC_BY_BUILTINS = atomic_by_builtins
          and atomic_by_builtins = 1,                                    "a header which takes GCC's builtins for its atomic type takes them in C");

   the_Counted.count := 40;
   the_Counted.after := char'Val (9);

   check (cc_counted.Item'Object_Size / 8 = Integer (size_of_counted),   "and its structure is the one which GCC compiles");
   check (counted_sum (the_Counted'unchecked_Access) = 49,               "whose members C reads where Ada wrote them");
   check (CC_ORDERS = compiled_orders and compiled_orders = 543_210,     "the orders of memory have the numbers which GCC gives them");
   check (CC_LOCK_FREE = compiled_lock_free and compiled_lock_free > 0,  "which of its types are free of locks, and a width which its older builtins swap, are told of");
   check (CC_ABI = compiled_abi and compiled_abi >= 1002,                "the version of the ABI of C++ is told of in C, as GCC has it there");
   check (CC_WEAK = 0 and compiled_weak = 0,                             "and that it has weak symbols is not, as GCC has that for C++ alone");
   check (CC_UNITS = compiled_units,                                     "what the processor has of its vector units is told of in C, as GCC has it there");

   Checks.finish;
end Tester;
