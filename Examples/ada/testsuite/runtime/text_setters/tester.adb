with
     text_setters.Binding,
     text_setters.Person,
     text_setters.Plain,
     text_setters.Named,
     text_setters.Pupil,
     text_setters.Either,
     text_setters.Outer,
     text_setters.Outer_part,
     text_setters.Packed,
     text_setters.Sealed,
     text_setters.Guarded,

     Heavies,
     Absent,

     ada.Characters.latin_1,
     interfaces.C,
     swig,

     Checks;


procedure Tester
--
--  The variables and the members which hold the characters of a string themselves, an array of characters and a
--  string of C++, each set to a string of Ada ('-thicken') by a procedure 'set_<name>': one of the package 'Text'
--  within the package which declares a variable or the record of a class, and one beside the function which reaches
--  a member that the record has no component for. Each is held against what C++ then has, which a function of the
--  header shows element by element (a nul as a dot, a character above 127 by its number), and is read again by the
--  function of 'Text' or the form which reads it.
--
is
   use text_setters,
       text_setters.Binding,
       interfaces.C,
       Checks;

   use type swig.bool;

   Zero  : Character renames ada.Characters.latin_1.NUL;     -- The nul of Ada: 'nul' is that of 'interfaces.C'.

   Euro  : constant Wide_Character      := Wide_Character'Val      (16#20AC#);
   High  : constant Wide_Character      := Wide_Character'Val      (16#D83D#);      -- The two units of UTF-16
   Low   : constant Wide_Character      := Wide_Character'Val      (16#DE00#);      -- which stand for the character below.
   Smile : constant Wide_Wide_Character := Wide_Wide_Character'Val (16#1F600#);     -- A character beyond 16 bits.

   --  A string which no string of C++ holds within its object, so that C++ allocates its characters.
   --
   Long      : constant String           := "a label which is far too long to be held within the object of its string";
   wide_Long : constant Wide_String      := "a wide label which is far too long to be held within its object " & Euro;
   long_32   : constant Wide_Wide_String := "a label of UTF-32 which is far too long to be held within its object " & Smile;

   --  The module and the package of its functions each have a 'Text', the latter for the variables of a type which a
   --  package of the module declares (a string of wide characters). Each is named from its own.
   --
   package Text   renames text_setters.Text;
   package Bound  renames text_setters.Binding.Text;


   generic
      with procedure set (to : in String);
   function raises_for (the_Text : in String) return Boolean;
   --
   --  Whether a procedure which sets a variable raises 'Constraint_Error' for a string.

   function raises_for (the_Text : in String) return Boolean
   is
   begin
      set (the_Text);
      return False;
   exception
      when Constraint_Error =>
         return True;
   end raises_for;

