with
     native_exceptions.Binding,
     native_exceptions.the_exception,
     native_exceptions.logic_error,
     native_exceptions.runtime_error,
     native_exceptions.invalid_argument,
     native_exceptions.out_of_range,
     native_exceptions.Failure,
     native_exceptions.Refusal,
     native_exceptions.parse_error,
     native_exceptions.token_error,
     native_exceptions.Status,
     native_exceptions.Oddity,
     native_exceptions.int_Carrier,
     native_exceptions.Fault,
     native_exceptions.Machine,
     native_exceptions.Located,
     native_exceptions.Coded,
     native_exceptions.Located_and_coded,
     native_exceptions.Reader,
     native_exceptions.int_Vector,
     native_exceptions.Tally,
     native_exceptions.Sealed,
     native_exceptions.Shapeless,
     native_exceptions.Triangle,
     native_exceptions.Holder,
     native_exceptions.Kept,
     native_exceptions.Rooted,
     native_exceptions.Visitor,
     native_exceptions.Weigher,

     native_exceptions.Failure.Guards,
     native_exceptions.Refusal.Guards,
     native_exceptions.token_error.Guards,
     native_exceptions.runtime_error.Guards,
     native_exceptions.Located_and_coded.Guards,
     native_exceptions.Tally.Guards,
     native_exceptions.Triangle.Guards,

     ada_Functions,
     Overriders,
     Endings,
     ada.Command_Line,
     swig.Exceptions,
     swig.cpp_Exceptions,
     swig.Pointers,
     interfaces.C.Strings,
     ada.Exceptions,
     ada.Strings.fixed,
     ada.Strings.unbounded,

     Checks;


