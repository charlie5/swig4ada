with
     cpp20_spaceship_operator.Binding,
     cpp20_spaceship_operator.A,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp20_spaceship_operator' of upstream's suite, after its Python test: the three way comparison of C++20,
--  as an operator of a class, renamed, and in the values of a variable and of a default argument, which C++ works
--  out. A constant whose value is a three way comparison is not worked out, and is left out (with a warning).
--
is
   use cpp20_spaceship_operator,
       cpp20_spaceship_operator.Binding,
       interfaces.C,
       Checks;

   x : aliased A.Item := A.construct (1);
   y : aliased A.Item := A.construct (2);
begin
   check (v = 42,                                                       "a variable whose value is worked out by C++");

   check (spaceship (x'unchecked_Access, y'unchecked_Access) < 0,       "the operator of a class, renamed");
   check (spaceship (x'unchecked_Access, x'unchecked_Access) = 0,       "of two which are equal");
   check (spaceship (y'unchecked_Access, x'unchecked_Access) > 0,       "and the other way");

   check (f = 42 and f (7) = 7,                                         "a default argument whose value is a three way comparison");

   finish;
end Tester;
