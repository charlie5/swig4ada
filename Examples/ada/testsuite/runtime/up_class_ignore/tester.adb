with
     class_ignore.Binding,
     class_ignore.Foo,
     class_ignore.Bar,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The case 'class_ignore' of upstream's suite, after its Python test: a class in a namespace whose abstract base the
--  interface file ignores, which is bound for its shape alone, and a function which takes a pointer to the base and makes
--  the virtual call.
--
is
   use class_ignore,
       class_ignore.Binding,
       interfaces.C.Strings,
       Checks;

   the_Bar : aliased Bar.Item;
   as_Foo  : constant Foo.Pointer := the_Bar'unchecked_Access;
begin
   check (Value (do_blah (as_Foo)) = "Bar::blah",                       "a function which calls a virtual function of an ignored base");
   check (Value (Bar.blah (the_Bar'Access)) = "Bar::blah",              "the function of the derived class");
   check (Value (Foo.blah (as_Foo)) = "Bar::blah",                      "and a dispatching call of it through the base");

   Bar.destruct_0 (the_Bar);
   finish;
end Tester;
