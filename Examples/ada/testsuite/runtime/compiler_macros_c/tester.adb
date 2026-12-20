with
     compiler_macros_c.Binding,
     compiler_macros_c.cc_chosen,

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

   the_Chosen : aliased cc_chosen.Item;
begin
   check (CC_IS_CPP = 0 and compiled_is_cpp = 0,                         "what GCC defines for C++ alone is not told of in C");

   the_Chosen.wide      := 30;
   the_Chosen.bytes (2) := 20;
   the_Chosen.after     := char'Val (6);

   check (cc_chosen.Item'Object_Size / 8 = Integer (size_of_chosen),     "a structure whose members GCC's own words choose");
   check (chosen_sum (the_Chosen'unchecked_Access) = 56,                 "and C reads its members where Ada wrote them");
   check (cc_scan (4) = 5,                                               "a function which has another name for the linker");
   check (after_the_scan = 98,                                           "and what follows it is bound");

   Checks.finish;
end Tester;