procedure Tester
--
--  A C++ exception reaches Ada, where the binding is generated with '-cpp-exceptions': a class which is thrown has
--  an exception of Ada, and the handler of it is given the object. Ada throws an object of such a class too, which
--  C++ catches, or a handler of Ada. Any handler, that of 'others' among them, learns the name of what was thrown
--  and what it says of itself.
--
is
   use native_exceptions,
       native_exceptions.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   function Text (From : in chars_ptr) return String renames interfaces.C.Strings.Value;

   Why    : chars_ptr := new_String ("the disk is full");
   Caught : Boolean;


   package not_Thrown
   --
   --  A procedure of the name by which Ada throws, for each class of which C++ throws no copy. The package of such a
   --  class declares none: where one did, a call which sees both would be ambiguous, and the tester would not compile.
   --
   is
      procedure throw (Self : in Sealed   .Item);
      procedure throw (Self : in Holder   .Item);
      procedure throw (Self : in Kept     .Item);
      procedure throw (Self : in Shapeless.Item'Class);

      Calls : Natural := 0;
   end not_Thrown;


   package body not_Thrown
   is
      procedure throw (Self : in Sealed.Item)
      is
         pragma Unreferenced (Self);
      begin
         Calls := Calls + 1;
      end throw;

      procedure throw (Self : in Holder.Item)
      is
         pragma Unreferenced (Self);
      begin
         Calls := Calls + 1;
      end throw;

      procedure throw (Self : in Kept.Item)
      is
         pragma Unreferenced (Self);
      begin
         Calls := Calls + 1;
      end throw;

      procedure throw (Self : in Shapeless.Item'Class)
      is
         pragma Unreferenced (Self);
      begin
         Calls := Calls + 1;
      end throw;
   end not_Thrown;

begin
   --  The tester runs itself again to find how a program ends where nothing handles an exception ('what_nothing_handles',
   --  below): with one of these arguments it does no more than let that exception out.
   --
   if ada.Command_Line.Argument_Count = 1
   then
      if    ada.Command_Line.Argument (1) = "unhandled" then   throw_failure (Why, 5);
      elsif ada.Command_Line.Argument (1) = "unnamed"   then   throw_for_any_handler (9);
      elsif ada.Command_Line.Argument (1) = "sealed"    then   sealed_throw (Why, 6);
      elsif ada.Command_Line.Argument (1) = "raised"    then   sealed_call (ada_Functions.raises_Refused'Access, 1);
      elsif ada.Command_Line.Argument (1) = "of_ada"    then   raise ada_Functions.Refused with "nothing handles it";
      end if;

      return;
   end if;


   check (checked_divide (12, 4) = 3,              "a call which does not throw returns its result");


   the_class_which_is_thrown :
   begin
      Caught := False;

      begin
         throw_failure (Why, 5);
         check (False,                             "a call which throws does not return");
      exception
         when the_Occurrence : Failure.Thrown =>
            declare
               the_Failure : constant Failure.Pointer := Failure.thrown_Object (the_Occurrence);
            begin
               Caught := True;
               check (the_Failure.code  = 5,       "the handler is given the object which was thrown, with its member");
               check (the_Failure.level = 2,       "a virtual function of the object is called");
               check (Text (the_Failure.what) = "the disk is full",   "and one which it has from a standard exception");
               check (ada.Exceptions.Exception_Message (the_Occurrence) = "",   "the occurrence has no message of its own");
            end;
      end;

      check (Caught,                               "an exception of C++ is handled by the exception of its class");
      check (guards_alive = 0,                     "the objects of the function which threw are destructed");
   end the_class_which_is_thrown;


   a_derived_class :
   begin
      Caught := False;

      begin
         throw_refusal (Why);
      exception
         when the_Occurrence : Failure.Thrown =>
            Caught := True;
            check (Failure.thrown_Object (the_Occurrence).level = 3,    "the handler of a base is given an object of a derived class, which dispatches");
            check (Failure.thrown_Object (the_Occurrence).code  = 99,   "with the members of the base");
      end;

      check (Caught,                               "a derived class is handled by the exception of its base");

      Caught := False;

      begin
         throw_refusal (Why);
      exception
         when Refusal.Thrown =>
            Caught := True;
         when Failure.Thrown =>
            null;
      end;

      check (Caught,                               "the first handler which matches is taken: that of the class itself");

      Caught := False;

      begin
         throw_failure (Why, 1);
      exception
         when Refusal.Thrown =>
            null;
         when Failure.Thrown =>
            Caught := True;
      end;

      check (Caught,                               "the exception of a derived class does not handle its base");
   end a_derived_class;


   the_standard_exceptions :
   begin
      Caught := False;

      begin
         throw_failure (Why, 1);
      exception
         when logic_error.Thrown =>
            null;
         when the_Occurrence : runtime_error.Thrown =>
            Caught := True;
            check (Text (runtime_error.thrown_Object (the_Occurrence).what) = "the disk is full",
                                                   "the handler of a standard exception is given the object as that class");
      end;

      check (Caught,                               "a class is handled by the standard exception which it is derived from, and not by another");

      Caught := False;

      begin
         throw_token_error (3, 9);
      exception
         when the_Occurrence : the_exception.Thrown =>
            Caught := True;
            check (Text (the_exception.thrown_Object (the_Occurrence).what) = "a token is not known",
                                                   "the root of the standard exceptions gives the message of any of them");
      end;

      check (Caught,                               "and by the root of the standard exceptions");

      Caught := False;

      begin
         throw_misuse (Why);
      exception
         when runtime_error.Thrown =>
            null;
         when the_Occurrence : logic_error.Thrown =>
            Caught := True;
            check (Text (logic_error.thrown_Object (the_Occurrence).what) = "the disk is full",
                                                   "with its message");
      end;

      check (Caught,                               "a class which is said not to be thrown is handled by the exception of its base");

      Caught := False;

      begin
         check (checked_divide (1, 0) = 0,         "a function which is said to throw does not return");
      exception
         when the_Occurrence : runtime_error.Thrown =>
            Caught := True;
            check (Text (runtime_error.thrown_Object (the_Occurrence).what) = "division by zero",
                                                   "with its message");
      end;

      check (Caught,                               "a standard exception which a function is said to throw is not caught by its wrapper");

      Caught := False;

      begin
         check (element (7) = 0,                   "a function which throws does not return");
      exception
         when out_of_range.Thrown =>
            Caught := True;
      end;

      check (Caught,                               "a standard exception which nothing says is thrown is handled too");
      check (element (1) = 20,                     "and a later call is as it should be");
   end the_standard_exceptions;


   classes_in_namespaces :
   begin
      Caught := False;

      begin
         throw_parse_error (12);
      exception
         when the_Occurrence : parse_error.Thrown =>
            Caught := True;
            check (parse_error.thrown_Object (the_Occurrence).line = 12,   "with its member");
      end;

      check (Caught,                               "a class of a namespace is handled by its exception");

      Caught := False;

      begin
         throw_token_error (3, 9);
      exception
         when the_Occurrence : token_error.Thrown =>
            Caught := True;
            check (token_error.thrown_Object (the_Occurrence).column = 9,   "with its member");
            check (token_error.thrown_Object (the_Occurrence).line   = 3,   "and that of its base");
      end;

      check (Caught,                               "a class of a nested namespace is handled by its exception");

      Caught := False;

      begin
         throw_token_error (4, 1);
      exception
         when the_Occurrence : parse_error.Thrown =>
            Caught := True;
            check (parse_error.thrown_Object (the_Occurrence).line = 4,   "with its member");
      end;

      check (Caught,                               "and by that of its base in the outer namespace");
   end classes_in_namespaces;


   classes_with_no_virtual_function :
   begin
      Caught := False;

      begin
         throw_status (4, 40);
      exception
         when the_Occurrence : Status.Thrown =>
            Caught := True;
            check (         Status.thrown_Object (the_Occurrence).code   = 4
                   and then Status.thrown_Object (the_Occurrence).detail = 40,   "with its members");
      end;

      check (Caught,                               "a structure which is thrown by value is handled by its exception");

      Caught := False;

      begin
         throw_oddity (77);
      exception
         when the_Occurrence : Oddity.Thrown =>
            Caught := True;
            check (Oddity.thrown_Object (the_Occurrence).number = 77,   "with its member");
      end;

      check (Caught,                               "a class which a function alone is said to throw has an exception");

      Caught := False;

      begin
         throw_carrier (123);
      exception
         when the_Occurrence : int_Carrier.Thrown =>
            Caught := True;
            check (int_Carrier.thrown_Object (the_Occurrence).value = 123,   "with its member");
      end;

      check (Caught,                               "an instance of a template is handled by its exception");

      Caught := False;

      declare
         the_Machine : aliased Machine.Item := Machine.construct;
      begin
         Machine.run (the_Machine, 404);
      exception
         when the_Occurrence : Fault.Thrown =>
            Caught := True;
            check (Fault.thrown_Object (the_Occurrence).number = 404,   "with its member");
      end;

      check (Caught,                               "a class which is nested in another is handled by its exception");
   end classes_with_no_virtual_function;


   a_class_of_two_bases :
   begin
      Caught := False;

      begin
         throw_located (7, 30);
      exception
         when the_Occurrence : Coded.Thrown =>
            Caught := True;
            check (Coded.thrown_Object (the_Occurrence).code  = 30,     "the handler of a second base is given the object as that base, which is at an offset");
            check (Coded.thrown_Object (the_Occurrence).which = 1030,   "and its virtual function is that of the class which was thrown");
      end;

      check (Caught,                               "a class of two bases is handled by the exception of the second");

      Caught := False;

      begin
         throw_located (7, 30);
      exception
         when the_Occurrence : Located.Thrown =>
            Caught := True;
            check (         Located.thrown_Object (the_Occurrence).line  = 7
                   and then Located.thrown_Object (the_Occurrence).where = 7,   "with its member and its virtual function");
      end;

      check (Caught,                               "and by that of the first");

      Caught := False;

      begin
         throw_located (8, 31);
      exception
         when the_Occurrence : Located_and_coded.Thrown =>
            Caught := True;
            check (Located_and_coded.thrown_Object (the_Occurrence).line          = 8,    "with the member of its first base");
            check (Located_and_coded.thrown_Object (the_Occurrence).as_Coded.code = 31,   "and that of its second");
      end;

      check (Caught,                               "and by its own");
   end a_class_of_two_bases;


   calls_with_no_wrapper :
   begin
      Caught := False;

      begin
         declare
            the_Reader : aliased Reader.Item := Reader.construct (-1) with Unreferenced;
         begin
            check (False,                          "a constructor which throws makes no object");
         end;
      exception
         when the_Occurrence : invalid_argument.Thrown =>
            Caught := True;
            check (Text (invalid_argument.thrown_Object (the_Occurrence).what) = "the limit is negative",
                                                   "with its message");
      end;

      check (Caught,                               "an exception which a constructor throws is handled where the object is declared");

      Caught := False;

      declare
         the_Reader : aliased Reader.Item := Reader.construct (10);
      begin
         check (the_Reader.read (4) = 8,           "a virtual function which does not throw returns its result");
         check (the_Reader.read (11) = 0,          "a virtual function which throws does not return");
      exception
         when the_Occurrence : parse_error.Thrown =>
            Caught := True;
            check (parse_error.thrown_Object (the_Occurrence).line = 11,   "with its member");
      end;

      check (Caught,                               "an exception which a virtual function throws, called through the vtable, is handled");
   end calls_with_no_wrapper;


   the_frames_between :
   begin
      Caught := False;
      ada_Functions.Finalized := 0;

      begin
         declare
            the_Watch : ada_Functions.Watch with Unreferenced;
         begin
            throw_failure (Why, 1);
         end;
      exception
         when Failure.Thrown =>
            Caught := True;
      end;

      check (Caught and ada_Functions.Finalized = 1,   "a controlled object of a frame which the exception leaves is finalized");

      Caught := False;

      begin
         begin
            throw_failure (Why, 8);
         exception
            when Failure.Thrown =>
               raise;
         end;
      exception
         when the_Occurrence : runtime_error.Thrown =>
            Caught := True;
            check (Text (runtime_error.thrown_Object (the_Occurrence).what) = "the disk is full",
                                                   "with its object");
      end;

      check (Caught,                               "an exception which a handler raises again is handled by an outer one");

      ada_Functions.Finalized := 0;

      check (caught_by_cpp (ada_Functions.throws_a_Failure'Access, 21) = 21,
                                                   "an exception of C++ which passes through a function of Ada is caught by C++");
      check (ada_Functions.Finalized = 1,          "and finalizes the object of that function");

      check (caught_by_cpp (ada_Functions.raises_Refused'Access, 1) = -1,
                                                   "an exception of Ada is caught by C++, where it catches whatever is thrown");

      Caught := False;

      begin
         call_through (ada_Functions.raises_Refused'Access, 2);
      exception
         when the_Occurrence : ada_Functions.Refused =>
            Caught := ada.Exceptions.Exception_Message (the_Occurrence) = "refused 2";
      end;

      check (Caught,                               "an exception of Ada passes through a function of C++, with its message");
      check (guards_alive = 0,                     "whose objects are destructed");

      Caught := False;

      begin
         call_through (ada_Functions.throws_a_Failure'Access, 33);
      exception
         when the_Occurrence : Failure.Thrown =>
            Caught := True;
            check (Failure.thrown_Object (the_Occurrence).code = 33,   "with its member");
      end;

      check (Caught,                               "an exception of C++ passes through Ada and C++, and is handled by Ada");
      check (guards_alive = 0,                     "and every object of C++ on its way is destructed");
   end the_frames_between;


   what_has_no_class :
   begin
      Caught := False;

      begin
         throw_an_integer (3);
      exception
         when the_Occurrence : others =>
            Caught := ada.Exceptions.Exception_Name (the_Occurrence) = "SYSTEM.EXCEPTIONS.FOREIGN_EXCEPTION";
      end;

      check (Caught,                               "what is thrown and is no class is handled by 'others', as a foreign exception");

      Caught := False;

      begin
         throw_refusal (Why);
      exception
         when the_Occurrence : Failure.Thrown =>
            begin
               declare
                  the_Refusal : constant Refusal.Pointer := Refusal.thrown_Object (the_Occurrence) with Unreferenced;
               begin
                  null;
               end;
            exception
               when Constraint_Error =>
                  Caught := True;
            end;
      end;

      check (Caught,                               "the object is not given as another class than that of the handler");
   end what_has_no_class;


   the_errors_of_a_wrapper :
   declare
      use ada.Strings.fixed;
   begin
      check (small_number (3) = 3,                 "a contract which holds lets the call be made");

      Caught := False;

      begin
         check (small_number (50) = 0,             "a contract which does not hold does not return");
      exception
         when the_Occurrence : invalid_argument.Thrown =>
            Caught := Index (Text (invalid_argument.thrown_Object (the_Occurrence).what), "Contract violation") /= 0;
      end;

      check (Caught,                               "a contract which does not hold is thrown, as an argument which is not valid");

      check (risky (4) = 4,                        "a call within '%exception' which does not throw returns its result");

      Caught := False;

      begin
         check (risky (-1) = 0,                    "an error which '%exception' reports does not return");
      exception
         when the_Occurrence : out_of_range.Thrown =>
            Caught := Text (out_of_range.thrown_Object (the_Occurrence).what) = "the value is negative";
      end;

      check (Caught,                               "an error which '%exception' reports is thrown, as the standard exception of its kind");

      Caught := False;

      declare
         use type swig.Pointers.int_Pointer;

         the_Vector : aliased int_Vector.Item := int_Vector.construct;
      begin
         check (int_Vector.get (the_Vector, 5) = null,   "an index which a container does not have does not return");
      exception
         when the_Occurrence : out_of_range.Thrown =>
            Caught := Text (out_of_range.thrown_Object (the_Occurrence).what) = "vector index out of range";
      end;

      check (Caught,                               "an index which a container of the library does not have is thrown");
      check (not swig.Exceptions.is_Pending,       "and nothing is left pending");
   end the_errors_of_a_wrapper;


   what_Ada_throws :
   begin
      Caught := False;

      declare
         the_Failure : aliased Failure.Item := Failure.construct (Why, 12);
         the_Guard   :         Failure.Guards.Guard (the_Failure'Access) with Unreferenced;
      begin
         Failure.throw (the_Failure);
      exception
         when the_Occurrence : Failure.Thrown =>
            Caught := True;
            check (Failure.thrown_Object (the_Occurrence).code = 12,   "the handler is given an object with the member of the one which Ada threw");
            check (Text (Failure.thrown_Object (the_Occurrence).what) = "the disk is full",   "and with what its base holds");
      end;

      check (Caught,                               "an object which Ada throws is handled by the exception of its class");

      Caught := False;

      declare
         the_Tally : aliased Tally.Item := Tally.construct (7);
         the_Guard :         Tally.Guards.Guard (the_Tally'Access) with Unreferenced;
      begin
         check (tallies_alive = 1 and tallies_copied = 0,   "an object which Ada makes is counted, and not copied");

         begin
            Tally.throw (the_Tally);
         exception
            when the_Occurrence : Tally.Thrown =>
               Caught := True;
               check (tallies_alive  = 2,          "what is thrown is another object");
               check (tallies_copied = 1,          "which the copy constructor of its class made, once");
               check (Tally.thrown_Object (the_Occurrence).number = 7,   "with the member of the object which was given");
         end;

         check (Caught,                            "an object of a class which counts its objects is thrown and handled");
         check (tallies_alive = 1,                 "the copy is destructed once it is handled");
      end;

      check (tallies_alive = 0,                    "and the object of Ada when its guard is left");

      Caught := False;

      declare
         the_Refusal : aliased Refusal.Item := Refusal.construct (Why);
         the_Guard   :         Refusal.Guards.Guard (the_Refusal'Access) with Unreferenced;
      begin
         begin
            Refusal.throw (the_Refusal);
         exception
            when the_Occurrence : Failure.Thrown =>
               Caught := Failure.thrown_Object (the_Occurrence).level = 3;
         end;

         check (Caught,                            "an object of a derived class is handled by the exception of its base, as itself");

         Caught := False;

         begin
            Failure.throw (the_Refusal);
         exception
            when Refusal.Thrown =>
               null;
            when the_Occurrence : Failure.Thrown =>
               Caught :=          Failure.thrown_Object (the_Occurrence).level = 2
                         and then Failure.thrown_Object (the_Occurrence).code  = 99;
         end;

         check (Caught,                            "the 'throw' of a base throws the part of the object which is of that base, as C++ does");
      end;

      Caught := False;

      begin
         Status.throw ((code => 3, detail => 4));
      exception
         when the_Occurrence : Status.Thrown =>
            Caught :=          Status.thrown_Object (the_Occurrence).code   = 3
                      and then Status.thrown_Object (the_Occurrence).detail = 4;
      end;

      check (Caught,                               "a structure is thrown, with its members");

      Caught := False;

      begin
         int_Carrier.throw (int_Carrier.construct (5));
      exception
         when the_Occurrence : int_Carrier.Thrown =>
            Caught := int_Carrier.thrown_Object (the_Occurrence).value = 5;
      end;

      check (Caught,                               "an instance of a template is thrown");

      Caught := False;

      begin
         Fault.throw (Fault.construct (6));
      exception
         when the_Occurrence : Fault.Thrown =>
            Caught := Fault.thrown_Object (the_Occurrence).number = 6;
      end;

      check (Caught,                               "a class which is nested in another is thrown");

      Caught := False;

      declare
         the_Error : aliased token_error.Item := token_error.construct (30, 4);
         the_Guard :         token_error.Guards.Guard (the_Error'Access) with Unreferenced;
      begin
         token_error.throw (the_Error);
      exception
         when the_Occurrence : parse_error.Thrown =>
            Caught := parse_error.thrown_Object (the_Occurrence).line = 30;
      end;

      check (Caught,                               "a class of a namespace is thrown, and handled by the exception of its base");

      Caught := False;

      declare
         the_Error : aliased runtime_error.Item := runtime_error.construct (Why);
         the_Guard :         runtime_error.Guards.Guard (the_Error'Access) with Unreferenced;
      begin
         runtime_error.throw (the_Error);
      exception
         when the_Occurrence : the_exception.Thrown =>
            Caught := Text (the_exception.thrown_Object (the_Occurrence).what) = "the disk is full";
      end;

      check (Caught,                               "a standard exception which Ada makes is thrown, with its message");

      Caught := False;

      declare
         the_Both  : aliased Located_and_coded.Item := Located_and_coded.construct (8, 9);
         the_Guard :         Located_and_coded.Guards.Guard (the_Both'Access) with Unreferenced;
      begin
         Located_and_coded.throw (the_Both);
      exception
         when the_Occurrence : Coded.Thrown =>
            Caught :=          Coded.thrown_Object (the_Occurrence).code  = 9
                      and then Coded.thrown_Object (the_Occurrence).which = 1009;
      end;

      check (Caught,                               "an object of two bases is handled as the second, at its place in the copy");

      Caught := False;

      declare
         the_Triangle : aliased Triangle.Item := Triangle.construct;
         the_Guard    :         Triangle.Guards.Guard (the_Triangle'Access) with Unreferenced;
      begin
         Triangle.throw (the_Triangle);
      exception
         when the_Occurrence : Shapeless.Thrown =>
            Caught := Shapeless.thrown_Object (the_Occurrence).sides = 3;
      end;

      check (Caught,                               "a class which is derived from an abstract one is handled by the exception of that one");

      Caught := False;

      begin
         begin
            throw_failure (Why, 8);
         exception
            when the_Occurrence : Failure.Thrown =>
               Failure.throw (Failure.thrown_Object (the_Occurrence).all);
         end;
      exception
         when the_Occurrence : Failure.Thrown =>
            Caught := Failure.thrown_Object (the_Occurrence).code = 8;
      end;

      check (Caught,                               "a handler throws a copy of the object which it was given, which an outer one handles");

      ada_Functions.Finalized := 0;

      check (caught_by_cpp (ada_Functions.throws_by_Ada'Access, 44) = 44,
                                                   "an object which Ada throws is caught by C++");
      check (ada_Functions.Finalized = 1,          "and the object of the function of Ada which threw it is finalized");

      Caught := False;

      begin
         call_through (ada_Functions.throws_by_Ada'Access, 45);
      exception
         when the_Occurrence : Failure.Thrown =>
            Caught := Failure.thrown_Object (the_Occurrence).code = 45;
      end;

      check (Caught,                               "and passes through a function of C++ to a handler of Ada");
      check (guards_alive = 0,                     "whose objects are destructed");
   end what_Ada_throws;


   what_an_override_throws :
   begin
      declare
         the_Refuser : aliased Overriders.Refuser;     -- Derived in Ada from the class itself.
      begin
         check (visited_by_cpp (the_Refuser'unchecked_Access, 4) = 8,
                                                   "C++ calls a virtual function which Ada overrides");

         ada_Functions.Finalized := 0;

         check (visited_by_cpp (the_Refuser'unchecked_Access, -17) = 17,
                                                   "what the override throws is caught by the function of C++ which called it");
         check (ada_Functions.Finalized = 1,       "and the object of the override is finalized");

         Caught := False;

         begin
            check (visit_through (the_Refuser'unchecked_Access, -18) = 0,
                                                   "a call whose override throws does not return");
         exception
            when the_Occurrence : Failure.Thrown =>
               Caught := Failure.thrown_Object (the_Occurrence).code = 18;
         end;

         check (Caught,                            "or passes through that function to a handler of Ada");
         check (guards_alive = 0,                  "whose objects are destructed");

         Caught := False;

         begin
            check (the_Refuser.visit (-19) = 0,    "a call of Ada whose override throws does not return");
         exception
            when the_Occurrence : runtime_error.Thrown =>
               Caught := Text (runtime_error.thrown_Object (the_Occurrence).what) = "thrown by an override";
         end;

         check (Caught,                            "and is handled where Ada calls the override itself, by the exception of a base");

         Visitor.destruct_0 (Visitor.Item (the_Refuser));
      end;

      declare
         the_Balance : aliased Overriders.Balance;     -- Derived in Ada from the director of its class.
      begin
         check (weighed_by_cpp (the_Balance'unchecked_Access, 3, 5) = 15,
                                                   "C++ calls a virtual function which Ada overrides through a director");

         ada_Functions.Finalized := 0;

         check (weighed_by_cpp (the_Balance'unchecked_Access, -27, 0) = 27,
                                                   "what that override throws is caught by the function of C++ which called it");
         check (ada_Functions.Finalized = 1,       "and the object of the override is finalized");

         Caught := False;

         begin
            check (weigh_through (the_Balance'unchecked_Access, -28, 0) = 0,
                                                   "a call whose override throws, through a director, does not return");
         exception
            when the_Occurrence : Failure.Thrown =>
               Caught := Failure.thrown_Object (the_Occurrence).code = 28;
         end;

         check (Caught,                            "or passes through the director and that function to a handler of Ada");
         check (guards_alive = 0,                  "whose objects are destructed");

         Caught := False;

         begin
            check (Weigher.weigh (the_Balance'Access, (code => -29, detail => 0)) = 0,
                                                   "a call of Ada, which C++ makes the virtual call of, does not return");
         exception
            when the_Occurrence : Failure.Thrown =>
               Caught := Failure.thrown_Object (the_Occurrence).code = 29;
         end;

         check (Caught,                            "and is handled where Ada calls the function of the class");

         Weigher.destruct_0 (Weigher.Item (the_Balance));
      end;
   end what_an_override_throws;


   what_Ada_cannot_throw :
   declare
      use ada.Strings.fixed;
   begin
      Caught := False;

      begin
         throw_sealed (6);
      exception
         when the_Occurrence : Sealed.Thrown =>
            Caught := Sealed.thrown_Object (the_Occurrence).number = 6;
      end;

      check (Caught,                               "a class which is only moved is thrown by C++, and handled by its exception");

      Caught := False;

      begin
         throw_holder (7);
      exception
         when the_Occurrence : Holder.Thrown =>
            Caught := Holder.thrown_Object (the_Occurrence).number = 7;
      end;

      check (Caught,                               "and so is one which holds what is only moved");

      Caught := False;

      begin
         Kept.fail (9);
      exception
         when the_Occurrence : Kept.Thrown =>
            Caught := Kept.thrown_Object (the_Occurrence).number = 9;
      end;

      check (Caught,                               "and one whose destructor is not public, which its own function throws");

      declare
         use Sealed, Holder, Kept, Shapeless, not_Thrown;

         the_Sealed   : aliased  Sealed  .Item    := Sealed  .construct (1);
         the_Holder   : aliased  Holder  .Item    := Holder  .construct (2);
         the_Kept     : constant Kept    .Pointer := Kept    .make (3);
         the_Triangle : aliased  Triangle.Item    := Triangle.construct;
         the_Guard    :          Triangle.Guards.Guard (the_Triangle'Access) with Unreferenced;
      begin
         throw (the_Sealed);
         throw (the_Holder);
         throw (the_Kept.all);
         throw (Shapeless.Item'Class (the_Triangle));

         Kept.release (the_Kept);
      end;

      check (not_Thrown.Calls = 4,                 "a class of which C++ throws no copy has no 'throw': one which is not copied, or not destructed, and an abstract one");

      Caught := False;

      begin
         throw_rooted (5);
      exception
         when the_Occurrence : Rooted.Thrown =>
            Caught := Rooted.thrown_Object (the_Occurrence).root = 5;
      end;

      check (Caught,                               "a class whose base the tool is not shown is thrown by C++, and handled by its exception");

      Caught := False;

      declare
         the_Rooted : constant Rooted.Pointer := Rooted.new_Item (4);
      begin
         begin
            Rooted.throw (the_Rooted.all);
         exception
            when the_Occurrence : runtime_error.Thrown =>
               Caught := Index (Text (runtime_error.thrown_Object (the_Occurrence).what), "cannot copy an object of this class") /= 0;
         end;

         Rooted.delete (the_Rooted);
      end;

      check (Caught,                               "where the compiler alone knows that it cannot be copied, an error which says so is thrown in its place");
   end what_Ada_cannot_throw;


   what_any_handler_learns :
   declare
      use swig.cpp_Exceptions,
          ada.Exceptions;

      procedure learn (Which : in int;   the_Name, the_Message : in String;   Label : in String)
      --
      --  Has C++ throw, and checks what a handler of 'others' is told of it.
      --
      is
         use ada.Strings.unbounded;

         Told : unbounded_String;     -- What it was told, where that is something else.
      begin
         begin
            throw_for_any_handler (Which);
            Told := to_unbounded_String (": nothing was thrown");
         exception
            when the_Occurrence : others =>
               if        thrown_Name    (the_Occurrence) /= the_Name
                 or else thrown_Message (the_Occurrence) /= the_Message
               then
                  Told := to_unbounded_String (  ": it was told '" & thrown_Name    (the_Occurrence)
                                               & "' and '"         & thrown_Message (the_Occurrence) & "'");
               end if;
         end;

         check (Told = "", Label & to_String (Told));
      end learn;

      Saved : Exception_Occurrence;
      Asked : Boolean;
   begin
      learn ( 1,   "std::out_of_range",   "beyond the end",
              "a handler of 'others' learns the name of the class which was thrown, and what it says");
      learn ( 2,   "survey::Mute",   "",
              "a class which is no 'std::exception' has its name, and says nothing");
      learn ( 3,   "survey::inner::Crate<long>",   "",
              "an instance of a template is named with its arguments and its namespaces");
      learn ( 4,   "survey::Second_base",   "its second base says this",
              "a class whose second base is a 'std::exception' says what that base holds");
      learn ( 5,   "survey::Shared_base",   "a virtual base says this",
              "and so does one of which it is a virtual base");
      learn ( 6,   "survey::Concealed",   "",
              "a class whose base is not public says nothing, as C++ would not catch it as a 'std::exception'");
      learn ( 7,   "survey::Twice",   "",
              "nor does one which is a 'std::exception' by two paths");
      learn ( 8,   "survey::Wordless",   "",
              "a 'what' which gives no text gives an empty message");
      learn ( 9,   "double",   "",
              "a number which is thrown has the name of its type");
      learn (10,   "char const*",   "",
              "and so has a pointer");
      learn (11,   "(anonymous namespace)::Unnamed_scope",   "",
              "a class of a namespace with no name is named as C++ writes it");
      learn (12,   "std::range_error",   "kept and thrown again",
              "an exception which C++ kept and threw again is known as the first was");

      Caught := False;

      begin
         throw_for_any_handler (13);
      exception
         when the_Occurrence : others =>
            Caught :=          thrown_Message (the_Occurrence) = "the outer one"
                      and then thrown_Name    (the_Occurrence) /= "";
      end;

      check (Caught,                               "an exception which holds another says what the outer one does");

      Caught := False;

      begin
         throw_for_any_handler (14);
      exception
         when Failure.Thrown =>
            null;
         when the_Occurrence : others =>
            Caught :=          thrown_Name    (the_Occurrence) = "Failure*"
                      and then thrown_Message (the_Occurrence) = "";
      end;

      check (Caught,                               "a pointer to an object of a class which is thrown is handled by 'others' alone, and is named as a pointer");

      Caught := False;

      begin
         throw_token_error (3, 9);
      exception
         when the_Occurrence : others =>
            Caught :=          thrown_Name    (the_Occurrence) = "parsing::detail::token_error"
                      and then thrown_Message (the_Occurrence) = "a token is not known";
      end;

      check (Caught,                               "a class which has an exception of Ada is known to 'others' too");
      check (guards_alive = 0,                     "and the objects of the functions which threw are destructed");


      --  A handler which names a class.
      --
      Caught := False;

      begin
         throw_refusal (Why);
      exception
         when the_Occurrence : Failure.Thrown =>
            Caught :=          thrown_Name    (the_Occurrence) = "Refusal"
                      and then thrown_Message (the_Occurrence) = "the disk is full";

            check (Exception_Identity (the_Occurrence) = Failure.Thrown'Identity,
                                                   "an occurrence which was asked of is still of the exception of its handler");
            check (Failure.thrown_Object (the_Occurrence).level = 3,
                                                   "and still gives its object");
      end;

      check (Caught,                               "the handler of a base learns the name of the derived class which was thrown");

      Caught := False;

      begin
         throw_for_any_handler (4);
      exception
         when the_Occurrence : Located.Thrown =>
            Caught :=          thrown_Name    (the_Occurrence) = "survey::Second_base"
                      and then thrown_Message (the_Occurrence) = "its second base says this"
                      and then Located.thrown_Object (the_Occurrence).where = 5;
      end;

      check (Caught,                               "the handler of a class which is no 'std::exception' learns what another base of the object says");


      --  What Ada throws.
      --
      Caught := False;

      declare
         the_Failure : aliased Failure.Item := Failure.construct (Why, 12);
         the_Guard   :         Failure.Guards.Guard (the_Failure'Access) with Unreferenced;
      begin
         Failure.throw (the_Failure);
      exception
         when the_Occurrence : others =>
            Caught :=          thrown_Name    (the_Occurrence) = "Failure"
                      and then thrown_Message (the_Occurrence) = "the disk is full";
      end;

      check (Caught,                               "an object which Ada throws is known to 'others' as one which C++ throws is");

      Caught := False;

      declare
         the_Tally : aliased Tally.Item := Tally.construct (7);
         the_Guard :         Tally.Guards.Guard (the_Tally'Access) with Unreferenced;
      begin
         begin
            Tally.throw (the_Tally);
         exception
            when the_Occurrence : others =>
               Caught :=          thrown_Name    (the_Occurrence) = "Tally"
                         and then thrown_Message (the_Occurrence) = ""
                         and then thrown_Message (the_Occurrence) = ""
                         and then tallies_alive = 2;
         end;

         check (Caught,                            "what is thrown is there while its handler asks of it, more than once");
         check (tallies_alive = 1,                 "and is destructed once, when that handler is left");
      end;


      --  An occurrence which goes on.
      --
      Caught := False;
      Asked  := False;

      begin
         begin
            throw_failure (Why, 31);
         exception
            when the_Occurrence : others =>
               Asked := thrown_Message (the_Occurrence) = "the disk is full";
               raise;
         end;
      exception
         when the_Occurrence : Failure.Thrown =>
            Caught := Asked and then Failure.thrown_Object (the_Occurrence).code = 31;
      end;

      check (Caught,                               "an exception which was asked of and raised again reaches the next handler, with its object");

      check (caught_by_cpp (ada_Functions.asks_and_passes_on'Access, 41) = 41,
                                                   "and one which a function of Ada asked of and raised again is caught by C++");
      check (ada_Functions.Learnt,                 "which that function had learnt the name and the message of");
      check (guards_alive = 0,                     "and the objects on the way are destructed");


      --  What is no exception of C++.
      --
      Caught := False;

      begin
         raise ada_Functions.Refused with "of Ada";
      exception
         when the_Occurrence : others =>
            Caught :=          thrown_Name    (the_Occurrence) = ""
                      and then thrown_Message (the_Occurrence) = ""
                      and then Exception_Message (the_Occurrence) = "of Ada";
      end;

      check (Caught,                               "an exception of Ada has neither, and is as it was");

      begin
         throw_failure (Why, 2);
      exception
         when the_Occurrence : others =>
            Save_Occurrence (Saved, the_Occurrence);
      end;

      check (thrown_Name (Saved) = "" and thrown_Message (Saved) = "",
                                                   "nor has an occurrence which was saved, as what was thrown is not kept with it");
      check (thrown_Name (Null_Occurrence) = "" and thrown_Message (Null_Occurrence) = "",
                                                   "nor the null occurrence");
   end what_any_handler_learns;


   what_nothing_handles :
   --
   --  An exception of C++ which nothing handles ends the program as it ends one of C++: the C++ library says what was
   --  thrown, once, and the signal of 'abort' ends it. GNAT's run-time makes an exception of Ada of that signal, in a
   --  program with no tasks as this one is, which cannot leave what ends the program, so that it was ended again and
   --  again until its stack was used up (some five thousand lines, and status 139); the wrapper sees to it.
   --
   begin
      Endings.run_again ("unhandled");

      check (Endings.Lines_with ("terminate called after throwing an instance of 'Failure'") = 1,
                                                   "an exception of C++ which nothing handles is said, by the name of its class");
      check (Endings.Lines_with ("what():  the disk is full") = 1,
                                                   "with what it says of itself");
      check (Endings.Lines = 2,                    "and nothing more is said: the program is ended once");
      check (Endings.Status = 134,                 "by the signal of 'abort', as a program of C++ is");

      Endings.run_again ("unnamed");

      check (Endings.Lines_with ("terminate called after throwing an instance of 'double'") = 1 and Endings.Lines = 1,
                                                   "what is thrown and is no class is said so too");
      check (Endings.Status = 134,                 "and ends the program likewise");

      Endings.run_again ("sealed");

      check (Endings.Lines_with ("terminate called after throwing an instance of 'Failure'") = 1 and Endings.Lines = 2,
                                                   "an exception which would leave a function that lets nothing out is said once");
      check (Endings.Status = 134,                 "and ends the program, as C++ has it");

      Endings.run_again ("raised");

      check (Endings.Lines_with ("terminate called") = 1 and Endings.Lines = 1,
                                                   "an exception of Ada which would leave such a function ends the program once too");
      check (Endings.Status = 134,                 "by the same signal");

      Endings.run_again ("of_ada");

      check (Endings.Lines_with ("raised ADA_FUNCTIONS.REFUSED : nothing handles it") = 1 and Endings.Lines = 2,
                                                   "an exception of Ada which nothing handles is reported as it ever was");
      check (Endings.Status = 1,                   "and ends the program with the status of a failure");
   end what_nothing_handles;


   free (Why);
   finish;
end Tester;
