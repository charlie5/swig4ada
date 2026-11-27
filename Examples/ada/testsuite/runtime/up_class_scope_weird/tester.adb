with
     class_scope_weird.Foo,
     class_scope_weird.Quat,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'class_scope_weird' of upstream's suite, after its Python test: constructors and member functions which the
--  interface file declares with the qualifier of their class ('Foo::Foo (int) {}', 'int Foo::bar (int x)'), as some
--  compilers accept, and which are bound as any others are.
--
is
   use class_scope_weird,
       interfaces.C,
       Checks;

   f : constant Foo.Item  := Foo.construct;
   g : constant Foo.Item  := Foo.construct (3);
   q : constant Quat.Item := Quat.construct (1.0, 0.0, 0.0, 0.0);
begin
   check (Foo.bar (f, 3) = 3,                                           "a member function declared with its qualifier");
   check (Foo.bar (g, 7) = 7,                                           "of an object of the other constructor");

   Foo.member (f);
   check (Quat.Item'Size = 8 and q'Size = 8,                            "a class whose constructors are so declared, of one byte");

   finish;
end Tester;
