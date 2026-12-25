with
     wide_string_forms.Binding,
     wide_string_forms.Herald.Guards,
     wide_string_forms.Tag16,

     Criers,

     swig.Pointers,
     interfaces.C,
     ada.Strings.wide_fixed,

     Checks;


procedure Tester
--
--  The forms of subprograms which take and return a string of Ada ('-thicken'), where the subprogram itself takes or
--  returns a string of wide characters of C: a 'Wide_String' for a string of 'wchar_t' and for one of 'char16_t',
--  and a 'Wide_Wide_String' for one of 'char32_t'. Each is beside the subprogram, and has its name.
--
is
   use wide_string_forms,
       wide_string_forms.Binding,
       interfaces.C,
       Checks;

   Euro   : constant Wide_Character      := Wide_Character'Val      (16#20AC#);
   High   : constant Wide_Character      := Wide_Character'Val      (16#D83D#);      -- The two units of UTF-16
   Low    : constant Wide_Character      := Wide_Character'Val      (16#DE00#);      -- which stand for the character below.
   Smile  : constant Wide_Wide_Character := Wide_Wide_Character'Val (16#1F600#);     -- A character beyond 16 bits.

   Long   : constant Wide_String         := ada.Strings.wide_fixed."*" (40, "abcdefghij");

