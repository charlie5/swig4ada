with
     cpp17_using_pack_alias_template.Binding,
     cpp17_using_pack_alias_template.OverAB,
     cpp17_using_pack_alias_template.CtorWrapIS,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp17_using_pack_alias_template' of upstream's suite, after its Python test: a class template whose
--  bases are a pack, each named through an alias template, with 'using' declarations of a pack, which name a function
--  of each base and the constructors of each.
--
is
   use cpp17_using_pack_alias_template,
       cpp17_using_pack_alias_template.Binding,
       interfaces.C,
       Checks;

   the_Over : constant OverAB.Item := OverAB.construct;
begin
   check (OverAB.g (the_Over)    = 1,                                   "the function of the first base, which 'using' names through the alias");
   check (OverAB.g (the_Over, 7) = 7,                                   "and that of the second");

   declare
      One : constant CtorWrapIS.Item := CtorWrapIS.construct (5) with Unreferenced;
   begin
      check (last_ctor = 105,                                           "the constructor of the first base, which the class inherits");
   end;

   declare
      Two : constant CtorWrapIS.Item := CtorWrapIS.construct (2, 3) with Unreferenced;
   begin
      check (last_ctor = 205,                                           "and that of the second");
   end;

   finish;
end Tester;
