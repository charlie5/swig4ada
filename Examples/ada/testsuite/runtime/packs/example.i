/* The packs of a template, expanded within what its instances are declared with. */

%module packs

%{
#include "example.h"
%}

%include "templates.h"

%template (Sum_none)   Sum<>;
%template (Sum_0)      Sum<0>;
%template (Sum_2)      Sum<2>;
%template (Sum_3)      Sum<3>;
%template (Sum_5)      Sum<5>;
%template (Sum_7)      Sum<7>;
%template (Sum_8)      Sum<8>;
%template (Sum_1_2)    Sum<1, 2>;
%template (Sum_2_3)    Sum<2, 3>;
%template (Sum_2_4)    Sum<2, 4>;
%template (Sum_3_4)    Sum<3, 4>;
%template (Sum_3_6)    Sum<3, 6>;
%template (Sum_4_6)    Sum<4, 6>;
%template (Sum_8_2)    Sum<8, 2>;
%template (Sum_9_5)    Sum<9, 5>;
%template (Sum_1_4)    Sum<1, 4>;
%template (Sum_1_2_5)  Sum<1, 2, 5>;
%template (Sum_4_5_6)  Sum<4, 5, 6>;
%template (Sum_7_3_4)  Sum<7, 3, 4>;
%template (Sum_less)   Sum<-1, 2>;
%template (Sum_10_20)  Sum<10, 20>;
%template (Sum_9_2_3_5)    Sum<9, 2, 3, 5>;
%template (Sum_2_3_1_2)    Sum<2, 3, 1, 2>;
%template (Sum_1_2_7_3_4)  Sum<1, 2, 7, 3, 4>;

%template (Number_1)   Number<1>;
%template (Number_2)   Number<2>;
%template (Number_3)   Number<3>;

%template (Truths_false_true)  Truths<false, true>;
%template (Truths_true)        Truths<true>;
%template (Truths_false)       Truths<false>;

%template (Letters_a_comma)    Letters<'a', ',', '!'>;

%template (Kinds_int_short)         Kinds<int, short>;
%template (Kinds_double_char)       Kinds<double, char>;
%template (Kinds_int_short_char)    Kinds<int, short, char>;
%template (Kinds_char)              Kinds<char>;
%template (Kinds_numbers)           Kinds<Number<2>, Number<3> >;

%template (Pair_int_double)    Pair<int, double>;
%template (Pair_short_char)    Pair<short, char>;
%template (Kinds_pairs)        Kinds<Pair<int, double>, Pair<short, char> >;

%extend Holder
{
  int how_many ()     { return sizeof... (N); }
  int in_code  ()     { int t = 0;  for (int i : {0, N...}) t = 10 * t + i;  return t; }
  int next_one ()     { return Sum< (N + 1)... > ().shown (); }
}

%include "example.h"

%template (Plain_1_2)       Plain<1, 2>;
%template (Plain_none)      Plain<>;
%template (Next_1_2)        Next<1, 2>;
%template (Next_4)          Next<4>;
%template (Next_none)       Next<>;
%template (Doubled_1_2)     Doubled<1, 2>;
%template (Tripled_1_2)     Tripled<1, 2>;
%template (Negated_1_2)     Negated<1, -2>;
%template (Chosen_1_2)      Chosen<1, 2>;
%template (Cast_1_2)        Cast<1, 2>;
%template (Above_one_1_2)   Above_one<1, 2>;

%template (Between_1_2)     Between<1, 2>;
%template (Between_none)    Between<>;
%template (Ahead_1_2)       Ahead<1, 2>;
%template (Ahead_none)      Ahead<>;
%template (Twice_over_1_2)  Twice_over<1, 2>;
%template (Spelt_a)         Spelt<'a', ','>;

%template (Counted_3)       Counted<4, 4, 4>;
%template (Counted_none)    Counted<>;
%template (With_count_3)    With_count<1, 2, 3>;
%template (Folded_3)        Folded<1, 2, 4>;
%template (From_ten_2)      From_ten<1, 2>;
%template (And_five_none)   And_five<>;
%template (All_above_2)     All_above<1, 2>;
%template (All_above_less)  All_above<1, -2>;
%template (All_above_none)  All_above<>;

%template (Sizes_2)         Sizes<char, int>;
%template (And_char_2)      And_char<int, short>;
%template (And_char_none)   And_char<>;
%template (Numbers_1_2)     Numbers<1, 2>;

%template (Each_0_1)        Each<0, 1>;
%template (Joined_2)        Joined<Second, Third>;
%template (Joined_none)     Joined<>;

%template (End_to_end)      Laid_end_to_end<Sum<1, 2>, Sum<3, 4> >;
%template (None_ahead)      Laid_end_to_end<Sum<>, Sum<3, 4> >;
%template (Added_2)         Added<Sum<1, 2>, Sum<3, 4> >;
%template (Zipped_2)        Zipped<Kinds<int, short>, Kinds<double, char> >;
%template (Scaled_2)        Scaled<10, Sum<1, 2> >;

%template (Holder_1_2)      Holder<1, 2>;
%template (take_next)       take_next<1, 2>;
%template (Fields_5)        Fields<5>;
