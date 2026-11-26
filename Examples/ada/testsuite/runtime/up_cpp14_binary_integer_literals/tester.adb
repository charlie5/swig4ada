with
     cpp14_binary_integer_literals,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp14_binary_integer_literals' of upstream's suite, after its Python test: binary literals of C++14
--  ('0b110', with a suffix too, '0B101UL') as the values of variables, of a '#define', of a constant and of a
--  '%constant', and in an expression of the preprocessor.
--
is
   use cpp14_binary_integer_literals,
       interfaces.C,
       Checks;
begin
   check (b1 = 1 and b2 = 2,                                            "variables of binary literals");
   check (b3 = 3 and b4 = 4 and b5 = 5,                                 "with suffixes");
   check (b6 = 6,                                                       "a '#define'");
   check (b7 = 7,                                                       "a constant");
   check (b8 = 8,                                                       "and a '%constant'");

   finish;
end Tester;
