with
     using_member_typedef_overload.Binding,
     using_member_typedef_overload.CalcInt,
     using_member_typedef_overload.Colours,
     using_member_typedef_overload.DerivedColours,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'using_member_typedef_overload' of upstream's suite, after its Python test: a 'using' declaration through a
--  typedef of a template instance which is a base, whose function is an overload of one which the class has, and an
--  enumeration of a class named through a typedef of that class.
--
is
   use using_member_typedef_overload,
       using_member_typedef_overload.Binding,
       using_member_typedef_overload.Colours,
       interfaces.C,
       Checks;

   the_Calc : constant CalcInt.Item := CalcInt.construct;
begin
   check (CalcInt.add (the_Calc, 5) = 105,                              "an overload of the class");
   check (CalcInt.add (the_Calc, 2, 3) = 5,                             "and one which 'using' names through a typedef");

   check (Color'Pos (RED) = 0 and Color'Pos (GREEN) = 1 and Color'Pos (BLUE) = 2,    "an enumeration of a class");
   check (to_int (GREEN) = 1,                                           "named through a typedef of its class");
   check (to_int (BLUE) = 2,                                            "another");

   declare
      the_Derived : constant DerivedColours.Item := DerivedColours.construct with Unreferenced;
   begin
      check (True,                                                      "a class derived through the typedef");
   end;

   finish;
end Tester;
