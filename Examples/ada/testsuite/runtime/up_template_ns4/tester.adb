with
     template_ns4.Binding,
     template_ns4.base,
     template_ns4.Class_DD,
     template_ns4.Function_DD,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The case 'template_ns4' of upstream's suite, after its Python test: an instance of a function template in a namespace
--  whose result is a typedef of a partial specialisation of a class template ('typename traits<AF, RF>::base'), which is
--  bound by the name of that typedef, and the function which the class inherits from its base, reached through it.
--
is
   use template_ns4,
       template_ns4.Binding,
       interfaces.C.Strings,
       Checks;

   the_Base  : constant base.Item     := make_Class_DD;
   the_Class : constant Class_DD.Item := Class_DD.construct;
begin
   check (Value (Function_DD.test (base.as_Function_DD (the_Base).all)) = "test",          "the result of an instance of a function template");
   check (Value (Function_DD.test (base.as_Function_DD (the_Class.base).all)) = "test",    "and the base of the class which it makes");

   finish;
end Tester;
