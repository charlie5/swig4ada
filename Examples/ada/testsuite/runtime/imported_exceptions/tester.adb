with
     exceptions_base.Binding,
     exceptions_base.Marked,
     exceptions_base.Caught,
     exceptions_base.Declared,
     exceptions_base.Fault,
     exceptions_base.runtime_error,
     exceptions_base.the_exception,

     imported_exceptions.Binding,
     imported_exceptions.From_marked,
     imported_exceptions.From_caught,
     imported_exceptions.From_declared,
     imported_exceptions.From_fault,
     imported_exceptions.Own,
     imported_exceptions.Marked_here,

     exceptions_base.Marked.Guards,
     imported_exceptions.From_marked.Guards,

     ada_Functions,
     Endings,
     ada.Command_Line,
     swig.cpp_Exceptions,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The exceptions of C++ across two modules, each generated with '-cpp-exceptions'. A class of the imported module
--  has the exception which that module's binding gives it, and none where nothing of that module says that it is
--  thrown, whatever the importing module says of it. A class of the importing module which is derived from one of
--  them is handled by the exception of its base, of the other binding, and by its own.
--
is
   use exceptions_base,
       imported_exceptions,
       imported_exceptions.Binding,
       swig.cpp_Exceptions,
       interfaces.C,
       Checks;

   function Text (From : in interfaces.C.Strings.chars_ptr) return String renames interfaces.C.Strings.Value;

   Caught_it : Boolean;
   By_others : Boolean;

