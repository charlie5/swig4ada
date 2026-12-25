with
     changed_string_forms.Binding,
     changed_string_forms.Journal,
     changed_string_forms.Editor.Guards,
     changed_string_forms.Censor.Guards,
     changed_string_forms.Labelled.Guards,
     changed_string_forms.Sealed,

     Overriders,
     Absent,

     swig.std_Strings,
     interfaces.C,
     ada.Strings.fixed,
     ada.Strings.unbounded,
     ada.Strings.wide_unbounded,
     ada.Strings.wide_wide_unbounded,

     Checks;


procedure Tester
--
--  The forms of subprograms which change a string of C++ in its place ('-thicken'): one which the subprogram takes
--  by a pointer, or by a reference to what is no constant. The form takes an unbounded string of Ada, of mode 'in
--  out', and gives its caller what the function leaves. The string of C++ which a form makes is destructed when the
--  form is left, which the sanitizer holds, and the header counts the blocks which C++ allocates.
--
is
   use changed_string_forms,
       changed_string_forms.Binding,
       swig.std_Strings,
       interfaces.C,
       ada.Strings.unbounded,
       ada.Strings.wide_unbounded,
       ada.Strings.wide_wide_unbounded,
       Checks;

   Long : constant String := ada.Strings.fixed."*" (40, "abcdefghij");     -- More than a string of C++ holds within itself.

   function "+" (From : in String) return unbounded_String
                 renames to_unbounded_String;

   function "+" (From : in Wide_String) return unbounded_wide_String
                 renames to_unbounded_wide_String;

   Grin : constant Wide_Wide_Character := Wide_Wide_Character'Val (16#1F600#);     -- Which no 'Wide_String' holds.

   function is_True (the_Truth : in swig.bool) return Boolean
   is (swig.bool'Pos (the_Truth) /= 0);

begin
   procedures :
   declare
      Text  : unbounded_String := +"padded   ";
      Other : unbounded_String := +"other";
      Empty : unbounded_String;
   begin
      trimmed (Text);
      check (Text = "padded",                                           "a string which a procedure changes by a reference is an unbounded string, of mode 'in out'");

      shouted (Text);
      check (Text = "PADDED",                                           "and so is one which it changes by a pointer");

      filled (Text, 400, 'x');
      check (Text = ada.Strings.fixed."*" (400, "x"),                   "a string is given back which is longer than it was, and than a string holds within itself");

      filled (Text, 2, 'y');
      check (Text = "yy",                                               "and one which is shorter");

      emptied (Text);
      check (Length (Text) = 0,                                         "and one of no characters");

      shouted (Empty);
      check (Length (Empty) = 0,                                        "an unbounded string of no characters is given");

      Text := +"abcd";
      halved (Text);
      check (Text = "ab" & Character'Val (0) & "cd",                    "what is given back is whole, a nul among its characters too");

      Text := +("left" & Character'Val (200));
      left (Text);
      check (Text = "left" & Character'Val (200),                       "what the function does not change is as it was, with a byte above 127");

      Text := +"abc";
      extended (Text, "def");
      check (Text = "abcdef",                                           "a string which is changed, beside one which is read");

      extended (Text, Long);
      check (Length (Text) = 406,                                       "and a long one");

      Text := +"one";
      exchanged (Text, Other);
      check (Text = "other" and then Other = "one",                     "two strings are changed by one procedure");

      Text := +"all: ";
      gathered (Text, "first", "+second", "+third");
      check (Text = "all: first+second+third",                          "a string which is changed beside a string of C, one of C++ by value and one by a reference");
   end procedures;


   --  The subprogram itself is beside its form, and takes the pointer: for a string which C++ holds, or the first of
   --  several, or no string.
   --
   the_subprograms_themselves :
   declare
      the_Text  : aliased std_String := to_std_String (to_C ("thin   "));
      the_Guard :         Guard (the_Text'Access) with Unreferenced;
      the_More  : aliased std_String := to_std_String (to_C (" and more"));
      more_Guard :        Guard (the_More'Access) with Unreferenced;
   begin
      trimmed (the_Text'unchecked_Access);
      check (to_Ada (the_Text) = "thin",                                "the procedure itself takes the pointer to a string");

      extended (the_Text'unchecked_Access, the_More'unchecked_Access);
      check (to_Ada (the_Text) = "thin and more",                       "and each of two");

      check (counted (the_Text'unchecked_Access) = 13,                  "and so does the function itself");
      check (Length (the_Text) = 0,                                     "which changes the string of its caller");
   end the_subprograms_themselves;


   functions :
   declare
      Text : unbounded_String := +"abc";
      Rest : unbounded_String := +"one two three";
      Word : unbounded_String;
      Seen : unbounded_String;
   begin
      check (counted (Text) = 3,                                        "a function which changes a string returns a number");
      check (Length (Text) = 0,                                         "and its form gives the string back");

      while is_True (next_word (Rest, Word))
      loop
         append (Seen,  "<" & Word & ">");
      end loop;

      check (Seen = "<one><two><three>",                                "a function changes two strings, call after call");
      check (Length (Rest) = 0 and then Length (Word) = 0,              "and leaves each as C++ has it");

      Text := +"note";
      check (marked (Text) = "marked",                                  "a function which changes a string returns a string of C");
      check (Text = "note!",                                            "and the string is given back");

      check (unmarked (Text) = "",                                      "a null result is the empty string");
      check (Text = "note!?",                                           "and the string is given back then too");

      Text := +"old";
      check (replaced (Text, "new") = "old",                            "a function which changes a string returns a string of C++ by value");
      check (Text = "new",                                              "and the string is given back");

      Text := +Long;
      check (remembered (Text) = Long,                                  "a function which changes a string returns a reference to another");
      check (Text = "remembered",                                       "and the string is given back");

      Text := +"grow";
      check (grown (Text, "ing") = "growing",                           "a function returns a reference to the very string which it is given, whose text is copied while that lasts");
      check (Text = "growing",                                          "and the string is given back");

      Text := +Long;
      check (grown (Text, Long) = Long & Long,                          "a long one too");
      check (Text = Long & Long,                                        "which is given back");
   end functions;


   --  A result which the caller owns is freed by the form, once it has its text.
   --
   a_new_result :
   declare
      Before : constant int       := live_blocks;
      Text   : unbounded_String   := +Long;
   begin
      check (drafted (Text) = "draft: " & Long,                         "a function which changes a string returns a string which its caller owns");
      check (Text = "drafted",                                          "and the string is given back");
      check (live_blocks = Before,                                      "and the result is freed, with the string of C++");
   end a_new_result;


   the_other_names :
   declare
      Text : unbounded_String := +"ab";
   begin
      doubled (Text);
      check (Text = "abab",                                             "a reference to a typedef of the string");

      doubled_at (Text);
      check (Length (Text) = 8,                                         "a typedef of the pointer to it");

      doubled_by (Text);
      check (Length (Text) = 16,                                        "a typedef of the reference to it");

      Text := +"std";
      outermost (Text);
      check (Text = "::std",                                            "and the string named from the outermost scope");
   end the_other_names;


   wide_strings :
   declare
      Wide    : unbounded_wide_String      := +"wide   ";
      Wider   : unbounded_wide_wide_String := to_unbounded_wide_wide_String ("ab");
      Plain   : unbounded_String           := +"four";
      Pair    : constant Wide_String       := [Wide_Character'Val (16#D83D#), Wide_Character'Val (16#DE00#)];     -- The surrogates of a character beyond 16 bits.
      Failed  : Boolean;
      Count   : int := 0;
      Before  : constant int := live_blocks;
   begin
      wide_trimmed (Wide);
      check (Wide = "wide",                                             "a 'std::wstring' which is changed is an unbounded string of wide characters");

      Wide := +("x" & Pair);
      twice_16 (Wide);
      check (Wide = "x" & Pair & "x" & Pair,                            "and so is a 'std::u16string', with a pair of surrogates");

      twice_32 (Wider);
      check (Wider = Wide_Wide_String'("abab" & Grin),                  "a 'std::u32string' is one of wide wide characters, which holds a character beyond 16 bits");

      Wide := +"old";
      check (wide_replaced (Wide, "new") = "old",                       "a function which changes a wide string returns one by value");
      check (Wide = "new",                                              "and the string is given back");

      check (widened (Wide) = 3,                                        "a function which changes a wide string returns a number");
      check (Wide = "wide new",                                         "and the string is given back");

      check (is_True (both (Plain, Wide)),                              "a string and a wide string are changed by one function");
      check (Plain = "four+" and then Wide = "wide new+",               "and each is given back");

      --  A character which the unbounded string cannot hold: the form raises, and gives nothing back.
      --
      Wide := +"beyond";

      begin
         Count  := widened (Wide);
         Failed := False;
      exception
         when Constraint_Error =>
            Failed := True;
      end;

      check (Failed,                                                    "a 'wchar_t' beyond 16 bits in what the function leaves raises");
      check (Wide = "beyond" and then Count = 0,                        "and the string is as it was, with nothing returned");

      --  The strings are given back in their order, so one which is ahead of the one that raises has what the
      --  function left of it.
      --
      declare
         First : unbounded_String := +"1";
         Third : unbounded_String := +"3";
      begin
         begin
            paired (First, Wide, Third);
            Failed := False;
         exception
            when Constraint_Error =>
               Failed := True;
         end;

         check (Failed,                                                 "of three strings, one which cannot be given back raises");
         check (First = "first",                                        "the one ahead of it is given back");
         check (Wide = "beyond" and then Third = "3",                   "and it and the one after it are as they were");
      end;

      check (live_blocks = Before,                                      "and each string of C++ is destructed");
   end wide_strings;


   --  A reference to a new string, which the form frees once it has its text, of a function which changes what it
   --  is given.
   --
   a_new_string :
   declare
      Before : constant int          := live_blocks;
      Metal  : unbounded_wide_String := +"tin";
      Failed : Boolean;
   begin
      check (minted (Metal) = "minted of tin, which is longer than a string holds within itself",
                                                                        "a function which changes a string returns a reference to a new one");
      check (Metal = "spent",                                           "and the string is given back");
      check (live_blocks = Before,                                      "and the new string is freed");

      Metal := +"beyond";

      begin
         declare
            Coin : constant Wide_String := minted (Metal) with Unreferenced;
         begin
            Failed := False;
         end;
      exception
         when Constraint_Error =>
            Failed := True;
      end;

      check (Failed,                                                    "where what is left of the string cannot be given back, the form raises");
      check (Metal = "beyond",                                          "the string is as it was");
      check (live_blocks = Before,                                      "and the new string is freed once, and not again");
   end a_new_string;


   --  What has no such form. 'Absent' declares each form which the binding must not have: a call by the simple name
   --  is of that one, and would be ambiguous, so that this does not compile, where the binding had the form.
   --
   what_has_no_such_form :
   declare
      use Absent;

      the_Text    : aliased std_String := to_std_String (to_C ("abc"));
      the_Guard   :         Guard (the_Text'Access) with Unreferenced;

      the_Texts   : aliased std_string_Array (0 .. 1);     -- Each an empty string, and given its text below: GNAT 12 to 15 do not compile an aggregate of them.
      first_Guard :         Guard (the_Texts (0)'Access) with Unreferenced;
      next_Guard  :         Guard (the_Texts (1)'Access) with Unreferenced;

      Text        : unbounded_String := +"abc";
   begin
      assign (the_Texts (0), to_C ("ab"));
      assign (the_Texts (1), to_C ("cde"));

      check (size_at (Text) = Marker,                                   "a pointer to a constant string is no string which a form gives back");
      check (size_at (the_Text'unchecked_Access) = 3,                   "the function takes the pointer");
      check (size_at (null) = -1,                                       "which may be null");

      check (measured (Text, "by") = Marker,                            "nor is it beside a string of C");
      check (measured (the_Text'unchecked_Access, "by") = 5,            "where the form takes the pointer, and a 'String'");
      check (measured (null, "by") = 1,                                 "or no string");

      check (summed (Text) = Marker,                                    "an array of strings is none");
      check (summed (the_Texts (0)'unchecked_Access) = 5,               "and is given by the pointer to its first");

      check (taken (Text) = Marker,                                     "an rvalue reference is none");
      check (taken (the_Text'unchecked_Access) = 3,                     "and is given by the pointer to the string which the function takes for its own");

      shortened (Text, 1);
      check (Text = Mark,                                               "a view is none");
   end what_has_no_such_form;


   two_forms_alike :
   declare
      Text : unbounded_String := +"which";
   begin
      check (which (Text, "?") = 1,                                     "of two functions whose forms would be one declaration, the first has the form");
      check (Text = "which?",                                           "which gives the string back");
   end two_forms_alike;


   --  A constructor which takes such a string keeps its address, as these do: its form takes the pointer.
   --
   a_class :
   declare
      the_Log   : aliased std_String := to_std_String (to_C (""));
      log_Guard :         Guard (the_Log'Access) with Unreferenced;

      the_Journal : aliased Journal.Item := Journal.Forge.construct ("travels", the_Log'unchecked_Access);
      the_Other   : aliased Journal.Item := Journal.construct (the_Log'unchecked_Access);

      Text      : unbounded_String;
   begin
      Journal.note (the_Journal, "day one");
      Journal.note (the_Other,   "day two");
      check (to_Ada (the_Log) = "day one;day two;",                     "the form of a constructor takes the pointer to a string, which the object keeps");

      Journal.title_to (the_Journal, Text);
      check (Text = "travels",                                          "a member function changes a string");

      Journal.title_to (the_Other, Text);
      check (Text = "untitled",                                         "of another object");

      check (Journal.drained (the_Journal, Text) = 16,                  "a member function changes a string by a pointer, and returns a number");
      check (Text = "day one;day two;",                                 "and the string is given back");
      check (Length (the_Log) = 0,                                      "of what the object keeps");

      Text := +"voyages";
      check (Journal.retitled (the_Journal, Text) = "travels",          "a member function changes a string, and returns one by value");
      check (Text = "travels (was)",                                    "and the string is given back");

      Journal.title_to (the_Journal, Text);
      check (Text = "voyages",                                          "and the object has what it was given");

      Journal.stamped (Text);
      check (Text = "[voyages]",                                        "a function of the class with no object changes a string");

      Journal.destruct_0 (the_Other);
      Journal.destruct_0 (the_Journal);
   end a_class;


   a_class_with_virtual_functions :
   declare
      the_Editor   : aliased Editor.Item         := Editor.construct;
      editor_Guard :         Editor.Guards.Guard (the_Editor'Access) with Unreferenced;

      the_Censor   : aliased Censor.Item         := Censor.construct;
      censor_Guard :         Censor.Guards.Guard (the_Censor'Access) with Unreferenced;

      Mirror       : aliased Overriders.Reverser := (Editor.construct with null record);
      mirror_Guard :         Editor.Guards.Guard (Mirror'Access) with Unreferenced;

      Text         : unbounded_String := +"text";
   begin
      Editor.edit (the_Editor, Text);
      check (Text = "text (edited)",                                    "a virtual procedure changes a string");

      the_Editor.edit (Text);
      check (Text = "text (edited) (edited)",                           "in the prefixed form too");

      Text := +"x";
      check (Editor.revise (the_Editor'Access, Text, 3) = 4,            "a virtual function changes a string by a pointer");
      check (Text = "x+++",                                             "and the string is given back");

      check (Editor.sign (the_Editor'Access, Text) = "the editor",      "a virtual function changes a string, and returns one by value");
      check (Text = "x+++ -- signed",                                   "and the string is given back");

      Editor.edit (the_Censor, Text);
      check (Text = "(censored)",                                       "the form of a class reaches the function of a class which is derived from it");

      Text := +"abc";
      check (Editor.revise (the_Censor'Access, Text, 1) = 4,            "and what that class inherits");

      Editor.edit (Mirror, Text);
      check (Text = "+cba",                                             "a form reaches a procedure which a type of Ada overrides, and gives back what that leaves");

      edited_by (Mirror'unchecked_Access, Text);
      check (Text = "abc+",                                             "as C++ does");

      check (Editor.revise (Mirror'Access, Text, 2) = 16,               "and so a function");
      check (Text = "abc+abc+",                                         "whose string is given back");

      Text := +"ab";
      check (revised_by (Mirror'unchecked_Access, Text, 3) = 12,        "which C++ calls");
      check (Text = "ababab",                                           "a function takes an object, and changes a string");

      check (signed_by (the_Editor'unchecked_Access, Text) = "the editor",   "and returns one");
      check (Text = "ababab -- signed",                                 "with the string given back");
   end a_class_with_virtual_functions;


   --  A class which C++ alone makes has 'new_Item' in the place of a constructor, which keeps the address of what it
   --  is given as a constructor does: it has no form which takes an unbounded string either.
   --
   a_class_which_cpp_alone_makes :
   declare
      use Absent,
          changed_string_forms.Sealed;
      use type Sealed.Pointer;

      the_Text   : aliased  std_String := to_std_String (to_C ("text"));
      text_Guard :          Guard (the_Text'Access) with Unreferenced;

      Text       :          unbounded_String := +"text";
      the_Sealed : constant Sealed.Pointer   := new_Item (the_Text'unchecked_Access);
      No_Object  : constant Sealed.Pointer   := new_Item (Text);
   begin
      check (No_Object = null,                                          "what makes an object of a class which C++ alone makes has no form which takes an unbounded string");
      check (the_Sealed /= null,                                        "it takes the pointer");

      stamp (the_Sealed.all);
      check (to_Ada (the_Text) = "text (sealed)",                       "which the object keeps");

      Sealed.delete (the_Sealed);
   end a_class_which_cpp_alone_makes;


   --  The function by which the core sets a member that is a pointer keeps the pointer: it has no form which takes
   --  an unbounded string, whose string of C++ would be gone when the form returned.
   --
   a_member_which_is_a_pointer :
   declare
      use Absent,
          changed_string_forms.Labelled;

      the_Labelled   : aliased Labelled.Item := Labelled.construct;
      labelled_Guard :         Labelled.Guards.Guard (the_Labelled'Access) with Unreferenced;

      the_Label   : aliased std_String := to_std_String (to_C ("label"));
      label_Guard :         Guard (the_Label'Access) with Unreferenced;

      Text        : unbounded_String := +"text";
   begin
      check (label_of (the_Labelled'unchecked_Access) = "none",         "a member which is a pointer to a string is null at first");

      set_label (the_Labelled, Text);
      check (Text = Mark,                                               "the function which sets it has no form which takes an unbounded string");
      check (label_of (the_Labelled'unchecked_Access) = "none",         "so nothing is set by one");

      set_label (the_Labelled, the_Label'unchecked_Access);
      check (label_of (the_Labelled'unchecked_Access) = "label",        "it takes the pointer");

      shouted (the_Label'unchecked_Access);
      check (label_of (the_Labelled'unchecked_Access) = "LABEL",        "which the object keeps");
   end a_member_which_is_a_pointer;


   nothing_is_left :
   declare
      Before : constant int := live_blocks;
      Total  :          Natural := 0;
   begin
      for Each in 1 .. 100
      loop
         declare
            Text  : unbounded_String      := +Long;
            Other : unbounded_String      := +(Long & Long);
            Wide  : unbounded_wide_String := to_unbounded_wide_String (Wide_String'(1 .. 300 => 'w'));
         begin
            extended  (Text, Long);
            exchanged (Text, Other);

            Total := Total + Length (Text) + Length (Other);            -- 800 and 800.
            Total := Total + grown (Text, Long)'Length;                 -- 1200.
            Total := Total + replaced (Other, Long)'Length;             -- 800.
            Total := Total + Natural (counted (Other));                 -- 400.
            Total := Total + wide_replaced (Wide, "w")'Length;          -- 300.
            Total := Total + Natural (widened (Wide));                  -- 1.
         end;
      end loop;

      check (Total = 100 * (800 + 800 + 1200 + 800 + 400 + 300 + 1),   "a hundred calls of each kind of form, with long strings");
      check (live_blocks = Before,                                      "leave no string of C++ which is not destructed");
   end nothing_is_left;

   finish;
end Tester;
