with
     typedef_classforward_same_name.Binding,
     typedef_classforward_same_name.Foo,
     typedef_classforward_same_name.Boo,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'typedef_classforward_same_name' of upstream's suite, after its Python test: structures of C with a
--  typedef of their own name, declared ahead of the structure and after it.
--
is
   use typedef_classforward_same_name,
       typedef_classforward_same_name.Binding,
       interfaces.C,
       Checks;

   the_Foo : aliased Foo.Item := (x => 5);
   the_Boo : aliased Boo.Item := (x => 6);
begin
   check (extractFoo (the_Foo'unchecked_Access) = 5,                    "a structure whose typedef comes ahead of it");
   check (extractBoo (the_Boo'unchecked_Access) = 6,                    "and one whose typedef comes after it");

   finish;
end Tester;
