with
     typed_constants.Binding,
     typed_constants.Limits,
     typed_constants.Pool8,
     typed_constants.Graded,
     typed_constants.Signs,

     interfaces,

     swig.pointers,
     interfaces.C,
     System,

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
      check (Whole (UNSIGNED_DIVISION)     = integer_of_UNSIGNED_DIVISION,      "'-1 / 2u' is a division of unsigned numbers");
      check (Whole (UNSIGNED_DIVISION)     = 2147483647,                        "which is half of all ones");
      check (WRAPPED_SUM                   = integer_of_WRAPPED_SUM,            "'0xFFFFFFFF + 1' wraps at the width of an unsigned");
      check (Whole (HALF_OF_A_DIFFERENCE)  = integer_of_HALF_OF_A_DIFFERENCE,   "'(1u - 2) / 2' is unsigned throughout");
      check (Whole (ALL_ONES_IS_MINUS_ONE) = integer_of_ALL_ONES_IS_MINUS_ONE,  "'-1 == 0xFFFFFFFF' compares them as unsigned");
      check (CAST_WITHIN                   = integer_of_CAST_WITHIN,            "a cast to 'double' within an integer makes its division real");
      check (CAST_WITHIN                   = 7,                                 "which is 7, and not 6");
      check (SUM_OF_SHORTS                 = integer_of_SUM_OF_SHORTS,          "two shorts are added as ints");
      check (SUM_OF_SHORTS                 = 60000,                             "which a short does not hold");
      check (TWICE_AN_UNSIGNED             = integer_of_TWICE_AN_UNSIGNED,      "'2 * (unsigned) -1' is unsigned, and beyond an int");
      check (Whole (GUARDED)               = integer_of_GUARDED,                "the right of '&&' is not worked out where the left is zero");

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
      check (all_ones_as_an_int               = integer_of_all_ones_as_an_int,   "'const int = 0xFFFFFFFF' is converted to an int");
      check (all_ones_as_an_int               = -1,                              "which is -1");
      check (the_top_bit                      = integer_of_the_top_bit,          "'1 << 31' is the least int");
      check (all_ones_widened                 = value_of_all_ones_widened,       "'const unsigned long = ~0u' is all ones of an unsigned");
      check (Whole (minus_one_unsigned)       = integer_of_minus_one_unsigned,   "'const long = -1u' is that number too");
      check (all_ones_of_64                   = value_of_all_ones_of_64,         "'const unsigned long long = -1' is all ones of 64 bits");
      check (Whole (all_ones_as_a_short)      = integer_of_all_ones_as_a_short,  "'const short = 0xFFFF' is -1");
      check (Whole (three_hundred)            = integer_of_three_hundred,        "'const unsigned char = 300' wraps to 44");
      check (Whole (five_is_true)             = integer_of_five_is_true,         "'const bool = 5' is true, which is 1");
      check (truncated                        = integer_of_truncated,            "'const int = 2.9' is truncated");
      check (chosen                           = integer_of_chosen,               "a conditional is worked out");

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

   finish;
end Tester;
