with
     cpp11_using_functor.OverloadedIntDouble,
     cpp11_using_functor.IntCase,

     swig.std_Strings,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp11_using_functor' of upstream's suite, after its Python test: a class whose two bases each have an
--  'operator()', which the interface file renames 'call', and which 'using' declarations bring into the class as two
--  overloads, each of which returns a 'std::string'.
--
is
   use cpp11_using_functor,
       swig.std_Strings,
       interfaces.C,
       Checks;

   the_Overloaded : constant OverloadedIntDouble.Item := OverloadedIntDouble.construct;
   Result         : aliased  std_String;
begin
   OverloadedIntDouble.call (the_Overloaded, int'(7), Result'unchecked_Access);
   check (to_Ada (Result) = "Int:7",                                    "an operator of a base brought in by 'using', renamed");

   OverloadedIntDouble.call (the_Overloaded, 2.5, Result'unchecked_Access);
   check (to_Ada (Result) = "Double:2.500000",                          "and its overload of the other base");

   IntCase.call (OverloadedIntDouble.as_IntCase (the_Overloaded).all, 3, Result'unchecked_Access);
   check (to_Ada (Result) = "Int:3",                                    "the operator of the base itself");

   destruct (Result);
   finish;
end Tester;
