with
     director_comparison_operators.Foo,

     Comparers,

     swig.std_Strings,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'director_comparison_operators' of upstream's suite, after its Python test: an abstract class whose pure
--  virtual functions are comparison operators, defined in Ada, and whose virtual function, with a default argument,
--  returns a string, and so is called through its wrapper.
--
is
   use director_comparison_operators,
       swig.std_Strings,
       interfaces.C,
       Checks;

   use type swig.bool;

   the_Same : aliased Comparers.Same;
   as_Foo   : constant access Foo.Item'Class := the_Same'Access;
   Result   : aliased std_String;
begin
   Foo.test (the_Same, Result'unchecked_Access);
   check (to_Ada (Result) = "a=1,b=2",                                  "a function with its default argument, inherited from the director");

   check (Foo.EqualEqual (as_Foo, the_Same'unchecked_Access) = swig.bool'Val (1),     "the operators which Ada defines, through the vtable");
   check (Foo.NotEqual   (as_Foo, the_Same'unchecked_Access) = swig.bool'Val (0),     "each in its place");
   check (Foo.LessThanEqual    (as_Foo, the_Same'unchecked_Access) = swig.bool'Val (1)
      and Foo.GreaterThanEqual (as_Foo, the_Same'unchecked_Access) = swig.bool'Val (1),     "and the others");

   destruct (Result);
   Foo.destruct_0 (Foo.Item (the_Same));
   finish;
end Tester;