begin
   --  The tester runs itself again to find how the program ends where nothing handles an exception: with this
   --  argument it does no more than let one out.
   --
   if         ada.Command_Line.Argument_Count = 1
     and then ada.Command_Line.Argument (1) = "unhandled"
   then
      throw_from_fault (1);
      return;
   end if;


   what_the_imported_module_throws :
   begin
      Caught_it := False;

      begin
         exceptions_base.Binding.throw_marked (5);
         check (False,                                         "a call which throws does not return");
      exception
         when the_Occurrence : Marked.Thrown =>
            Caught_it := True;
            check (Marked.thrown_Object (the_Occurrence).code = 5,   "a class which a directive of the imported module marks is handled by its exception");
            check (Marked.thrown_Object (the_Occurrence).rank = 1,   "and a virtual function of the object is called");
      end;

      check (Caught_it,                                        "which the imported module throws");

      Caught_it := False;

      begin
         exceptions_base.Binding.throw_caught (6);
      exception
         when the_Occurrence : Caught.Thrown =>
            Caught_it := Caught.thrown_Object (the_Occurrence).code = 6;
      end;

      check (Caught_it,                                        "a class which '%catches' of the imported module names is handled by its exception");

      Caught_it := False;

      begin
         exceptions_base.Binding.throw_declared (7);
      exception
         when the_Occurrence : Declared.Thrown =>
            Caught_it := Declared.thrown_Object (the_Occurrence).code = 7;
      end;

      check (Caught_it,                                        "and one which a throw specification of the imported module names");

      Caught_it := False;

      begin
         exceptions_base.Binding.throw_fault (8);
      exception
         when the_Occurrence : Fault.Thrown =>
            Caught_it := True;
            check (Fault.thrown_Object (the_Occurrence).code = 8,              "a standard exception of the imported module is handled by its exception");
            check (Text (Fault.thrown_Object (the_Occurrence).what) = "of the base",   "and says what it was given");
      end;

      check (Caught_it,                                        "which the imported module throws");

      Caught_it := False;
      By_others := False;

      begin
         exceptions_base.Binding.throw_unmarked (9);
      exception
         when Marked.Thrown | Caught.Thrown | Declared.Thrown | the_exception.Thrown =>
            Caught_it := True;

         when the_Occurrence : others =>
            By_others := True;
            check (thrown_Name (the_Occurrence) = "lower::Unmarked",   "a class of which the imported module says nothing is named to any handler");
      end;

      check (By_others and not Caught_it,                      "and is handled by 'others' alone");
   end what_the_imported_module_throws;


   a_class_which_is_derived_from_an_imported_one :
   begin
      Caught_it := False;

      begin
         throw_from_marked (11);
         check (False,                                         "a call of the importing module which throws does not return");
      exception
         when the_Occurrence : Marked.Thrown =>
            Caught_it := True;
            check (Marked.thrown_Object (the_Occurrence).code = 11,   "a class of the module is handled by the exception of its base, which is of the other binding");
            check (Marked.thrown_Object (the_Occurrence).rank = 2,    "and the object dispatches to the class of the module");
      end;

      check (Caught_it,                                        "which the importing module throws");

      Caught_it := False;

      begin
         throw_from_marked (12);
      exception
         when the_Occurrence : From_marked.Thrown =>
            Caught_it := True;
            check (From_marked.thrown_Object (the_Occurrence).code = 12,   "it is handled by its own exception too, with the member of its base");
            check (From_marked.thrown_Object (the_Occurrence).more = 1,    "and its own");

         when Marked.Thrown =>
            check (False,                                      "the first handler which matches has it");
      end;

      check (Caught_it,                                        "which stands ahead of that of its base");

      Caught_it := False;

      begin
         throw_the_marked (13);
      exception
         when From_marked.Thrown =>
            check (False,                                      "an object of the base is not handled by the exception of a derived class");

         when the_Occurrence : Marked.Thrown =>
            Caught_it :=          Marked.thrown_Object (the_Occurrence).code = 13
                         and then Marked.thrown_Object (the_Occurrence).rank = 1;
      end;

      check (Caught_it,                                        "a class of the imported module which the importing module throws is handled by its exception");

      Caught_it := False;

      begin
         throw_from_caught (14);
      exception
         when the_Occurrence : Caught.Thrown =>
            Caught_it := Caught.thrown_Object (the_Occurrence).code = 14;
      end;

      check (Caught_it,                                        "a class which is derived from one that '%catches' of the imported module names is handled by that one's");

      Caught_it := False;

      begin
         throw_from_caught (15);
      exception
         when the_Occurrence : From_caught.Thrown =>
            Caught_it :=          From_caught.thrown_Object (the_Occurrence).code = 15
                         and then From_caught.thrown_Object (the_Occurrence).more = 2;
      end;

      check (Caught_it,                                        "and by its own");

      Caught_it := False;

      begin
         throw_the_caught (16);
      exception
         when the_Occurrence : Caught.Thrown =>
            Caught_it := Caught.thrown_Object (the_Occurrence).code = 16;
      end;

      check (Caught_it,                                        "and that class itself, which the importing module names too and throws");

      Caught_it := False;

      begin
         throw_from_declared (17);
      exception
         when the_Occurrence : Declared.Thrown =>
            Caught_it := Declared.thrown_Object (the_Occurrence).code = 17;
      end;

      check (Caught_it,                                        "a class which is derived from one that a throw specification of the imported module names, by that one's");

      Caught_it := False;

      begin
         throw_from_declared (18);
      exception
         when the_Occurrence : From_declared.Thrown =>
            Caught_it :=          From_declared.thrown_Object (the_Occurrence).code = 18
                         and then From_declared.thrown_Object (the_Occurrence).more = 3;
      end;

      check (Caught_it,                                        "and by its own");
   end a_class_which_is_derived_from_an_imported_one;


   a_standard_exception_across_the_modules :
   begin
      Caught_it := False;

      begin
         throw_from_fault (21);
      exception
         when the_Occurrence : the_exception.Thrown =>
            Caught_it := True;
            check (Text (the_exception.thrown_Object (the_Occurrence).what) = "of the importer",   "a class of the module is handled by the exception of 'std::exception', of the other binding");
            check (thrown_Name    (the_Occurrence) = "upper::From_fault",                       "whose handler learns the name of the class of the module");
            check (thrown_Message (the_Occurrence) = "of the importer",                            "and what it says");
      end;

      check (Caught_it,                                        "which the importing module throws");

      Caught_it := False;

      begin
         throw_from_fault (22);
      exception
         when the_Occurrence : runtime_error.Thrown =>
            Caught_it := Text (runtime_error.thrown_Object (the_Occurrence).what) = "of the importer";
      end;

      check (Caught_it,                                        "and by that of 'std::runtime_error'");

      Caught_it := False;

      begin
         throw_from_fault (23);
      exception
         when the_Occurrence : Fault.Thrown =>
            Caught_it := Fault.thrown_Object (the_Occurrence).code = 23;
      end;

      check (Caught_it,                                        "and by that of its base of the imported module");

      Caught_it := False;

      begin
         throw_from_fault (24);
      exception
         when the_Occurrence : From_fault.Thrown =>
            Caught_it :=          From_fault.thrown_Object (the_Occurrence).code = 24
                         and then From_fault.thrown_Object (the_Occurrence).more = 5;
      end;

      check (Caught_it,                                        "and by its own");
   end a_standard_exception_across_the_modules;


   a_class_which_the_importing_module_alone_names :
   --
   --  The package of 'lower::Unmarked' is the other module's, and has no exception: the tool says so where this module
   --  is generated, and neither that class nor one which is derived from it is given one.
   --
   begin
      Caught_it := False;
      By_others := False;

      begin
         throw_the_unmarked (31);
      exception
         when Marked.Thrown | Caught.Thrown | Declared.Thrown | the_exception.Thrown | Own.Thrown | Marked_here.Thrown =>
            Caught_it := True;

         when the_Occurrence : others =>
            By_others := True;
            check (thrown_Name    (the_Occurrence) = "lower::Unmarked",   "a class of the imported module which the importing module alone names is named to any handler");
            check (thrown_Message (the_Occurrence) = "",                  "and says nothing, as it is no standard exception");
      end;

      check (By_others and not Caught_it,                      "and is handled by 'others' alone");

      Caught_it := False;
      By_others := False;

      begin
         throw_from_unmarked (32);
      exception
         when Marked.Thrown | Caught.Thrown | Declared.Thrown | the_exception.Thrown | Own.Thrown | Marked_here.Thrown =>
            Caught_it := True;

         when the_Occurrence : others =>
            By_others := thrown_Name (the_Occurrence) = "upper::From_unmarked";
      end;

      check (By_others and not Caught_it,                      "so is a class of the module which is derived from it, and of which nothing more is said");

      Caught_it := False;

      begin
         throw_marked_here (33);
      exception
         when the_Occurrence : Marked_here.Thrown =>
            Caught_it :=          Marked_here.thrown_Object (the_Occurrence).code = 33
                         and then Marked_here.thrown_Object (the_Occurrence).more = 6;
      end;

      check (Caught_it,                                        "one which the module says is thrown has its exception, whatever its base has");

      Caught_it := False;

      begin
         throw_own (34);
      exception
         when the_Occurrence : Own.Thrown =>
            Caught_it := Own.thrown_Object (the_Occurrence).code = 34;
      end;

      check (Caught_it,                                        "and so has a class of the module which is derived from none");
   end a_class_which_the_importing_module_alone_names;


   what_Ada_throws :
   begin
      Caught_it := False;

      declare
         the_Marked : aliased Marked.Item := Marked.construct (41);
         the_Guard  :         Marked.Guards.Guard (the_Marked'Access) with Unreferenced;
      begin
         Marked.throw (the_Marked);
      exception
         when the_Occurrence : Marked.Thrown =>
            Caught_it :=          Marked.thrown_Object (the_Occurrence).code = 41
                         and then Marked.thrown_Object (the_Occurrence).rank = 1;
      end;

      check (Caught_it,                                        "Ada throws an object of a class of the imported module, which its exception handles");

      Caught_it := False;

      declare
         the_Marked : aliased From_marked.Item := From_marked.construct (42);
         the_Guard  :         From_marked.Guards.Guard (the_Marked'Access) with Unreferenced;
      begin
         From_marked.throw (the_Marked);
      exception
         when the_Occurrence : Marked.Thrown =>
            Caught_it :=          Marked.thrown_Object (the_Occurrence).code = 42
                         and then Marked.thrown_Object (the_Occurrence).rank = 2;
      end;

      check (Caught_it,                                        "and one of a class of the module, which the exception of its base handles");

      check (caught_as_marked (ada_Functions.throws_a_Marked'Access,      43) = 431,   "C++ catches an object of a class of the imported module which Ada throws");
      check (caught_as_marked (ada_Functions.throws_a_From_marked'Access, 44) = 442,   "and one of a class of the module, as its base");
      check (caught_as_marked (ada_Functions.throws_an_Own'Access,        45) = -1,    "and one of another class by its last handler");
   end what_Ada_throws;


   what_nothing_handles :
   --
   --  The program has two wrappers, each of which sees to how it ends: the second hands on to the first.
   --
   begin
      Endings.run_again ("unhandled");

      check (Endings.Lines_with ("terminate called after throwing an instance of 'upper::From_fault'") = 1,
                                                               "an exception which nothing handles is said, by the name of its class");
      check (Endings.Lines_with ("what():  of the importer") = 1 and Endings.Lines = 2,
                                                               "with what it says of itself, once, in a program of two wrappers");
      check (Endings.Status = 134,                             "and the program is ended by the signal of 'abort'");
   end what_nothing_handles;


   finish;
end Tester;
