with
     values.Binding,
     values.Point,
     values.Glyph,
     values.Runes,
     values.Tagged_8,
     values.Held_8,
     values.Static_8,
     values.Sized_8,
     values.Dt_holder,
     values.Dt_spot,

     swig.Pointers,

     Callbacks,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  References, pointers, enumerations, plain structures and callbacks.
--
is
   use values,
       values.Binding,
       interfaces.C,
       Checks;

begin
   references_and_pointers :
   declare
      I    : aliased int    := 41;
      J    : aliased int    := 5;
      A, B : aliased double := 1.5;
   begin
      increment (I'unchecked_Access);
      check (I = 42,                             "a value is changed through a reference");
      check (twice (I'unchecked_Access) = 84,    "a value is read through a constant reference");

      B := 9.25;
      check (largest (A'unchecked_Access, B'unchecked_Access).all = 9.25,   "a reference is returned");

      swap_ints (I'unchecked_Access, J'unchecked_Access);
      check (I = 5 and J = 42,                   "two values are swapped through pointers");
   end references_and_pointers;

   enumerations :
   begin
      check (next (Red)   = Green,               "an enumeration is passed and returned");
      check (next (Green) = Blue,                "a literal with a value of its own");
      check (value_of (Green) = 5,               "C++ sees the value which the literal was given");
      check (value_of (Blue)  = 6,               "and the value of the literal after it");
   end enumerations;

   structures :
   declare
      P : aliased Point.Item := make_point (3, 4);
   begin
      check (P.x = 3 and P.y = 4,                "a structure is returned by value");
      check (manhattan (P) = 7,                  "a structure is passed by value");

      shift (P'unchecked_Access, 10, 20);
      check (P.x = 13 and P.y = 24,              "a structure is changed through a pointer");
   end structures;

   functions_called_by_Cpp :
   begin
      check (apply     (add'Access,      3, 4) = 7,    "C++ calls a C++ function through a pointer given by Ada");
      check (apply     (Callbacks.multiply'Access, 3, 4) = 12,   "C++ calls an Ada function");
      check (apply_raw (Callbacks.multiply'Access, 5, 6) = 30,   "C++ calls an Ada function through a pointer type with no typedef");
   end functions_called_by_Cpp;

   wide_Characters :
   declare
      the_Glyph : aliased Glyph.Item := Glyph.construct (wchar_t'Val (16#E9#), 2);
   begin
      --  (Until 2026-11-28 a wide character had no typemaps of its own, and was taken for a class: the wrapper took
      --  a pointer where Ada gives the character, and read through the character as an address.)
      --
      check (wchar_t'Pos (after_wide (wchar_t'Val (97))) = 98,          "a wide character is passed by value, and returned");
      check (wide_code (wchar_t'Val (16#20AC#)) = 16#20AC#,             "one which is beyond a byte among them");
      check (wchar_t'Pos (the_Glyph.sign) = 16#E9# and the_Glyph.step = 2,   "a constructor takes one");
      check (wchar_t'Pos (Glyph.stepped (the_Glyph, wchar_t'Val (97))) = 99,   "and so does a member function");
      check (wchar_t'Pos (Glyph.first) = 97,                           "a static member function returns one");
   end wide_Characters;

   characters_of_UTF_16_and_UTF_32 :
   declare
      use swig.Pointers;

      the_Runes : aliased Runes.Item := (small => char16_t'Val (97),
                                         large => char32_t'Val (16#1F600#),
                                         word  => [char16_t'Val (120), char16_t'Val (16#20AC#), char16_t'Val (0)],
                                         count => 3);
      the_Text  : constant char16_t_Pointer := text_16;
      wide_Text : constant char32_t_Pointer := text_32;
   begin
      --  (Until 2026-11-28 'char16_t' and 'char32_t' were types which are not known: a function which takes one was
      --  left out, and so was a member of a structure, whose record was then smaller than the structure.)
      --
      check (char16_t'Pos (after_16 (char16_t'Val (16#20AB#))) = 16#20AC#,   "a character of UTF-16 is passed by value, and returned");
      check (char32_t'Pos (after_32 (char32_t'Val (16#1F5FF#))) = 16#1F600#,   "and so is one of UTF-32, beyond 16 bits");

      check (int (Runes.Item'Size / 8) = size_of_runes,                "a structure with members of them has the size which C++ has");
      check (large_of (the_Runes'unchecked_Access) = 16#1F600#,        "and C++ reads a member which Ada set");
      check (word_of (the_Runes'unchecked_Access, 1) = 16#20AC#,       "and an element of a member which is an array of them");

      check (length_16 (the_Text) = 3 and char16_t'Pos (the_Text.all) = 97,   "a string of UTF-16 is reached through a pointer");
      check (char16_t'Pos (c_char16_t_Pointers.Value (the_Text) (2)) = 16#20AC#,   "whose characters are read");
      check (length_32 (wide_Text) = 2 and char32_t'Pos (c_char32_t_Pointers.Value (wide_Text) (1)) = 16#1F600#,   "and so is one of UTF-32");

      check (char16_t'Pos (euro_16) = 16#20AC# and char32_t'Pos (grin_32) = 16#1F600#,   "constants of them are given by their positions");

      --  A '#define' has its type from its value. (Until 2026-11-28 the core wrote each character with a prefix as a
      --  wide one, so 'MARK_16' and 'FACE_32' were each a 'wchar_t'; and it kept the last byte of a hexadecimal
      --  escape, so 'FACE_32' and 'EURO_WIDE' were the characters 0 and 16#AC#, with no warning.)
      --
      check (char16_t'Pos (MARK_16) = c_mark_16 and Boolean (mark_is_of_16),   "a '#define' of a character of UTF-16 is of that type");
      check (char32_t'Pos (FACE_32) = c_face_32 and c_face_32 = 16#1F600#,  "and one of UTF-32, by a hexadecimal escape of more than a byte");
      check (wchar_t'Pos (EURO_WIDE) = c_euro_wide,                     "as is a wide one, which is of its own type");
   end characters_of_UTF_16_and_UTF_32;

   characters_of_UTF_8 :
   declare
      the_Tagged : constant Tagged_8.Item := (tag => 'q', value => 5);
   begin
      --  A character of UTF-8 ('char8_t' of C++20) is a 'char' in Ada, and a string of them is a string. (Until
      --  2026-11-29 the type was not known: each function here was left out, the structure lost its member, and a
      --  '#define' of such a character was a 'wchar_t'.)
      --
      check (MARK_8 = 'c' and Boolean (mark_is_of_8),                   "a '#define' of a character of UTF-8 is a 'char'");
      check (high_8 = 'h',                                              "and so is a constant of one");
      check (next_8 ('a') = 'b',                                        "which is passed and returned by value");
      check (length_8 (text_8) = 3 and String'(interfaces.C.Strings.Value (text_8)) = "abc",   "a string of UTF-8 is a string");
      check (tag_of (the_Tagged) = 'q',                                 "and a member of one has its place in a structure");
   end characters_of_UTF_8;

   typedefs_of_a_Character_of_UTF_8 :
   declare
      the_Held : aliased Held_8.Item;
   begin
      --  A typedef of 'char8_t' is a 'char' too, and 'char8_t' is still one in what follows it. (Until 2026-12-11 such a
      --  typedef was a structure which is declared and not defined, and so was 'char8_t' from then on: each function
      --  here took an address, where the wrapper has one byte, and the structure was one which C++ alone makes.)
      --
      check (next_unit ('a') = 'b',                                     "a typedef of a character of UTF-8 is a 'char', passed and returned by value");
      check (after_them ('a') = 'b' and next_8 ('y') = 'z',             "and 'char8_t' itself is still one, after its typedefs");
      check (again_unit ('a') = 'd' and coded ('a') = 'e',              "as are a typedef of the typedef, and an alias");
      check (stamped ('a') = 'c',                                       "and a typedef of a namespace");
      check (         length_of (same_text (text_8)) = 3
             and then String'(interfaces.C.Strings.Value (same_text (text_8))) = "abc",
                                                                        "a typedef of a pointer to one is a string");
      check (first_of (text_8) = 'a',                                   "as is a pointer to a typedef of one");

      fill_held (the_Held'unchecked_Access);

      check (Held_8.Item'Size / 8 = Integer (size_of_held),             "a structure with members of them is a record, of the size of C++");
      check (         the_Held.i = 'i' and then the_Held.u = 'u' and then the_Held.v = 'v'
             and then the_Held.g = 'g' and then the_Held.after = 7,     "each member has its place: a typedef of the class, of the module, of a typedef, and 'char8_t'");
      check (the_Held.l (0) = 'w' and the_Held.l (3) = 'z',             "as has a member which is a typedef of an array of them");
      check (Held_8.raised (the_Held, by => char'Val (2)) = 'k',        "a member function takes and returns the typedef of its class");

      the_Held.u     := 'U';
      the_Held.l (3) := 'Z';
      check (held_sum (the_Held'unchecked_Access) =   Character'Pos ('i') + Character'Pos ('U') + Character'Pos ('v')
                                                    + Character'Pos ('Z') + Character'Pos ('g') + 7,
                                                                        "and C++ reads what Ada wrote into two of them");
   end typedefs_of_a_Character_of_UTF_8;

   casts_to_a_Character_of_UTF_8 :
   begin
      --  (Until 2026-12-11 such a '#define' was no constant, and nothing was said.)
      --
      check (CAST_8 = 'e' and interfaces.C.char'Pos (CAST_8) = position_of_cast_8,
                                                                        "'#define ((char8_t) u8'e')' is a constant of 'char'");
      check (CAST_UNIT_8 = 'f' and interfaces.C.char'Pos (CAST_UNIT_8) = position_of_cast_unit_8,
                                                                        "one which is cast to a typedef of 'char8_t' is of the typedef");
      check (interfaces.C.char'Pos (CAST_HIGH_8) = position_of_cast_high_8 and interfaces.C.char'Pos (CAST_HIGH_8) = 233,
                                                                        "and a number beyond 127 which is cast to one is the character of that position");
   end casts_to_a_Character_of_UTF_8;

   values_of_a_Character_of_UTF_8 :
   begin
      --  (Until 2026-12-11 each was worked out as a 'char' with a sign is: 'const int int_of_cast_8 = (char8_t) 200;'
      --  was -56, where C++ has 200.)
      --
      check (int_of_cast_8 = 200 and int_of_cast_8 = value_of_int_of_cast_8,
                                                                        "a cast to 'char8_t' within the value of another constant has no sign");
      check (int_of_cast_unit_8 = 200 and int_of_cast_unit_8 = value_of_int_of_cast_unit_8,
                                                                        "nor has one to a typedef of it");
      check (int_of_cast_again_8 = 200 and int_of_cast_again_8 = value_of_int_of_cast_again_8,
                                                                        "nor one to a typedef of that typedef");
      check (int_of_call_8 = 200 and int_of_call_8 = value_of_int_of_call_8,
                                                                        "nor one which is written as a call");
      check (int_of_static_8 = 200 and int_of_static_8 = value_of_int_of_static_8,
                                                                        "nor a 'static_cast'");
      check (int_of_sum_8 = 300 and int_of_sum_8 = value_of_int_of_sum_8,
                                                                        "and what is added to one is added to a number with no sign");
      check (interfaces.C.char'Pos (top_8) = 200 and interfaces.C.char'Pos (top_8) = value_of_top_8,
                                                                        "a constant of 'char8_t' beyond 127 is the character of that position");
      check (interfaces.C.char'Pos (top_unit_8) = 201 and interfaces.C.char'Pos (top_unit_8) = value_of_top_unit_8,
                                                                        "and so is one of a typedef of it");
      check (int_after_top_8 = 201 and int_after_top_8 = value_of_int_after_top_8,
                                                                        "a constant which names one has its value with no sign");
      check (int_after_top_unit_8 = 202 and int_after_top_unit_8 = value_of_int_after_top_unit_8,
                                                                        "and so has one which names one of a typedef");
      check (SUM_OF_CAST_8 = 201 and SUM_OF_CAST_8 = value_of_SUM_OF_CAST_8,
                                                                        "a '#define' which adds to such a cast");
      check (CONSTANT_OF_CAST_8 = 200,                                  "and a '%constant' of one");
      check (Marks_8'Enum_Rep (high_mark_8) = 200 and Marks_8'Enum_Rep (high_mark_8) = value_of_high_mark_8,
                                                                        "a literal of an enumeration which is such a cast");
      check (the_high_mark_8 = high_mark_8 and the_low_mark_8 = low_mark_8,
                                                                        "which C++ returns as Ada has it");
      check (Static_8.held = 200 and Static_8.held = value_of_static_held,
                                                                        "a static member of a class which is such a cast");
      check (interfaces.C.char'Pos (Static_8.unit) = 200 and interfaces.C.char'Pos (Static_8.unit) = value_of_static_unit,
                                                                        "one which is a 'char8_t' beyond 127");
      check (Static_8.after = 201 and Static_8.after = value_of_static_after,
                                                                        "and one which names that member");
   end values_of_a_Character_of_UTF_8;

   enumerations_of_a_Character_of_UTF_8 :
   declare
      the_Sized : aliased Sized_8.Item;
   begin
      --  (Until 2026-12-11 each was of the size of an 'int'.)
      --
      check (bits_of_char8 = By_char8'Object_Size and bits_of_unit8 = By_unit8'Object_Size and By_char8'Object_Size = 8,
                                                                        "an enumeration of 'char8_t', and of a typedef of it, is of one byte");
      sized_8_fill (the_Sized'unchecked_Access);
      check (the_Sized.first = c8_high and the_Sized.second = unit_high and the_Sized.after = 'z',
                                                                        "members of them are read as C++ wrote them");
      the_Sized.first  := c8_low;
      the_Sized.second := unit_low;
      check (sized_8_sum (the_Sized'unchecked_Access) = 2 + Character'Pos ('z'),
                                                                        "and C++ reads what Ada wrote");
      check (By_char8'Enum_Rep (c8_high) = 200 and a_sized_8 = c8_high,   "a literal beyond 127 is that number, and a variable of one is read");
      check (other_8 (c8_low) = c8_high and other_8 (c8_high) = c8_low,   "and one is passed and returned");
   end enumerations_of_a_Character_of_UTF_8;

   a_ret_Typemap :
   begin
      --  (Until 2026-11-28 the typemap was sought and never written.)
      --
      check (returns_counted = 0,                                      "a function with a 'ret' typemap has not been called");
      check (counted = 7 and returns_counted = 1,                      "its typemap runs when it returns");
      check (counted = 7 and returns_counted = 2,                      "each time");
   end a_ret_Typemap;


   types_which_decltype_gives :
   declare
      use type values.Dt_tint;

      X, Y : aliased int := 3;
      Held : aliased Dt_holder.Item;
   begin
      check (dt_second.all = 5 and dt_rows (0) = 14 and dt_rows (2) = 16,
                                                                       "'decltype' of a pointer is a pointer, and of an array an array");
      check (dt_call (21) = 42 and dt_thrice (5) = 15,                 "and of a function, one which is pointed to, or declared");
      dt_reset (dt_base'Access);
      check (    dt_base = 70 and dt_named.all = 70 and dt_named_again.all = 70
             and dt_bracketed.all = 70,                                "and of a reference, or of a name in brackets, a reference");
      check (dt_untouched = 9 and dt_read (dt_untouched'Access) = 9,   "what it names has the type which it had");
      check (dt_last (dt_rows (0)'Access).all = 16,                    "a parameter which is an array, and a result which is a pointer");
      check (dt_other (dt_red) = dt_blue and dt_other (dt_blue) = dt_red and dt_moved ((z => 4)).z = 14,
                                                                       "and an enumeration, and a structure, of a namespace");
      Y          := 5;
      Held.link  := X'unchecked_Access;
      Held.next  := Y'unchecked_Access;
      Held.row   := (1, 2, 6);
      Held.after := interfaces.C.char'Val (1);
      check (dt_sum (Held'unchecked_Access) = 3 + 50 + 600 + 1,                  "members of such types have their places");
   end types_which_decltype_gives;

   finish;
end Tester;
