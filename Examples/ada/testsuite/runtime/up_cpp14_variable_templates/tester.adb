with
     cpp14_variable_templates.Binding,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp14_variable_templates' of upstream's suite, after its Python test: instances of variable templates of
--  C++14. One whose value is worked out ('sizeof (T) * 8') is a constant; those whose value is the call of a 'constexpr'
--  function ('compute_factorial (N)') have it from the wrapper. (Until 2026-12-18 they were left out, with a warning,
--  and the function alone was called.)
--
is
   use cpp14_variable_templates,
       cpp14_variable_templates.Binding,
       interfaces.C,
       Checks;
begin
   check (bits_in_char = 8,                                             "an instance of a variable template");
   check (compute_factorial (5) = 120,                                  "the 'constexpr' function of the others");
   check (compute_factorial (10) = 3628800,                             "another");
   check (factorial_5 = 120 and factorial_10 = 3628800,                 "and the instances whose value is a call of that function, which have it from the wrapper");

   finish;
end Tester;
