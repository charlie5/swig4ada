with
     cpp17_hex_floating_literals,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp17_hex_floating_literals' of upstream's suite, after its Python test: variables whose initial values
--  are hexadecimal floating literals of C++17, of 'double' and of 'float', read from the library.
--
is
   use cpp17_hex_floating_literals,
       interfaces.C,
       Checks;
begin
   check (f1 = 0.0 and f2 = 0.0 and f3 = 0.0,                           "hexadecimal literals of zero");
   check (f4 = 7.5,                                                     "with a negative exponent");
   check (f5 = 20.0 and f6 = 64.0,                                      "and a positive one");
   check (f7 = 11452.0,                                                 "of no fraction");
   check (f8 = 149140.0,                                                "of 'float'");
   check (f9 = 18253638.0,                                              "another");

   finish;
end Tester;
