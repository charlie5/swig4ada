with
     whole_string_forms.Binding,
     whole_string_forms.Named,
     whole_string_forms.Pupil,
     whole_string_forms.Sealed,
     whole_string_forms.Titled,
     whole_string_forms.wstring,
     whole_string_forms.u16string,

     swig.std_Strings,
     swig.wide_Strings,
     swig.Pointers,
     interfaces.C,
     ada.Characters.latin_1,
     ada.Strings.fixed,
     ada.Strings.unbounded,
     ada.Strings.wide_unbounded,
     ada.Strings.wide_wide_unbounded,

     Checks;


procedure Tester
--
--  Strings of C++ with a nul among their characters ('-thicken'). A string of C++ is its characters and their number,
--  and need end at no nul: a form gives a function every character of a string of Ada, and gives its caller every
--  character of what the function returns or leaves, and a variable and a member are read and set so too. What C++
--  has of a string is shown by a function of the header, a nul as a dot.
--
--  The string of UTF-16 of this module has nothing which is given a count, as its interface ignores each: it is made,
--  read and set up to a nul, as every string of C++ was until 2026-12-26.
--
is
   use whole_string_forms,
       whole_string_forms.Binding,
       swig.std_Strings,
       interfaces.C,
       ada.Strings.unbounded,
       ada.Strings.wide_unbounded,
       ada.Strings.wide_wide_unbounded,
       Checks;

   package wstring_Guards is new swig.wide_Strings.Guards (wstring.Item, wstring.destruct);

   Zero    :          Character           renames ada.Characters.latin_1.NUL;     -- The nul of Ada: 'nul' is that of 'interfaces.C'.
   Zero_16 : constant Wide_Character      :=      Wide_Character'Val (0);
   Zero_32 : constant Wide_Wide_Character :=      Wide_Wide_Character'Val (0);

   Long : constant String := ada.Strings.fixed."*" (40, "abcde" & Zero & "fghi");     -- More than a string of C++ holds within itself, a nul in each ten.

   function "+" (From : in String) return unbounded_String
                 renames to_unbounded_String;

   function "+" (From : in Wide_String) return unbounded_wide_String
                 renames to_unbounded_wide_String;

   function "+" (From : in Wide_Wide_String) return unbounded_wide_wide_String
                 renames to_unbounded_wide_wide_String;


   function turned (the_Text : in String) return String
   is
   begin
      return Result : String (the_Text'Range)
      do
         for Each in the_Text'Range
         loop
            Result (Each) := the_Text (the_Text'Last - (Each - the_Text'First));
         end loop;
      end return;
   end turned;

   Before : constant int := live_blocks;

