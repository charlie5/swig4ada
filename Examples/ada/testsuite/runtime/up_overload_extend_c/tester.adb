with
     overload_extend_c.Binding,
     overload_extend_c.Foo,
     overload_extend_c.Bar,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The case 'overload_extend_c' of upstream's suite, after its Python test, in C: overloads which '%extend' adds to a
--  structure, and a constructor and destructor which it adds to another, which in C are functions of the binding. The
--  default which a typemap gives ('%typemap (default) double y') is no default argument, and the caller gives it.
--
is
   use overload_extend_c,
       overload_extend_c.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type Bar.Pointer;

   the_Foo : constant Foo.Item := (variable => 0);
   Hello   : chars_ptr         := new_String ("hello");
begin
   check (Foo.test (the_Foo) = 0,                                       "an overload of no argument");
   check (Foo.test (the_Foo, int'(3)) = 1,                              "of a number");
   check (Foo.test (the_Foo, Hello) = 2,                                "of a string");
   check (Foo.test (the_Foo, 3.0, 2.0) = 5.0,                           "of two reals");
   check (Foo.test (the_Foo, 3.0, 1000.0) = 1003.0,                     "with the second given as the typemap gives it");

   declare
      the_Bar : constant Bar.Pointer := new_Bar;
   begin
      check (the_Bar /= null,                                           "a constructor which '%extend' adds");
      the_Bar.variable := 7;
      check (the_Bar.variable = 7,                                      "and the object which it makes");
      delete_Bar (the_Bar);
   end;

   free (Hello);
   finish;
end Tester;
