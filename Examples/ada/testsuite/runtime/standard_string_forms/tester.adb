with
     standard_string_forms.Binding,
     standard_string_forms.Tag,
     standard_string_forms.Speaker.Guards,
     standard_string_forms.Shouter.Guards,

     Overriders,

     swig.std_Strings,
     interfaces.C,
     ada.Strings.fixed,
     ada.Strings.unbounded,

     Checks;


procedure Tester
--
--  The forms of subprograms which take and return a 'String' ('-thicken'), where the subprogram itself takes or
--  returns a string of C++: each is beside the subprogram, and has its name. A string which a form makes of a
--  'String' is destructed when the form is left, which the sanitizer holds: one which was left would be reported.
--
is
   use standard_string_forms,
       standard_string_forms.Binding,
       swig.std_Strings,
       interfaces.C,
       Checks;

   Long : constant String := ada.Strings.fixed."*" (40, "abcdefghij");     -- More than a string of C++ holds within itself.

begin
   functions :
   declare
      Greeting : constant String := greet ("world");
   begin
      check (Greeting = "hello world",                                  "a string is given by a reference to a constant, and one returned by value");
      check (Greeting'First = 1,                                        "a result begins at one");
      check (length_of ("abc") = 3,                                     "a string is given by value");
      check (greet (Long) = "hello " & Long,                            "a string which is too long to be held within the string itself");
      check (length_of (Long) = 400,                                    "and one by value");
      check (longer ("ab", "abc") = "abc",                              "a reference to a string is returned as its text");
      check (longer (Long & "x", Long) = Long & "x",                    "which may be one of the arguments, and is copied while they last");
      check (repeated ("ab", 3) = "ababab",                             "a string beside a number");
      check (repeated ("ab", 0)'Length = 0,                             "an empty string is returned");
      check (greet ("") = "hello ",                                     "and one given");
      check (joined ("left", "right") = "left+right",                   "one by value beside one by a reference");
      check (byte_at (Character'Val (200) & "", 0) = 200,               "a byte above 127");
      check (greet (Long (3 .. 5)) = "hello cde",                       "a slice is given");
      check (length_of ("ab" & Character'Val (0) & "cd") = 5,           "a nul among the characters of a string is one of them");
   end functions;


   --  A string which a function may change is an unbounded string in its form, which is given what the function
   --  leaves (the case 'changed_string_forms' has the whole of that). The function itself takes the pointer.
   --
   what_a_function_may_change :
   declare
      use ada.Strings.unbounded;

      the_Text   : aliased std_String := to_std_String (to_C ("abc"));
      the_Guard  :         Guard (the_Text'Access) with Unreferenced;
      the_More   : aliased std_String := to_std_String (to_C (Long));
      more_Guard :         Guard (the_More'Access) with Unreferenced;

      Changed    : unbounded_String := to_unbounded_String ("abc");
   begin
      append_to (Changed, "def");
      check (Changed = "abcdef",                                        "a string which the function changes is an unbounded string, beside a 'String'");

      append_to (Changed, Long);
      check (Length (Changed) = 406,                                    "and a long one");

      append_to (the_Text'unchecked_Access, the_More'unchecked_Access);
      check (Length (the_Text) = 403,                                   "the function itself takes each string by its pointer");
      check (size_at (the_Text'unchecked_Access) = 403,                 "a pointer to a constant string is a pointer");

      clear_it (the_Text'unchecked_Access);
      check (Length (the_Text) = 0,                                     "and so is a pointer to a string, to the function itself");

      clear_it (Changed);
      check (Length (Changed) = 0,                                      "whose form takes the unbounded string");
   end what_a_function_may_change;     -- The guard of the support package destructs each string here.


   a_string_which_the_library_holds :
   declare
      New_Title : constant String := "a title which is longer than a string holds within itself";
   begin
      check (title = "untitled",                                        "a reference which is no constant gives its text too");

      entitle (New_Title);
      check (title = New_Title,                                         "a procedure takes a string");
      check (to_Ada (title_at.all) = New_Title,                         "a pointer to a string is returned as it is");
      check (to_Ada (std_string_Pointer'(title).all) = New_Title,       "and the function itself returns the pointer still");

      entitle ("untitled");     -- So that the library holds nothing which was allocated.
   end a_string_which_the_library_holds;


   strings_of_both_languages :
   begin
      check (between ("left", "right", '-') = "left-right",             "a string of C beside one of C++");
      check (kept ("text") = "text",                                    "a string of C++ is given and one of C returned");
   end strings_of_both_languages;


   the_string_by_its_other_names :
   begin
      check (shout ("quiet") = "quiet!",                                "a string which a using declaration names");
      check (labelled ("part", 7) = "part 7",                           "a typedef of the string");
      check (measured ("abcd") = 4,                                     "a typedef of a reference to a constant string");
      check (outermost ("a") = "::a",                                   "the string named from the outermost scope");
   end the_string_by_its_other_names;


   functions_of_one_name :
   declare
      the_Text  : aliased std_String := to_std_String (to_C ("abc"));
      the_Guard :         Guard (the_Text'Access) with Unreferenced;
   begin
      check (which ("abc") = 1,                                         "of two functions whose forms would be one, the first has the form");
      check (which (the_Text'unchecked_Access) = 2,                     "and the later is called by the string itself");
      check (which ("abc", 4) = 7,                                      "a function of the name which takes more has a form of its own");
   end functions_of_one_name;


   a_class :
   declare
      the_Name   : aliased std_String := to_std_String (to_C ("first"));
      the_Guard  :         Guard (the_Name'Access) with Unreferenced;
      the_Tag    : aliased Tag.Item   := Tag.construct (the_Name'unchecked_Access);
      Second     : constant String    := "second, which is longer than the first";
   begin
      check (Tag.name (the_Tag) = "first",                              "a member function returns a string by value");
      check (Tag.name_kept (the_Tag) = "first",                         "and by a reference");

      Tag.rename (the_Tag, Second);
      check (Tag.name (the_Tag) = Second,                               "a member function takes a string");

      Tag.take (the_Tag, "third");
      check (Tag.name (the_Tag) = "third",                              "and one by value");

      check (Tag.kind = "tag",                                          "a function of the class with no object returns one");
      check (Tag.count_in ("banana", 'a') = 3,                          "and takes one");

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

      Words         : constant String := "some words, which are longer than a string holds within itself";
   begin
      check (Speaker.motto (the_Speaker'Access) = "plain",              "a virtual function returns a reference to a string");
      check (the_Speaker.motto = "plain",                               "in the prefixed form too");

      Speaker.hear (the_Speaker, Words);
      check (Speaker.heard (the_Speaker'Access) = Words,                "a virtual procedure takes a string, and a function which is not virtual returns one");
      check (Speaker.weigh (the_Speaker'Access, "four") = 4,            "a virtual function takes a string");
      check (Speaker.speak (the_Speaker'Access, "you") = "hello you",   "a virtual function returns a string by value");

      check (Speaker.motto (the_Shouter'Access) = "LOUD",               "the form of a class reaches the function of a class which is derived from it");
      check (Speaker.speak (the_Shouter'Access, "you") = "HELLO you!",  "where it returns a string by value too");
      check (Shouter.speak (the_Shouter'Access, "you") = "HELLO you!",  "which has a form in the package of that class");

      Speaker.hear (the_Shouter, "inherited");
      check (Speaker.heard (the_Shouter'Access) = "inherited",          "and what the class inherits");

      check (Speaker.motto (Hush'Access) = "hushed",                    "a form reaches a function which a type of Ada overrides");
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


   --  A reference to a new string, which the caller owns: the form frees the string once it has its text, where
   --  the interface says how. (The header counts each block which C++ allocates.)
   --
   new_strings :
   declare
      the_Metal   : aliased std_String := to_std_String (to_C (Long));
      metal_Guard :         Guard (the_Metal'Access) with Unreferenced;

      Before      : constant int := live_blocks;
      the_Coin    :          std_string_Pointer;
   begin
      check (minted (Long) = "minted of " & Long,                       "a reference to a new string is returned as its text");
      check (live_blocks = Before,                                      "and the string is freed once its text is had");

      the_Coin := coined (the_Metal'unchecked_Access);
      check (to_Ada (the_Coin.all) = "coined of " & Long,               "a function whose new string nothing says how to free has no form, and returns the pointer");
      uncoined (the_Coin);
      check (live_blocks = Before,                                      "which the caller frees as the library does");
   end new_strings;


   --  The header counts each block which C++ allocates. A form makes a string of C++ of each 'String' which it is
   --  given, and one for a result by value, each of which holds its characters in such a block where it is long.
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
                  + between (Long, Long, '-')'Length
                  + shout (Long)'Length
                  + Natural (length_of (Long))
                  + Natural (measured (Long));
      end loop;

      check (Total = 100 * (406 + 401 + 800 + 801 + 801 + 401 + 400 + 400),   "a hundred calls of each form, with long strings");
      check (live_blocks = Before,                                      "leave no string of C++ which is not destructed");
   end nothing_is_left;

   finish;
end Tester;
