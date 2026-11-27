with
     constant_directive.Binding,
     constant_directive.Type1,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'constant_directive' of upstream's suite, after its Python test: '%constant' of a number, of a value of an
--  enumeration and of pointers to a function which returns a class by value, named and through typedefs. The constants
--  whose value is an object of a class, or its address, have no value which Ada can give, and are left out.
--
is
   use constant_directive,
       constant_directive.Binding,
       interfaces.C,
       Checks;
begin
   check (getType1Instance.val = 111,                                   "a function which returns a class by value");
   check (TYPE1FPTR1_CONSTANT1.all.val = 111,                           "called through a constant pointer to it");
   check (TYPE1CFPTR1_CONSTANT1.all.val = 111,                          "one which is itself constant");
   check (TYPE1FPTR1DEF_CONSTANT1.all.val = 111,                        "one of a typedef");
   check (TYPE1CFPTR1DEF_CONSTANT1.all.val = 111,                       "and one of a typedef of a constant pointer");

   check (Type1.construct (5).val = 5,                                  "the constructor of the class");
   check (Type1.construct.val = 0,                                      "with its default argument");

   check (TYPE_INT = 0,                                                 "a number");
   check (newValue = EnumValue,                                         "and a value of an enumeration");

   finish;
end Tester;
