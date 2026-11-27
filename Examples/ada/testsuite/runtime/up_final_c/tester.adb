with
     final_c.Binding,
     final_c.Y,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'final_c' of upstream's suite, after its Python test, in C: a global variable named 'final', which is a word
--  of C++ and of other languages, of a structure which a function of C sets.
--
is
   use final_c,
       final_c.Binding,
       interfaces.C,
       Checks;
begin
   init;
   check (final.yval = 123,                                             "a variable of a structure, set by a function of C");
   check (Y.Item'Size = int'Size,                                       "whose record is the size of its structure");

   finish;
end Tester;
