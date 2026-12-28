with
     typed_constants.Binding,
     typed_constants.Floors,
     typed_constants.Lettering,
     typed_constants.Limits,
     typed_constants.Pool8,
     typed_constants.Reach_base,
     typed_constants.Reach_derived,
     typed_constants.Graded,
     typed_constants.Titled,
     typed_constants.Braced,
     typed_constants.Worded,
     typed_constants.Signs,
     typed_constants.Shaded,
     typed_constants.Stark_holder,
     typed_constants.Kept_mark,
     typed_constants.mark_ref,
     typed_constants.label_t,
     typed_constants.Parted,

     interfaces,

     swig.pointers,
     interfaces.C.Strings,
     System.storage_Elements,

     Checks;


procedure Tester
--
--  Constants, literals and default arguments whose values depend on the types of C: each is checked against the
--  value which the compiler gives it.
--
is
   use typed_constants,
       typed_constants.Binding,
       interfaces.C,
       Checks;

   use type swig.long_Long,
            swig.unsigned_long_Long,
            swig.bool;

   subtype Whole is swig.long_Long;

begin
   defines_as_C_works_them_out :
   begin
      check (Whole (UNSIGNED_DIVISION)     = integer_of_UNSIGNED_DIVISION,              "'-1 / 2u' is a division of unsigned numbers");
      check (Whole (UNSIGNED_DIVISION)     = 2147483647,                                "which is half of all ones");
      check (WRAPPED_SUM                   = integer_of_WRAPPED_SUM,                    "'0xFFFFFFFF + 1' wraps at the width of an unsigned");
      check (Whole (HALF_OF_A_DIFFERENCE)  = integer_of_HALF_OF_A_DIFFERENCE,           "'(1u - 2) / 2' is unsigned throughout");
      check (swig.bool'Pos (ALL_ONES_IS_MINUS_ONE) = integer_of_ALL_ONES_IS_MINUS_ONE,  "'-1 == 0xFFFFFFFF' compares them as unsigned");
      check (CAST_WITHIN                   = integer_of_CAST_WITHIN,                    "a cast to 'double' within an integer makes its division real");
      check (CAST_WITHIN                   = 7,                                         "which is 7, and not 6");
      check (SUM_OF_SHORTS                 = integer_of_SUM_OF_SHORTS,                  "two shorts are added as ints");
      check (SUM_OF_SHORTS                 = 60000,                                     "which a short does not hold");
      check (TWICE_AN_UNSIGNED             = integer_of_TWICE_AN_UNSIGNED,              "'2 * (unsigned) -1' is unsigned, and beyond an int");
      check (swig.bool'Pos (GUARDED)               = integer_of_GUARDED,                "the right of '&&' is not worked out where the left is zero");

      check (A_THIRD            = real_of_A_THIRD,                              "'(double) 1 / 3' is a real third");
      check (OCTAL_BY_A_REAL    = real_of_OCTAL_BY_A_REAL,                      "an octal number is octal within a real expression");
      check (OCTAL_BY_A_REAL    = 12.0,                                         "so that '010 * 1.5' is 12");
      check (BYTE_BY_A_REAL     = real_of_BYTE_BY_A_REAL,                       "a cast to a byte wraps within a real expression");
      check (UNSIGNED_BY_A_REAL = real_of_UNSIGNED_BY_A_REAL,                   "as does one to an unsigned");
      check (HALF               = real_of_HALF,                                 "'.5' is a real number");
      check (FIVE               = real_of_FIVE,                                 "as is '5.'");
      check (A_HUNDRED          = real_of_A_HUNDRED,                            "and '1.e2'");
      check (TWELVE             = real_of_TWELVE,                               "and a hexadecimal one");
   end defines_as_C_works_them_out;


   constants_of_their_declared_Type :
   begin
      check (all_ones_as_an_int               = integer_of_all_ones_as_an_int,     "'const int = 0xFFFFFFFF' is converted to an int");
      check (all_ones_as_an_int               = -1,                                "which is -1");
      check (the_top_bit                      = integer_of_the_top_bit,            "'1 << 31' is the least int");
      check (all_ones_widened                 = value_of_all_ones_widened,         "'const unsigned long = ~0u' is all ones of an unsigned");
      check (Whole (minus_one_unsigned)       = integer_of_minus_one_unsigned,     "'const long = -1u' is that number too");
      check (all_ones_of_64                   = value_of_all_ones_of_64,           "'const unsigned long long = -1' is all ones of 64 bits");
      check (Whole (all_ones_as_a_short)      = integer_of_all_ones_as_a_short,    "'const short = 0xFFFF' is -1");
      check (Whole (three_hundred)            = integer_of_three_hundred,          "'const unsigned char = 300' wraps to 44");
      check (swig.bool'Pos (five_is_true)             = integer_of_five_is_true,   "'const bool = 5' is true, which is 1");
      check (truncated                        = integer_of_truncated,              "'const int = 2.9' is truncated");
      check (chosen                           = integer_of_chosen,                 "a conditional is worked out");

      check (double (three_tenths)            = real_of_three_tenths,            "'const float = 0.1 * 3' is worked out in double, and rounded");
      check (double (three_tenths_of_float)   = real_of_three_tenths_of_float,   "and of a float which is known, in float");
      check (a_third_rounded                  = real_of_a_third_rounded,         "'const double = 1.0L / 3' is a long double, rounded");
      check (a_long_third                     = long_real_of_a_long_third,       "and 'const long double' has it whole");
      check (double (a_long_third) /= 0.0 and then a_long_third /= long_double (a_third_rounded),
                                                                                 "which is more than a double holds");
   end constants_of_their_declared_Type;


   names_in_their_Scope :
   begin
      check (twice_the_first  = real_of_twice_the_first,                         "a name is that of the namespace of the constant which names it");
      check (twice_the_second = real_of_twice_the_second,                        "in each of two namespaces which have a constant of the name");
      check (twice_the_first  = 3.0 and then twice_the_second = 5.0,             "which are 3 and 5");

      check (Limits.below = real_of_below,                                       "a static member in brackets ahead of a sign is no cast");
      check (Limits.below = 0.5,                                                 "so that '(count) - 2.5' is a half");
      check (Limits.fewer = integer_of_fewer,                                    "a static member is known to a later one");
      check (Limits.anonymous_enum_1'Enum_Rep (Limits.most) = integer_of_most,   "and to a literal of an enumeration of its class");

      declare
         the_Limits : Limits.Item;
         pragma Warnings (Off, the_Limits);     -- Whose length alone is asked of.
      begin
         check (the_Limits.items'Length = length_of_items,                       "and to the length of an array of its class");
      end;
   end names_in_their_Scope;


   literals_of_an_unsigned_Enumeration :
   begin
      check (unsigned (Masks'Enum_Rep (all_bits)) = value_of_all_bits,           "a literal which is '~0u' is all ones, and not -1");
      check (is_all_bits (all_bits) = swig.bool'Val (1),                         "which C++ takes for that literal");
      check (the_low_bits = low_bits,                                            "and another is returned as itself");
   end literals_of_an_unsigned_Enumeration;


   default_Arguments :
   begin
      check (byte_of  = 44,                                                      "a default of 300 for a byte is 44, as C passes it");
      check (scaled   = 2.0,                                                     "a default which names a static member in brackets");
      check (widened  = 4294967295,                                              "a default of '~0u' for a long long is all ones of an unsigned");
      check (narrowed = -1,                                                      "a default of 0xFFFF for a short is -1");
      check (byte_of (7) = 7,                                                    "and an argument which is given is passed");
   end default_Arguments;


   null_Pointers :     -- Each is written as the Ada type which its pointer is bound as has it.
   declare
      use type system.Address,
               swig.pointers.int_Pointer,
               typed_constants.Operation;

      Yes : constant swig.bool := swig.bool'Val (1);
      No  : constant swig.bool := swig.bool'Val (0);
   begin
      check (no_address   = system.null_Address,                                 "a constant 'void*' which is null is the null address");
      check (no_depth     = system.null_Address,                                 "as is a constant pointer of three levels, which is an address too");
      check (no_number    = null,                                                "one to a number is the null of its pointer type");
      check (no_operation = null,                                                "and one to a function likewise");

      check (is_no_address   = Yes,                                              "a default of null for a 'void*' is the null address");
      check (is_no_depth     = Yes,                                              "as it is for a pointer of three levels");
      check (is_no_number    = Yes,                                              "for a pointer to a number it is null");
      check (is_no_text      = Yes,                                              "for a string it is 'Null_Ptr'");
      check (is_no_operation = Yes,                                              "and for a pointer to a function it is null");
      check (is_no_address (no_number'Address) = No,                             "and an address which is given is passed");

      check (speed_of        = 5,                                                "a default which is a literal of an enumeration is that literal");
      check (speed_of (Slow) = 2,                                                "and a literal which is given is passed");
   end null_Pointers;

   one_name_in_two_Namespaces :
   begin
      check (metric_unit = unit_of_metric and imperial_unit = unit_of_imperial,   "two constants of one name in two namespaces are each named with its namespace");
      check (metric_unit = 2.5 and imperial_unit = 0.5,                          "and each has its own value");
      check (metric_count * 10 + imperial_count = both_counts,                   "as have two more of them");
   end one_name_in_two_Namespaces;

   wide_Characters :
   begin
      check (wchar_t'Pos (WIDE_LETTER)  = code_of_letter,                        "a wide character is given by its position");
      check (wchar_t'Pos (WIDE_NEWLINE) = 10,                                    "as is one which is written as an escape");
      check (wchar_t'Pos (WIDE_ACCENT)  = code_of_accent,                        "one which is beyond a 'char'");
      check (wchar_t'Pos (WIDE_EURO)    = code_of_euro and code_of_euro = 16#20AC#,   "and one which is beyond a byte");

      --  A variable which is a wide character has no symbol in C++. (Until 2026-11-28 it was left out, where a
      --  '#define' of one was bound.)
      --
      check (wchar_t'Pos (wide_mark)  = code_of_mark  and code_of_mark  = 98,    "a variable which is a wide character is given by its position too");
      check (wchar_t'Pos (wide_next)  = code_of_next  and code_of_next  = 99,    "as is one whose value is an expression");
      check (wchar_t'Pos (wide_sharp) = code_of_sharp and code_of_sharp = 16#DF#,   "and one which is beyond a 'char'");
      check (wchar_t'Pos (Signs.separator) = code_of_separator and code_of_separator = 47,   "and so is a static member of a class");
   end wide_Characters;

   a_long_double_with_a_double_in_it :
   begin
      --  Each real number is of the type which its suffix says. (Until 2026-11-28 the suffix of a 'long double' was
      --  lost, and each number of a value with one in it was read as a 'long double'; and a 'double' which is made a
      --  'long double' was written with the digits of the 'double', which Ada read as another 'long double'.)
      --
      check (a_mixed_sum    = long_real_of_a_mixed_sum,                          "the sum of a 'double' and a 'long double' is that of C");
      check (a_double_tenth = long_real_of_a_double_tenth,                       "a 'double' which is made a 'long double' is that 'double'");
      check (a_long_tenth   = long_real_of_a_long_tenth,                         "and a 'long double' is itself");
      check (a_double_tenth /= a_long_tenth,                                     "which is another number");
      check (two_tenths     = long_real_of_two_tenths,                           "the sum of the two is that of C");
      check (a_float_tenth  = long_real_of_a_float_tenth,                        "a 'float' which is made a 'long double' is that 'float'");
      check (MIXED_DEFINE   = long_real_of_MIXED_DEFINE,                         "a '#define' of a 'double' and a 'long double' is the sum of C");
      check (LONG_DEFINE    = long_real_of_LONG_DEFINE and LONG_DEFINE = a_long_tenth,   "and one of a 'long double' is that number");

      --  A literal of a 'long double' with an exponent and no point, beyond what a 'double' holds. (One which is
      --  beyond the 'long double' itself, 'BEYOND_A_LONG_DOUBLE' of the interface file, is left out with a warning:
      --  until 2026-12-18 it was written as it is, and this spec did not compile.)
      --
      check (A_LONG_GREAT = long_real_of_A_LONG_GREAT and A_LONG_SLIGHT = long_real_of_A_LONG_SLIGHT,
                                                                                 "a 'long double' with an exponent and no point is that number");
      check (TWICE_A_LONG_GREAT = long_real_of_TWICE_A_LONG_GREAT and TWICE_A_LONG_GREAT > A_LONG_GREAT,
                                                                                 "and what names one is worked out as C has it");
   end a_long_double_with_a_double_in_it;

   the_type_which_C_gives_a_define :
   declare
      --  A number of no type is given to an 'int' and to a 'long' alike, which a constant of a 'short' is not.
      --
      as_an_Int  : constant interfaces.C.int  := TEN_OF_SHORTS;
      as_a_Long  : constant interfaces.C.long := TEN_OF_SHORTS;
      negated    : constant interfaces.C.long := A_SHORT_NEGATED;
   begin
      check (Whole (as_an_Int) = integer_of_TEN_OF_SHORTS and as_a_Long = 10,    "two shorts which are added are an 'int', as C has them: a number of no type");
      check (Whole (negated)   = integer_of_A_SHORT_NEGATED,                     "as is a short which is negated");
      check (A_SHORT_ITSELF'Size / 8 = size_of_a_short_itself,                   "and a short itself is a short");
      check (Whole (A_SHORT_ITSELF) = integer_of_A_SHORT_ITSELF,                 "of its value");
   end the_type_which_C_gives_a_define;

   literals_whose_values_the_compiler_alone_knows :
   declare
      use type interfaces.Integer_16;

      the_Graded : aliased Graded.Item := Graded.construct;
   begin
      --  An enumeration with such a literal is an integer type, and each literal a constant of it: one whose value
      --  is not known here is a constant of the wrapper. (Until 2026-11-28 it was given the next value in sequence:
      --  'Low_mark' was 0 and 'Mid_mark' 1, where C++ has 6 and 7.)
      --
      check (number_of_mark (Low_mark) = 6 and int (Low_mark) = 6,               "a literal which is the result of a function has the value of C++");
      check (number_of_mark (Mid_mark) = 7 and int (Mid_mark) = 7,               "as has the one after it, which follows from it");
      check (High_mark = 20 and Top_mark = 21,                                   "and those whose values are known are given them");
      check (number_of_mark (Top_mark) = 21,                                     "which C++ is passed");
      check (mark_after (Low_mark) = Mid_mark,                                   "a value which C++ returns is that of a literal");

      check (number_of_grade (Poor) = -4 and number_of_grade (Fair) = -3,        "the literals of an enumeration which names its type, and are negative");
      check (best_grade = Good and number_of_grade (Good) = 5,                   "and one whose value is known");
      check (Grade'Size = 16,                                                    "whose type is of the size of that type");

      check (int (Pool8.PER_BLOCK) = per_block_of_8 and per_block_of_8 = 512,    "a literal which depends on a parameter of a template has the value of its instance");
      check (int (Pool8.HALF_BLOCK) = half_of_8      and half_of_8      = 256,    "as has one which is worked out from it");

      check (int (Graded.Item'Size / 8) = size_of_graded,                        "a class with members of such enumerations has the size of C++");
      check (the_Graded.mark = Mid_mark and the_Graded.grade = Fair,             "whose members are read");
      check (the_Graded.after = 5 and after_of_graded (the_Graded'unchecked_Access) = 5,   "and the member after them is in its place");
   end literals_whose_values_the_compiler_alone_knows;


   numbers_below_Zero_of_a_fixed_Width :     -- Each is written by its position, as the spec does not see the operators of its type.
   declare
      the_Floors : aliased Floors.Item := Floors.construct;
   begin
      check (Whole (a_byte_below)      = integer_of_a_byte_below,                "'const int8_t = -3' has its value");
      check (Whole (a_byte_below)      = -3,                                     "which is -3");
      check (Whole (the_least_byte)    = integer_of_the_least_byte,              "the least 'int8_t'");
      check (Whole (a_byte_wrapped)    = integer_of_a_byte_wrapped,              "one of 200, which wraps to -56");
      check (Whole (a_short_below)     = integer_of_a_short_below,               "an 'int16_t' whose value is an expression");
      check (Whole (a_difference)      = integer_of_a_difference,                "an 'int32_t' which is a difference");
      check (Whole (far_below)         = integer_of_far_below,                   "an 'int64_t' which is beyond an 'int'");
      check (Whole (far_below)         = -5_000_000_000,                         "which is five thousand million below zero");
      check (Whole (the_least_of_64)   = integer_of_the_least_of_64,             "the least 'int64_t'");
      check (Whole (an_address_before) = integer_of_an_address_before,           "an 'intptr_t', which is a type of 'swig'");
      check (Whole (below_in_std)      = integer_of_below_in_std,                "a 'std::int64_t'");
      check (Whole (before_in_std)     = integer_of_before_in_std,               "and a 'std::intptr_t'");
      check (swig.unsigned_long_Long (not_below) = value_of_not_below,           "a 'uint64_t' of -1 is all ones, and no number below zero");
      check (Whole (not_below_either)  = integer_of_not_below_either,            "and one which is above zero is written as it was");

      check (Whole (a_level_below)     = integer_of_a_level_below,               "a constant of a typedef of an 'int32_t'");
      check (Whole (a_depth_below)     = integer_of_a_depth_below,               "of a typedef of that typedef");
      check (Whole (an_offset_behind)  = integer_of_an_offset_behind,            "and of a typedef of an 'intptr_t'");
      check (Whole (never)             = integer_of_never,                       "one of a typedef of a namespace, in that namespace");
      check (Whole (the_least_short)   = integer_of_the_least_short,             "and the least 'int16_t' beside it");

      check (Whole (Floors.none)       = integer_of_none,                        "a static member of an 'int32_t'");
      check (Whole (Floors.deepest)    = integer_of_deepest,                     "one which is a 'constexpr'");
      check (Whole (Floors.unset)      = integer_of_unset,                       "and one of the typedef of the namespace");

      check (Whole (A_CAST_BELOW)      = integer_of_A_CAST_BELOW,                "a '#define' which is cast to an 'int32_t'");
      check (Whole (A_WIDE_CAST_BELOW) = integer_of_A_WIDE_CAST_BELOW,           "and one to an 'int64_t'");

      check (         Whole (each_below (0)) = one_of_each_below (0)
             and then Whole (each_below (1)) = one_of_each_below (1),            "the elements of an array of 'int64_t'");
      check (Whole (each_below (1)) = -2,                                        "of which the second is -2");
      check ((for all i in a_grid_below'Range (1)
              => (for all j in a_grid_below'Range (2)
                  => Whole (a_grid_below (i, j)) = one_of_a_grid_below (int (i), int (j)))),
                                                                                 "those of one of two dimensions, some below zero and some not");
      check ((for all i in steps_around'Range
              => Whole (steps_around (i)) = one_of_steps_around (int (i))),      "those of an array of 'intptr_t'");
      check ((for all i in depths_around'Range
              => Whole (depths_around (i)) = one_of_depths_around (int (i))),    "and of one of a typedef");

      check (Whole (lowered)           = lowered_by_default,                     "a default of -2 for an 'int16_t' is what C++ passes");
      check (Whole (lowered)           = -2,                                     "which is -2");
      check (Whole (sunk)              = sunk_by_default,                        "defaults of an 'int64_t', a typedef and an 'intptr_t'");
      check (Whole (sunk (m => 3))     = sunk_by_default + 6,                    "of which one may be given");
      check (Whole (earlier)           = earlier_by_default,                     "the default of a function of a namespace, of its typedef");
      check (Whole (Floors.shifted (the_Floors'Access)) = shifted_by_default (the_Floors'unchecked_Access),
                                                                                 "that of a member function");
      check (Whole (Floors.placed (the_Floors'Access))  = placed_by_default (the_Floors'unchecked_Access),
                                                                                 "and that of a virtual one");
      check (Whole (Floors.placed (the_Floors'Access))  = 3,                     "which is seven below what the object holds");

      Floors.destruct_0 (the_Floors);
   end numbers_below_Zero_of_a_fixed_Width;

   constants_of_a_typedef_of_a_Character :     -- Each is a constant of the type which its typedef names at last.
   begin
      --  (Until 2026-12-11 the name of a constant's type was asked, and a typedef of a character type or of 'bool' was
      --  none: each of these was left out, imported by a symbol which it has not, or written with its character bare.)
      --
      check (a_letter = 'a',                                                     "'typedef char letter_t;  const letter_t = 'a'' has its value");
      check (Whole (char'Pos (a_letter))          = position_of_a_letter,        "which is that of C++");
      check (Whole (char'Pos (a_fixed_letter))    = position_of_a_fixed_letter,  "one of 'constexpr'");
      check (Whole (char'Pos (a_numbered_letter)) = position_of_a_numbered_letter and a_numbered_letter = 'C',
                                                                                 "one whose value is a number");
      check (Whole (char'Pos (a_high_letter))     = position_of_a_high_letter and char'Pos (a_high_letter) = 233,
                                                                                 "one beyond 127, which is the character of its bits");
      check (Whole (char'Pos (an_initial))        = position_of_an_initial,      "one of a typedef of the typedef");
      check (Whole (char'Pos (a_spaced_letter))   = position_of_a_spaced_letter, "and one of a namespace");

      check (Whole (wchar_t'Pos  (a_wide_letter))  = integer_of_a_wide_letter,   "a constant of a typedef of 'wchar_t'");
      check (Whole (char16_t'Pos (a_unit_letter))  = integer_of_a_unit_letter and char16_t'Pos (a_unit_letter) = 16#20AC#,
                                                                                 "one of 'char16_t', beyond a byte");
      check (Whole (char32_t'Pos (a_point_letter)) = integer_of_a_point_letter and char32_t'Pos (a_point_letter) = 16#1_F600#,
                                                                                 "and one of 'char32_t', beyond sixteen bits");

      check (swig.bool'Pos (a_flag) = integer_of_a_flag and Boolean (a_flag),          "a constant of a typedef of 'bool' which is true");
      check (swig.bool'Pos (no_flag) = integer_of_no_flag and not Boolean (no_flag),   "and one which is false");

      check (Whole (char'Pos (Lettering.held))     = position_of_held and Lettering.held = 'h',
                                                                                 "a static constant member of a typedef of 'char' has its value");
      check (Whole (wchar_t'Pos (Lettering.broad)) = integer_of_broad,           "as has one of a typedef of 'wchar_t'");
      check (swig.bool'Pos (Lettering.set)                 = integer_of_set,     "and one of a typedef of 'bool'");

      check (Whole (char'Pos (A_CAST_LETTER))  = position_of_A_CAST_LETTER and A_CAST_LETTER = 'd',
                                                                                 "a '#define' of a character which is cast to a typedef of 'char' is a constant of it");
      check (Whole (char'Pos (A_CAST_INITIAL)) = position_of_A_CAST_INITIAL,     "as is one which is cast to a typedef of that");
      check (A_CONSTANT_LETTER = 'k',                                            "a '%constant' of a typedef of 'char' is the character");
      check (wchar_t'Pos (A_CONSTANT_WIDE) = Character'Pos ('K'),                "and one of a typedef of 'wchar_t' the character of its position");
   end constants_of_a_typedef_of_a_Character;

   constants_of_a_typedef_of_an_Enumeration :     -- Each has the value which one of the enumeration has.
   declare
      function Position_of (S : in Shading) return Whole     -- As C++ has the value which Ada holds.
      is (shade_as_it_is (S));

   begin
      --  (Until 2026-12-20 the kind of the type itself was asked, and a typedef of an enumeration was none: but for the
      --  'inline' one, which has a symbol, each constant of a typedef was left out, and each member was imported by a
      --  symbol which it may not have.)
      --
      check (Position_of (a_shade)         = integer_of_a_shade,                   "a constant of an enumeration has its value");
      check (Position_of (a_typed_shade)   = integer_of_a_typed_shade and a_typed_shade = strong,
                                                                                   "'typedef Shading shading_t;  const shading_t = strong' has its own");
      check (Position_of (a_further_shade) = integer_of_a_further_shade and a_further_shade = stark,
                                                                                   "so has one of a typedef of the typedef");
      check (Position_of (a_fixed_shade)   = integer_of_a_fixed_shade,             "one of 'constexpr'");
      check (Position_of (a_static_shade)  = integer_of_a_static_shade,            "a 'static' one");
      check (Position_of (an_inline_shade) = integer_of_an_inline_shade,           "an 'inline' one");
      check (Position_of (a_shade_below)   = integer_of_a_shade_below and integer_of_a_shade_below = -2,
                                                                                   "one whose value is below zero");
      check (Position_of (a_const_shade)   = integer_of_a_const_shade,             "one whose typedef says that it is constant");
      check (Position_of (an_aliased_shade) = integer_of_an_aliased_shade,         "one of an alias");
      check (Position_of (a_cast_shade)    = integer_of_a_cast_shade and a_cast_shade = strong,
                                                                                   "one whose value is a cast to the typedef");
      check (Position_of (a_shade_of_C)    = integer_of_a_shade_of_C,              "one of 'extern ""C""'");
      check (integer_of_a_shade_of_none = 6 and shade_as_it_is (a_shade_of_none) = 6,
                                                                                   "one which no literal has, read from C++");
      check (Position_of (a_named_shade)   = integer_of_a_named_shade,             "and one whose value is another constant");
      check (Whole (Fathom'Enum_Rep (a_fathom)) = integer_of_a_fathom and a_fathom = abyss,
                                                                                   "one of a typedef of an enumeration with a scope, of two bytes");
      check (Whole (Toggle'Enum_Rep (a_toggle)) = integer_of_a_toggle and a_toggle = tog_off,
                                                                                   "one of a typedef of an enumeration which a typedef names");
      check (Whole (Murky'Enum_Rep (a_spaced_shade)) = integer_of_a_spaced_shade,  "one of a namespace");
      check (Whole (Murky'Enum_Rep (an_outer_murk))  = integer_of_an_outer_murk,   "and one of a typedef of an enumeration of a namespace");

      check (Position_of (Shaded.held)  = integer_of_Shaded (0) and Shaded.held = strong,
                                                                                   "a static constant member of a typedef of an enumeration has its value");
      check (Position_of (Shaded.fixed) = integer_of_Shaded (1),                   "so has one of 'constexpr'");
      check (Whole (Fathom'Enum_Rep (Shaded.deep)) = integer_of_Shaded (2),        "one of an enumeration with a scope");
      check (Whole (Shaded.Within'Enum_Rep (Shaded.own)) = integer_of_Shaded (3),  "one of an enumeration of its class");
      check (shade_as_it_is (Shaded.none) = integer_of_Shaded (4) and integer_of_Shaded (4) = 6,
                                                                                   "one which no literal has");
      check (Stark_holder.which = stark,                                           "and one of an instance, whose value is a parameter of the typedef");
   end constants_of_a_typedef_of_an_Enumeration;

   characters_and_strings_which_were_left_out :
   declare
      use interfaces.C.Strings;
      use type interfaces.C.double;
   begin
      --  (Until 2026-12-11 each of these was left out: the '%constant's and the arrays with a warning, the '#define's
      --  with nothing said, and the strings with a warning.)
      --
      check (Whole (A_SIGNED_A)   = integer_of_a_signed_a and A_SIGNED_A = 97,       "'%constant signed char = 'a'' is the number of the character");
      check (Whole (A_HIGH_BYTE)  = integer_of_a_high_byte and A_HIGH_BYTE = 233,    "one of 'unsigned char' beyond 127 is that number");
      check (Whole (A_HIGH_SIGN)  = integer_of_a_high_sign and A_HIGH_SIGN = -23,    "and one of 'signed char' is below zero, as C++ converts it");
      check (Whole (A_SHORT_LINE) = integer_of_a_short_line,                         "a character with an escape which is the value of a 'short'");
      check (AN_INT_OF_A_C = 99,                                                     "one which is the value of an 'int', a named number");
      check (A_REAL_OF_A_D = real_of_a_d and A_REAL_OF_A_D = 100.0,                  "and one which is the value of a 'double'");

      check (Whole (wchar_t'Pos  (A_CAST_WIDE))        = integer_of_A_CAST_WIDE and A_CAST_WIDE = wchar_t'Val (97),
                                                                                                     "'#define ((wchar_t) L'a')' is a constant of 'wchar_t'");
      check (Whole (wchar_t'Pos  (A_CAST_WIDE_LETTER)) = integer_of_A_CAST_WIDE_LETTER,
                                                                                                     "one which is cast to a typedef of 'wchar_t' is of the typedef");
      check (Whole (char16_t'Pos (A_CAST_UNIT))        = integer_of_A_CAST_UNIT and char16_t'Pos (A_CAST_UNIT) = 16#20AC#,
                                                                                                     "one of 'char16_t', of a universal character name");
      check (Whole (wchar_t'Pos  (A_CAST_ACCENT))      = integer_of_A_CAST_ACCENT and wchar_t'Pos (A_CAST_ACCENT) = 16#E9#,
                                                                                                     "one of a character which the source holds as two bytes of UTF-8");
      check (Whole (char32_t'Pos (A_CAST_POINT))       = integer_of_A_CAST_POINT and char32_t'Pos (A_CAST_POINT) = 16#1_F600#,
                                                                                                     "one of 'char32_t', beyond sixteen bits");
      check (Whole (wchar_t'Pos  (A_CAST_OF_A_CHAR))   = integer_of_A_CAST_OF_A_CHAR,  "a 'char' which is cast to 'wchar_t'");
      check (swig.bool'Pos (A_CAST_TRUTH) = integer_of_A_CAST_TRUTH and Boolean (A_CAST_TRUTH),      "'#define ((bool) true)' is a constant which is true");
      check (swig.bool'Pos (A_CAST_FLAG)  = integer_of_A_CAST_FLAG  and not Boolean (A_CAST_FLAG),   "and one which is cast to a typedef of 'bool' is of it");
      check (A_WIDE_AS_AN_INT = integer_of_A_WIDE_AS_AN_INT,                                         "a wide character which is cast to 'int' is a number");
      check (A_WIDE_SUM       = integer_of_A_WIDE_SUM and A_WIDE_SUM = 234,                          "and so is a sum of one which a universal character name gives");

      check (         (for all Each in wide_marks'Range => Whole (wchar_t'Pos (wide_marks (Each))) = wide_mark_at (int (Each)))
             and then wide_marks'Length = 3,                                         "an array of 'wchar_t' with a value has its elements");
      check (        Whole (char16_t'Pos (unit_marks (0))) = unit_mark_at (0)
             and then Whole (char16_t'Pos (unit_marks (1))) = unit_mark_at (1)
             and then char16_t'Pos (unit_marks (0)) = 16#20AC#
             and then unit_marks (1) = unit_marks (0),                               "one of 'char16_t', of a universal character name and of the character itself");
      check (        Whole (char32_t'Pos (point_marks (0))) = point_mark_at (0)
             and then Whole (char32_t'Pos (point_marks (1))) = point_mark_at (1),    "one of 'char32_t'");
      check (        Whole (wchar_t'Pos (typed_marks (0))) = typed_mark_at (0)
             and then Whole (wchar_t'Pos (typed_marks (1))) = typed_mark_at (1),     "one of a typedef of 'wchar_t'");
      check (         (for all Each in some_marks'Range => Whole (wchar_t'Pos (some_marks (Each))) = some_mark_at (int (Each)))
             and then some_marks (3) = wchar_t'Val (0),                              "one whose value gives some of its elements: the rest are zero");
      check (         (for all Each in no_marks'Range => Whole (wchar_t'Pos (no_marks (Each))) = no_mark_at (int (Each)))
             and then no_marks'Length = 2,                                           "and one whose value is empty braces");
      check ((for all Row in grid_marks'Range (1) =>
                (for all Place in grid_marks'Range (2) =>
                   Whole (char32_t'Pos (grid_marks (Row, Place))) = grid_mark_at (int (Row), int (Place)))),
                                                                                     "an array of two dimensions");

      check (String'(Value (a_text)) = "typedef" and String'(Value (a_text)) = Value (the_text),
                                                                                     "a constant string of a typedef of a pointer to 'char' is its text");
      check (String'(Value (a_caption))     = Value (the_caption),                   "one of a typedef of the typedef");
      check (String'(Value (a_fixed_text))  = Value (the_fixed_text),                "one of 'constexpr', with quotes within it");
      check (String'(Value (a_spaced_text)) = Value (the_spaced_text),               "and one of a namespace");
      check (String'(Value (A_CONSTANT_TEXT)) = "directive",                         "a '%constant' of the typedef is its text");
      check (String'(Value (AN_EMPTY_TEXT))   = "",                                  "and one which is empty is the empty string");

      check (         String'(Value (a_blank_text)) = ""
             and then length_of_text (a_blank_text) = 0,                            "a constant string which is empty is the empty string, which C++ reads");
      check (         String'(Value (a_blank_caption)) = ""
             and then length_of_text (a_blank_caption) = 0,                         "and so is one of a typedef");
      check (         String'(Value (Titled.title)) = "titled"
             and then length_of_text (Titled.title) = 6,                             "a static constant member which is a string is its text");
      check (         String'(Value (Titled.fixed)) = "fixed"
             and then String'(Value (Titled.blank)) = "",                            "one which is 'inline' too, and one which is empty");

      check (         a_made_count = 42
             and then a_made_most  = 2_147_483_647,                                  "a constant whose value is not worked out has it from the wrapper");
      check (         a_made_ratio  = 1.5
             and then a_made_truth  = swig.bool'Val (1)
             and then a_made_letter = 'B'
             and then a_made_mark   = High_mark,                                     "one of a 'double', a truth value, a character of a namespace and a literal of an enumeration");
      check (         a_braced_count = 3
             and then a_braced_ratio = 2.5
             and then a_braced_mark  = High_mark,                                    "a constant which is written with braces and no equals sign has its value from the wrapper");
      check (Braced.depth = 4,                                                       "and so has a member of a class which is written so");

      check (         wide_length (A_WIDE_TITLE) = 5
             and then interfaces.C.to_Ada (swig.pointers.c_wchar_t_Pointers.Value (A_WIDE_TITLE)) = "title",
                                                                                     "a wide string which a '#define' gives is a pointer to its characters, from the wrapper");
      check (         wide_length (A_WIDE_MIXED) = 7
             and then wide_at (A_WIDE_MIXED, 1) = 16#20AC#
             and then wide_at (A_WIDE_MIXED, 3) = 9
             and then wide_at (A_WIDE_MIXED, 4) = Character'Pos ('"')
             and then wide_at (A_WIDE_MIXED, 6) = Character'Pos ('\'),               "one with a universal character name, a tab, a quote and a backslash");
      check (         wide_length (A_WIDE_HERE) = 6
             and then wide_at (A_WIDE_HERE, 4) = 16#20AC#
             and then wide_at (A_WIDE_HERE, 5) = Character'Pos ('\'),                "one of the interface file alone, whose literal the wrapper writes");
      check (         at_16 (A_TITLE_16, 3) = 16#20AC#
             and then at_16 (A_TITLE_16, 7) = Character'Pos ('n')
             and then at_16 (A_TITLE_16, 8) = 0
             and then at_32 (A_TITLE_32, 6) = 16#1F600#
             and then at_32 (A_TITLE_32, 9) = Character'Pos ('o'),                   "and a string of UTF-16 and one of UTF-32 which a directive gives");

      check (         wide_length (a_wide_name) = 5
             and then wide_at (a_wide_name, 4) = 16#20AC#
             and then at_16 (a_name_16, 6) = Character'Pos ('n')
             and then at_32 (a_name_32, 1) = 16#1F600#,                              "a constant pointer to a wide string has its value from the wrapper");
      check (         wide_length (Worded.label) = 5
             and then wide_at (Worded.label, 0) = Character'Pos ('l'),               "and so has a member of a class which is one");

      check (         String'(interfaces.C.Strings.Value (A_NAMED_TEXT)) = "a" & Character'Val (226) & Character'Val (130) & Character'Val (172) & "b"
             and then length_of_text (A_NAMED_TEXT) = 5,                             "a universal character name in a narrow string is its bytes of UTF-8");
      check (         String'(interfaces.C.Strings.Value (A_QUERY_TEXT)) = "what?"
             and then length_of_text (A_BIG_TEXT) = 6
             and then String'(interfaces.C.Strings.Value (A_SLASHED_TEXT)) = "a\u20acb",
                                                                                     "an escaped question mark, a name of eight digits, and a backslash ahead of what is no name");
      check (         String'(interfaces.C.Strings.Value (a_named_pointer)) = "d" & Character'Val (195) & Character'Val (169) & "f"
             and then a_named_array'Length = 5
             and then a_named_array (3) = interfaces.C.char'Val (63)
             and then named_length = 4,                                              "a constant pointer, an array and a default argument with such a name");

      check (         a_wide_array'Length = 4
             and then a_wide_array (2) = wchar_t'Val (16#20AC#)
             and then a_wide_array (3) = wide_nul
             and then a_wide_room'Length = 6
             and then to_Ada (a_wide_room) = "ab",                                   "a wide string which is the value of an array is its characters and its nul");
      check (         an_array_16'Length = 4
             and then an_array_16 (1) = char16_t'Val (16#D83D#)
             and then an_array_16 (2) = char16_t'Val (16#DE00#)
             and then an_array_32'Length = 3
             and then an_array_32 (1) = char32_t'Val (16#1F600#),                    "one of UTF-16, with a surrogate pair, and one of UTF-32");
   end characters_and_strings_which_were_left_out;


   strings_with_a_nul_within :
   declare
      use type interfaces.C.long;

      --  Each array has as many elements as the compiler counts, and each element is the compiler's.
      --
      function agrees (the_Array : in char_array;   Which : in int) return Boolean
      is (         the_Array'Length = size_t (parts_length (Which))
          and then (for all i in the_Array'Range => long (char'Pos (the_Array (i))) = part_of (Which, int (i - the_Array'First))));

      function agrees (the_Array : in wchar_array;   Which : in int) return Boolean
      is (         the_Array'Length = size_t (parts_length (Which))
          and then (for all i in the_Array'Range => long (wchar_t'Pos (the_Array (i))) = part_of (Which, int (i - the_Array'First))));

      function agrees (the_Array : in char16_array;   Which : in int) return Boolean
      is (         the_Array'Length = size_t (parts_length (Which))
          and then (for all i in the_Array'Range => long (char16_t'Pos (the_Array (i))) = part_of (Which, int (i - the_Array'First))));

      function agrees (the_Array : in char32_array;   Which : in int) return Boolean
      is (         the_Array'Length = size_t (parts_length (Which))
          and then (for all i in the_Array'Range => long (char32_t'Pos (the_Array (i))) = part_of (Which, int (i - the_Array'First))));
   begin
      --  (Until 2026-12-27 each array was as long as its string up to the first nul: 'two_parts' was of three
      --  elements where C has six, and 'starts_at_nul' of one where C has four.)
      --
      check (         two_parts'Length = 6
             and then two_parts (3) = char'Val (Character'Pos ('c'))
             and then two_parts (5) = nul
             and then agrees (two_parts, 0),                                         "an array whose string has a nul within it has what follows the nul too");
      check (         parts_in_room'Length = 8
             and then parts_in_room (4) = char'Val (Character'Pos ('d'))
             and then agrees (parts_in_room, 1),                                     "and so has one which is longer than its string");
      check (         ends_twice'Length = 4
             and then agrees (ends_twice, 2),                                        "a string which ends in a nul has that nul and its own");
      check (         starts_at_nul'Length = 4
             and then starts_at_nul (1) = char'Val (Character'Pos ('a'))
             and then agrees (starts_at_nul, 3),                                     "one which begins with a nul has what follows it");
      check (         nul_alone'Length = 2
             and then agrees (nul_alone, 4),                                         "and one which is a nul alone is two of them");
      check (         joined_parts'Length = 9
             and then joined_parts (7) = char'Val (Character'Pos ('f'))
             and then agrees (joined_parts, 5),                                      "literals which are joined are one string, with each nul among them");
      check (         octal_parts'Length = 6
             and then octal_parts (4) = char'Val (Character'Pos ('1'))
             and then agrees (octal_parts, 6),                                       "a nul which is written by three digits, and a digit after one");
      check (         high_parts'Length = 4
             and then high_parts (2) = char'Val (255)
             and then agrees (high_parts, 7),                                        "bytes above 127 on either side of a nul");
      check (         wide_parts'Length = 6
             and then wide_parts (4) = wchar_t'Val (Character'Pos ('d'))
             and then agrees (wide_parts, 8),                                        "a wide string with a nul within it");
      check (         wide_in_room'Length = 8
             and then wide_in_room (2) = wchar_t'Val (Character'Pos ('b'))
             and then agrees (wide_in_room, 9),                                      "and one in an array which is longer");
      check (         parts_16'Length = 5
             and then parts_16 (2) = char16_t'Val (16#D83D#)
             and then agrees (parts_16, 10),                                         "one of UTF-16, with a surrogate pair after the nul");
      check (         parts_32'Length = 4
             and then agrees (parts_32, 11),                                         "and one of UTF-32");
      check (         fixed_parts'Length = 4
             and then agrees (fixed_parts, 12),                                      "an array which 'constexpr' declares");
      check (         Parted.held'Length = 5
             and then Parted.held (3) = char'Val (Character'Pos ('z'))
             and then agrees (Parted.held, 13),                                      "and a static member of a class");

      check (         String'(interfaces.C.Strings.Value (pointed_parts)) = "ab"
             and then length_of_text (pointed_parts) = 2
             and then String'(interfaces.C.Strings.Value (PARTS_TEXT)) = "ab"
             and then length_of_text (PARTS_TEXT) = 2,                               "a pointer to such a string ends at the nul, as a string of C does");
      check (         wide_length (PARTS_WIDE_TEXT) = 2
             and then wide_at (PARTS_WIDE_TEXT, 3) = Character'Pos ('c')
             and then wide_at (PARTS_WIDE_TEXT, 5) = 0,                              "the pointer to a wide one points to the whole of what the header has");
      check (         wide_length (OWN_PARTS_WIDE_TEXT) = 1
             and then wide_at (OWN_PARTS_WIDE_TEXT, 2) = Character'Pos ('q')
             and then wide_at (OWN_PARTS_WIDE_TEXT, 3) = 0,                          "and to the whole of the literal which the wrapper writes for one of the interface file alone");
   end strings_with_a_nul_within;


   arrays_which_constexpr_declares :
   begin
      --  (Until 2026-12-18 each was left out, with a warning: its type has no qualifier.)
      --
      check (         fixed_steps'Length = 3
             and then (for all i in fixed_steps'Range => fixed_steps (i) = fixed_step_at (int (i))),
                                                                                     "an array which 'constexpr' declares has the value which C++ reads");
      check (         fixed_scales'Length = 2
             and then (for all i in fixed_scales'Range => fixed_scales (i) = fixed_scale_at (int (i))),
                                                                                     "one of no given length has as many elements as its value");
      check (         fixed_name'Length = size_t (fixed_name_size)
             and then to_Ada (fixed_name) = "abc",                                   "one of characters has its string and its nul");
      check ((for all i in size_t range 0 .. 1 => (for all j in size_t range 0 .. 1 => fixed_grid (i, j) = fixed_grid_at (int (i), int (j)))),
                                                                                     "and one of two dimensions has its rows");
   end arrays_which_constexpr_declares;


   literals_of_the_type_which_C_gives_them :
   begin
      --  Within the braces of an enumeration which names its underlying type, a literal is of that type.
      --
      check (Whole (Flags_over'Enum_Rep (flag_all)) = value_of_flag_all and Flags_over'Enum_Rep (flag_all) = 4294967295,
                                                                                     "'all = ~none' of an enumeration over 'unsigned' is all ones, and not -1");
      check (Whole (Flags_over'Enum_Rep (flag_most))   = value_of_flag_most,         "and a literal which shifts it is half of that");
      check (Whole (Plain_over'Enum_Rep (plain_all))   = value_of_plain_all,         "so it is where the enumeration has no scope");
      check (Whole (Plain_over'Enum_Rep (plain_low))   = value_of_plain_low,         "where 'none - 4' wraps");
      check (swig.unsigned_long_Long (Long_over'Enum_Rep (long_all)) = value_of_long_all,
                                                                                     "one over 'unsigned long long' is all ones of 64 bits");
      check (        Whole (Byte_over'Enum_Rep (byte_all)) = value_of_byte_all
             and then Whole (Byte_over'Enum_Rep (byte_few)) = value_of_byte_few,     "a literal of a byte is promoted to an 'int'");
      check (Whole (Short_over'Enum_Rep (short_twice)) = value_of_short_twice,       "as is one of a 'short'");
      check (Whole (Plain_scope'Enum_Rep (scope_not))  = value_of_scope_not,         "one of a scoped enumeration which names no type is an 'int'");

      --  Within the braces of one which names none, it is of the type of its value.
      --
      check (Whole (No_sign'Enum_Rep (sign_all)) = value_of_sign_all and No_sign'Enum_Rep (sign_all) = 4294967295,
                                                                                     "'all = ~none' where 'none = 0u' is all ones");
      check (Whole (Beyond'Enum_Rep (beyond_big))      = value_of_beyond_big,        "a literal beyond an 'int' has its value");
      check (Whole (Both'Enum_Rep (both_big))          = value_of_both_big,          "beside one below zero too");
      check (Whole (Grows'Enum_Rep (grows_twice)) = value_of_grows_twice and Grows'Enum_Rep (grows_twice) = 3705032704,
                                                                                     "twice a literal with no sign wraps");
      check (Whole (Grows'Enum_Rep (grows_more)) = value_of_grows_more and Grows'Enum_Rep (grows_more) = 8000000000,
                                                                                     "and twice one which is a 'long' does not");
      check (Whole (Past'Enum_Rep (past_next))         = value_of_past_next,         "a literal with no value follows the greatest 'int'");
      check (        Whole (Past'Enum_Rep (past_has_no_sign)) = value_of_past_has_no_sign
             and then Whole (Past'Enum_Rep (past_size))        = value_of_past_size, "and is of the type which the compiler chooses for it");
      check (Whole (anonymous_enum_2'Enum_Rep (loose_all)) = value_of_loose_all,     "so it is of an enumeration with no name");
      check (Whole (anonymous_enum_3'Enum_Rep (apart_big)) = value_of_apart_big,     "and of another");

      --  After the braces, a literal is of the type of its enumeration: of the underlying type which is named, or of
      --  that which the compiler gives the enumeration for all its literals.
      --
      check (flags_wide = integer_of_flags_wide and flags_wide = 4294967295,         "a literal over 'unsigned' which is cast to 64 bits is not all ones of them");
      check (long_wide  = integer_of_long_wide,                                      "one over 'unsigned long long' is");
      check (scope_less = integer_of_scope_less and scope_less = -4,                 "one of a scoped enumeration keeps its sign");
      check (plain_sum  = integer_of_plain_sum and plain_sum = 4294967296,           "'all + 1LL' over 'unsigned' is 4294967296, and not 0");
      check (plain_below = integer_of_plain_below and plain_below = 4294967295,      "'none - 1' wraps there, and is not -1");
      check (plain_is_above = integer_of_plain_is_above and plain_is_above = 1,      "so that it is above zero");
      check (byte_below  = integer_of_byte_below and byte_below = -1,                "'none - 1' over a byte is -1, as a byte is promoted");
      check (short_below = integer_of_short_below,                                   "as is one over a 'short'");
      check (sign_sum    = integer_of_sign_sum and sign_sum = 4294967296,            "a literal of an enumeration which names no type has no sign where its enumeration has none");
      check (beyond_below = integer_of_beyond_below and beyond_below = 4294967295,   "'none - 1' wraps where another literal is beyond an 'int'");
      check (both_twice   = integer_of_both_twice and both_twice = 8000000000,       "and twice that literal does not, where one is below zero");
      check (both_below   = integer_of_both_below and both_below = -2,               "of which one less is below it");
      check (both_size    = integer_of_both_size and both_size = 8,                  "a literal of such an enumeration is of eight bytes");
      check (beyond_size  = integer_of_beyond_size and beyond_size = 4,              "and of four where an 'unsigned' holds them all");
      check (loose_sum    = integer_of_loose_sum,                                    "so it is of an enumeration with no name");
      check (apart_below  = integer_of_apart_below,                                  "and of another");

      --  A literal which is named from another scope.
      --
      check (        Whole (Near_set'Enum_Rep (entire)) = value_of_near_entire
             and then Whole (Far_set'Enum_Rep (entire))  = value_of_far_entire,      "two enumerations of two namespaces have a literal of one name");
      check (near_sum  = integer_of_near_sum and near_sum = 4294967296,              "which is of its own enumeration within the first namespace");
      check (far_sum   = integer_of_far_sum  and far_sum  = 0,                       "and within the second");
      check (from_near = integer_of_from_near and from_near = 4294967296,            "and from outside the first");
      check (from_far  = integer_of_from_far  and from_far  = -1,                    "and the second");
      check (Reach_base.within = value_of_within and Reach_base.within = 4294967295, "a literal of a class is of its enumeration within the class");
      check (from_class = integer_of_from_class and from_class = 4294967295,         "and from outside it");
      check (from_other = integer_of_from_other and from_other = -1,                 "as is one of the same name of another class");
      check (Reach_derived.inherited = value_of_inherited and Reach_derived.inherited = 4294967295,
                                                                                     "and one which a class has from its base is that of the base");
   end literals_of_the_type_which_C_gives_them;

   macros_which_hold_the_size_of_a_type :
   declare
      use type interfaces.C.unsigned_long,
               interfaces.C.double;
   begin
      --  '#define MAXCONDLEN_1 (MAXCONDLEN - sizeof(char*))', of hunspell. (Until 2026-12-18 the preprocessor of the
      --  core handed no such macro on, and nothing was said of it.)
      --
      check (         Whole (SIZED_LESS_POINTER) = integer_of_SIZED_LESS_POINTER
             and then SIZED_LESS_POINTER         = 12,                               "a macro whose value holds the size of a pointer is a constant");
      check (Whole (SIZED_TWO_POINTERS) = integer_of_SIZED_TWO_POINTERS,             "as is one of the size of a pointer to nothing");
      check (Whole (SIZED_BITS_OF_LONG) = integer_of_SIZED_BITS_OF_LONG,             "and of a type of two words");
      check (         Whole (SIZED_SUM) = integer_of_SIZED_SUM
             and then SIZED_SUM         = 7,                                         "and of the sizes of several, one of them a typedef");
      check (         SIZED_AS_AN_INT   = integer_of_SIZED_AS_AN_INT
             and then SIZED_AS_AN_INT   = 4,                                         "a size which is cast to an 'int' is one");
      check (         SIZED_BELOW_ZERO  = integer_of_SIZED_BELOW_ZERO
             and then SIZED_BELOW_ZERO  = -96,                                       "so that less than it is below zero");
      check (SIZED_ABOVE_ZERO = unsigned_of_SIZED_ABOVE_ZERO,                        "where a size which is not cast has no sign, and wraps");
      check (swig.bool'Pos (SIZED_IS_WIDE) = integer_of_SIZED_IS_WIDE,               "a size is compared");
      check (SIZED_CHOSEN          = integer_of_SIZED_CHOSEN,                        "and chosen by");
      check (Whole (SIZED_TYPEDEF) = integer_of_SIZED_TYPEDEF,                       "the size of a typedef is that of its type of Ada");
      check (Whole (SIZED_FOUR)    = integer_of_SIZED_FOUR,                          "and that of an array is the size of its elements");
      check (Whole (SIZED_DECLARED) = integer_of_SIZED_DECLARED,                     "the size of a pointer to a class which is declared alone is a number");
      check (         Whole (SIZED_PAIR_POINTER)   = integer_of_SIZED_PAIR_POINTER
             and then Whole (SIZED_STRUCT_POINTER) = integer_of_SIZED_STRUCT_POINTER,
                                                                                     "as is that of a pointer to a class which is defined");
      check (Whole (SIZED_TRUTH)       = integer_of_SIZED_TRUTH,                     "the size of a truth value is that of its type of Ada");
      check (Whole (SIZED_LONG_DOUBLE) = integer_of_SIZED_LONG_DOUBLE,               "as is that of the longest real type");
      check (Whole (SIZED_WIDE_LETTER) = integer_of_SIZED_WIDE_LETTER,               "and of a wide character");
      check (SIZED_HALF_AGAIN = real_of_SIZED_HALF_AGAIN,                            "a size which is multiplied by a real number is a 'double'");
      check (Whole (SIZED_STATED) = Whole (size_of_the_pointer_stated),              "a constant which a directive gives the size of a pointer to a class is a number");
   end macros_which_hold_the_size_of_a_type;

   sizes_of_types_which_are_no_numbers :
   begin
      --  (Until 2026-12-18 each of these was left out, with a warning: the evaluator knew the sizes of the numbers, of
      --  the pointers which are written with a star and of the arrays of numbers alone. The size of the type of Ada
      --  was then written as that of the type, which is two bits for an enumeration of three literals, and nought
      --  bytes: it is that of an object of the type.)
      --
      check (         Whole (SIZED_OF_HUE) = integer_of_SIZED_OF_HUE
             and then Whole (SIZED_OF_HUE) = 4,                                      "the size of an enumeration is that of an 'int'");
      check (         Whole (SIZED_OF_TINY) = integer_of_SIZED_OF_TINY
             and then Whole (SIZED_OF_TINY) = 1,                                     "but where it names a type of another size");
      check (Whole (SIZED_OF_FAR)     = integer_of_SIZED_OF_FAR,                     "which may be greater");
      check (         Whole (SIZED_OF_TIGHT) = integer_of_SIZED_OF_TIGHT
             and then Whole (SIZED_OF_TIGHT) = 1,                                    "or an attribute packs it");
      check (Whole (SIZED_OF_GREAT)   = integer_of_SIZED_OF_GREAT,                   "or a literal of it is beyond an 'int'");
      check (Whole (SIZED_OF_TINT)    = integer_of_SIZED_OF_TINT,                    "the size of a typedef of an enumeration is that of the enumeration");
      check (Whole (SIZED_OF_REF)     = integer_of_SIZED_OF_REF,                     "the size of a typedef of a pointer is that of a pointer");
      check (         Whole (SIZED_OF_QUAD) = integer_of_SIZED_OF_QUAD
             and then Whole (SIZED_OF_QUAD) = 16,                                    "the size of a typedef of an array is that of its elements");
      check (         Whole (SIZED_OF_GRID) = integer_of_SIZED_OF_GRID
             and then Whole (SIZED_OF_GRID) = 48,                                    "as is that of an array of such arrays");
      check (Whole (SIZED_OF_HANDLER) = integer_of_SIZED_OF_HANDLER,                 "the size of a pointer to a function is that of a pointer");
      check (Whole (SIZED_OF_TEXT)    = integer_of_SIZED_OF_TEXT,                    "as is that of a typedef of a string");
      check (         Whole (SIZED_OF_OCTETS) = integer_of_SIZED_OF_OCTETS
             and then Whole (SIZED_OF_OCTETS) = 16,                                  "the size of an array of a typedef is that of its elements");
      check (Whole (SIZED_OF_TWO_DIM)  = integer_of_SIZED_OF_TWO_DIM,                "of two dimensions too");
      check (Whole (SIZED_OF_CONSTANT) = integer_of_SIZED_OF_CONSTANT,               "the size of a type which is written as constant is that of the type");
      check (Whole (SIZED_OF_VOLATILE) = integer_of_SIZED_OF_VOLATILE,               "as is that of one which is written as volatile");
      check (Whole (SIZED_OF_HEADING)  = integer_of_SIZED_OF_HEADING,                "the size of an enumeration of a namespace is known");
      check (Whole (SIZED_OF_SPAN_REF) = integer_of_SIZED_OF_SPAN_REF,               "as is that of a typedef of a pointer of a namespace");
      check (         Whole (SIZED_OF_REFS) = integer_of_SIZED_OF_REFS
             and then Whole (SIZED_OF_REFS) = 40,                                    "the size of an array of a typedef of a pointer is that of its pointers");
      check (         Whole (SIZED_OF_SEVERAL) = integer_of_SIZED_OF_SEVERAL
             and then Whole (SIZED_OF_SEVERAL) = 16,                                 "and the sizes of an array of an enumeration and of its typedef are added");
   end sizes_of_types_which_are_no_numbers;


   --  A '#define' which is a string of UTF-16 or of UTF-32 is a pointer to its characters, of the type which its
   --  prefix says. (Until 2026-12-18 each was a narrow string of the same text.)
   --
   strings_of_UTF_16_and_of_UTF_32_in_macros:
   begin
      check (         length_16 (A_MACRO_16) = 5
             and then at_16 (A_MACRO_16, 0) = Character'Pos ('t')
             and then at_16 (A_MACRO_16, 4) = Character'Pos ('e'),                   "a macro which is a string of UTF-16 is a pointer to its characters");
      check (         length_32 (A_MACRO_32) = 5
             and then at_32 (A_MACRO_32, 0) = Character'Pos ('t')
             and then at_32 (A_MACRO_32, 4) = Character'Pos ('e'),                   "and one of UTF-32 too");
      check (String'(interfaces.C.Strings.Value (A_MACRO_8)) = "title",              "one of UTF-8 is a narrow string");
      check (         length_16 (A_JOINED_16) = 6
             and then at_16 (A_JOINED_16, 0) = Character'Pos ('o')
             and then at_16 (A_JOINED_16, 5) = Character'Pos ('o')
             and then length_32 (A_JOINED_32) = 6
             and then at_32 (A_JOINED_32, 3) = Character'Pos ('t'),                  "one which is joined of strings is of the prefix which one of them has");
      check (         length_16 (A_RAW_16) = 3
             and then at_16 (A_RAW_16, 1) = Character'Pos ('\')
             and then at_16 (A_RAW_16, 2) = Character'Pos ('n'),                     "a raw one keeps its backslash");
      check (         length_16 (A_BLEND_16) = 7
             and then at_16 (A_BLEND_16, 1) = 16#20AC#
             and then at_16 (A_BLEND_16, 3) = 9
             and then at_16 (A_BLEND_16, 4) = Character'Pos ('"')
             and then at_16 (A_BLEND_16, 6) = Character'Pos ('\')
             and then length_32 (A_BLEND_32) = 2
             and then at_32 (A_BLEND_32, 1) = 16#1F600#,                             "one with a universal character name, a tab, a quote and a backslash, and one in brackets");
      check (length_16 (AN_EMPTY_16) = 0,                                            "and one of no character");
   end strings_of_UTF_16_and_of_UTF_32_in_macros;


   --  A macro whose value is the size of a class, or is worked out from one, has its value from the wrapper, and is
   --  of the type which C++ gives it. (Until 2026-12-18 each was left out, with a warning.)
   --
   sizes_of_Classes_in_Macros :
   begin
      check (THE_SIZE_OF_A_SPOT = 12 and THE_SIZE_OF_A_SPOT = size_as_compiled (0),          "a macro which is the size of a class of a namespace is that size");
      check (THE_SIZE_OF_A_PART = 16 and THE_SIZE_OF_A_PART = size_as_compiled (1),          "so is that of a class within a class");
      check (THE_SIZE_OF_A_TYPEDEF = 16 and THE_SIZE_OF_A_TYPEDEF = size_as_compiled (2),    "and that of a typedef of a class");
      check (    THE_SIZE_IS_GREAT = swig.bool'Val (1)
             and THE_SIZE_IS_GREAT = great_as_compiled,                                      "a comparison of such a size is a truth value");
      check (THE_SIZE_OR_A_LONG = 1 and THE_SIZE_OR_A_LONG = long_as_compiled,               "a choice by one is of the type of what it chooses between");
      check (THE_SIZE_AS_A_REAL = 24.0 and THE_SIZE_AS_A_REAL = real_as_compiled,            "a real number which is worked out from one is a real number");
      check (THE_SIZE_SHIFTED = 16 and THE_SIZE_SHIFTED = shifted_as_compiled,               "and a shift by one is of the type of what is shifted");
      check (the_stated_size = 16,                                                           "a constant which is declared with a type has such a value from the wrapper too");
      check (the_SIZED_PAIR = 8 and SIZED_OF_PAIRS = 16,                                     "the size of a class of no scope, whose name the macro has but for its case, and of an array of it");
   end sizes_of_Classes_in_Macros;

   constants_of_an_Enumeration_which_the_Interface_makes :
   declare
      use type swig.unsigned_long_Long;
   begin
      --  (Until 2026-12-20 the spec did not compile for a value which no literal has, nor for a literal which the
      --  compiler alone knows, of a namespace or of a class.)
      --
      check (shade_as_it_is (K_OF_NO_LITERAL) = shade_as_compiled (0) and shade_as_compiled (0) = 6,
                                                                            "a '%constant' of an enumeration whose value no literal has is read from C++");
      check (shade_as_it_is (K_BARE)          = shade_as_compiled (1),      "so is one which is written with no cast");
      check (shade_as_it_is (K_BELOW)         = shade_as_compiled (2) and shade_as_compiled (2) = -3,
                                                                            "and one below zero");
      check (shade_as_it_is (K_OF_A_REAL)     = shade_as_compiled (3) and K_OF_A_REAL = strong,
                                                                            "a real number which is cast to the enumeration is truncated");
      check (shade_as_it_is (K_WRAPPED)       = shade_as_compiled (4) and K_WRAPPED = below,
                                                                            "a number beyond the enumeration is the one which C++ makes of it");
      check (shade_as_it_is (K_OF_A_SIZE)     = shade_as_compiled (5) and shade_as_compiled (5) = 16,
                                                                            "one which is the size of a class has it from the wrapper");
      check (fathom_as_it_is (K_FATHOM) = 4,                                "one of an enumeration of two bytes");
      check (within_as_it_is (K_WITHIN) = 1,                                "one of an enumeration of a class");
      check (murky_as_it_is (K_MURKY) = 3,                                  "one of a namespace");
      check (vast_as_it_is (K_VAST) = 18_000_000_000_000_000_001,           "and one of eight bytes with no sign");
      check (K_AFTER = 7,                                                   "a constant which names one has its value");

      check (shade_as_it_is (K_OF_A_CALL) = 4 and K_OF_A_CALL = strong,     "one whose value is the result of a function has it from the wrapper");
      check (shade_as_it_is (K_OF_A_VARIABLE) = 5 and K_OF_A_VARIABLE = stark,
                                                                            "so has one whose value is a variable");
      check (shade_as_it_is (K_OF_A_LATE) = 9,                              "and one of an expression of a literal that the compiler alone knows");

      check (late_as_it_is  (K_LATE)  = 8 and K_LATE = late_one,            "a '%constant' which is a literal that the compiler alone knows has its value");
      check (later_as_it_is (K_LATER) = 10,                                 "so has one of a class");
      check (late_as_it_is  (A_LATE_SHADE) = 9 and A_LATE_SHADE = late_two, "and a macro which is one");
   end constants_of_an_Enumeration_which_the_Interface_makes;

   Pointers_which_the_Interface_makes :
   declare
      use type system.Address,
               interfaces.C.Strings.chars_ptr,
               swig.pointers.int_Pointer,
               typed_constants.Kept_mark.Pointer,
               typed_constants.Operation,
               typed_constants.p_f_int_ret_int;

      Yes : constant swig.bool := swig.bool'Val (1);
   begin
      --  (Until 2026-12-20 the spec did not compile for any of these, but for the texts, each of which was the text of its value.)
      --
      check (P_NONE = null and P_NONE_NAMED = null,                         "a '%constant' which is a null pointer is null, as 0 and as NULL");
      check (P_NONE_CAST = null and P_NONE_WORKED = null,                   "so is one which is cast, and one which is worked out");
      check (P_NONE_AS_WELL = null,                                         "and one whose value names another");
      check (P_NO_MARK = null and P_NO_REF = null,                          "one to a class is null, by a typedef too");
      check (P_NO_ADDRESS = system.null_Address and P_NO_DEPTH = system.null_Address,
                                                                            "one which is an address in Ada is the null address");
      check (P_NO_TEXT = interfaces.C.Strings.Null_Ptr and P_NO_LABEL = interfaces.C.Strings.Null_Ptr,
                                                                            "a text which is null is 'Null_Ptr', and not the text 'NULL'");
      check (P_NO_OPERATION = null and P_NO_FUNCTION = null,                "a pointer to a function is null, by a typedef and without one");

      check (is_the_end (P_END) = Yes,                                      "a '%constant' which is an address has it from the wrapper");
      check (P_END_AS_WELL = P_END,                                         "and one whose value names it has the same");
      check (mark_of (P_MARK) = 7 and mark_of (P_NO_MARK) = -1,             "one which is the result of a function points to its object");
      check (String'(interfaces.C.Strings.Value (P_LABEL)) = "kept",        "a text which a variable holds is that of the variable, and not its name");
      check (String'(interfaces.C.Strings.Value (P_LITERAL)) = "literal",   "and a literal is its text");
      check (String'(interfaces.C.Strings.Value (P_LITERAL_AS_WELL)) = "literal" and P_LABEL_AS_WELL = P_LABEL,
                                                                            "so is one whose value names a constant that is one");
   end Pointers_which_the_Interface_makes;


   null_Pointers_of_the_Header :
   declare
      use type system.Address,
               interfaces.C.int,
               interfaces.C.Strings.chars_ptr,
               swig.pointers.int_Pointer,
               typed_constants.Kept_mark.Pointer;

      package C_Strings renames interfaces.C.Strings;

      Yes : constant swig.bool := swig.bool'Val (1);
   begin
      check (null_text = C_Strings.Null_Ptr and null_constexpr = C_Strings.Null_Ptr,
                                                                            "a constant text of the header which is null is 'Null_Ptr'");
      check (null_cast = C_Strings.Null_Ptr and null_static = C_Strings.Null_Ptr, "so is one whose null is cast");
      check (null_as_well = C_Strings.Null_Ptr,                             "one whose value names another");
      check (null_label = C_Strings.Null_Ptr,                               "one of a typedef");
      check (null_inline = C_Strings.Null_Ptr and null_within = C_Strings.Null_Ptr, "one which is 'inline', and one of a namespace");
      check (is_a_null_text (null_text) = Yes,                              "and C++ has it as null");
      check (null_number = null and null_number_2 = null and null_mark = null, "a pointer to a number or to a class is null, where that is cast or named");
      check (null_place = system.null_Address,                              "and one which is an address in Ada");
      check (null_which = null_as_compiled (0) and null_size = null_as_compiled (1), "what is worked out of such a constant is as the compiler has it");
      check (Of_null'Enum_Rep (null_eight) = null_as_compiled (2) and Of_null'Enum_Rep (null_next) = null_as_compiled (3),
                                                                            "and so are the literals of an enumeration");
   end null_Pointers_of_the_Header;


   Pointers_which_the_Wrapper_gives :
   declare
      package C_Strings renames interfaces.C.Strings;
      last_Place : constant system.Address := system.storage_Elements.to_Address (system.storage_Elements.Integer_Address'Last);
      use type system.Address,
               C_Strings.chars_ptr;
   begin
      check (at_the_spot.all = 7 and which_spot (at_the_spot) = 1,          "a constant pointer of the header to a variable");
      check (which_spot (spot_too) = 2,                                     "one of a namespace, whose value is an expression");
      check (which_spot (by_typedef) = 1,                                   "and one of a typedef");
      check (String'(C_Strings.Value (spoken_too)) = "abc",                          "one to the characters of another constant");
      check (in_braces = C_Strings.Null_Ptr,                                "one which is null within braces");
      check (no_such_place = last_Place,                                    "and an address which is a number");
   end Pointers_which_the_Wrapper_gives;



   --  Each is written on several lines, as GNAT reads none of more than 32,766 characters. (Until 2026-12-20 each was one line, and the
   --  spec did not compile.)
   --
   Values_longer_than_a_Line_may_be :
   begin
      check ((for all Each in long_numbers'Range => long_numbers (Each) = long_number_at (int (Each))) and long_numbers'Length = 4096,
                                                                            "an array of four thousand numbers");
      check ((for all Each in long_marks'Range => char32_t'Pos (long_marks (Each)) = long_mark_at (int (Each))) and long_marks'Length = 2048,
                                                                            "one of two thousand wide characters");
      check (Boolean (is_long_text (long_text)) and interfaces.C.Strings.Strlen (long_text) = 5 * 512 * 15,
                                                                            "and a text of thirty-eight thousand characters");
   end Values_longer_than_a_Line_may_be;


   A_Character_of_UTF_8 :
   begin
      check (high_of_8 = -23 and high_of_8_is = -23,                        "a character of UTF-8 has the sign of a 'char' in C++17");
   end A_Character_of_UTF_8;

   Literals_which_are_wide_Characters :
   begin
      check (         wide_mark_is (WIDE_KIND) = 98       and then kinds_of_mark'Enum_Rep (WIDE_KIND) = 98
             and then wide_mark_is (EURO_KIND) = 8364     and then kinds_of_mark'Enum_Rep (EURO_KIND) = 8364
             and then wide_mark_is (FACE_KIND) = 128512   and then kinds_of_mark'Enum_Rep (FACE_KIND) = 128512
             and then wide_mark_is (BYTE_KIND) = 99       and then kinds_of_mark'Enum_Rep (BYTE_KIND) = 99,
                                                                            "literals of an enumeration whose values are wide characters");
      check (         kinds_of_mark'Enum_Rep (SUM_KIND)   = 107
             and then kinds_of_mark'Enum_Rep (AFTER_KIND) = wide_mark_is (AFTER_KIND)
             and then wide_mark_is (AFTER_KIND)        = 108,              "and one which is worked out of such a one, and the one after it");
   end Literals_which_are_wide_Characters;

   finish;
end Tester;
