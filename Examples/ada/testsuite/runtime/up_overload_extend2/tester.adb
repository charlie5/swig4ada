with
     overload_extend2.Foo,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The case 'overload_extend2' of upstream's suite, after its Python test, in C: overloads which '%extend' adds to a
--  structure, one of which has default arguments, which are its defaults in Ada. The default which a typemap gives
--  ('%typemap (default) int int2') is no default argument, and the caller gives it.
--
is
   use overload_extend2,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   the_Foo : aliased Foo.Item := (dummy => 0);
   Hello   : chars_ptr        := new_String ("hello");
begin
   check (Foo.test (the_Foo, int'(3)) = 1,                              "an overload of a number");
   check (Foo.test (the_Foo, Hello) = 2,                                "of a string");
   check (Foo.test (the_Foo, 3.5, 2.5) = 3,                             "of two reals");
   check (Foo.test (the_Foo, Hello, 20, 1000) = 1020,                   "of a string and two numbers, the second given");
   check (Foo.test (the_Foo, Hello, 20, 100) = 120,                     "and given another");

   check (Foo.test (the_Foo, the_Foo'unchecked_Access) = 30,            "and one whose default arguments are left out");
   check (Foo.test (the_Foo, the_Foo'unchecked_Access, 100) = 120,      "the first given");
   check (Foo.test (the_Foo, the_Foo'unchecked_Access, 100, 200) = 300, "and both");

   free (Hello);
   finish;
end Tester;
