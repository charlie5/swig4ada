with
     text_readers.Binding,
     text_readers.Person,
     text_readers.Plain,
     text_readers.Named,
     text_readers.Pupil,
     text_readers.Either,
     text_readers.Outer,
     text_readers.Outer_part,
     text_readers.Packed,
     text_readers.Clashing,

     text_readers_base.Base_person,

     Heavies,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The variables and the members which hold a string, of C or of C++, each read as a string of Ada ('-thicken') by a
--  function of its name, in the package 'Text' within the package which declares it. Each is held against what the
--  header gives it, read again once C++ has changed it and once Ada has, and the variable or the member itself is
--  seen to be what it is without the option.
--
is
   use text_readers,
       interfaces.C,
       Checks;

   use type interfaces.C.Strings.chars_ptr;

   Euro  : constant Wide_Character      := Wide_Character'Val      (16#20AC#);
   High  : constant Wide_Character      := Wide_Character'Val      (16#D83D#);      -- The two units of UTF-16
   Low   : constant Wide_Character      := Wide_Character'Val      (16#DE00#);      -- which stand for the character below.
   Smile : constant Wide_Wide_Character := Wide_Wide_Character'Val (16#1F600#);     -- A character beyond 16 bits.

   --  The module and the package of its functions each have a 'Text', the latter for the variables of a type which a
   --  package of the module declares (a typedef, a string of wide characters, a view). Each is named from its own.
   --
   package Text   renames text_readers.Text;
   package Bound  renames text_readers.Binding.Text;

