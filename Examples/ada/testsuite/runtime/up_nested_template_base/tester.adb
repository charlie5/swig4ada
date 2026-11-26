with
     nested_template_base.InnerS,
     nested_template_base.InnerC,
     nested_template_base.OuterTInnerS,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'nested_template_base' of upstream's suite, after its Python test: classes nested in another, one of which
--  is derived from an instance of a template of the other, and returns a reference to that base.
--
is
   use nested_template_base,
       interfaces.C,
       Checks;

   the_S : constant InnerS.Item := InnerS.construct (123);
   the_C : constant InnerC.Item := InnerC.construct;
begin
   check (OuterTInnerS.outer (InnerC.as_OuterTInnerS (the_C).all, the_S).val = 123,     "a function of the base, which is an instance of a template");
   check (OuterTInnerS.outer (InnerC.innerc (the_C).all, the_S).val = 123,              "and through the reference to the base which the class returns");
   check (InnerS.construct.val = 0,                                                       "a constructor with a default argument");

   finish;
end Tester;
