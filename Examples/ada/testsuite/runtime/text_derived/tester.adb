with
     text_derived.Binding,
     text_derived.Named,
     text_derived.Pupil,
     text_derived.Graduate,
     text_derived.Marked,
     text_derived.Shared,
     text_derived.Thing,
     text_derived.Early,
     text_derived.Handle,
     text_derived.Guide,
     text_derived.Tutor,

     Heavies,

     ada.Characters.latin_1,
     interfaces.C,
     swig,

     Checks;


procedure Tester
--
--  The members which a class adds to its base, where its type is a type extension, and those which a smart pointer
--  reaches: the record of the class has no component for one, and the core gives each a function which reads it and
--  one which sets it. With '-thicken' the string of such a member is read and set from the member itself: the form
--  of the function which reads an array reads as many elements as the array has, and a member which holds its
--  characters is set by a procedure 'set_<name>', which takes the string as 'to' and raises for one which is too
--  long. Each is held against what C++ then has, which a function of the header shows element by element (a nul as
--  a dot, a character above 127 by its number).
--
is
   use text_derived,
       text_derived.Binding,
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
   Long      : constant String           := "a motto which is far too long to be held within the object of its string";
   wide_Long : constant Wide_String      := "a wide motto which is far too long to be held within its object " & Euro;
   long_32   : constant Wide_Wide_String := "a motto of UTF-32 which is far too long to be held within its object " & Smile;

