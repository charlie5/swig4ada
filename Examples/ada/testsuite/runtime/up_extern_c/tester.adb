with
     extern_c.Binding,
     extern_c.Hook1_t,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'extern_c' of upstream's suite, after its Python test: functions, typedefs and variables declared
--  within 'extern "C"' and outside it, among them variables which are defined, and one which is set, in an
--  'extern "C"' block of the wrapper, each imported by its C name.
--
is
   use extern_c,
       extern_c.Binding,
       interfaces.C,
       Checks;

   use type Hook1_t.Item;
begin
   RealFunction (2);
   check (int2 = 123,                                                   "a variable declared 'extern ""C""' and defined in a block");
   check (int3 = 456,                                                   "one declared within a block");
   check (int4 = 789,                                                   "and one defined within a block, with its value");

   int1 := 5;
   check (int1 = 5,                                                     "a variable of a typedef of 'extern ""C""'");

   funcy1 (null);
   check (hook1 = null,                                                 "and one of a pointer to a function of such a typedef");

   finish;
end Tester;
