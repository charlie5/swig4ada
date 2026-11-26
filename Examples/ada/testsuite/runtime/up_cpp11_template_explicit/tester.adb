with
     cpp11_template_explicit.Binding,
     cpp11_template_explicit.A,
     cpp11_template_explicit.TemperInt,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp11_template_explicit' of upstream's suite, after its Python test: instances of a function template
--  which are instantiated explicitly, and declared 'extern template', returning a number, a class and an instance of
--  a class template.
--
is
   use cpp11_template_explicit,
       cpp11_template_explicit.Binding,
       interfaces.C,
       Checks;

   the_A      : constant A.Item         := my_templated_function_A (2, 2.0);
   the_Temper : constant TemperInt.Item := my_templated_function_TemperInt (3, 3.0);
begin
   check (my_templated_function_int (1, 1.0) = 0,                       "an instance which returns a number");
   check (A.memberFunction (the_A) = 100,                               "one which returns a class");
   check (the_Temper'Size = int'Size,                                   "and one which returns an instance of a class template");

   finish;
end Tester;