begin
   the_Members_which_a_Class_adds_are_read :
   declare
      the_Pupil : aliased Pupil.Item;
   begin
      check (String'(Pupil.grade (the_Pupil'Access)) = "g1",                   "an array which a derived class adds is read as a string of Ada");
      check (String'(Pupil.full  (the_Pupil'Access)) = "full",                 "one which its string fills is read to its end, and no further");
      check (String'(Pupil.nickname      (the_Pupil'Access)) = "nick",         "an array of a typedef is read");
      check (String'(Pupil.full_nickname (the_Pupil'Access)) = "nickname",     "and one which its string fills");

      check (Wide_String'(Pupil.wide      (the_Pupil'Access)) = "w1",          "an array of wide characters is read");
      check (Wide_String'(Pupil.full_wide (the_Pupil'Access)) = "wide",        "and one which its string fills");
      check (Wide_String'(Pupil.code_16   (the_Pupil'Access)) = "u1",          "an array of UTF-16");
      check (Wide_Wide_String'(Pupil.code_32 (the_Pupil'Access)) = "U1",       "and one of UTF-32");
      check (Wide_String'(Pupil.units     (the_Pupil'Access)) = "unit",        "an array of a typedef of its character, which is filled");
      check (Wide_String'(Pupil.wide_nick (the_Pupil'Access)) = "wnick",       "and one of a typedef of wide characters");
      check (String'(Pupil.boxed (the_Pupil'Access)) = "box",                  "a 'std::array' of characters is read");

      check (String'(Pupil.motto (the_Pupil'Access)) = "a motto",              "a 'std::string' is read");
      check (String'(Pupil.label (the_Pupil'Access)) = "a label of a typedef", "and one of a typedef");
      check (Wide_String'(Pupil.wide_motto (the_Pupil'Access)) = "a wide motto",   "a 'std::wstring'");
      check (Wide_String'(Pupil.motto_16   (the_Pupil'Access)) = "sixteen",        "a 'std::u16string'");
      check (Wide_Wide_String'(Pupil.motto_32 (the_Pupil'Access)) = "thirty-two",  "and a 'std::u32string'");

      check (String'(Pupil.view   (the_Pupil'Access)) = "a view",              "a view is read, by as many characters as it counts");
      check (String'(Pupil.fixed  (the_Pupil'Access)) = "fix",                 "and an array which is constant");
      check (String'(Pupil.locked (the_Pupil'Access)) = "loc",                 "and what the interface marks as not to be set");
      check (String'(Pupil.kept   (the_Pupil'Access)) = "kept",                "an array and a string");
      check (String'(Pupil.school (the_Pupil'Access)) = "a school",            "a pointer to characters is read by the form of its function");

      --  C++ fills the array with no nul: 'full' follows it in the object, and a form which read on to a nul
      --  would give its characters too.
      --
      fill_the_grade (the_Pupil'unchecked_Access);

      check (String'(Pupil.grade (the_Pupil'Access)) = "FULL",                 "an array which C++ has filled is read to its end, and not into what follows it");

      Pupil.destruct_0 (the_Pupil);
   end the_Members_which_a_Class_adds_are_read;


   the_Functions_themselves :
   declare
      use type Pupil.Pointer;

      the_Pupil : aliased Pupil.Item;
      the_Nick  :         name_t := [others => 'z'];
   begin
      --  The function by which the core reads a member of an array type of its own returns the pointer to that
      --  array, as the function of the wrapper gives it. (Until 2026-12-26 it was declared to return the array.)
      --
      check (Pupil.nickname (the_Pupil'Access).all (0) = 'n',                  "the function of a member of an array type returns the pointer to the array");
      check (Pupil.nickname (the_Pupil'Access).all (3) = 'k',                  "which has each element");
      check (Pupil.nickname (the_Pupil'Access).all (4) = nul,                  "and the nul after them");
      check (Pupil.triple   (the_Pupil'Access).all (1) = 5,                    "and so does that of an array of numbers");

      Pupil.nickname (the_Pupil'Access).all (0) := 'N';

      check (nickname_of (the_Pupil'unchecked_Access) = "Nick....",            "an element is set through that pointer");

      --  The function by which the core sets the member is beside the procedure, and takes the array itself, which
      --  the wrapper copies as a string of C: one element fewer than the array has, and a nul.
      --
      Pupil.set_nickname (the_Pupil, nickname => the_Nick);

      check (nickname_of (the_Pupil'unchecked_Access) = "zzzzzzz.",            "the function which sets the member takes an array of its type");

      the_Nick := [others => nul];

      check (nickname_of (the_Pupil'unchecked_Access) = "zzzzzzz.",            "which it copies");

      check (Pupil.letter (the_Pupil'Access) = 'l',                            "a member which is one character is read as that");
      check (Pupil.number (the_Pupil'Access) = 5,                              "and one which is a number");

      Pupil.destruct_0 (the_Pupil);
   end the_Functions_themselves;


   the_Arrays_which_a_Class_adds_are_set :
   declare
      the_Pupil : aliased Pupil.Item;
      Raised    :         Natural := 0;
      Sliced    : constant String := "xxabxx";
   begin
      Pupil.set_grade (the_Pupil, "g2");

      check (grade_of (the_Pupil'unchecked_Access) = "g2..",                   "an array which a derived class adds is set to a string of Ada");
      check (String'(Pupil.grade (the_Pupil'Access)) = "g2",                   "and read as it was set");

      Pupil.set_grade (the_Pupil, "abcd");

      check (grade_of (the_Pupil'unchecked_Access) = "abcd",                   "a string which fills its array is held with no nul");
      check (String'(Pupil.grade (the_Pupil'Access)) = "abcd",                 "and is read to the end of the array");
      check (full_of  (the_Pupil'unchecked_Access) = "full",                   "what follows the array is as it was");

      begin
         Pupil.set_grade (the_Pupil, "abcde");
      exception
         when Constraint_Error =>
            Raised := Raised + 1;
      end;

      check (Raised = 1,                                                       "a string which is longer than its array raises 'Constraint_Error'");
      check (grade_of (the_Pupil'unchecked_Access) = "abcd",                   "and nothing of the array is set: it is not cut");

      Pupil.set_grade (the_Pupil, "a");

      check (grade_of (the_Pupil'unchecked_Access) = "a...",                   "a shorter string leaves nothing of a longer one after it");

      Pupil.set_grade (the_Pupil, "");

      check (grade_of (the_Pupil'unchecked_Access) = "....",                   "the string of no characters sets every element to a nul");
      check (String'(Pupil.grade (the_Pupil'Access)) = "",                     "and is what is then read");

      Pupil.set_grade (the_Pupil, Sliced (3 .. 4));

      check (grade_of (the_Pupil'unchecked_Access) = "ab..",                   "a slice is set by its characters, whatever its bounds");

      Pupil.set_grade (the_Pupil, "a" & Zero & "b");

      check (grade_of (the_Pupil'unchecked_Access) = "a.b.",                   "a nul within the string is held as any character");
      check (String'(Pupil.grade (the_Pupil'Access)) = "a",                    "and ends what is read");

      Pupil.set_grade (the_Pupil, Character'Val (16#E2#) & Character'Val (16#82#) & Character'Val (16#AC#));

      check (grade_of (the_Pupil'unchecked_Access) = "<E2><82><AC>.",          "bytes above 127 are held as they are");

      Pupil.set_full (the_Pupil, "FOUR");

      check (full_of (the_Pupil'unchecked_Access) = "FOUR",                    "an array which is followed by a character is filled");

      --  A member of an array type of its own has two subprograms 'set_<name>', the core's, which takes the array,
      --  and the procedure, which takes a string: a string literal is either, so the parameter is named.
      --
      Pupil.set_nickname (the_Pupil, to => "nicky");

      check (nickname_of (the_Pupil'unchecked_Access) = "nicky...",            "an array of a typedef is set");
      check (String'(Pupil.nickname (the_Pupil'Access)) = "nicky",             "and read");

      Pupil.set_full_nickname (the_Pupil, to => "EIGHTFUL");

      check (full_nickname_of (the_Pupil'unchecked_Access) = "EIGHTFUL",       "and filled");

      begin
         Pupil.set_full_nickname (the_Pupil, to => "NINE long");
      exception
         when Constraint_Error =>
            Raised := Raised + 1;
      end;

      check (Raised = 2,                                                       "a longer string raises there too");
      check (full_nickname_of (the_Pupil'unchecked_Access) = "EIGHTFUL",       "and sets nothing");

      Pupil.set_wide (the_Pupil, "w" & Euro);

      check (wide_of (the_Pupil'unchecked_Access) = "w<20AC>..",               "an array of wide characters is set");
      check (Wide_String'(Pupil.wide (the_Pupil'Access)) = "w" & Euro,         "and read");

      Pupil.set_full_wide (the_Pupil, "WIDE");

      check (full_wide_of (the_Pupil'unchecked_Access) = "WIDE",               "and filled");

      begin
         Pupil.set_full_wide (the_Pupil, "WIDER");
      exception
         when Constraint_Error =>
            Raised := Raised + 1;
      end;

      check (Raised = 3,                                                       "a longer string of wide characters raises");
      check (full_wide_of (the_Pupil'unchecked_Access) = "WIDE",               "and sets nothing");

      Pupil.set_code_16 (the_Pupil, High & Low);

      check (code_16_of (the_Pupil'unchecked_Access) = "<D83D><DE00>..",       "an array of UTF-16 is set, a pair of surrogates as two units");

      Pupil.set_code_32 (the_Pupil, "s" & Smile);

      check (code_32_of (the_Pupil'unchecked_Access) = "s<1F600>..",           "and one of UTF-32, a character beyond 16 bits as one");
      check (Wide_Wide_String'(Pupil.code_32 (the_Pupil'Access)) = "s" & Smile,   "which is read");

      Pupil.set_units (the_Pupil, to => "ab");

      check (units_of (the_Pupil'unchecked_Access) = "ab..",                   "an array of a typedef of its character is set");

      Pupil.set_wide_nick (the_Pupil, to => "wn");

      check (wide_nick_of (the_Pupil'unchecked_Access) = "wn....",             "and one of a typedef of wide characters");

      Pupil.set_boxed (the_Pupil, "boxed");

      check (boxed_of (the_Pupil'unchecked_Access) = "boxed...",               "a 'std::array' of characters is set");

      Pupil.set_boxed (the_Pupil, "12345678");

      check (boxed_of (the_Pupil'unchecked_Access) = "12345678",               "and filled");
      check (String'(Pupil.boxed (the_Pupil'Access)) = "12345678",             "and read to its end");

      begin
         Pupil.set_boxed (the_Pupil, "123456789");
      exception
         when Constraint_Error =>
            Raised := Raised + 1;
      end;

      check (Raised = 4,                                                       "a longer string raises for it");

      check (afters_are_kept (the_Pupil'unchecked_Access) /= 0,                "the character which follows each array that may be filled is as it was");
      check (Pupil.number (the_Pupil'Access) = 5,                              "and so is the member which follows them all");

      Pupil.destruct_0 (the_Pupil);
   end the_Arrays_which_a_Class_adds_are_set;


   the_Strings_which_a_Class_adds_are_set :
   declare
      At_first : constant int := live_blocks;
   begin
      declare
         the_Pupil : aliased Pupil.Item;
      begin
         Pupil.set_motto (the_Pupil, "another motto");

         check (motto_of (the_Pupil'unchecked_Access) = "another motto",       "a 'std::string' which a derived class adds is set to a string of Ada");
         check (String'(Pupil.motto (the_Pupil'Access)) = "another motto",     "and read");

         Pupil.set_motto (the_Pupil, Long);

         check (String'(Pupil.motto (the_Pupil'Access)) = Long,                "a string which C++ allocates is set");

         Pupil.set_motto (the_Pupil, "not" & Zero & "cut");

         check (motto_of (the_Pupil'unchecked_Access) = "not.cut",             "a string of C++ is assigned every character, a nul among them");

         Pupil.set_motto (the_Pupil, "");

         check (motto_of (the_Pupil'unchecked_Access) = "",                    "and the string of no characters is set");

         Pupil.set_label (the_Pupil, Long);

         check (String'(Pupil.label (the_Pupil'Access)) = Long,                "a string of a typedef is set");

         Pupil.set_wide_motto (the_Pupil, wide_Long);

         check (Wide_String'(Pupil.wide_motto (the_Pupil'Access)) = wide_Long, "a 'std::wstring' is set");

         Pupil.set_wide_motto (the_Pupil, "w" & Euro);

         check (wide_motto_of (the_Pupil'unchecked_Access) = "w<20AC>",        "and set again");

         Pupil.set_motto_16 (the_Pupil, High & Low);

         check (motto_16_of (the_Pupil'unchecked_Access) = "<D83D><DE00>",     "a 'std::u16string' is set");

         Pupil.set_motto_32 (the_Pupil, long_32);

         check (Wide_Wide_String'(Pupil.motto_32 (the_Pupil'Access)) = long_32,   "and a 'std::u32string'");

         Pupil.set_motto_32 (the_Pupil, "s" & Smile);

         check (motto_32_of (the_Pupil'unchecked_Access) = "s<1F600>",         "which is set again");

         Pupil.destruct_0 (the_Pupil);
      end;

      check (live_blocks = At_first,                                           "C++ has freed every block which the strings of the object were assigned");
   end the_Strings_which_a_Class_adds_are_set;


   --  The forms and the procedures are no primitives of the class: each takes an object of the class or of one
   --  which is derived from it, in C++ or in Ada.
   --
   Classes_which_are_derived_from_the_Class :
   declare
      At_first : constant int := live_blocks;
   begin
      declare
         the_Graduate : aliased Graduate.Item;
         the_Heavy    : aliased Heavies.Heavy;
         the_Marked   : aliased Marked.Item;
         the_Shared   : aliased Shared.Item;
         Raised       :         Boolean := False;
      begin
         Graduate.set_thesis (the_Graduate, "on Ada");
         Graduate.set_title  (the_Graduate, Long);

         check (thesis_of (the_Graduate'unchecked_Access) = "on Ada..",        "what a class adds to a derived class is set");
         check (title_of  (the_Graduate'unchecked_Access) = Long,              "an array and a string");
         check (String'(Graduate.thesis (the_Graduate'Access)) = "on Ada",     "and read");

         Pupil.set_grade (the_Graduate, "G3");
         Pupil.set_motto (the_Graduate, "of a graduate");

         check (grade_of (Pupil.Item (the_Graduate)'unchecked_Access) = "G3..",   "what its base adds is set of an object of the class which is derived from it");
         check (String'(Pupil.motto (the_Graduate'Access)) = "of a graduate",  "and read of it");
         check (thesis_of (the_Graduate'unchecked_Access) = "on Ada..",        "what the class adds is as it was");

         Named.Text.set_code (the_Graduate, "GR");

         check (Named.Text.code (the_Graduate) = "GR",                         "and a component of the record of the first base is set and read");

         Pupil.set_grade (the_Heavy, "H4");
         Pupil.set_motto (the_Heavy, Long);

         check (grade_of (Pupil.Item (the_Heavy)'unchecked_Access) = "H4..",   "a member is set of an object of a type which is derived in Ada");
         check (String'(Pupil.motto (the_Heavy'Access)) = Long,                "and read of it");
         check (the_Heavy.Load = 40,                                           "whose own component is as it was");

         begin
            Pupil.set_grade (the_Heavy, "heavy");
         exception
            when Constraint_Error =>
               Raised := True;
         end;

         check (Raised,                                                        "a longer string raises for such an object too");

         --  The class has a function of the name which the procedure would have, so the procedure is prefixed.
         --
         Marked.the_set_mark (the_Marked, "m2");
         Marked.set_mark     (the_Marked, 7);

         check (mark_of (the_Marked'unchecked_Access) = "m2..",                "a procedure whose name a function of the class has is prefixed");
         check (String'(Marked.mark (the_Marked'Access)) = "m2",               "and its member is read");
         check (Marked.number (the_Marked'Access) = 7,                         "the function of the class is as it was");

         Shared.set_tag  (the_Shared, "s2");
         Shared.set_note (the_Shared, Long);

         check (tag_of  (the_Shared'unchecked_Access) = "s2..",                "what a class with a virtual base adds is set");
         check (note_of (the_Shared'unchecked_Access) = Long,                  "an array and a string");
         check (String'(Shared.tag (the_Shared'Access)) = "s2",                "and read");

         Graduate.destruct_0 (the_Graduate);
         Pupil   .destruct_0 (Pupil.Item (the_Heavy));
         Marked  .destruct_0 (the_Marked);
         Shared  .destruct_0 (the_Shared);
      end;

      check (live_blocks = At_first,                                           "C++ has freed every block which the strings of those objects were assigned");
   end Classes_which_are_derived_from_the_Class;


   --  A smart pointer has the members of what it points to, each by a function of the wrapper which reads it and
   --  one which sets it: the forms and the procedures are as those of a class which adds the members.
   --
   the_Members_which_a_smart_Pointer_reaches :
   declare
      At_first : constant int := live_blocks;
   begin
      declare
         the_Handle : aliased Handle.Item := Handle.construct;
         the_Held   : constant Thing.Pointer := held_by (the_Handle'unchecked_Access);
         Raised     :          Natural       := 0;
      begin
         check (String'(Handle.code (the_Handle)) = "c1",                      "a member which a smart pointer reaches is read as a string of Ada");
         check (String'(Handle.full (the_Handle)) = "full",                    "an array which its string fills to its end, and no further");
         check (String'(Handle.nickname (the_Handle)) = "nick",                "an array of a typedef");
         check (Wide_String'(Handle.wide (the_Handle)) = "w1",                 "one of wide characters");
         check (String'(Handle.label (the_Handle)) = "a label",                "a 'std::string'");
         check (Wide_String'(Handle.wide_label (the_Handle)) = "a wide label", "a 'std::wstring'");
         check (String'(Handle.title (the_Handle)) = "a title",                "a pointer to characters");
         check (String'(Handle.fixed (the_Handle)) = "fix",                    "and a constant array");

         check (Handle.nickname (the_Handle).all (0) = 'n',                    "the function of a member of an array type returns the pointer to the array");
         check (Handle.number (the_Handle) = 3,                                "and that of a number the number");

         Handle.set_code (the_Handle, "c2");

         check (thing_code_of (the_Held) = "c2..",                             "an array is set through the smart pointer");
         check (Thing.Text.code (the_Held.all) = "c2",                         "as the object which is pointed to has it");

         Handle.set_full (the_Handle, "FOUR");

         check (thing_full_of (the_Held) = "FOUR",                             "and filled");

         begin
            Handle.set_full (the_Handle, "FIVE!");
         exception
            when Constraint_Error =>
               Raised := Raised + 1;
         end;

         check (Raised = 1,                                                    "a longer string raises 'Constraint_Error'");
         check (thing_full_of (the_Held) = "FOUR",                             "and nothing of the array is set");

         Handle.set_nickname (the_Handle, to => "handled!");

         check (thing_nickname_of (the_Held) = "handled!",                     "an array of a typedef is filled");

         Handle.set_wide (the_Handle, "w" & Euro);

         check (thing_wide_of (the_Held) = "w<20AC>..",                        "an array of wide characters is set");

         begin
            Handle.set_wide (the_Handle, "wider");
         exception
            when Constraint_Error =>
               Raised := Raised + 1;
         end;

         check (Raised = 2,                                                    "and a longer string raises for it");
         check (thing_afters_are_kept (the_Held) /= 0,                         "the character which follows each array is as it was");

         Handle.set_label      (the_Handle, Long);
         Handle.set_wide_label (the_Handle, wide_Long);

         check (thing_label_of (the_Held) = Long,                              "a 'std::string' is set through the smart pointer");
         check (Wide_String'(Handle.wide_label (the_Handle)) = wide_Long,      "and a 'std::wstring'");

         --  A smart pointer which is declared ahead of what it points to, and whose type is not limited.
         --
         declare
            the_Early : aliased Early.Item := Early.construct;
         begin
            point_to (the_Early'unchecked_Access, the_Held);

            check (String'(Early.code (the_Early)) = "c2",                     "a smart pointer which is declared ahead of its class reads the member");

            Early.set_code  (the_Early, "e3");
            Early.set_label (the_Early, "early");

            check (thing_code_of  (the_Held) = "e3..",                         "and sets it");
            check (thing_label_of (the_Held) = "early",                        "an array and a string");
         end;

         Handle.destruct_0 (the_Handle);
      end;

      --  A smart pointer whose type is tagged: its forms and its procedures are no primitives of it.
      --
      declare
         the_Guide  : aliased Guide.Item;
         its_Thing  : constant Thing.Pointer := guided_by (the_Guide'unchecked_Access);
         Raised     :          Boolean       := False;
      begin
         check (String'(Guide.full (the_Guide'Access)) = "full",               "a smart pointer with virtual functions reads the member, to its end");

         Guide.set_code  (the_Guide, "g4");
         Guide.set_label (the_Guide, Long);

         check (thing_code_of  (its_Thing) = "g4..",                           "and sets it");
         check (thing_label_of (its_Thing) = Long,                             "an array and a string");

         begin
            Guide.set_code (the_Guide, "guide");
         exception
            when Constraint_Error =>
               Raised := True;
         end;

         check (Raised,                                                        "a longer string raises");
         check (Guide.steps (the_Guide'Access) = 4,                            "its virtual function is as it was");

         Guide.destruct_0 (the_Guide);
      end;

      check (live_blocks = At_first,                                           "C++ has freed every block which the strings of the object were assigned");
   end the_Members_which_a_smart_Pointer_reaches;


   a_smart_Pointer_to_a_derived_Class :
   declare
      At_first : constant int := live_blocks;
   begin
      declare
         the_Tutor : aliased Tutor.Item := Tutor.construct;
         its_Pupil : constant Pupil.Pointer := pupil_of (the_Tutor'unchecked_Access);
         Raised    :          Boolean       := False;
      begin
         check (String'(Tutor.grade (the_Tutor)) = "g1",                       "a smart pointer to a derived class reads what that class adds");
         check (String'(Tutor.full  (the_Tutor)) = "full",                     "an array which is filled to its end");
         check (String'(Tutor.code  (the_Tutor)) = "N1",                       "and what its base has");
         check (String'(Tutor.kept  (the_Tutor)) = "kept",                     "and what is not to be set");
         check (Wide_Wide_String'(Tutor.motto_32 (the_Tutor)) = "thirty-two",  "and a string of UTF-32");

         Tutor.set_grade (the_Tutor, "t2");
         Tutor.set_code  (the_Tutor, "T2");
         Tutor.set_motto (the_Tutor, Long);

         check (grade_of (its_Pupil) = "t2..",                                 "and sets what the class adds");
         check (Named.Text.code (its_Pupil.all) = "T2",                        "what its base has");
         check (String'(Pupil.motto (its_Pupil)) = Long,                       "and a 'std::string'");

         begin
            Tutor.set_grade (the_Tutor, "tutor");
         exception
            when Constraint_Error =>
               Raised := True;
         end;

         check (Raised,                                                        "a longer string raises");
         check (grade_of (its_Pupil) = "t2..",                                 "and sets nothing");
         check (afters_are_kept (its_Pupil) /= 0,                              "the character which follows each array is as it was");

         Tutor.destruct_0 (the_Tutor);
      end;

      check (live_blocks = At_first,                                           "C++ has freed every block which the strings of the object were assigned");
   end a_smart_Pointer_to_a_derived_Class;

   finish;
end Tester;
