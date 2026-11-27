with
     typename.Binding,
     typename.Foo,
     typename.Bar,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'typename' of upstream's suite, after its Python test: instances of a function template whose result is
--  named by 'typename T::Number', a typedef of each class, of 'double' in one and 'int' in the other, and a function
--  whose result is such a typedef.
--
is
   use typename,
       typename.Binding,
       interfaces.C,
       Checks;

   the_Foo : aliased Foo.Item := Foo.construct;
   the_Bar : aliased Bar.Item := Bar.construct;
begin
   check (twoFoo (the_Foo'unchecked_Access) = 2.0 * Foo.blah (the_Foo),     "an instance whose result is a typedef of 'double'");
   check (twoBar (the_Bar'unchecked_Access) = 84,                       "and one whose result is a typedef of 'int'");
   check (spam = 3,                                                     "a function whose result is a typedef of a class");

   finish;
end Tester;
