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

     ada_Functions,
     swig.Exceptions,
     swig.Pointers,
     interfaces.C.Strings,
     ada.Exceptions,
     ada.Strings.fixed,

     Checks;


procedure Tester
--
--  A C++ exception reaches Ada, where the binding is generated with '-cpp-exceptions': a class which is thrown has
--  an exception of Ada, and the handler of it is given the object.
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
begin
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


   free (Why);
   finish;
end Tester;