begin
   strings_of_wchar_t :
   declare
      Greeting : constant Wide_String := wide_greeting;
      Nothing  : constant Wide_String := wide_nothing;
      Empty    : constant Wide_String := wide_empty;
   begin
      check (wide_length ("abc") = 3,                                         "a string of wide characters is given");
      check (wide_at ("a" & Euro & "b", 1) = 16#20AC#,                        "each character with its position");
      check (Greeting'Length = 11 and then Greeting (11) = Euro,              "one is returned");
      check (Greeting (3) = Wide_Character'Val (16#FC#),                      "with a character of Latin-1");
      check (Greeting'First = 1,                                              "a result begins at one");
      check (Nothing'Length = 0,                                              "a null pointer is the empty string");
      check (Empty'Length = 0,                                                "as a string of no characters is");
      check (wide_echo ("a" & Euro & "b") = "a" & Euro & "b",                 "one is given and returned");
      check (wide_echo ("") = "",                                             "an empty string is given");
      check (wide_echo (Long) = Long,                                         "a long string");
      check (wide_echo (Long (3 .. 5)) = "cde",                               "a slice");
      check (wide_length ("ab" & Wide_Character'Val (0) & "cd") = 2,          "a string ends at a nul, as one of C does");
      check (wide_count ("banana", 'a') = 3,                                  "a pointer which is not to a constant is a string which is read");
      check (wide_text_length ("abcd") = 4,                                   "a typedef of the pointer is given as a string");
      check (Wide_String'(wide_text_of (1)) = "one",                          "and returned as one");
   end strings_of_wchar_t;


   --  A 'wchar_t' is of 32 bits here, and a 'Wide_Character' of 16: a string with a character beyond those has no
   --  'Wide_String'. The form says so, where 'interfaces.C.to_Ada' would give another character in its place.
   --
   a_character_beyond_16_bits :
   declare
      the_Pointer : constant swig.Pointers.wchar_t_Pointer := wide_beyond;
      Raised      :          Boolean                       := False;
   begin
      check (wide_at (the_Pointer, 1) = 16#1F600#,                            "the function itself returns the pointer, beside its form");

      begin
         declare
            Unused : constant Wide_String := wide_beyond with Unreferenced;
         begin
            null;
         end;
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                          "a character which a 'Wide_String' cannot hold raises 'Constraint_Error'");
   end a_character_beyond_16_bits;


   strings_of_UTF_16 :
   declare
      Pair : constant Wide_String := pair_16;
   begin
      check (units_of ("abc") = 3,                                            "a string of UTF-16 is given");
      check (Pair'Length = 4 and then Pair (2) = High and then Pair (3) = Low,   "one is returned, a character beyond 16 bits as its two units");
      check (unit_at ("a" & High & Low, 1) = 16#D83D#,                        "and given so");
      check (echo_16 (Pair) = Pair,                                           "one is given and returned");
      check (echo_16 ("") = "",                                               "an empty one");
   end strings_of_UTF_16;


   strings_of_UTF_32 :
   declare
      Smiling : constant Wide_Wide_String := smile_32;
      Nothing : constant Wide_Wide_String := nothing_32;
   begin
      check (points_of ("abc") = 3,                                           "a string of UTF-32 is given");
      check (Smiling'Length = 3 and then Smiling (2) = Smile,                 "one is returned, with a character beyond 16 bits");
      check (point_at ("a" & Smile, 1) = 16#1F600#,                           "and given so");
      check (echo_32 (Smiling) = Smiling,                                     "one is given and returned");
      check (Nothing'Length = 0,                                              "a null pointer is the empty string");
   end strings_of_UTF_32;


   several_kinds :
   declare
      the_Units : aliased char16_array := to_C (Wide_String'("xy"));
   begin
      check (mixed ("a", "bc", "def", "ghij") = 4321,                         "a string of each kind in one function");

      check (which (String'("x"))           = 1,                              "of the functions of one name, that of a 'String'");
      check (which (Wide_String'("x"))      = 2,                              "that of a 'Wide_String', which is the one of 'wchar_t'");
      check (which (Wide_Wide_String'("x")) = 4,                              "and that of a 'Wide_Wide_String'");
      check (which (the_Units (the_Units'First)'unchecked_Access) = 3,        "the one of UTF-16 has no form, and is called by the pointer");
   end several_kinds;


   --  The header counts each block which C++ allocates.
   --
   results_which_the_caller_owns :
   declare
      Before      : constant int := live_blocks;
      the_Text    : aliased wchar_array := to_C (Wide_String'("ab"));
      the_Pointer : swig.Pointers.wchar_t_Pointer;
      the_Points  : swig.Pointers.char32_t_Pointer;
      Raised      : Boolean := False;
   begin
      check (wide_made ("ab", 3) = "ababab",                                  "a result which the caller owns is returned as a string");
      check (live_blocks = Before,                                            "and is freed once it is copied");
      check (wide_made (Long, 2) = Long & Long,                               "a long one");
      check (live_blocks = Before,                                            "which is freed too");

      the_Pointer := wide_made (the_Text (the_Text'First)'unchecked_Access, 2);
      check (live_blocks = Before + 1,                                        "the function itself gives the pointer, which the caller owns");
      check (wide_length (the_Pointer) = 4,                                   "with its characters");
      free_wide_made (the_Pointer);
      check (live_blocks = Before,                                            "and frees by the procedure of the package");

      begin
         declare
            Unused : constant Wide_String := wide_made_beyond with Unreferenced;
         begin
            null;
         end;
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                          "a result with a character which a 'Wide_String' cannot hold raises");
      check (live_blocks = Before,                                            "and is freed all the same");

      the_Points := made_32;
      check (point_at (the_Points, 1) = Character'Pos ('k'),                  "a function whose result nothing says how to free has no form, and returns the pointer");
      unmake_32 (the_Points);
      check (live_blocks = Before,                                            "which the caller frees as the library says");
   end results_which_the_caller_owns;


   a_class :
   declare
      the_Tag : constant Tag16.Item := (number => 5);
   begin
      check (Tag16.measure (the_Tag, "abc") = 8,                              "a member function takes a string of UTF-16");
      check (Wide_String'(Tag16.label (the_Tag)) = "tag",                     "and returns one");
   end a_class;


   a_class_with_virtual_functions :
   declare
      the_Herald   : aliased Herald.Item  := Herald.construct;
      herald_Guard :         Herald.Guards.Guard (the_Herald'Access) with Unreferenced;

      the_Crier    : aliased Criers.Crier := (Herald.construct with null record);
      crier_Guard  :         Herald.Guards.Guard (the_Crier'Access) with Unreferenced;
   begin
      check (Wide_String'(Herald.motto (the_Herald'Access)) = "heard",        "a virtual function returns a string of wide characters");
      check (Wide_String'(the_Herald.motto) = "heard",                        "in the prefixed form too");
      check (Herald.weigh (the_Herald'Access, "four") = 4,                    "a virtual function takes one");
      check (Wide_Wide_String'(Herald.seal (the_Herald'Access)) = "plain",    "a virtual function returns a string of UTF-32");
      check (Herald.announce (the_Herald'Access, "abc") = 30,                 "a function which is not virtual takes a string");
      check (Herald.repeat (the_Herald'Access, "a" & Euro) = "a" & Euro,      "and returns one");
      check (Wide_String'(Herald.kind) = "herald",                            "a function of the class with no object returns one");

      check (Wide_String'(Herald.motto (the_Crier'Access)) = "cried " & Euro, "a form reaches a function which a type of Ada overrides");
      check (Wide_String'(motto_of (the_Crier'unchecked_Access)) = "cried " & Euro,   "as C++ does");
      check (Herald.weigh (the_Crier'Access, "four") = 8,                     "and one which takes a string");
      check (weighed (the_Crier'unchecked_Access, "sixsix") = 12,             "which C++ calls");
      check (Herald.announce (the_Crier'Access, "abc") = 60,                  "a function of the class calls what the type overrides");
      check (Wide_Wide_String'(Herald.seal (the_Crier'Access)) = "wax " & Smile,      "a string of UTF-32 which a type of Ada returns");
      check (Wide_Wide_String'(seal_of (the_Crier'unchecked_Access)) = "wax " & Smile,   "by C++ too");
      check (Herald.repeat (the_Crier'Access, "abc") = "abc",                 "what the type does not override is that of the class");
   end a_class_with_virtual_functions;

   finish;
end Tester;
