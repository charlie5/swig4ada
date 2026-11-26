with
     smart_pointer_multi_typedef.Foo,
     smart_pointer_multi_typedef.Bar,
     smart_pointer_multi_typedef.Spam,
     smart_pointer_multi_typedef.Grok,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'smart_pointer_multi_typedef' of upstream's suite, after its Python test: smart pointers whose 'operator->'
--  returns a typedef of a pointer, a typedef of another smart pointer by value, and a typedef of a reference to one.
--
is
   use smart_pointer_multi_typedef,
       interfaces.C,
       Checks;

   the_Foo  : aliased  Foo .Item := Foo .construct;
   the_Bar  : aliased  Bar .Item := Bar .construct (the_Foo'unchecked_Access);
   the_Spam : constant Spam.Item := Spam.construct (the_Bar'unchecked_Access);
   the_Grok : constant Grok.Item := Grok.construct (the_Bar'unchecked_Access);
begin
   Spam.set_x (the_Spam, 3);
   check (Spam.getx (the_Spam) = 3 and Spam.x (the_Spam) = 3,           "a member through a typedef of a smart pointer which is given by value");

   Grok.set_x (the_Grok, 4);
   check (Grok.getx (the_Grok) = 4 and the_Foo.x = 4,                   "and through a typedef of a reference to one");

   check (Bar.x (the_Bar) = 4,                                          "and through the smart pointer which gives a typedef of a pointer");

   finish;
end Tester;