begin
   variables_which_are_Arrays_of_Characters :
   declare
      function code_raises_for is new raises_for (Text.set_code);

      Sliced : constant String := "xxabxx";
   begin
      check (Text.code = "C1",                                                 "a variable which is an array of characters is read as it was given");

      Text.set_code ("K9");

      check (Text.code = "K9",                                                 "and is set to a string of Ada");
      check (code_now  = "K9......",                                           "which C++ then has, with a nul in each element after it");
      check (text_setters.code (0) = 'K' and text_setters.code (2) = nul,      "as the variable itself has");

      Text.set_code ("12345678");

      check (code_now  = "12345678",                                           "a string which fills its array is held with no nul");
      check (Text.code = "12345678",                                           "and is read to the end of the array");

      check (code_raises_for ("123456789"),                                    "a string which is longer than its array raises 'Constraint_Error'");
      check (code_now = "12345678",                                            "and nothing of the array is set");

      Text.set_code ("ab");

      check (code_now = "ab......",                                            "a shorter string leaves nothing of a longer one after it");

      Text.set_code ("");

      check (code_now  = "........",                                           "the string of no characters sets every element to a nul");
      check (Text.code = "",                                                   "and is what is then read");

      Text.set_code (Sliced (3 .. 4));

      check (code_now = "ab......",                                            "a slice is set by its characters, whatever its bounds");

      Text.set_code ("a" & Zero & "b");

      check (code_now  = "a.b.....",                                           "a nul within the string is held as any character");
      check (Text.code = "a",                                                  "and ends what is read");

      Text.set_code (Character'Val (16#E2#) & Character'Val (16#82#) & Character'Val (16#AC#));

      check (code_now = "<E2><82><AC>.....",                                   "bytes above 127 are held as they are");

      Text.set_nickname ("nicky");

      check (nickname_now  = "nicky...",                                       "an array of a typedef is set");
      check (Text.nickname = "nicky",                                          "and read");

      Text.set_inner ("in");

      check (inner_now = "in......",                                           "and one of a namespace");
   end variables_which_are_Arrays_of_Characters;


   variables_which_are_Arrays_of_wide_Characters :
   declare
      Raised : Boolean := False;
   begin
      Text.set_wide_code ("w" & Euro);

      check (wide_code_now  = "w<20AC>..",                                     "an array of 'wchar_t' is set to a 'Wide_String'");
      check (Text.wide_code = "w" & Euro,                                      "and read as one");

      Text.set_wide_code ("wide");

      check (wide_code_now = "wide",                                           "one which the string fills has no nul");

      begin
         Text.set_wide_code ("wider");
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                           "and a longer string raises 'Constraint_Error'");
      check (wide_code_now = "wide",                                           "with nothing set");

      Text.set_code_16 (High & Low);

      check (code_16_now  = "<D83D><DE00>..",                                  "an array of UTF-16 is set unit for unit, a surrogate pair as its two");
      check (Text.code_16 = High & Low,                                        "and read so");

      Text.set_code_32 ("a" & Smile);

      check (code_32_now  = "a<1F600>..",                                      "an array of UTF-32 is set to a 'Wide_Wide_String', a character beyond 16 bits in one element");
      check (Text.code_32 = "a" & Smile,                                       "and read as one");

      Text.set_units ("un");

      check (units_now  = "un....",                                            "an array of a typedef of its character is set");
      check (Text.units = "un",                                                "and read");
   end variables_which_are_Arrays_of_wide_Characters;


   variables_which_are_Strings_of_Cpp :
   begin
      Text.set_label ("another label");

      check (label_now  = "another label",                                     "a variable which is a 'std::string' is set to a string of Ada");
      check (Text.label = "another label",                                     "and read as one");

      Text.set_label (Long);

      check (label_now = Long,                                                 "a string which the object cannot hold within itself is assigned too");

      Text.set_label ("");

      check (label_now = "",                                                   "and the string of no characters");

      Text.set_label ("not" & Zero & "cut");

      check (label_now = "not.cut",                                            "a string of C++ is assigned every character, a nul among them");

      Text.set_typed_label ("typed");

      check (typed_label_now = "typed",                                        "a variable of a typedef of the string is set");

      Text.set_inner_label ("inner");

      check (inner_label_now = "inner",                                        "and one of a namespace");

      Bound.set_wide_label ("wide " & Euro);

      check (wide_label_now   = "wide <20AC>",                                 "a 'std::wstring' is set to a 'Wide_String', by the function of its class which assigns");
      check (Bound.wide_label = "wide " & Euro,                                "and read as one");

      Bound.set_wide_label (wide_Long);

      check (Bound.wide_label = wide_Long,                                     "also to one which it must allocate");

      Bound.set_wide_label ("");

      check (wide_label_now = "",                                              "and to the string of no characters");

      Bound.set_label_16 ("sixteen " & High & Low);

      check (label_16_now   = "sixteen <D83D><DE00>",                          "a 'std::u16string' is set unit for unit");
      check (Bound.label_16 = "sixteen " & High & Low,                         "and read so");

      Bound.set_label_32 ("thirty-two " & Smile);

      check (label_32_now   = "thirty-two <1F600>",                            "a 'std::u32string' is set to a 'Wide_Wide_String'");
      check (Bound.label_32 = "thirty-two " & Smile,                           "and read as one");
   end variables_which_are_Strings_of_Cpp;


   --  The procedure which sets 'mark' would be 'set_mark', which is the function that reads the variable of that
   --  name: it is prefixed.
   --
   a_Name_which_is_Taken :
   begin
      Text.the_set_mark ("m2");

      check (mark_now      = "m2..",                                           "a procedure whose name a function of 'Text' has is prefixed");
      check (Text.set_mark = "sm",                                             "and the function of that name reads its own variable");

      Text.set_set_mark ("other");

      check (set_mark_now = "other...",                                        "which its own procedure sets");
      check (mark_now     = "m2..",                                            "and that one alone");
   end a_Name_which_is_Taken;


   --  What holds none of its own characters, and what is constant or marked as not to be set, is read: 'Text' has
   --  no procedure for it, which the test suite's check of the specs holds.
   --
   what_is_read_and_not_set :
   begin
      check (Text.title      = "a title",                                      "a pointer to characters is read");
      check (Text.buffer     = "",                                             "and one which is null");
      check (Text.wide_title = "a wide title",                                 "and one to wide characters");
      check (Bound.viewed    = "viewed",                                       "and a view");
      check (Text.locked     = "locked",                                       "an array which the interface marks as not to be set is read");
      check (Text.kept       = "kept",                                         "and so is a string of C++");
      check (Text.fixed      = "fixed",                                        "a constant array whose value the interface is not shown is read");
      check (Text.typed_fixed = "typed",                                       "and one which is constant by its typedef");
      check (Text.version    = "1.2.3",                                        "and an array of no known length");
   end what_is_read_and_not_set;


   the_Members_of_a_Structure :
   declare
      At_first : constant int := live_blocks;
   begin
      declare
         Ann    : aliased Person.Item;
         Raised : Boolean := False;
      begin
         Person.Text.set_code (Ann, "B2");

         check (code_of (Ann'unchecked_Access)          = "B2......",                           "a member which is an array of characters is set to a string of Ada");
         check (Person.Text.code (Ann) = "B2",                                 "and read as one");
         check (Ann.code (0) = 'B' and Ann.code (2) = nul,                     "as the component itself has it");

         Person.Text.set_full (Ann, "FULL");

         check (full_of (Ann'unchecked_Access) = "FULL",                                        "one which the string fills has no nul");

         begin
            Person.Text.set_full (Ann, "FULLER");
         exception
            when Constraint_Error =>
               Raised := True;
         end;

         check (Raised,                                                        "and a longer string raises 'Constraint_Error'");
         check (full_of (Ann'unchecked_Access) = "FULL",                                        "with nothing set");

         Person.Text.set_nickname  (Ann, "an");
         Person.Text.set_wide_code (Ann, "wide");
         Person.Text.set_code_16   (Ann, "u" & High & Low & "v");
         Person.Text.set_code_32   (Ann, "U" & Smile & "VW");
         Person.Text.set_units     (Ann, "");
         Person.Text.set_wide_nick (Ann, "nick" & Euro);

         check (nickname_of  (Ann'unchecked_Access) = "an......",                               "a member of a typedef of the array is set");
         check (wide_code_of (Ann'unchecked_Access) = "wide",                                   "and one of 'wchar_t', which is filled");
         check (code_16_of   (Ann'unchecked_Access) = "u<D83D><DE00>v",                         "and one of UTF-16");
         check (code_32_of   (Ann'unchecked_Access) = "U<1F600>VW",                             "and one of UTF-32");
         check (units_of     (Ann'unchecked_Access) = "......",                                 "one of a typedef of its character, to the string of no characters");
         check (wide_nick_of (Ann'unchecked_Access) = "nick<20AC>.",                            "and one of a typedef of a wide array");

         check (afters_are_kept (Ann'unchecked_Access) /= swig.bool'Val (0),                                    "what follows each array which was filled is as it was");

         check (Person.Text.wide_code (Ann) = "wide",                          "each is read as it was set");
         check (Person.Text.code_32   (Ann) = "U" & Smile & "VW",              "whatever its characters");

         Person.Text.set_label       (Ann, Long);
         Person.Text.set_typed_label (Ann, "typed");
         Person.Text.set_wide_label  (Ann, wide_Long);
         Person.Text.set_label_16    (Ann, wide_Long);
         Person.Text.set_label_32    (Ann, long_32);

         check (label_of       (Ann'unchecked_Access) = Long,                                   "a member which is a 'std::string' is set");
         check (typed_label_of (Ann'unchecked_Access) = "typed",                                "and one of a typedef of it");
         check (Person.Text.wide_label (Ann) = wide_Long,                      "and a 'std::wstring'");
         check (Person.Text.label_16   (Ann) = wide_Long,                      "and a 'std::u16string'");
         check (Person.Text.label_32   (Ann) = long_32,                        "and a 'std::u32string'");

         Person.Text.set_label      (Ann, "short");
         Person.Text.set_wide_label (Ann, "w");
         Person.Text.set_label_16   (Ann, "s");
         Person.Text.set_label_32   (Ann, "t");

         check (label_of      (Ann'unchecked_Access) = "short",                                 "each is set again, to a string which it holds within itself");
         check (wide_label_of (Ann'unchecked_Access) = "w",                                     "of wide characters");
         check (label_16_of   (Ann'unchecked_Access) = "s",                                     "of UTF-16");
         check (label_32_of   (Ann'unchecked_Access) = "t",                                     "and of UTF-32");

         check (Person.Text.name        (Ann) = "ann",                         "a member which is a pointer is read, and has no procedure");
         check (Person.Text.view        (Ann) = "a view",                      "nor has a view");
         check (Person.Text.fixed_code  (Ann) = "fix",                         "nor a member which is a constant array");
         check (Person.Text.fixed_nick  (Ann) = "fixed",                       "or one by its typedef");
         check (Person.Text.fixed_label (Ann) = "a fixed label",               "or a constant string of C++");
         check (Person.Text.locked      (Ann) = "locked",                      "or one which the interface marks as not to be set");

         Person.destruct_0 (Ann);
      end;

      check (live_blocks = At_first,                                           "C++ has freed every block which the strings of the object were assigned");

      Person.Text.set_shared ("static");
      Person.Text.set_motto  ("carpe diem");

      check (shared_now          = "static..",                                 "a static member which is an array is set, as a variable is");
      check (motto_now           = "carpe diem",                               "and one which is a 'std::string'");
      check (Person.Text.shared  = "static",                                   "each is read");
      check (Person.Text.motto   = "carpe diem",                               "as it was set");
      check (Person.Text.fixed_shared = "fixed",                               "and one which is constant is read alone");
   end the_Members_of_a_Structure;


   a_Structure_which_Ada_makes :
   declare
      the_Plain : aliased Plain.Item := (code      => [others => 'x'],
                                         wide_code => [others => wchar_t'Val (120)],
                                         number    => 3);
   begin
      Plain.Text.set_code      (the_Plain, "P1");
      Plain.Text.set_wide_code (the_Plain, "W" & Euro);

      check (plain_code_of (the_Plain'unchecked_Access) = "P1......",                           "a member of a structure which Ada made is set");
      check (Plain.Text.wide_code (the_Plain) = "W" & Euro,                    "and one of wide characters");
      check (the_Plain.number = 3,                                             "what is beside them is as it was");
   end a_Structure_which_Ada_makes;


   --  The procedures of a tagged type are no primitives of it: each takes an object of the class, or of one which is
   --  derived from it.
   --
   the_Members_of_a_Class_with_virtual_Functions :
   declare
      the_Named : aliased Named.Item;
      the_Pupil : aliased Pupil.Item;
      the_Heavy : aliased Heavies.Heavy;
      Raised    :         Boolean := False;
   begin
      Named.Text.set_code  (the_Named, "N2");
      Named.Text.set_label (the_Named, "named again");

      check (named_code_of  (the_Named'unchecked_Access) = "N2..",                              "a member of a class with virtual functions is set");
      check (named_label_of (the_Named'unchecked_Access) = "named again",                       "and one which is a 'std::string'");

      Named.Text.set_code  (the_Pupil, "P2");
      Named.Text.set_label (the_Pupil, "a pupil");

      check (named_code_of  (Named.Item (the_Pupil)'unchecked_Access) = "P2..",                 "of an object of a class which is derived in C++");
      check (Named.Text.label (the_Pupil) = "a pupil",                         "which is read as it was set");

      Named.Text.set_code  (the_Heavy, "H2");
      Named.Text.set_label (the_Heavy, Long);

      check (Named.Text.code  (the_Heavy) = "H2",                              "and of one of a type which is derived in Ada");
      check (Named.Text.label (the_Heavy) = Long,                              "whose string C++ allocates");
      check (the_Heavy.Load = 40,                                              "its own component is as it was");
      check (named_code_of (the_Named'unchecked_Access) = "N2..",                               "and so is each other object");

      --  What a derived class adds has no component in its record: the core's pair of functions reads and sets it.
      --  The form of the one which reads it reads the member, and a procedure of the name of the one which sets it
      --  sets the member to a string of Ada, as a procedure of 'Text' does ('text_derived' has the whole of it).
      --  (Until 2026-12-26 it was set by the form of the core's function, which cut a longer string.)
      --
      Pupil.set_grade (the_Pupil, "g2");
      Pupil.set_motto (the_Pupil, "another motto");

      check (grade_of       (the_Pupil'unchecked_Access) = "g2..",                              "a member which a derived class adds is set by the procedure beside its function");
      check (pupil_motto_of (the_Pupil'unchecked_Access) = "another motto",                     "and so is one which is a 'std::string'");
      check (String'(Pupil.grade (the_Pupil'Access)) = "g2",                   "each is read by the form of the function which gets it");

      begin
         Pupil.set_grade (the_Pupil, "grade");
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                           "a longer string raises there too");
      check (grade_of (the_Pupil'unchecked_Access) = "g2..",                                    "and sets nothing: it is not cut");

      Named.destruct_0 (the_Named);
      Pupil.destruct_0 (the_Pupil);
      Named.destruct_0 (Named.Item (the_Heavy));
   end the_Members_of_a_Class_with_virtual_Functions;


   a_Union_and_a_Part_with_no_Name :
   declare
      the_Either : aliased Either.Item := (union_Variant => Either.code_variant,
                                           code          => [others => 'x']);
      the_Outer  : aliased Outer.Item  := Outer.construct;
   begin
      Either.Text.set_code (the_Either, "either");

      check (either_code_of (the_Either'unchecked_Access) = "either..",                         "a member of a union is set");
      check (Either.Text.code (the_Either) = "either",                         "and read");

      Outer_part.Text.set_inner (the_Outer.part, "part");

      check (inner_of (the_Outer'unchecked_Access) = "part....",                                "and one of a part of a structure which has no name");
   end a_Union_and_a_Part_with_no_Name;


   --  The arrays of wide characters of a packed structure are each of a type of its own, of elements which are not
   --  aliased: each element is given its character.
   --
   a_packed_Structure :
   declare
      the_Packed : aliased Packed.Item := Packed.construct;
   begin
      Packed.Text.set_code  (the_Packed, "P2");
      Packed.Text.set_wide  (the_Packed, "w" & Euro);
      Packed.Text.set_units (the_Packed, High & Low);

      check (packed_code_of  (the_Packed'unchecked_Access) = "P2...",                           "an array of a packed structure is set");
      check (packed_wide_of  (the_Packed'unchecked_Access) = "w<20AC>.",                        "and one of wide characters, which is not where its type is aligned");
      check (packed_units_of (the_Packed'unchecked_Access) = "<D83D><DE00>",                    "and one of UTF-16, which is filled");
      check (packed_count_of (the_Packed'unchecked_Access) = 7,                                 "what follows them is as it was");
      check (Packed.Text.wide (the_Packed) = "w" & Euro,                       "each is read as it was set");
   end a_packed_Structure;


   --  A class which C++ alone makes: each member is reached by a function, and set by a procedure beside it.
   --
   the_Members_which_Functions_reach :
   declare
      At_first   : constant int            := live_blocks;
      the_Sealed : constant Sealed.Pointer := Sealed.new_Item;
      Raised     :          Natural        := 0;
   begin
      Sealed.set_code (the_Sealed, "T2");

      check (sealed_code_of (the_Sealed) = "T2......",                         "a member which a function reaches is set to a string of Ada");
      check (Sealed.code (the_Sealed) = "T2",                                  "and read by the form of that function");

      Sealed.set_full (the_Sealed, "FULL");

      check (sealed_full_of (the_Sealed) = "FULL",                             "an array which the string fills has no nul");

      begin
         Sealed.set_full (the_Sealed, "FULLER");
      exception
         when Constraint_Error =>
            Raised := Raised + 1;
      end;

      begin
         Sealed.set_wide_code (the_Sealed, "wider");
      exception
         when Constraint_Error =>
            Raised := Raised + 1;
      end;

      begin
         Sealed.set_nickname (the_Sealed, "a nickname");
      exception
         when Constraint_Error =>
            Raised := Raised + 1;
      end;

      check (Raised = 3,                                                       "a string which is longer than its array raises 'Constraint_Error'");
      check (sealed_full_of     (the_Sealed) = "FULL",                         "and nothing is set");
      check (sealed_nickname_of (the_Sealed) = "nick....",                     "of any of them");

      Sealed.set_nickname  (the_Sealed, "nickname");
      Sealed.set_wide_code (the_Sealed, "wide");
      Sealed.set_code_16   (the_Sealed, High & Low);
      Sealed.set_code_32   (the_Sealed, "U" & Smile & "VW");
      Sealed.set_units     (the_Sealed, "");
      Sealed.set_wide_nick (the_Sealed, "nick" & Euro);

      check (sealed_nickname_of  (the_Sealed) = "nickname",                    "a member of a typedef of the array is set, and filled");
      check (sealed_wide_code_of (the_Sealed) = "wide",                        "and one of 'wchar_t'");
      check (sealed_code_16_of   (the_Sealed) = "<D83D><DE00>..",              "and one of UTF-16");
      check (sealed_code_32_of   (the_Sealed) = "U<1F600>VW",                  "and one of UTF-32");
      check (sealed_units_of     (the_Sealed) = "......",                      "one of a typedef of its character, to the string of no characters");
      check (sealed_wide_nick_of (the_Sealed) = "nick<20AC>.",                 "and one of a typedef of a wide array");

      check (sealed_afters_are_kept (the_Sealed) /= swig.bool'Val (0),                         "what follows each array which was filled is as it was");
      check (hidden_Sum (the_Sealed) = 6,                                      "and so is what the base of the class holds");

      check (Sealed.wide_code (the_Sealed) = "wide",                           "each is read as it was set");
      check (Sealed.code_32   (the_Sealed) = "U" & Smile & "VW",               "whatever its characters");

      Sealed.set_label       (the_Sealed, Long);
      Sealed.set_typed_label (the_Sealed, "typed");
      Sealed.set_wide_label  (the_Sealed, wide_Long);
      Sealed.set_label_16    (the_Sealed, wide_Long);
      Sealed.set_label_32    (the_Sealed, long_32);

      check (sealed_label_of       (the_Sealed) = Long,                        "a member which is a 'std::string' is set");
      check (sealed_typed_label_of (the_Sealed) = "typed",                     "and one of a typedef of it");
      check (Sealed.wide_label (the_Sealed) = wide_Long,                       "and a 'std::wstring'");
      check (Sealed.label_16   (the_Sealed) = wide_Long,                       "and a 'std::u16string'");
      check (Sealed.label_32   (the_Sealed) = long_32,                         "and a 'std::u32string'");

      Sealed.set_label      (the_Sealed, "");
      Sealed.set_wide_label (the_Sealed, "w");

      check (sealed_label_of      (the_Sealed) = "",                           "each is set again");
      check (sealed_wide_label_of (the_Sealed) = "w",                          "to a shorter string");

      --  The class has a function 'set_tag', which takes a number: the procedure which sets the member 'tag' is
      --  prefixed.
      --
      Sealed.the_set_tag (the_Sealed, "t2");
      Sealed.set_tag     (the_Sealed.all, 5);

      check (sealed_tag_of (the_Sealed) = "t2..",                              "a procedure whose name a function of the class has is prefixed");
      check (Sealed.number (the_Sealed).all = 5,                               "and that function is as it was");

      check (Sealed.name        (the_Sealed) = "sealed",                       "a member which is a pointer is read, and has no procedure");
      check (Sealed.view        (the_Sealed) = "a view",                       "nor has a view");
      check (Sealed.fixed_code  (the_Sealed) = "fix",                          "nor a member which is a constant array");
      check (Sealed.fixed_label (the_Sealed) = "a fixed label",                "or a constant string of C++");
      check (Sealed.locked      (the_Sealed) = "locked",                       "or one which the interface marks as not to be set");

      Sealed.delete (the_Sealed);

      check (live_blocks = At_first,                                           "C++ has freed every block which the strings of the object were assigned");
   end the_Members_which_Functions_reach;

   --  A class with private members: each is a component of its record, and has neither a function nor a procedure in
   --  'Text'. 'Absent' declares each with the profile which it would have, and is made visible beside 'Text', so
   --  a call below is of what 'Absent' declares, and would be ambiguous were the binding to have it too.
   --
   the_private_Members :
   declare
      use text_setters.Guarded.Text,
          Absent;

      At_first    : constant int := live_blocks;
      the_Guarded : aliased Guarded.Item;
   begin
      set_heading (the_Guarded, "public");
      set_stamp   (the_Guarded, "s2");

      check (heading (the_Guarded) = "public" and Guarded.heading_now (the_Guarded) = "public..",
                                                                               "a public member of a class with private ones is set and read");
      check (stamp   (the_Guarded) = "s2"     and Guarded.stamp_now   (the_Guarded) = "s2..",
                                                                               "and so is a protected one, which a class that is derived may use");

      check (    pass_key (the_Guarded) = Absent.Nothing
             and pin      (the_Guarded) = Absent.Nothing
             and secret   (the_Guarded) = Absent.Nothing
             and wide_pin (the_Guarded) = Absent.wide_Nothing,                 "a private member has no function which reads it as a string");

      set_pin      (the_Guarded, "x");
      set_secret   (the_Guarded, Long);
      set_wide_pin (the_Guarded, "y");

      check (Absent.Sets = 3,                                                  "and no procedure which sets it");
      check (    Guarded.pin_now      (the_Guarded) = "1234"
             and Guarded.secret_now   (the_Guarded) = "a secret"
             and Guarded.wide_pin_now (the_Guarded) = "w1..",                  "so each is as its class made it");

      Guarded.destruct (the_Guarded);

      check (live_blocks = At_first,                                           "and C++ has allocated nothing for one");
   end the_private_Members;

   finish;
end Tester;