begin
   pointers_to_the_Characters_of_a_String_of_C :
   begin
      check (Text.title = "a title",                                           "a variable which points to a string of C is read as a 'String'");
      check (Text.title = interfaces.C.Strings.Value (text_readers.title),     "which is what the variable itself points to");
      check (Text.buffer = "",                                                 "one which is null is the string of no characters");
      check (text_readers.buffer = interfaces.C.Strings.null_Ptr,              "and the variable is the null pointer");

      check (Text.wide_title = "wide " & Euro,                                 "a pointer to wide characters is read as a 'Wide_String'");
      check (Text.title_16   = "sixteen " & High & Low,                        "one of UTF-16 unit for unit, with its surrogate pair");
      check (Text.title_32   = "thirty-two " & Smile,                          "and one of UTF-32 as a 'Wide_Wide_String'");
      check (Text.wide_null  = "",                                             "a null pointer to wide characters is the string of none");

      check (Bound.typed   = "of a typedef",                                   "a variable of a typedef of the pointer is read, in the package which declares it");
      check (Text.shifting = "volatile",                                       "and so is one which is volatile");
      check (Text.inner    = "in a namespace",                                 "and one of a namespace");
      check (Text.made     = "picked",                                         "a constant whose value is no literal is read too, as Ada imports it");
      check (Text.made     = String'(text_readers.Binding.pick),               "and is what the function gave it");
   end pointers_to_the_Characters_of_a_String_of_C;


   a_Character_which_no_wide_String_holds :
   declare
      Raised : Boolean := False;
   begin
      begin
         declare
            Unused : constant Wide_String := Text.beyond with Unreferenced;
         begin
            null;
         end;
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                           "a pointer to a 'wchar_t' beyond 16 bits raises 'Constraint_Error'");

      Raised := False;

      begin
         declare
            Unused : constant Wide_String := Text.wide_beyond with Unreferenced;
         begin
            null;
         end;
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                           "and so does an array which holds one");
   end a_Character_which_no_wide_String_holds;


   arrays_of_Characters :
   begin
      check (Text.name_buffer = "buffer",                                      "an array which is longer than its string is read up to its nul");
      check (Text.name_buffer'Length = 6,                                      "and no further");
      check (Text.full = "full",                                               "one which its string fills is read to its end");
      check (Text.bytes =   Character'Val (16#E2#)
                          & Character'Val (16#82#)
                          & Character'Val (16#AC#),                            "the bytes of UTF-8 are read as they are");
      check (Text.nickname = "nick",                                           "an array of a typedef is read");
      check (Text.version  = "1.2.3",                                          "and one whose length is not shown, up to its nul");

      check (Text.wide_buffer = "wide",                                        "an array of wide characters is read up to its nul");
      check (Text.wide_full   = "hi",                                          "or to its end");
      check (Text.units       = "units",                                       "one of UTF-16 as a 'Wide_String'");
      check (Text.points      = "points " & Smile,                             "and one of UTF-32 as a 'Wide_Wide_String'");

      check (Text.word        = "word",                                        "an array of a typedef of 'char' is read");
      check (Text.typed_units = "unit",                                        "and one of a typedef of a wide character, to its end");
   end arrays_of_Characters;


   strings_of_Cpp :
   begin
      check (Text.greeting       = "hello",                                    "a 'std::string' is read as a 'String'");
      check (Bound.wide_greeting = "wide hello",                               "a 'std::wstring' as a 'Wide_String'");
      check (Bound.viewed        = "viewed",                                   "and a 'std::string_view' as a 'String'");
      check (Text.labelled       = "of a typedef of a string",                 "a variable of a typedef of a string is read");
   end strings_of_Cpp;


   what_a_Variable_holds_when_it_is_read :
   begin
      text_readers.Binding.change;

      check (Text.title      = "another title",                                "a variable which C++ has changed is read as it then is");
      check (Text.buffer     = "a buffer",                                     "one which was null and no longer is");
      check (Text.wide_title = "another wide title",                           "one of wide characters");
      check (Text.title_32   = "",                                             "and one which has become null");

      check (Text.name_buffer = "changed",                                     "an array which C++ has written into");
      check (Text.full        = "FULL",                                        "one which is still filled");
      check (Text.wide_buffer = "changed",                                     "and one of wide characters");

      check (Text.greeting =   "a changed greeting, which is longer than the"
                             & " string which it was",                         "a 'std::string' which C++ has assigned to");
      check (Bound.wide_greeting = "a changed wide greeting",                  "a 'std::wstring'");
      check (Bound.viewed = "a view with" & Character'Val (0) & "a nul",       "and a view, which is read as many characters as it counts");

      text_readers.title := interfaces.C.Strings.new_String ("set by Ada");
      check (Text.title = "set by Ada",                                        "a variable which Ada has set is read as it then is");

      text_readers.name_buffer (0) := 'C';
      check (Text.name_buffer = "Changed",                                     "and so is an array which Ada has written into");

      interfaces.C.Strings.free (text_readers.title);
      check (Text.title = "",                                                  "one which Ada has freed is the string of no characters");
   end what_a_Variable_holds_when_it_is_read;


   the_Members_of_a_Structure :
   declare
      Ann     : aliased  Person.Item;
      the_Ann : constant Person.Pointer := Ann'unchecked_Access;
   begin
      check (Person.Text.name      (Ann) = "ann",                              "a member which points to a string of C is read as a 'String'");
      check (Person.Text.name      (Ann) = interfaces.C.Strings.Value (Ann.name),   "which is what the member itself points to");
      check (Person.Text.nick      (Ann) = "",                                 "one which is null is the string of no characters");
      check (Person.Text.wide_name (Ann) = "wide ann",                         "a pointer to wide characters is read as a 'Wide_String'");
      check (Person.Text.name_32   (Ann) = "ann " & Smile,                     "and one of UTF-32 as a 'Wide_Wide_String'");
      check (Person.Text.typed     (Ann) = "ann, of a typedef",                "a member of a typedef of the pointer is read");

      check (Person.Text.code      (Ann) = "A1",                               "an array is read up to its nul");
      check (Person.Text.full      (Ann) = "full",                             "or to its end");
      check (Person.Text.nickname  (Ann) = "annie",                            "one of a typedef is read");
      check (Person.Text.wide_code (Ann) = "W1",                               "one of wide characters up to its nul");
      check (Person.Text.units     (Ann) = "unit",                             "and one of UTF-16 to its end");
      check (Person.Text.typed_units (Ann) = "typed",                          "and one of a typedef of that character");

      check (Person.Text.label      (Ann) = "a label",                         "a 'std::string' is read as a 'String'");
      check (Person.Text.wide_label (Ann) = "a wide label",                    "a 'std::wstring' as a 'Wide_String'");
      check (Person.Text.view       (Ann) = "a view",                          "a 'std::string_view' as a 'String'");
      check (Person.Text.labelled   (Ann) = "ann, labelled",                   "and a member of a typedef of a string");

      check (Person.Text.kind  = "a person",                                   "a static member is a variable of the package of its class, and is read so");
      check (Person.Text.motto = "festina lente",                              "also one which is a 'std::string'");

      text_readers.Binding.rename (the_Ann);

      check (Person.Text.name  (Ann) = "bob",                                  "a member which C++ has changed is read as it then is");
      check (Person.Text.nick  (Ann) = "annie",                                "one which was null and no longer is");
      check (Person.Text.label (Ann) = "another label",                        "a 'std::string' which C++ has assigned to");
      check (Person.Text.code  (Ann) = "B2345678",                             "and an array which is now filled");

      Ann.name := interfaces.C.Strings.new_String ("cat");
      check (Person.Text.name (Ann)         = "cat",                           "a member which Ada has set is read as it then is");
      check (Person.Text.name (the_Ann.all) = "cat",                           "and through a pointer to its object");

      check (String'(interfaces.C.Strings.Value (Ann.aliases (1))) = "b",      "a member which holds no string is as it was");
      check (Ann.age = 33,                                                     "and so is a number");

      interfaces.C.Strings.free (Ann.name);
      Person.destruct_0 (Ann);
   end the_Members_of_a_Structure;


   a_Structure_which_Ada_makes :
   declare
      the_Plain : aliased Plain.Item := (name   => interfaces.C.Strings.null_Ptr,
                                         code   => [0 => 'C',  1 => '1',  others => nul],
                                         number => 3);
   begin
      check (Plain.Text.name (the_Plain) = "",                                 "a member of a structure which Ada made, and which is null");
      check (Plain.Text.code (the_Plain) = "C1",                               "and an array of one");

      the_Plain.name := interfaces.C.Strings.new_String ("plain");
      the_Plain.code := [others => 'x'];

      check (Plain.Text.name (the_Plain) = "plain",                            "what Ada sets, it reads");
      check (Plain.Text.code (the_Plain) = "xxxxxxxx",                         "also an array which it fills");

      interfaces.C.Strings.free (the_Plain.name);
   end a_Structure_which_Ada_makes;


   --  The functions of a tagged type are no primitives of it: each takes an object of the class, or of one which is
   --  derived from it.
   --
   the_Members_of_a_Class_with_virtual_Functions :
   declare
      the_Named : aliased Named.Item;
      the_Pupil : aliased Pupil.Item;
      the_Heavy : aliased Heavies.Heavy;
   begin
      check (Named.Text.name  (the_Named) = "a named one",                     "a member of a class with virtual functions is read");
      check (Named.Text.label (the_Named) = "its label",                       "and one which is a 'std::string'");
      check (Named.Text.code  (the_Named) = "N1",                              "and an array");

      check (Named.Text.name  (the_Pupil) = "a named one",                     "of an object of a class which is derived in C++");
      check (Named.Text.name  (the_Heavy) = "a named one",                     "and of one of a type which is derived in Ada");
      check (the_Heavy.Load = 40,                                              "whose own component is as it was");

      --  What a derived class adds is reached by functions of the wrapper, as its record has no component for it:
      --  each has its form beside it.
      --
      check (String'(Pupil.school (the_Pupil'Access)) = "a school",            "a member which a derived class adds has the form of its function");
      check (String'(Pupil.motto  (the_Pupil'Access)) = "a motto",             "and so has one which is a 'std::string'");

      Named.destruct_0 (the_Named);
      Pupil.destruct_0 (the_Pupil);
      Named.destruct_0 (Named.Item (the_Heavy));
   end the_Members_of_a_Class_with_virtual_Functions;


   a_Union_and_a_Part_with_no_Name :
   declare
      a_Line    : aliased Either.Item (Either.line_variant);
      a_Code    : aliased Either.Item (Either.code_variant);
      the_Outer : aliased Outer.Item := Outer.construct;
   begin
      a_Line.line := interfaces.C.Strings.new_String ("a line");
      a_Code.code := [0 => 'E',  1 => '1',  others => nul];

      check (Either.Text.line (a_Line) = "a line",                             "a member of a union is read");
      check (Either.Text.code (a_Code) = "E1",                                 "and another of it");

      check (Outer.Text.name       (the_Outer)      = "outer",                 "a member of a structure with a part which has no name");
      check (Outer_part.Text.inner (the_Outer.part) = "inner",                 "and a member of that part, in the package of the part");

      interfaces.C.Strings.free (a_Line.line);
   end a_Union_and_a_Part_with_no_Name;


   a_Structure_which_is_packed :
   declare
      the_Packed : aliased Packed.Item := Packed.construct;
   begin
      check (Packed.Text.name      (the_Packed) = "packed",                    "a pointer which a packing displaces is read");
      check (Packed.Text.wide_name (the_Packed) = "wide packed",               "and one to wide characters");
      check (Packed.Text.code      (the_Packed) = "P1",                        "an array beside them");
      check (Packed.Text.wide      (the_Packed) = "wid",                       "an array of wide characters which is displaced, to its end");
      check (Packed.Text.units     (the_Packed) = "u",                         "and one of UTF-16, up to its nul");
      check (the_Packed.count = 7,                                             "and what follows them is where it was");
   end a_Structure_which_is_packed;


   Names_which_are_taken :
   declare
      the_Clashing : aliased Clashing.Item := Clashing.construct;
   begin
      check (Clashing.Text.KIND = "a constant",                                "a constant of the class is a constant of 'Text'");
      check (Clashing.Text.the_kind (the_Clashing) = "a member",               "a member whose name differs from it by its case alone is prefixed");
      check (Clashing.Text.the_text (the_Clashing) = "its text",               "and so is one of the name of the package of strings");
      check (Clashing.Text.the_swig (the_Clashing) = "of the name of a package",   "and one of the name of a package which a spec names by");
   end Names_which_are_taken;


   the_Strings_of_an_imported_Module :
   declare
      the_Person : aliased text_readers_base.Base_person.Item;
   begin
      check (text_readers_base.Text.base_title = "of the module which is imported",   "a variable of a module which is imported is read by that module's 'Text'");

      check (  text_readers_base.Base_person.Text.name (the_Person)
             = "of a class of the module which is imported",                   "and so is a member of a class of it");
      check (text_readers_base.Base_person.Text.label (the_Person) = "its label",   "and one which is a 'std::string'");

      text_readers_base.Base_person.destruct_0 (the_Person);
   end the_Strings_of_an_imported_Module;

   finish;
end Tester;