begin
   strings_which_are_given :
   begin
      check (seen ("ab" & Zero & "cd") = "ab.cd",                       "a string which is given by value has every character, a nul among them");
      check (seen_by ("ab" & Zero & "cd") = "ab.cd",                    "and one which is given by a reference to a constant");
      check (length_of ("ab" & Zero & "cd") = 5,                        "as many characters as the string of Ada has");
      check (seen (Zero & "") = ".",                                    "a nul alone is a string of one character");
      check (seen (Zero & "begun") = ".begun",                          "a nul may begin a string");
      check (seen ("ended" & Zero & Zero) = "ended..",                  "and nuls may end it");
      check (seen ("") = "" and then length_of ("") = 0,                "the string of no characters is given as none");
      check (length_of (Long) = 400,                                    "a long string with nuls among its characters is given whole");
      check (seen (Long (5 .. 7)) = "e.f",                              "and a slice of it");
      check (seen_both ("a" & Zero, Zero & "b") = "a.+.b",              "two strings of one function");
      check (live_blocks = Before,                                      "the strings which the forms made are destructed");
   end strings_which_are_given;


   strings_which_are_returned :
   declare
      Every : constant String := bytes (256);
   begin
      check (Every'Length = 256,                                        "a string of every byte is returned whole, though the first is a nul");
      check ((for all Each in Every'Range
                => Character'Pos (Every (Each)) = Each - Every'First),  "each byte as it is");
      check (echoed (Every) = Every,                                    "and is given and returned as it was");
      check (echoed (Long) = Long,                                      "a long string too");
      check (nul_alone = Zero & "",                                     "a string of a nul alone is returned as one character");
      check (begun = Zero & "begun",                                    "one which begins with a nul");
      check (ended = "ended" & Zero & Zero,                             "and one which ends in two");
      check (bytes (0) = "",                                            "a string of no characters is the empty string");
      check (String' (kept) = "kept" & Zero & "whole",                  "a reference to a string is read whole");
      check (String' (minted (3)) = [1 .. 3 => Zero],                   "and so is a reference to a new string, which the form frees");
      check (String' (minted (300))'Length = 300,                       "a long one of nuls alone");
      check (String' (minted (0)) = "",                                 "and one of no characters");
      check (live_blocks = Before,                                      "nothing which the forms made is left");
   end strings_which_are_returned;


   strings_which_are_changed :
   declare
      Changed : unbounded_String := +("ab" & Zero & "cd");
      Other   : unbounded_String := +Long;
   begin
      reversed (Changed);
      check (Changed = "dc" & Zero & "ba",                              "a string which a function changes is given whole, and what it leaves is given back whole");

      padded (Changed, 3);
      check (Changed = "dc" & Zero & "ba" & Zero & Zero & Zero,         "nuls which the function adds at its end are given back");

      check (         stripped (Changed) = 4
             and then Changed = "dcba",                                 "and a function which takes them away returns its number beside the string");

      reversed (Other);
      check (Other = turned (Long),                                     "a long string with nuls among its characters is changed");

      Changed := +(Zero & "");
      reversed (Changed);
      check (Changed = Zero & "",                                       "and a nul alone is given back as one character");
      check (live_blocks = Before,                                      "nothing which the forms made is left");
   end strings_which_are_changed;


   strings_of_wide_characters :
   declare
      Changed : unbounded_wide_String := +("ab" & Zero_16 & "cd");
      Raised  : Boolean               := False;
   begin
      check (wide_seen ("ab" & Zero_16 & "cd") = "ab.cd",               "a string of 'wchar_t' which is given by value has every character, a nul among them");
      check (wide_seen_by ("ab" & Zero_16 & "cd") = "ab.cd",            "and one which is given by a reference to a constant");
      check (wide_seen (Zero_16 & "") = ".",                            "a nul alone is a string of one character");
      check (wide_seen ("") = "",                                       "and the string of no characters is given as none");
      check (wide_echoed ("ab" & Zero_16 & "cd")
             = "ab" & Zero_16 & "cd",                                   "one which is returned by value is read whole");
      check (wide_made = "wi" & Zero_16 & "de",                         "as C++ made it");
      check (Wide_String' (wide_kept) = "k" & Zero_16 & "w",            "a reference to one is read whole");
      check (Wide_String' (wide_minted (3)) = [1 .. 3 => Zero_16],      "and so is a reference to a new one, which the form frees");
      check (Wide_String' (wide_minted (300))'Length = 300,             "a long one of nuls alone");

      wide_reversed (Changed);
      check (Changed = "dc" & Zero_16 & "ba",                           "one which a function changes is given whole, and given back whole");

      --  A character beyond 16 bits which follows a nul was never read until a string was read by its count.
      --
      begin
         declare
            the_Face : constant Wide_String := wide_face with Unreferenced;
         begin
            null;
         end;
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                    "a character after a nul which a 'Wide_String' cannot hold raises 'Constraint_Error'");
      check (live_blocks = Before,                                      "and nothing which the forms made is left");
   end strings_of_wide_characters;


   strings_of_UTF_32 :
   declare
      Changed : unbounded_wide_wide_String := +("ab" & Zero_32 & "cd");
   begin
      check (seen_32 ("th" & Zero_32 & "ree") = "th.ree",               "a string of UTF-32 is given whole");
      check (echoed_32 ("th" & Zero_32 & "ree")
             = "th" & Zero_32 & "ree",                                  "and returned whole");
      check (made_32 = "th" & Zero_32 & "ree",                          "as C++ made it");

      reversed_32 (Changed);
      check (Changed = "dc" & Zero_32 & "ba",                           "one which a function changes is given whole, and given back whole");
   end strings_of_UTF_32;


   --  The class of the string of UTF-16 has, in this module, no constructor which takes a count, no function which
   --  returns one and no function which assigns as many characters.
   --
   a_class_with_nothing_counted :
   declare
      Changed : unbounded_wide_String := +("ab" & Zero_16 & "cd");
   begin
      check (seen_16 ("si" & Zero_16 & "xteen") = "si",                 "a string whose class has no constructor which takes a count is made up to a nul");
      check (made_16 = "si",                                            "and is read up to one, where its class has no function which returns the count");

      reversed_16 (Changed);
      check (Changed = "ba",                                            "one which a function changes is given and given back so");

      check (Binding.Text.label_16 = "si",                              "a variable of it is read up to a nul");

      Binding.Text.set_label_16 ("ab" & Zero_16 & "cd");
      check (label_16_now = "ab",                                       "and set up to one");
   end a_class_with_nothing_counted;


   variables :
   begin
      check (whole_string_forms.Text.label = "la" & Zero & "bel",       "a variable which is a string of C++ is read whole");

      whole_string_forms.Text.set_label ("x" & Zero & "y" & Zero);
      check (label_now = "x.y.",                                        "and is set to every character of a string of Ada");

      whole_string_forms.Text.set_label (Zero & "");
      check (label_now = ".",                                           "a nul alone is set as one character");

      whole_string_forms.Text.set_label ("");
      check (label_now = "",                                            "and the string of no characters as none");

      check (Binding.Text.wide_label = "wi" & Zero_16 & "de",           "a variable which is a string of 'wchar_t' is read whole");

      Binding.Text.set_wide_label ("w" & Zero_16 & "x" & Zero_16);
      check (wide_label_now = "w.x.",                                   "and set whole");

      Binding.Text.set_wide_label ("");
      check (wide_label_now = "",                                       "the string of no characters is set as none");

      check (Binding.Text.label_32 = "th" & Zero_32 & "ree",            "one of UTF-32 is read whole");

      Binding.Text.set_label_32 (Zero_32 & "u");
      check (label_32_now = ".u",                                       "and set whole");
   end variables;


   the_members_of_a_structure :
   declare
      the_Named : aliased Named.Item := Named.construct;
   begin
      check (Named.Text.name (the_Named) = "na" & Zero & "me",          "a member which is a string of C++ is read whole");

      Named.Text.set_name (the_Named, "n" & Zero & "m");
      check (name_of (the_Named'unchecked_Access) = "n.m",              "and set whole");

      Named.Text.set_name (the_Named, Long);
      check (Named.Text.name (the_Named) = Long,                        "a long string with nuls among its characters is set and read");

      check (Named.Text.wide_name (the_Named) = "wn" & Zero_16 & "am",  "one of 'wchar_t' is read whole");

      Named.Text.set_wide_name (the_Named, "a" & Zero_16 & "b" & Zero_16);
      check (wide_name_of (the_Named'unchecked_Access) = "a.b.",        "and set whole");

      Named.destruct (the_Named);
   end the_members_of_a_structure;


   the_members_which_a_class_adds :
   declare
      the_Pupil : aliased Pupil.Item;
   begin
      check (String' (Pupil.motto (the_Pupil'Access))
             = "mo" & Zero & "tto",                                     "a member which a class adds to its base is read whole");

      Pupil.set_motto (the_Pupil, "m" & Zero & "o");
      check (motto_of (the_Pupil'unchecked_Access) = "m.o",             "and set whole");

      check (Wide_String' (Pupil.wide_motto (the_Pupil'Access))
             = "wm" & Zero_16 & "ot",                                   "one of 'wchar_t' is read whole, by the pointer which its function gives once");

      Pupil.set_wide_motto (the_Pupil, Zero_16 & "w");
      check (wide_motto_of (the_Pupil'unchecked_Access) = ".w",         "and set whole");

      Pupil.destruct_0 (the_Pupil);
   end the_members_which_a_class_adds;


   the_members_which_a_function_reaches :
   declare
      the_Sealed : constant Sealed.Pointer := Sealed.new_Item;
   begin
      check (String' (Sealed.title (the_Sealed)) = "ti" & Zero & "tle", "a member of a class which C++ alone makes is read whole");

      Sealed.set_title (the_Sealed, "t" & Zero);
      check (title_of (the_Sealed) = "t.",                              "and set whole");

      check (Wide_String' (Sealed.wide_title (the_Sealed))
             = "wt" & Zero_16 & "it",                                   "one of 'wchar_t' is read whole");

      Sealed.set_wide_title (the_Sealed, "t" & Zero_16 & "w");
      check (wide_title_of (the_Sealed) = "t.w",                        "and set whole");

      Sealed.delete (the_Sealed);
   end the_members_which_a_function_reaches;


   constructors :
   declare
      the_Titled : aliased Titled.Item := Titled.Forge.construct ("ti" & Zero & "tle");
      the_Other  : aliased Titled.Item := Titled.Forge.construct ("wi" & Zero_16 & "de", 0);
   begin
      check (String' (Titled.title (the_Titled)) = "ti.tle",            "a constructor is given every character of a string");
      check (         Titled.wide_length (the_Other) = 5
             and then String' (Titled.title (the_Other)) = "wi.de",     "and of one of 'wchar_t'");

      Titled.destruct (the_Titled);
      Titled.destruct (the_Other);
   end constructors;


   --  The classes of the strings of wide characters themselves: the constructor and the function which are given a
   --  count, and the form of the function which returns the pointer to the characters.
   --
   the_classes_of_the_strings :
   declare
      the_Characters : aliased wchar_array  := to_C ("ab" & Zero_16 & "cd");
      the_String     : aliased wstring.Item := wstring.construct (the_Characters (the_Characters'First)'unchecked_Access, 5);
      the_Guard      :         wstring_Guards.Guard (the_String'Access) with Unreferenced;

      the_Forged     : aliased wstring.Item := wstring.Forge.construct ("xy" & Zero_16 & "z", 4);
      forged_Guard   :         wstring_Guards.Guard (the_Forged'Access) with Unreferenced;

      the_Units      : aliased char16_array   := to_C ("ab" & Zero_16 & "cd");
      the_16         : aliased u16string.Item := u16string.construct (the_Units (the_Units'First)'unchecked_Access);
   begin
      check (wstring.size (the_String) = 5,                             "the constructor which is given a count makes a string of as many characters");
      check (Wide_String' (wstring.c_str (the_String))
             = "ab" & Zero_16 & "cd",                                   "the form of the function which returns the pointer to its characters gives them all");
      check (swig.wide_Strings.to_Ada (wstring.c_str (the_String),
                                       wstring.size  (the_String))
             = "ab" & Zero_16 & "cd",                                   "as the support package reads them by their count");
      check (swig.wide_Strings.to_Ada (wstring.c_str (the_String))
             = "ab",                                                    "where it reads a string of C up to its nul");
      check (wide_seen (Wide_String' (wstring.c_str (the_Forged)))
             = "xy.z",                                                  "the form of the constructor which is given a count takes a string of Ada beside it");

      wstring.assign (the_String, the_Characters (the_Characters'First)'unchecked_Access, 3);
      check (wide_seen (Wide_String' (wstring.c_str (the_String)))
             = "ab.",                                                   "the function which assigns as many characters as are counted");

      check (Wide_String' (u16string.c_str (the_16)) = "ab",            "the form of that function of a class which has no count reads up to a nul");

      u16string.destruct (the_16);
   end the_classes_of_the_strings;


   --  What a program of the thin binding has of this: the constructor and the procedure of 'swig.std_Strings' which
   --  are given a count, its 'to_Ada', and the functions of 'swig.wide_Strings' which read as many as are counted.
   --
   the_support_packages :
   declare
      use type swig.Pointers.wchar_t_Pointer;

      the_Bytes  : constant char_array := to_C ("ab" & Zero & "cd");

      the_Text   : aliased std_String  := to_std_String (the_Bytes, 5);
      the_Guard  :         Guard (the_Text'Access) with Unreferenced;

      the_Empty  : aliased std_String  := to_std_String (the_Bytes, 0);
      empty_Guard :        Guard (the_Empty'Access) with Unreferenced;

      the_Cut    : aliased std_String  := to_std_String (the_Bytes);
      cut_Guard  :         Guard (the_Cut'Access) with Unreferenced;
   begin
      check (Length (the_Text) = 5,                                     "a 'std_String' which is made of counted characters has as many");
      check (to_Ada (the_Text) = "ab" & Zero & "cd",                    "and 'to_Ada' gives every one of them");
      check (length_of (the_Text) = 5,                                  "as the function itself is given them");
      check (Length (the_Empty) = 0 and then to_Ada (the_Empty) = "",   "one of no characters is empty");
      check (to_Ada (the_Cut) = "ab",                                   "the constructor which is given no count ends at a nul, as it did");

      assign (the_Text, to_C ("x" & Zero & "yz"), 4);
      check (to_Ada (the_Text) = "x" & Zero & "yz",                     "'assign' which is given a count assigns as many characters");

      assign (the_Text, to_C (Long), Long'Length);
      check (to_Ada (the_Text) = Long,                                  "a long string with nuls among its characters");

      assign (the_Text, to_C ("unused"), 0);
      check (Length (the_Text) = 0,                                     "and none, which empties the string");

      assign (the_Text, to_C ("up to" & Zero & "a nul"));
      check (to_Ada (the_Text) = "up to",                               "the one which is given no count ends at a nul, as it did");

      check (swig.wide_Strings.to_Ada (swig.Pointers.wchar_t_Pointer'  (null), 0) = "",   "no characters of a null pointer are the empty string");
      check (swig.wide_Strings.to_Ada (swig.Pointers.char16_t_Pointer' (null), 0) = "",   "of each kind of character");
      check (swig.wide_Strings.to_Ada (swig.Pointers.char32_t_Pointer' (null), 0) = "",   "of wide characters");
   end the_support_packages;


   check (live_blocks = Before,                                         "every string which a form or the tester made is destructed");

   finish;
end Tester;
