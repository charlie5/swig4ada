with
     constants.Binding,
     constants.Limits,
     constants.Packet,
     constants.Sprocket,

     swig,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Constants made by '#define' and by 'const', and enumerations:
--  plain, anonymous, used as flags, scoped, of one byte and nested in a class.
--
is
   use constants,
       constants.Binding,
       interfaces.C,
       Checks;

   use type swig.bool,
            Limits.Kind;

   True : constant swig.bool := swig.bool'Val (1);

   --  What must be no constant of the binding. Were one of these names declared by it, the two declarations would hide
   --  each other here, and this would not compile.
   --
   package not_Bound
   is
      UNDO_NOTHING : constant Boolean := Standard.True;     -- A cast to a pointer.
      UNDO_ALWAYS  : constant Boolean := Standard.True;
      AS_A_LEVEL   : constant Boolean := Standard.True;     -- A cast to an enumeration.
      level_of     : constant Boolean := Standard.True;     -- The name of a function,
      Level_type   : constant Boolean := Standard.True;     -- of a type,
      level_inline : constant Boolean := Standard.True;     -- and a reserved word.
   end not_Bound;

   use not_Bound;

begin
   defined_constants :
   begin
      check (COUNT = 12,                                            "an integer");
      check (SCALE = 2.5,                                           "a real number");
      check (String'(Strings.Value (NAME)) = "constants",           "a string");
      check (LETTER = 'x',                                          "a character");
      check (the_FLAGS = 19 and SHIFTED = 64,                       "expressions of bits");
      check (NEGATIVE = -7,                                         "a negative number");
      check (DERIVED = 25,                                          "an expression of another constant");
      check (limit = 100,                                           "a 'const int', which has no symbol in C++");
      check (epsilon = 0.25,                                        "a 'const double'");
   end defined_constants;

   plain_enumerations :
   declare
      the_Level : aliased Level := Low;
   begin
      check (level_number (Low) = -1 and level_number (Top) = 11,   "literals with a negative value, and one which follows a value");
      check (raise_level (Middle) = High,                           "an enumeration is passed and returned");

      set_level (the_Level'unchecked_Access, High);
      check (the_Level = High,                                      "and set through a pointer");

      top_level (the_Level'unchecked_Access);
      check (the_Level = Top,                                       "and through a reference");

      check (anonymous_five'Enum_Rep = 5,                           "an enumeration with no name");
   end plain_enumerations;

   flags :
   begin
      check (can (the_All, Write) = True,                           "a literal whose value is an expression of the others");
      check (can (Read,    Write) /= True,                          "literals used as flags");
   end flags;

   scoped_enumerations :
   begin
      check (mode_number (Automatic) = 7,                           "a literal of an 'enum class' is passed");
      check (next_mode (Off) = On,                                  "and returned");
   end scoped_enumerations;

   small_enumerations :
   declare
      the_Packet : aliased Packet.Item;
   begin
      check (small_number (Huge) = 200,                             "an enumeration of one byte is passed");

      packet_fill (the_Packet'unchecked_Access);
      check (the_Packet.first = Huge and the_Packet.second = Tiny,  "members of an enumeration of one byte");
      check (the_Packet.length = 5,                                 "and the member which follows them");

      the_Packet.second := Huge;
      check (packet_sum (the_Packet'unchecked_Access) = 405,        "C++ reads what Ada wrote to one");
   end small_enumerations;

   nested :
   begin
      check (Limits.clamp (100) = 64,                               "a static function of a class");
      check (Limits.kind_of (100) = Limits.Hard,                    "which returns an enumeration of the class");
      check (kind_number (Limits.Hard) = 3,                         "whose literal has a value of its own");
   end nested;

   written_constants :
   begin
      check (String'(Strings.Value (QUOTED)) = "a ""quoted"" word",                   "a string which holds quotes");
      check (String'(Strings.Value (QUOTED)) = Strings.Value (quoted_text),           "is the string which C++ has");

      check (String'(Strings.Value (TABBED)) = "one" & Character'Val (9) & "two",     "a string which holds an escape");
      check (String'(Strings.Value (TABBED)) = Strings.Value (tabbed_text),           "is the string which C++ has");

      check (BINARY = 10,                                           "a binary number");
      check (PACKED = 16#6162#,                                     "an expression of characters and shifts");
      check (LETTER_SUM = 67,                                       "a character which is added to");
      check (COMPARED = True,                                       "a comparison");
      check (REMAINDER = 2,                                         "a remainder");

      check (IN_ORDER    = 9  and c_in_order    = 9,                "operators of one level are applied from the left, as C applies them");
      check (SUM_SHIFTED = 24 and c_sum_shifted = 24,               "a sum is made before it is shifted");
      check (AND_THEN_OR = 10 and c_and_then_or = 10,               "'and' binds more tightly than 'or'");
      check (TWICE_MINUS = 5  and c_twice_minus = 5,                "a sign is applied to a sign");

      check (OCTAL       = 493 and c_octal     = 493,               "a number which begins with a zero is octal");
      check (OCTAL_SUM   = 9   and c_octal_sum = 9,                 "within an expression too");
      check (Octals'Enum_Rep (Eighth) = 8 and octal_mark = 8,       "and as the value of an enumeration");
      check (Octals'Enum_Rep (Ninth) = 9 and Octals'Enum_Rep (Sixteenth) = 16,   "whose next literal follows it");
   end written_constants;

   real_constants :
   begin
      check (CAST_SEVENTH   = c_cast_seventh,                       "an expression of 'float' with a cast is the 'float' which C++ has");
      check (DOUBLE_SEVENTH = c_double_seventh,                     "and one of 'double' the 'double'");
      check (real_more      = c_real_more,                          "a constant of a typedef of 'float' which names another");
      check (float_seventh  = c_float_seventh,                      "a 'float' worked out in 'float'");
      check (interfaces.C.C_float (DOUBLE_SEVENTH) /= c_cast_seventh,
             "which is not the 'double' rounded once");
   end real_constants;

   integer_casts :
   begin
      check (CAST_TRUNCATED = 4 and CAST_TRUNCATED = c_cast_truncated,                      "a real number cast to an integer is truncated");
      check (CAST_ALL_ONES = 4294967295 and CAST_ALL_ONES = c_cast_all_ones,                "-1 cast to 'unsigned' is the largest");
      check (int (CAST_BYTE) = 44 and int (CAST_BYTE) = c_cast_byte,                       "a cast to 'unsigned char' is modulo its size");
      check (int (CAST_SIGNED_BYTE) = -56 and int (CAST_SIGNED_BYTE) = c_cast_signed_byte, "and one to 'signed char' within its range");
      check (named_all_ones = 4294967295 and named_all_ones = c_named_all_ones,            "a cast which is named");
      check (int (call_short) = 4465 and int (call_short) = c_call_short,                 "and one in the form of a call");
      check (call_unsigned = 4294967295 and call_unsigned = c_call_unsigned,               "of a type of two words");
      check (int (call_byte) = 44 and int (call_byte) = c_call_byte,                      "a cast to a typedef of an integer type");
      check (byte_sum = 46 and byte_sum = c_cast_byte_sum,                                "in brackets too");

      --  A '#define' of a cast is of the type of the cast, where its operand has a sign ('Size is that of no named number).
      --
      check (CAST_ALL_ONES'Size    = interfaces.C.unsigned'Size,                         "a '#define' of a cast is of its type");
      check (CAST_SHORT_MINUS = -1 and CAST_SHORT_MINUS = c_cast_short_minus
             and CAST_SHORT_MINUS'Size = interfaces.C.short'Size,                         "and with a minus");
      check (CAST_LONG_NOT = -1    and CAST_LONG_NOT = c_cast_long_not
             and CAST_LONG_NOT'Size    = interfaces.C.long'Size,                          "and with a complement");
      check (CAST_NOT_ZERO = 1     and CAST_NOT_ZERO = c_cast_not_zero
             and CAST_NOT_ZERO'Size    = interfaces.C.unsigned'Size,                      "and with a negation");
   end integer_casts;

   elided_braces :
   declare
      function "+" (Index : in interfaces.C.size_t) return int is (int (Index));

      Flat  : constant Boolean := (for all i in flat_grid'Range (1)  => (for all j in flat_grid'Range (2)  =>
                                    flat_grid  (i, j) = c_flat_grid  (+i, +j)));
      Mixed : constant Boolean := (for all i in mixed_grid'Range (1) => (for all j in mixed_grid'Range (2) =>
                                    mixed_grid (i, j) = c_mixed_grid (+i, +j)));
      Open  : constant Boolean := (for all i in open_grid'Range (1)  => (for all j in open_grid'Range (2)  =>
                                    open_grid  (i, j) = c_open_grid  (+i, +j)));
      Real  : constant Boolean := (for all i in real_grid'Range (1)  => (for all j in real_grid'Range (2)  =>
                                    real_grid  (i, j) = c_real_grid  (+i, +j)));
      Cube  : constant Boolean := (for all i in flat_cube'Range (1)  => (for all j in flat_cube'Range (2)  =>
                                    (for all k in flat_cube'Range (3) => flat_cube (i, j, k) = c_flat_cube (+i, +j, +k))));
   begin
      check (Flat  and flat_grid (1, 0) = 3,                        "an array whose value leaves out the braces of its rows");
      check (Mixed and mixed_grid (0, 2) = 0,                       "and one whose value has the braces of some rows");
      check (Open  and open_grid'Length (1) = 2,                    "one whose first length is taken from the value");
      check (Cube  and flat_cube (1, 0, 0) = 5,                     "one of three dimensions");
      check (Real  and real_grid (1, 1) = 0.0,                      "and one of real numbers");
   end elided_braces;

   characters_which_are_escaped :
   begin
      --  A backslash escapes the character after it, a backslash among them. (Until 2026-11-28 the quote which ends
      --  '\\' was taken for one which is escaped, and an array which held that character was left out.)
      --
      check (slashes (0) = c_slashes (0) and slashes (0) = char'Val (92),   "an array of characters which begins with a backslash is given its value");
      check (slashes (1) = 'a' and slashes'Length = 2,              "with the character after it");
      check ((for all i in the_quoted'Range => the_quoted (i) = c_quoted (int (i))),   "and so is one which has a quote after a backslash, each of them escaped");
      check (the_quoted (1) = char'Val (92) and the_quoted (2) = char'Val (39) and the_quoted (3) = 'c',   "each in its place");

      --  C tells 'QUOTED' from 'quoted', and Ada does not. (Until 2026-11-28 both were declared, and the spec did not
      --  compile.)
      --
      check (String'(interfaces.C.Strings.Value (QUOTED)) = "a ""quoted"" word",   "of two constants whose names differ only in case, the first keeps its name");
      check (the_quoted'Length = 4,                                 "and the second is prefixed");
   end characters_which_are_escaped;

   further_Arrays :
   begin
      --  (Until 2026-11-28 each of these was left out, with a warning.)
      --
      check ((for all i in switches'Range => switches (i) = c_switches (int (i))) and switches (0) /= 0 and switches (1) = 0,
                                                                     "an array of truth values is given its value");
      check ((for all i in levels'Range => levels (i) = c_levels (int (i))),   "and so is an array of an enumeration");
      check (levels (0) = High and levels (1) = Low and levels (2) = Middle,   "whose element which the value does not give is that of zero");
      check ((for all i in ladder'Range (1) => (for all j in ladder'Range (2) => ladder (i, j) = c_ladder (int (i), int (j)))),
                                                                     "one of two dimensions");
      check (lowest = Low and lowest = c_lowest,                     "a constant of a literal which is below zero is given its value");
      check (nothing (0) = 0 and nothing (1) = 0 and nothing'Length = 2,   "an array whose value is empty braces is all zero");

      --  Until 2026-11-28 an array was taken for one of constants where the text of its type had the qualifier after
      --  a bracket: this one has it through a typedef, was bound as a variable to be imported, and has no symbol.
      --
      check ((for all i in steps'Range => steps (i) = c_steps (int (i))) and steps'Length = 3,   "an array whose elements are constant through a typedef is a constant, with its value");
      check (no_reals (0) = 0.0 and no_reals (1) = 0.0,              "of real numbers too");
      check (no_text'Length = 1 and no_text (0) = nul,               "an array whose value is the empty string is its nul");
      check (blank'Length = 3 and (for all Each of blank => Each = nul),   "and one of a given length is all nul");
   end further_Arrays;

   enumerations_whose_names_differ_only_in_Case :
   begin
      --  (Until 2026-11-28 both were declared by the one name of Ada, and the spec did not compile.)
      --
      check (shade'Pos (dim) = 1 and Shade_2'Enum_Rep (Bright) = 5,   "of two enumerations whose names differ only in case, the later is suffixed");
      check (brighter (dim) = Bright and brighter (dark) = Light,   "and each is passed and returned as itself");
   end enumerations_whose_names_differ_only_in_Case;

   character_enumerations :
   begin
      check (mark_number (Comma) = 44 and mark_number (Capital) = 65,   "an enumeration whose values are characters");
      check (mark_number (Newline) = 10,                            "one of which is an escape");
      check (mark_number (After) = 66,                              "a literal which follows a character");
      check (mark_number (Escaped) = 68,                            "and one which is an expression of a character");
      check (mark_of (',') = Comma and mark_of ('B') = After,       "C++ returns the literal of a character");
   end character_enumerations;

   the_kinds_of_Value :
   begin
      --  The value of a constant says what it is, and is written as that is. A truth value which is worked out is 0 or
      --  1: until 2026-11-29 one whose expression began with a number in another base was written in that base
      --  ('16#0#'), and whatever was not written "0" or "false" was taken for true, so 'UNEQUAL_OF_HEX' was true.
      --
      check (UNEQUAL_OF_HEX = c_unequal_of_hex and UNEQUAL_OF_HEX /= True,   "a truth value which is false, of an expression which begins in hexadecimal");
      check (EQUAL_OF_HEX   = c_equal_of_hex   and EQUAL_OF_HEX    = True,   "and one which is true");
      check (LESS_OF_OCTAL  = c_less_of_octal  and LESS_OF_OCTAL  /= True,   "and one which begins in octal");
      check (PLAIN_LETTER = 'q' and TAB_LETTER = interfaces.C.char'Val (9),  "a character itself, and one which is given by its position");
      check (int_size = interfaces.C.int'Size / interfaces.C.char'Size,      "the size of a type");
   end the_kinds_of_Value;

   numbers_which_hold_the_name_of_a_Macro :
   begin
      --  A number is one token to the preprocessor. (Until 2026-11-29 the core, as upstream's does, took the letters
      --  after the digits of a number for an identifier, and replaced one which is the name of a macro: 'UL' was
      --  4242, the mask was 3, and the thousand 17, each with no warning.)
      --
      check (UL = 42 and UL = c_ul,                                   "a number whose suffix is the name of its own macro");
      check (MASK_AB = 16#AB# and MASK_AB = c_mask_ab,                "a hexadecimal number whose digits are the name of a macro");
      check (THOUSAND = 1000.0 and THOUSAND = c_thousand,             "a real number whose exponent is the name of one");
      check (SEVEN_UL = 7 and SEVEN_UL = c_seven_ul,                  "and a number which is joined to its suffix by a macro");
   end numbers_which_hold_the_name_of_a_Macro;

   a_constexpr_which_follows_its_Type :
   begin
      --  'inline int constexpr one_more (int number)' and 'static int constexpr after_its_type = 7;': the specifiers
      --  of a declaration may come in any order. (Until 2026-11-29 the parser of the core took a 'constexpr' after the
      --  type for a syntax error, which ended the reading of the header: 'ImathMatrix.h' of Imath has a function so.)
      --
      check (one_more (41) = 42,                                      "a function whose 'constexpr' follows its type is bound");
      check (after_its_type = 7,                                      "and a constant which is written so has its value");
   end a_constexpr_which_follows_its_Type;

   defines_of_Names :
   declare
      use type constants.Level;
   begin
      --  'USUAL_LEVEL' is '#define USUAL_LEVEL Middle', a macro which names a literal of an enumeration. (Until
      --  2026-12-05 the preprocessor of the core dropped each macro which holds a name, with no warning, so none of
      --  these five was a constant. Found by 'CURLVERSION_NOW' of libcurl.)
      --
      check (USUAL_LEVEL = Middle and level_number (USUAL_LEVEL) = 0, "a macro which names a literal of an enumeration is a constant of that enumeration");
      check (HIGHEST_LEVEL = Top,                                     "and so is one which names it within brackets");
      check (READ_AND_WRITE = 3,                                      "an expression of two literals is a number");
      check (ABOVE_THE_TOP = 12,                                      "and so is one of a literal and a number");
      check (TWICE_THE_FIVE = 10,                                     "and one of a literal of an enumeration which has no name");
   end defines_of_Names;

   conditionals_of_the_Preprocessor :
   begin
      --  Each is a macro which a conditional defines as 1 where it holds, and as 0 otherwise. (Until 2026-12-05 the
      --  core worked '1 + 2 * 3 == 8' out as true, and a comparison with a negative number which another follows as
      --  false. Found by libpng, whose header tests the limits of the integer types so.)
      --
      check (THE_SUM_IS_SEVEN = 1 and THE_SUM_IS_EIGHT = 0,           "a conditional does a product ahead of a sum, and both ahead of a comparison");
      check (BOTH_WITH_A_SIGN = 1 and TWO_IS_ITS_NEGATIVE = 0,        "and a comparison with a negative number ahead of the 'and' which follows it");
      check (THE_REST_HOLDS = 1,                                      "and a difference from the left, a sum ahead of a shift, and a 'not' ahead of a comparison");

      --  Each of these is a conditional of numbers which are signed or unsigned, and is held against the compiler,
      --  which reads the same header: 'as_the_compiler_has' gives what each macro is to it. (Until 2026-12-05 the core
      --  worked in a signed 'long' alone, and seven of the eight were otherwise than the compiler has them: all but
      --  'MINUS_ONE_IS_BELOW' were 0, and that was 1. libpng's '#if ~0U > 0xffffU' was false so, and the constant
      --  which it guards was no constant of the binding.)
      --
      check (AN_UNSIGNED_IS_BEYOND = 1 and AN_UNSIGNED_IS_BEYOND = as_the_compiler_has (0),
                                                                      "an unsigned number is beyond the greatest signed one, as the compiler has it");
      check (MINUS_ONE_IS_BELOW = 0 and MINUS_ONE_IS_BELOW = as_the_compiler_has (1),
                                                                      "a negative number which is compared with an unsigned one is unsigned");
      check (A_SHIFT_KEEPS_ITS_SIGN = 1 and A_SHIFT_KEEPS_ITS_SIGN = as_the_compiler_has (2),
                                                                      "a shift is of the sign of what is shifted");
      check (EVERY_BIT_IS_MANY = 1 and EVERY_BIT_IS_MANY = as_the_compiler_has (3),
                                                                      "the complement of an unsigned zero is the greatest number");
      check (AN_UNSIGNED_WRAPS = 1 and AN_UNSIGNED_WRAPS = as_the_compiler_has (4),
                                                                      "an unsigned difference wraps, and a number in hexadecimal which is beyond the signed ones is unsigned");
      check (A_QUOTIENT_HAS_ITS_SIGN = 1 and A_QUOTIENT_HAS_ITS_SIGN = as_the_compiler_has (5),
                                                                      "a quotient and a remainder are unsigned or signed as their operands are");
      check (MORE_THAN_AN_INT_HOLDS = 1 and MORE_THAN_AN_INT_HOLDS = as_the_compiler_has (6),
                                                                      "a value which is beyond an 'int' holds");
      check (A_SHIFT_AFTER_A_LESS = 1 and A_SHIFT_AFTER_A_LESS = as_the_compiler_has (7),
                                                                      "and a shift to the right may follow a comparison");
   end conditionals_of_the_Preprocessor;

   casts_to_named_Types :
   declare
      use type swig.unsigned_long_Long;

      subtype Widest is swig.unsigned_long_Long;

      the_Flag : constant flag_t := FLAG_ON;
   begin
      --  Each is a macro which casts a number to a typedef, and is held against the compiler, which reads the same
      --  header. (Until 2026-12-05 none of them was a constant: the core's preprocessor keeps out a macro which holds a
      --  name. Found by 'XML_TRUE' of expat and 'PNG_SIZE_MAX' of libpng.)
      --
      check (Widest (FLAG_ON) = the_cast_of_the_compiler (0) and flag_given (the_Flag) = 1,
                                                                      "a macro which casts a number to a typedef is a constant of that typedef, which a function takes");
      check (FLAG_WRAPPED = 44 and Widest (FLAG_WRAPPED) = the_cast_of_the_compiler (1),
                                                                      "with the value which the cast gives: one to a type of a byte wraps");
      check (Widest (TALLY_MOST) = the_cast_of_the_compiler (2) and TALLY_MOST = 4_294_967_295,
                                                                      "a negative number which is cast to an unsigned type is the greatest of it");
      check (Widest (SIZE_MOST) = the_cast_of_the_compiler (3) and Widest (SIZE_SHIFTED) = the_cast_of_the_compiler (4),
                                                                      "and so is one to 'size_t', which a shift is then worked out in");
      check (Widest (TALLY_AND_ONE) = the_cast_of_the_compiler (5) and TALLY_AND_ONE = 2,
                                                                      "a cast of another such macro is worked out");
      check (FLAG_AND_ONE = 256 and Widest (FLAG_AND_ONE) = the_cast_of_the_compiler (6),
                                                                      "and an expression which begins with a cast is of the type which C gives the whole of it");
      check (SHARE_HALF = 0.5 and double (SHARE_HALF) = the_share_of_the_compiler,
                                                                      "a cast to a typedef of a real number is a real constant");

      --  'UNDO_NOTHING' and 'UNDO_ALWAYS' are casts to a pointer to a function, and 'AS_A_LEVEL' to an enumeration.
      --
      check (UNDO_NOTHING and UNDO_ALWAYS and AS_A_LEVEL,             "a macro which casts to a pointer, or to an enumeration, is no constant");
      check (level_of and Level_type and level_inline,                "nor is one which names a function, a type or a reserved word");
      check (undone (null) = 0,                                       "and a function which takes such a pointer is bound");
   end casts_to_named_Types;

   --  'Stroke' has the literals 'J' and 'j', 'M' and 'm', 'Q' and 'q', 'w' and 'W'. (Until 2026-12-06 each pair
   --  had one name in Ada, and the spec did not compile. Found by the operators of a page, of PoDoFo.)
   --
   check (         stroke_number (J)     = 1
          and then stroke_number (the_j) = 2
          and then stroke_number (M)     = 3
          and then stroke_number (the_m) = 4
          and then stroke_number (the_W) = 7
          and then stroke_after  (Q)     = the_q,            "literals of one enumeration which differ by case alone are told apart");

   --  'Part' has a literal 'Sprocket', and 'Sprocket' is a structure which is declared ahead of it, with a package.
   --  (Until 2026-12-06 the literal kept its name, and hid the package: neither spec compiled.)
   --
   declare
      a_Sprocket : constant Sprocket.Item := (teeth => 12);
   begin
      check (part_number (the_Sprocket) = 1 and a_Sprocket.teeth = 12,
                                                             "a literal gives way to the package of a class which is declared ahead of it");
   end;

   finish;
end Tester;
