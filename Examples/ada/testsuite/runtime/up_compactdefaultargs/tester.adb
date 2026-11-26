with
     compactdefaultargs.Defaults1,
     compactdefaultargs.Defaults2,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'compactdefaultargs' of upstream's suite, after its Python test: default arguments which are private
--  or static members of their class, given by the wrapper of each form of a function, and with 'compactdefaultargs',
--  where a function has one form alone, of all its arguments, and the caller gives each.
--
is
   use compactdefaultargs,
       interfaces.C,
       Checks;

   the_Defaults1 : aliased constant Defaults1.Item := Defaults1.construct;
   given_1       :         constant Defaults1.Item := Defaults1.construct (1000) with Unreferenced;
   the_Defaults2 :         constant Defaults2.Item := Defaults2.construct;
   given_2       :         constant Defaults2.Item := Defaults2.construct (1000) with Unreferenced;

   Ten           : aliased Defaults1.Item := Defaults1.construct (10);
   Twenty        : aliased Defaults1.Item := Defaults1.construct (20);
begin
   check (Defaults1.ret (the_Defaults1, 10.0) = 10.0,                   "a function given its argument");
   check (Defaults1.ret (the_Defaults1) = -1.0,                         "and with its default, a static member of its class");

   check (Defaults2.ret (the_Defaults2, 10.0) = 10.0,                   "a function of one form alone, with 'compactdefaultargs'");
   check (Defaults2.ret (the_Defaults2, Defaults2.PUBLIC_DEFAULT) = -1.0,     "given the value of its default");
   check (Defaults2.nodefault (the_Defaults2, -2) = -2.0,               "and one with no default");

   Defaults2.references (the_Defaults2, Ten'unchecked_Access, Twenty'unchecked_Access);
   check (True,                                                         "a function of references, each given");

   finish;
end Tester;
