with
     string_forms_thrown.Binding,
     string_forms_thrown.Failure,
     string_forms_thrown.runtime_error,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  A C++ exception passes through the form of a subprogram which takes and returns a 'String', and reaches Ada: the
--  binding is generated with '-thicken' and '-cpp-exceptions'. The form holds its copies of the strings in objects of
--  its own, so nothing is left where the call does not return.
--
is
   use string_forms_thrown,
       string_forms_thrown.Binding,
       interfaces.C,
       Checks;

   Caught : Boolean;

begin
   check (settle ("it", 0) = "settled it",                              "a call which does not throw returns its string");

   a_function :
   begin
      Caught := False;

      declare
         Unused : constant String := settle ("the disk is full", 5);
      begin
         check (False,                                                  "a call which throws does not return");
      end;
   exception
      when the_Occurrence : Failure.Thrown =>
         declare
            the_Failure : constant Failure.Pointer := Failure.thrown_Object (the_Occurrence);
         begin
            Caught := True;
            check (the_Failure.code = 5,                                "the handler is given the object which was thrown");
            check (the_Failure.what = "the disk is full",               "whose message is the string which the form was given, read as a string");
            check (the_Failure.place ("code") = "code 5",               "and a virtual function of it takes and returns one");
         end;
   end a_function;

   check (Caught,                                                       "an exception passes through the form of a function");


   a_procedure :
   begin
      Caught := False;
      decline ("fine", 0);
      decline ("no room", 7);
      check (False,                                                     "a procedure which throws does not return");
   exception
      when the_Occurrence : runtime_error.Thrown =>
         Caught := True;
         check (runtime_error.thrown_Object (the_Occurrence).what = "no room",   "the exception of a base class handles it, and has its message");
   end a_procedure;

   check (Caught,                                                       "an exception passes through the form of a procedure");


   a_result_which_the_caller_owns :
   begin
      Caught := False;
      check (draft ("kept", 0) = "kept",                                "a result which the caller owns is returned as a string");
      check (live_drafts = 0,                                           "and freed by the form");

      declare
         Unused : constant String := draft ("lost", 3);
      begin
         check (False,                                                  "such a call which throws does not return");
      end;
   exception
      when Failure.Thrown =>
         Caught := True;
   end a_result_which_the_caller_owns;

   check (Caught,                                                       "an exception passes through the form of such a function");
   check (live_drafts = 0,                                              "and no result is left");


   many_times :
   declare
      Count : Natural := 0;
      Long  : constant String (1 .. 10_000) := [others => 'y'];
   begin
      for Each in 1 .. 200
      loop
         begin
            decline (Long, int (Each));
         exception
            when Failure.Thrown =>
               Count := Count + 1;
         end;
      end loop;

      check (Count = 200,                                               "each of many exceptions through a form with a long string is handled");
   end many_times;


   --  A form which takes or returns a string of C++ makes such strings, each with a guard which destructs it
   --  however the form is left.
   --
   strings_of_cpp :
   declare
      Count  :          Natural := 0;
      Long   : constant String (1 .. 10_000) := [others => 'z'];
      Before : constant int     := live_blocks;     -- The header counts each block which C++ allocates.
   begin
      check (settled ("it", 0) = "settled it",                          "a call with a string of C++ which does not throw returns its string");
      declined (Long, 0);

      for Each in 1 .. 200
      loop
         begin
            if Each mod 2 = 0
            then
               declined (Long, int (Each));
            else
               declare
                  Unused : constant String := settled (Long, int (Each));
               begin
                  null;
               end;
            end if;
         exception
            when the_Occurrence : Failure.Thrown =>
               if Failure.thrown_Object (the_Occurrence).code = int (Each)
               then
                  Count := Count + 1;
               end if;
         end;
      end loop;

      check (Count = 200,                                               "each of many exceptions through a form which made strings of C++ is handled");
      check (live_blocks = Before,                                      "and each of those strings is destructed as the exception leaves the form");
   end strings_of_cpp;

   finish;
end Tester;
