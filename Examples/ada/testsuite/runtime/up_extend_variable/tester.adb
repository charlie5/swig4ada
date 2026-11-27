with
     extend_variable.ExtendMe,
     extend_variable.Foo,
     extend_variable.Bar,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'extend_variable' of upstream's suite, after its Python test: member variables which '%extend' adds, which
--  are no data members of C++, and are read and set by functions which the interface file defines (by upstream's names,
--  'ExtendMe_ExtendVar_get' and '_set'): of an object, of a structure in a namespace, and static, of which those which
--  are constant and have a value are given it.
--
is
   use extend_variable,
       interfaces.C,
       Checks;

   the_Extended : constant ExtendMe.Item := ExtendMe.construct;
   the_Bar      : constant Bar.Item      := Bar.construct;
begin
   ExtendMe.set_ExtendVar (the_Extended, 2.5);
   check (ExtendMe.ExtendVar (the_Extended) = 2.5,                      "a member which '%extend' adds, set and read by functions");
   check (the_Extended.var = 2.5,                                       "which set the data member of the class");

   check (Foo.Bar = 42 and Foo.AllBarOne = 4422,                        "static constants which '%extend' adds, given their values");
   check (Foo.StaticConstInt = 2222,                                    "and one with no value, read by a function");

   check (Foo.StaticInt = 1111,                                         "a static member, read by a function");
   Foo.set_StaticInt (3333);
   check (Foo.StaticInt = 3333,                                         "and set by one");

   Bar.set_x (the_Bar, 5);
   check (Bar.x (the_Bar) = 1,                                          "a member of a structure in a namespace, whose function gives 1");

   finish;
end Tester;
