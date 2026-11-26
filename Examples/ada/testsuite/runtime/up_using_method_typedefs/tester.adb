with
     using_method_typedefs.UseDirect,
     using_method_typedefs.UseTypedef,
     using_method_typedefs.UseTypedefChain,
     using_method_typedefs.UseTemplateTypedef,
     using_method_typedefs.UseTemplateArgTypedef,
     using_method_typedefs.UseQualified,
     using_method_typedefs.UseNsChain,
     using_method_typedefs.UseCtorTypedef,
     using_method_typedefs.UseNsQualified,
     using_method_typedefs.UseNsCtorTypedef,
     using_method_typedefs.UseNsPlainTypedef,

     swig.std_Strings,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'using_method_typedefs' of upstream's suite, after its Python test: a protected function of a base, which
--  returns a string, made public in a derived class by a 'using' declaration which names the base directly, through a
--  typedef of it, a chain of typedefs, a typedef of a template instance (whose argument is a typedef), a namespace,
--  and a typedef in another namespace which is not qualified.
--
is
   use using_method_typedefs,
       swig.std_Strings,
       interfaces.C,
       Checks;

   Five   : aliased std_String := to_std_String (to_C ("5"));
   Result : aliased std_String;
begin
   UseDirect.testmethod (UseDirect.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "Base:5",                                   "a function which 'using' names directly");

   UseTypedef.testmethod (UseTypedef.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "Base:5",                                   "through a typedef of the base");

   UseTypedefChain.testmethod (UseTypedefChain.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "Base:5",                                   "through a chain of typedefs");

   UseTemplateTypedef.testmethod (UseTemplateTypedef.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "TBase:5",                                  "through a typedef of a template instance");

   UseTemplateArgTypedef.testmethod (UseTemplateArgTypedef.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "TBase:5",                                  "whose argument is a typedef");

   UseQualified.testmethod (UseQualified.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "Ns:5",                                     "through a namespace");

   UseNsChain.testmethod (UseNsChain.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "Ns:5",                                     "and a chain of typedefs of a class of one");

   UseCtorTypedef.testmethod (UseCtorTypedef.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "Ctor:5",                                   "of a base with constructors");

   UseNsQualified.testmethod (UseNsQualified.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "Constructor:5",                            "of one in a namespace");

   UseNsCtorTypedef.testmethod (UseNsCtorTypedef.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "Constructor:5",                            "through a typedef which is not qualified");

   UseNsPlainTypedef.plainmethod (UseNsPlainTypedef.construct, Five, Result'unchecked_Access);
   check (to_Ada (Result) = "Plain:5",                                  "and of a base with no constructor");

   destruct (Result);
   destruct (Five);
   finish;
end Tester;
