with
     string_view_forms.Binding,
     string_view_forms.Tag,
     string_view_forms.string_view,
     string_view_forms.Speaker.Guards,
     string_view_forms.Shouter.Guards,

     Overriders,

     swig.string_Views,
     interfaces.C.Strings,
     ada.Strings.fixed,
     ada.Characters.latin_1,

     Checks;


procedure Tester
--
--  The forms of subprograms which take and return a 'String' ('-thicken'), where the subprogram itself takes or
--  returns the view of a string of C++: each is beside the subprogram, and has its name. A view is a pointer to its
--  characters and their number, so a form gives and reads as many characters as are counted, a nul among them too.
--
is
   use string_view_forms,
       string_view_forms.Binding,
       interfaces.C,
       Checks;

   package C_Strings renames interfaces.C.Strings;

   Long : constant String    := ada.Strings.fixed."*" (40, "abcdefghij");
   Nul  : constant Character := ada.Characters.latin_1.NUL;
   No   : constant swig.bool := swig.bool'Val (0);

begin
   views_which_are_given :
   begin
      check (length_of ("hello") = 5,                                   "a view is given by value");
      check (length_at ("hello") = 5,                                   "and by a reference to a constant");
      check (length_of ("") = 0,                                        "an empty string is given");
      check (is_empty ("") /= No,                                       "whose view is empty");
      check (has_its_place ("") /= No,                                  "and points to a place all the same");
      check (length_of (Long) = 400,                                    "a long string");
      check (length_of (Long (3 .. 5)) = 3,                             "a slice is given");
      check (length_of ("ab" & Nul & "cd") = 5,                         "a nul is one of the characters of a view");
      check (nuls_in ("ab" & Nul & "cd" & Nul) = 2,                     "wherever it is among them");
      check (sum_of (Character'Val (200) & Character'Val (250)) = 450,  "bytes above 127 are given as they are");
   end views_which_are_given;


   views_which_are_returned :
   declare
      First : constant String := first_word ("alpha beta");
   begin
      check (First = "alpha",                                           "a view is returned by value, of a part of what was given, and is read while that lasts");
      check (First'First = 1,                                           "a result begins at one");
      check (first_word ("") = "",                                      "an empty view is returned");
      check (first_word (Long & " x") = Long,                           "a long one");
      check (tail_of ("alpha beta", 6) = "beta",                        "a view of what was given by a reference");
      check (motto = "festina lente",                                   "a view of characters which the library holds");
      check (nothing = "",                                              "the view of no characters, whose pointer is null, is the empty string");
      check (with_a_nul = "ab" & Nul & "cd",                            "a view with a nul among its characters is returned whole");
      check (unterminated = "abc",                                      "as many characters as the view counts are read, where no nul ends them");
      check (above_127 = Character'Val (16#E9#) & "t" & Character'Val (16#E9#),   "bytes above 127 are returned as they are");
      check (title = "untitled",                                        "a reference to a view is returned as its text");
      check (fixed = "fixed text",                                      "which may be a part of longer characters");
   end views_which_are_returned;


   --  What a function may change, or keep the address of, is a pointer in its form too. The function of a view
   --  which returns the pointer to its characters has a form which returns as many of them as the view counts.
   --
   what_stays_a_pointer :
   declare
      the_Title : constant string_view.Pointer := title_at;
   begin
      check (size_at (the_Title) = 8,                                   "a pointer to a view stays a pointer");

      shorten (the_Title, 2);
      check (title = "untitl",                                          "and so does a reference to a view which is no constant");
      check (string_view.data (the_Title.all) = "untitl",               "the characters of a view are read as a 'String', as many as it counts");
      check (String' (C_Strings.Value (string_view.data (the_Title.all))) = "untitled",   "where the pointer to them is to more");
      check (size_at (null) = -1,                                       "a null pointer is given");
   end what_stays_a_pointer;


   a_view_of_the_program :
   declare
      the_Characters : aliased  char_array       := to_C ("abcdef");
      the_View       : constant string_view.Item := string_view.construct (C_Strings.to_chars_ptr (the_Characters'unchecked_Access),  4);
      Raised         :          Boolean          := False;
   begin
      check (string_view.data (the_View) = "abcd",                      "a view which a program makes is read by the function of its class");
      check (length_of (the_View) = 4,                                  "and is given to the function itself");
      check (first_word (the_View).impl_M_len = 4,                      "which returns a view");
      check (swig.string_Views.to_Ada (string_view.data (the_View), string_view.size (the_View)) = "abcd",   "the support package reads the characters of a view");
      check (swig.string_Views.to_Ada (string_view.data (the_View), 0) = "",   "none of them");
      check (swig.string_Views.to_Ada (C_Strings.null_Ptr, 0) = "",     "and none of a null pointer");

      begin
         declare
            the_Text : constant String := swig.string_Views.to_Ada (C_Strings.null_Ptr, 3) with Unreferenced;
         begin
            null;
         end;
      exception
         when C_Strings.Dereference_Error =>
            Raised := True;
      end;

      check (Raised,                                                    "and raises for characters of a null pointer");
   end a_view_of_the_program;


   --  The view which a form gives a function lasts for the call alone: a function which keeps a copy of what it is
   --  shown may be called by it.
   --
   what_is_copied :
   begin
      keep ("kept by a copy");
      check (kept_length = 14,                                          "a procedure takes a view");
      check (the_kept = "kept by a copy",                               "and what it copied lasts");
      forget;
   end what_is_copied;


   beside_other_strings :
   begin
      check (joined ("a", "b", "c") = "a+b+c",                          "a view beside a string of C++ and one of C");
      check (measured ("a", "bb", "ccc", "dddd") = 4321,                "views by value and by a reference beside them");
      check (as_string ("of a view") = "of a view",                     "a string of C++ which is made of a view");
      check (as_string ("not" & Nul & "cut") = "not" & Nul & "cut",     "which is read whole, a nul among its characters too");
      check (as_view ("of a string") = "of a string",                   "a view of a string of C++ which the form made is read while that lasts");
      check (as_view (Long) = Long,                                     "a long one too");
   end beside_other_strings;


   other_names :
   begin
      check (labelled ("label") = "lab",                                "a typedef of the view is given and returned");
      check (counted ("four") = 4,                                      "a typedef of a reference to one is given");
      check (outermost ("outermost") = "outermost",                     "the view named from the outermost scope");
      check (the_label = "label",                                       "a reference to a typedef of the view is returned as its text");
   end other_names;


   --  A string of C, a view and a string of C++ are each a 'String': of functions of one name which take one, the
   --  first has the form.
   --
   functions_of_one_name :
   declare
      the_Characters : aliased  char_array       := to_C ("abc");
      the_View       : constant string_view.Item := string_view.construct (C_Strings.to_chars_ptr (the_Characters'unchecked_Access),  3);
   begin
      check (which ("abc") = 1,                                         "of functions of one name which take a string, the first has the form");
      check (which (the_View) = 2,                                      "that which takes a view is called with one");
      check (which (7) = 4,                                             "and that which takes a number is as it was");
   end functions_of_one_name;


   a_class :
   declare
      the_Characters : aliased  char_array       := to_C ("first");
      the_Name       : constant string_view.Item := string_view.construct (C_Strings.to_chars_ptr (the_Characters'unchecked_Access),  5);
      the_Tag        : aliased  Tag.Item         := Tag.construct (the_Name);
      Second         : constant String           := "second, which is longer than a string holds within itself";
   begin
      check (Tag.name (the_Tag) = "first",                              "a member function returns a view by value");

      Tag.rename (the_Tag, Second);
      check (Tag.name (the_Tag) = Second,                               "a member function takes a view");
      check (Tag.is_named (the_Tag, Second) /= No,                      "and one by a reference");
      check (Tag.is_named (the_Tag, "first") = No,                      "which it compares");
      check (Tag.kind = "tag",                                          "a function of the class with no object returns one");

      Tag.destruct_0 (the_Tag);
   end a_class;


   a_class_with_virtual_functions :
   declare
      the_Speaker   : aliased Speaker.Item         := Speaker.construct;
      speaker_Guard :         Speaker.Guards.Guard (the_Speaker'Access) with Unreferenced;

      the_Shouter   : aliased Shouter.Item         := Shouter.construct;
      shouter_Guard :         Shouter.Guards.Guard (the_Shouter'Access) with Unreferenced;

      Hush          : aliased Overriders.Whisperer := (Speaker.construct with null record);
      hush_Guard    :         Speaker.Guards.Guard (Hush'Access) with Unreferenced;
   begin
      check (Speaker.motto (the_Speaker'Access) = "speak",              "a virtual function returns a reference to a view");
      check (the_Speaker.motto = String' ("speak"),                     "in the prefixed form too");
      check (Speaker.weigh (the_Speaker'Access, "four") = 4,            "a virtual function takes a view by a reference");
      check (Speaker.heard (the_Speaker'Access, "four") = 4,            "a function which is not virtual takes one by value");
      check (Speaker.spoken (the_Speaker'Access) = "speak",             "and returns one");

      check (Speaker.motto (the_Shouter'Access) = "SHOUT",              "the form of a class reaches the function of a class which is derived from it");
      check (Speaker.weigh (the_Shouter'Access, "four") = 8,            "where it takes a view too");
      check (Speaker.spoken (the_Shouter'Access) = "SHOUT",             "and what the class inherits");

      check (Speaker.motto (Hush'Access) = "hushed",                    "a form reaches a function which a type of Ada overrides");
      check (motto_of (Hush'unchecked_Access) = "hushed",               "as C++ does");
      check (Speaker.weigh (Hush'Access, "sixsix") = 3,                 "one which takes a view is given it");
      check (Overriders.last_Weighed = "sixsix",                        "whose characters it reads");
      check (weighed (Hush'unchecked_Access, "by c++!!") = 4,           "by C++ too");
      check (Overriders.last_Weighed = "by c++!!",                      "with the characters");
      check (Speaker.heard (Hush'Access, "ab" & Nul & "cd") = 2,        "and through a function of the class which takes one by value");
      check (Overriders.last_Weighed = "ab" & Nul & "cd",               "with a nul among them");
   end a_class_with_virtual_functions;


   --  A reference to a new view, which the caller owns: the form frees the view once it has its text, where the
   --  interface says how. (The header counts each block which C++ allocates.)
   --
   new_views :
   declare
      Before         : constant int := live_blocks;
      the_Characters : aliased  char_array       := to_C ("silver");
      the_Metal      : constant string_view.Item := string_view.construct (C_Strings.to_chars_ptr (the_Characters'unchecked_Access),  6);
   begin
      check (minted ("gold") = "gold",                                  "a reference to a new view is returned as its text");
      check (live_blocks = Before,                                      "and the view is freed by the form");

      declare
         the_Coin : constant string_view.Pointer := minted (the_Metal);
      begin
         check (live_blocks = Before + 1,                               "the function itself gives the view, which its caller frees");
         check (string_view.data (the_Coin.all) = "silver",             "and reads");
         free_minted (the_Coin);
         check (live_blocks = Before,                                   "by the procedure of the function");
      end;

      declare
         the_Coin : constant string_view.Pointer := coined (the_Metal);     -- It has no other form: nothing says how its view is freed.
      begin
         check (string_view.data (the_Coin.all) = "silver",             "a function whose new view nothing frees returns the pointer alone");
         uncoined (the_Coin);
         check (live_blocks = Before,                                   "which the program frees as the library has it");
      end;
   end new_views;


   --  The copy of the characters which a form makes is an object of its own, and its view holds nothing: a form
   --  allocates nothing of C++, but for a string of C++ which it is given or returns too.
   --
   nothing_is_left :
   declare
      Before : constant int := live_blocks;
      Total  :          Natural := 0;
   begin
      for Each in 1 .. 100
      loop
         Total :=   Total
                  + Natural (length_of (Long))
                  + Natural (length_at (Long))
                  + first_word (Long)'Length
                  + tail_of (Long, 100)'Length
                  + joined (Long, Long, "x")'Length
                  + as_string (Long)'Length
                  + as_view (Long)'Length
                  + labelled (Long)'Length
                  + minted (Long)'Length;
      end loop;

      check (Total = 100 * (400 + 400 + 400 + 300 + 803 + 400 + 400 + 3 + 400),   "a hundred calls of each form, with long strings");
      check (live_blocks = Before,                                      "leave nothing of C++");
   end nothing_is_left;

   finish;
end Tester;
