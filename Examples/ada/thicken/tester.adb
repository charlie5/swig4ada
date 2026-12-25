with
     thick_example.Binding,
     thick_example.Pet,

     swig.std_Strings,

     interfaces.C,
     ada.Strings.unbounded,
     ada.Command_Line,
     ada.Text_IO;


procedure Tester
--
--  Exercises a binding which is generated with '-thicken': each string of C and of C++ which the library takes,
--  returns or holds is given and read as a string of Ada, by a form which stands beside what the binding has
--  without the option.
--
is
   use thick_example.Binding,
       ada.Strings.unbounded,
       ada.Text_IO;

   use type interfaces.C.int;

   package Pet renames thick_example.Pet;

   Nul      : constant Character := Character'Val (0);
   Failures :          Natural   := 0;


   procedure check (Condition : in Boolean;   What : in String)
   --
   --  Says whether a result is as it should be, and notes one which is not, so that the tester ends with a
   --  failure status.
   --
   is
   begin
      if Condition
      then
         put_Line ("   ok      " & What);
      else
         put_Line ("   FAILED  " & What);
         Failures := Failures + 1;
      end if;
   end check;

begin
   --  Without the option, a program makes each string of C++ itself, and destructs it.
   --
   declare
      use swig.std_Strings;

      Name   : aliased std_String := to_std_String (interfaces.C.to_C ("Ada"));
      Result : aliased std_String;
   begin
      greeting (Name'unchecked_Access, Result'unchecked_Access);
      put_Line ("The thin binding:  '" & to_Ada (Result) & "'");
      check (to_Ada (Result) = "Hello Ada, and welcome to a string which is returned by value.",   "the subprogram itself is as it is without the option");

      destruct (Result);
      destruct (Name);
   end;

   --  With it, the form of the same name takes and returns a 'String'.
   --
   put_Line ("The thick binding: '" & greeting ("Ada") & "'");
   check (greeting ("Ada") = "Hello Ada, and welcome to a string which is returned by value.",   "its form takes and returns a 'String'");
   new_Line;


   --  Strings of C.
   --
   put_Line ("planet            => '" & planet & "'");
   put_Line ("vowels_in         =>" & vowels_in ("an education")'Image);

   check (planet = "Earth",                  "a string of C is returned as a 'String'");
   check (vowels_in ("an education") = 6,    "and taken as one");
   new_Line;


   --  A constant.
   --
   put_Line ("MOTTO             => '" & thick_example.Text.MOTTO & "'");
   check (thick_example.Text.MOTTO = "strings of Ada, to and from C and C++",   "a constant which is a string of C is a constant 'String' in 'Text'");
   new_Line;


   --  A string which the function changes in its place.
   --
   declare
      Words : unbounded_String := to_unbounded_String ("quiet words");
   begin
      shout (Words);
      put_Line ("shout             => '" & to_String (Words) & "'");
      check (Words = "QUIET WORDS!",   "a string which C++ changes in its place is an unbounded string of mode 'in out'");
   end;

   new_Line;


   --  A string of C++ is its characters and their number.
   --
   check (reversed ("ab" & Nul & "cd") = "dc" & Nul & "ba",   "a nul among the characters of a string of C++ is one of them");


   --  Wide characters, and a view.
   --
   check (framed ("wide") = "[wide]",                 "a string of wide characters is a 'Wide_String'");
   check (first_word ("one view of it") = "one",      "a view of a string is a 'String'");
   new_Line;


   --  A variable which holds a string.
   --
   put_Line ("title             => '" & thick_example.Text.title & "'");
   check (thick_example.Text.title = "untitled",      "a variable which holds a string is read as a 'String'");

   thick_example.Text.set_title ("A tale of two bindings");
   put_Line ("title             => '" & thick_example.Text.title & "'");
   check (thick_example.Text.title = "A tale of two bindings" and title_length = 22,   "and set to one, which C++ then has");
   new_Line;


   --  A class: its constructor in 'Forge', and its members in 'Text'.
   --
   declare
      the_Pet : aliased Pet.item := Pet.Forge.construct ("Rex", 3);
   begin
      put_Line ("describe          => '" & Pet.describe (the_Pet) & "'");
      check (Pet.Text.name (the_Pet) = "Rex" and Pet.Text.tag (the_Pet) = "none",   "a constructor takes a 'String', and the members which hold strings are read as such");
      check (Pet.describe (the_Pet) = "Rex (none), aged 3",                         "a member function returns one");

      Pet.Text.set_name (the_Pet, "Maximilian the second");
      Pet.Text.set_tag  (the_Pet, "T-17");
      put_Line ("describe          => '" & Pet.describe (the_Pet) & "'");
      check (Pet.describe (the_Pet) = "Maximilian the second (T-17), aged 3",       "a string of C++ and an array of characters are each set to a 'String'");

      begin
         Pet.Text.set_tag (the_Pet, "too long a tag");     -- The array holds eight characters.
         check (False,   "a string which is longer than its array is refused");
      exception
         when Constraint_Error =>
            check (Pet.Text.tag (the_Pet) = "T-17",   "a string which is longer than its array is refused, and nothing is set");
      end;

      Pet.destruct (the_Pet);
   end;

   if Failures /= 0
   then
      ada.Command_Line.set_exit_Status (ada.Command_Line.Failure);
   end if;
end Tester;
