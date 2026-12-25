with
     standard_wide_string_forms.Binding,
     standard_wide_string_forms.Tag,
     standard_wide_string_forms.wstring,
     standard_wide_string_forms.u16string,
     standard_wide_string_forms.Speaker.Guards,
     standard_wide_string_forms.Shouter.Guards,

     Overriders,

     swig.wide_Strings,
     interfaces.C,
     ada.Strings.wide_fixed,
     ada.Strings.wide_wide_fixed,
     ada.Strings.wide_unbounded,

     Checks;


procedure Tester
--
--  The forms of subprograms which take and return a 'Wide_String' or a 'Wide_Wide_String' ('-thicken'), where the
--  subprogram itself takes or returns a string of wide characters of C++: each is beside the subprogram, and has its
--  name. A string which a form makes is destructed when the form is left, which the count of the header holds.
--
is
   use standard_wide_string_forms,
       standard_wide_string_forms.Binding,
       interfaces.C,
       Checks;

   --  The guards which a program declares for a string of its own, as the bodies of the forms do for theirs.
   --
   package wstring_Guards is new swig.wide_Strings.Guards (wstring.Item, wstring.destruct);

   Long    : constant Wide_String      := ada.Strings.wide_fixed."*"      (40, "abcdefghij");     -- More than a string of C++ holds within itself.
   Long_32 : constant Wide_Wide_String := ada.Strings.wide_wide_fixed."*" (40, "abcdefghij");

   Euro    : constant Wide_Character      := Wide_Character'Val      (16#20AC#);
   Face    : constant Wide_Wide_Character := Wide_Wide_Character'Val (16#1F600#);

begin
   functions :
   declare
      Greeting : constant Wide_String := greet ("world");
   begin
      check (Greeting = "hello world",                                  "a string is given by a reference to a constant, and one returned by value");
      check (Greeting'First = 1,                                        "a result begins at one");
      check (length_of ("abc") = 3,                                     "a string is given by value");
      check (greet (Long) = "hello " & Long,                            "a string which is too long to be held within the string itself");
      check (length_of (Long) = 400,                                    "and one by value");
      check (longer ("ab", "abc") = Wide_String' ("abc"),               "a reference to a string is returned as its text");
      check (longer (Long & "x", Long) = Long & "x",                    "which may be one of the arguments, and is copied while they last");
      check (repeated ("ab", 3) = "ababab",                             "a string beside a number");
      check (repeated ("ab", 0)'Length = 0,                             "an empty string is returned");
      check (greet ("") = "hello ",                                     "and one given");
      check (joined ("left", "right") = "left+right",                   "one by value beside one by a reference");
      check (unit_at (Euro & "", 0) = 16#20AC#,                         "a character beyond those of a 'Character'");
      check (greet (Euro & "") = "hello " & Euro,                       "which is returned too");
      check (greet (Long (3 .. 5)) = "hello cde",                       "a slice is given");
      check (length_of ("ab" & Wide_Character'Val (0) & "cd") = 5,      "a nul among the characters of a string is one of them");
   end functions;


   --  A 'wchar_t' is of 32 bits, and a 'Wide_Character' of 16: a string with a character beyond them has no
   --  'Wide_String'. The string which the function returned is destructed all the same.
   --
   a_character_beyond_16_bits :
   declare
      Before : constant int := live_blocks;
      Raised :          Boolean := False;
   begin
      begin
         declare
            the_Text : constant Wide_String := beyond with Unreferenced;
         begin
            null;
         end;
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                    "a character which a 'Wide_String' cannot hold raises 'Constraint_Error'");
      check (live_blocks = Before,                                      "and the string which held it is destructed");
   end a_character_beyond_16_bits;


   --  A string which a function may change is an unbounded string in its form, which is given what the function
   --  leaves (the case 'changed_string_forms' has the whole of that). The function itself takes the pointer.
   --
   what_a_function_may_change :
   declare
      use ada.Strings.wide_unbounded;

      the_Characters : aliased wchar_array  := to_C (Wide_String' ("abc"));
      the_Text       : aliased wstring.Item := wstring.construct (the_Characters (the_Characters'First)'unchecked_Access);
      the_Guard      :         wstring_Guards.Guard (the_Text'Access) with Unreferenced;

      more_Characters : aliased wchar_array  := to_C (Long);
      the_More        : aliased wstring.Item := wstring.construct (more_Characters (more_Characters'First)'unchecked_Access);
      more_Guard      :         wstring_Guards.Guard (the_More'Access) with Unreferenced;

      Changed        : unbounded_wide_String := to_unbounded_wide_String ("abc");
   begin
      append_to (Changed, "def");
      check (Changed = Wide_String' ("abcdef"),                         "a string which the function changes is an unbounded string of wide characters, beside a 'Wide_String'");

      append_to (Changed, Long);
      check (Length (Changed) = 406,                                    "and a long one");

      append_to (the_Text'unchecked_Access, the_More'unchecked_Access);
      check (wstring.length (the_Text) = 403,                           "the function itself takes each string by its pointer");
      check (size_at (the_Text'unchecked_Access) = 403,                 "a pointer to a constant string is a pointer");

      clear_it (the_Text'unchecked_Access);
      check (wstring.length (the_Text) = 0,                             "and so is a pointer to a string, to the function itself");

      clear_it (Changed);
      check (Length (Changed) = 0,                                      "whose form takes the unbounded string");
   end what_a_function_may_change;     -- The guard of the support package destructs each string here.


   a_string_which_the_library_holds :
   declare
      New_Title : constant Wide_String := "a title which is longer than a string holds within itself";
   begin
      check (title = Wide_String' ("untitled"),                         "a reference which is no constant gives its text too");

      entitle (New_Title);
      check (title = New_Title,                                         "a procedure takes a string");
      check (wstring.c_str (title_at.all) = New_Title,                  "a pointer to a string is returned as it is");
      check (wstring.c_str (wstring.Pointer' (title).all) = New_Title,  "and the function itself returns the pointer still");

      entitle ("untitled");     -- So that the library holds nothing which was allocated.
   end a_string_which_the_library_holds;


   strings_of_UTF_16 :
   declare
      the_Face : constant Wide_String := face_16;
   begin
      check (greet_16 ("world") = "hello world",                        "a string of UTF-16 is given and returned");
      check (greet_16 (Long) = "hello " & Long,                         "and a long one");
      check (units_of (Long) = 400,                                     "one by value");
      check (longer_16 ("ab", Long) = Long,                             "a reference to one is returned as its text");
      check (unit_16_at (Euro & "", 0) = 16#20AC#,                      "a character beyond those of a 'Character'");
      check (         the_Face'Length = 2
             and then Wide_Character'Pos (the_Face (1)) = 16#D83D#
             and then Wide_Character'Pos (the_Face (2)) = 16#DE00#,     "a character beyond 16 bits is the two units of its pair");
      check (         units_of (the_Face) = 2
             and then unit_16_at (the_Face, 1) = 16#DE00#,              "which are given as they are");
      check (units_of ("ab" & Wide_Character'Val (0) & "cd") = 5,       "a nul among the units of a string is one of them");
      check (greet_16 ("a" & Wide_Character'Val (0) & "b")
             = "hello a" & Wide_Character'Val (0) & "b",                "and is returned among them");
   end strings_of_UTF_16;


   strings_of_UTF_32 :
   declare
      the_Face : constant Wide_Wide_String := face_32;
   begin
      check (greet_32 ("world") = "hello world",                        "a string of UTF-32 is given and returned, as a 'Wide_Wide_String'");
      check (greet_32 (Long_32) = "hello " & Long_32,                   "and a long one");
      check (points_of (Long_32) = 400,                                 "one by value");
      check (longer_32 ("ab", Long_32) = Long_32,                       "a reference to one is returned as its text");
      check (the_Face'Length = 1 and then the_Face (1) = Face,          "a character beyond 16 bits is one character of it");
      check (point_at (Face & "", 0) = 16#1F600#,                       "and is given as one");
      check (greet_32 (Face & "") = "hello " & Face,                    "and returned");
      check (points_of ("ab" & Wide_Wide_Character'Val (0) & "cd") = 5, "a nul among the characters of a string is one of them");
      check (greet_32 ("a" & Wide_Wide_Character'Val (0) & "b")
             = "hello a" & Wide_Wide_Character'Val (0) & "b",           "and is returned among them");
   end strings_of_UTF_32;


   strings_of_each_kind :
   begin
      check (measured ("a", "bb", "ccc", "dddd", "eeeee", "ffffff") = 654321,
                                                                        "strings of C and of C++, of each kind of character, in one function");
      check (between ("left", "right", to_C (Wide_Character' ('-'))) = "left-right",
                                                                        "a string of C beside one of C++");
      check (kept ("text") = Wide_String' ("text"),                     "a string of C++ is given and one of C returned");
   end strings_of_each_kind;


   the_string_by_its_other_names :
   begin
      check (shout ("quiet") = "quiet!",                                "a string which a using declaration names");
      check (labelled ("part", 7) = "part 7",                           "a typedef of the string");
      check (counted ("abcd") = 4,                                      "a typedef of a reference to a constant string");
      check (outermost ("a") = "::a",                                   "the string named from the outermost scope");
   end the_string_by_its_other_names;


   --  A literal does not say which string it is, so each call names the type.
   --
   functions_of_one_name :
   declare
      the_Characters : aliased char16_array   := to_C (Wide_String' ("abc"));
      the_Text       : aliased u16string.Item := u16string.construct (the_Characters (the_Characters'First)'unchecked_Access);
   begin
      check (which (String' ("abc")) = 1,                               "of functions of one name, that of a 'String' has its form");
      check (which (Wide_String' ("abc")) = 2,                          "and so has that of a 'Wide_String'");
      check (which (Wide_Wide_String' ("abc")) = 3,                     "and that of a 'Wide_Wide_String'");
      check (which (the_Text'unchecked_Access) = 4,                     "the later of two whose forms would be one is called by the string itself");
      check (which (Wide_String' ("abc"), 4) = 9,                       "a function of the name which takes more has a form of its own");

      u16string.destruct (the_Text);
   end functions_of_one_name;


   a_class :
   declare
      the_Characters : aliased wchar_array  := to_C (Wide_String' ("first"));
      the_Name       : aliased wstring.Item := wstring.construct (the_Characters (the_Characters'First)'unchecked_Access);
      the_Guard      :         wstring_Guards.Guard (the_Name'Access) with Unreferenced;
      the_Tag        : aliased Tag.Item     := Tag.construct (the_Name'unchecked_Access);
      Second         : constant Wide_String := "second, which is longer than the first";
   begin
      check (Tag.name (the_Tag) = "first",                              "a member function returns a string by value");
      check (Tag.name_kept (the_Tag) = Wide_String' ("first"),          "and by a reference");

      Tag.rename (the_Tag, Second);
      check (Tag.name (the_Tag) = Second,                               "a member function takes a string");

      Tag.take (the_Tag, "third");
      check (Tag.name (the_Tag) = "third",                              "and one by value");

      check (Tag.kind = "tag",                                          "a function of the class with no object returns one");
      check (Tag.count_in ("banana", to_C (Wide_Character' ('a'))) = 3, "and takes one");

      Tag.destruct_0 (the_Tag);
   end a_class;


   a_class_with_virtual_functions :
   declare
      the_Speaker   : aliased Speaker.Item        := Speaker.construct;
      speaker_Guard :         Speaker.Guards.Guard (the_Speaker'Access) with Unreferenced;

      the_Shouter   : aliased Shouter.Item        := Shouter.construct;
      shouter_Guard :         Shouter.Guards.Guard (the_Shouter'Access) with Unreferenced;

      Hush          : aliased Overriders.Whisperer := (Speaker.construct with null record);
      hush_Guard    :         Speaker.Guards.Guard (Hush'Access) with Unreferenced;

      Words         : constant Wide_String := "some words, which are longer than a string holds within itself";
   begin
      check (Speaker.motto (the_Speaker'Access) = Wide_String' ("plain"),   "a virtual function returns a reference to a string");
      check (the_Speaker.motto = Wide_String' ("plain"),                "in the prefixed form too");

      Speaker.hear (the_Speaker, Words);
      check (Speaker.heard (the_Speaker'Access) = Words,                "a virtual procedure takes a string, and a function which is not virtual returns one");
      check (Speaker.weigh (the_Speaker'Access, "four") = 4,            "a virtual function takes a string");
      check (Speaker.speak (the_Speaker'Access, "you") = "hello you",   "a virtual function returns a string by value");

      check (Speaker.motto (the_Shouter'Access) = Wide_String' ("LOUD"),    "the form of a class reaches the function of a class which is derived from it");
      check (Speaker.speak (the_Shouter'Access, "you") = "HELLO you!",  "where it returns a string by value too");

      Speaker.hear (the_Shouter, "inherited");
      check (Speaker.heard (the_Shouter'Access) = "inherited",          "and what the class inherits");

      check (Speaker.motto (Hush'Access) = Wide_String' ("hushed"),     "a form reaches a function which a type of Ada overrides");
      check (motto_of (Hush'unchecked_Access) = "hushed",               "as C++ does");

      Speaker.hear (Hush, "Mixed Case");
      check (Overriders.last_Heard = "mixed case",                      "a procedure which a type of Ada overrides is given the string");

      tell (Hush'unchecked_Access, "Told By C++");
      check (Overriders.last_Heard = "told by c++",                     "by C++ too");

      check (Speaker.weigh (Hush'Access, "four") = 2,                   "and so is a function");
      check (weighed (Hush'unchecked_Access, "sixsix") = 3,             "which C++ calls");
      check (Speaker.speak (Hush'Access, "you") = "hello you",          "what the type does not override is that of the class");

      check (spoken (the_Shouter'unchecked_Access, "all") = "HELLO all!",   "a function takes an object and a string");
   end a_class_with_virtual_functions;


   --  A reference to a new string, which the caller owns: the form frees the string once it has its text, or has
   --  failed to read it, where the interface says how. (The header counts each block which C++ allocates.)
   --
   new_strings :
   declare
      the_Characters : aliased wchar_array  := to_C (Long);
      the_Metal      : aliased wstring.Item := wstring.construct (the_Characters (the_Characters'First)'unchecked_Access);
      metal_Guard    :         wstring_Guards.Guard (the_Metal'Access) with Unreferenced;

      Before         : constant int := live_blocks;
      the_Coin       :          wstring.Pointer;
      Raised         :          Boolean := False;
   begin
      check (minted (Long) = "minted of " & Long,                       "a reference to a new string is returned as its text");
      check (live_blocks = Before,                                      "and the string is freed once its text is had");

      begin
         declare
            the_Text : constant Wide_String := minted_beyond with Unreferenced;
         begin
            null;
         end;
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                    "a new string with a character which a 'Wide_String' cannot hold raises");
      check (live_blocks = Before,                                      "and is freed all the same");

      the_Coin := coined (the_Metal'unchecked_Access);
      check (wstring.c_str (the_Coin.all) = "coined of " & Long,        "a function whose new string nothing says how to free has no form, and returns the pointer");
      uncoined (the_Coin);
      check (live_blocks = Before,                                      "which the caller frees as the library does");
   end new_strings;


   --  The header counts each block which C++ allocates. A form makes a string of C++ of each string of Ada which it
   --  is given, and one for a result by value, each of which holds its characters in such a block where it is long.
   --
   nothing_is_left :
   declare
      Before : constant int := live_blocks;
      Total  :          Natural := 0;
   begin
      for Each in 1 .. 100
      loop
         Total :=   Total
                  + greet (Long)'Length
                  + longer (Long, Long & "x")'Length
                  + repeated (Long, 2)'Length
                  + joined (Long, Long)'Length
                  + between (Long, Long, to_C (Wide_Character' ('-')))'Length
                  + shout (Long)'Length
                  + greet_16 (Long)'Length
                  + greet_32 (Long_32)'Length
                  + Natural (length_of (Long))
                  + Natural (counted (Long));
      end loop;

      check (Total = 100 * (406 + 401 + 800 + 801 + 801 + 401 + 406 + 406 + 400 + 400),   "a hundred calls of each form, with long strings");
      check (live_blocks = Before,                                      "leave no string of C++ which is not destructed");
   end nothing_is_left;

   finish;
end Tester;
