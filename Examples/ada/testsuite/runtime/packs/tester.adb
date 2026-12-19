with
     packs.Binding,
     packs.Above_one_1_2,
     packs.Added_2,
     packs.Ahead_1_2,
     packs.Ahead_none,
     packs.All_above_2,
     packs.All_above_less,
     packs.All_above_none,
     packs.And_char_2,
     packs.And_char_none,
     packs.And_five_none,
     packs.Between_1_2,
     packs.Between_none,
     packs.Cast_1_2,
     packs.Chosen_1_2,
     packs.Counted_3,
     packs.Counted_none,
     packs.Doubled_1_2,
     packs.Each_0_1,
     packs.End_to_end,
     packs.Fields_5,
     packs.First,
     packs.Folded_3,
     packs.From_ten_2,
     packs.Holder_1_2,
     packs.Joined_2,
     packs.Joined_none,
     packs.Kinds_char,
     packs.Kinds_int_short_char,
     packs.Kinds_numbers,
     packs.Kinds_pairs,
     packs.Last,
     packs.Letters_a_comma,
     packs.Negated_1_2,
     packs.Next_1_2,
     packs.Next_4,
     packs.Next_none,
     packs.None_ahead,
     packs.Number_1,
     packs.Number_2,
     packs.Numbers_1_2,
     packs.Plain_1_2,
     packs.Plain_none,
     packs.Scaled_2,
     packs.Second,
     packs.Sizes_2,
     packs.Spelt_a,
     packs.Sum_0,
     packs.Sum_10_20,
     packs.Sum_1_2,
     packs.Sum_1_2_5,
     packs.Sum_1_2_7_3_4,
     packs.Sum_1_4,
     packs.Sum_2_3,
     packs.Sum_2_3_1_2,
     packs.Sum_2_4,
     packs.Sum_3,
     packs.Sum_3_6,
     packs.Sum_4_5_6,
     packs.Sum_4_6,
     packs.Sum_5,
     packs.Sum_7,
     packs.Sum_7_3_4,
     packs.Sum_8_2,
     packs.Sum_9_2_3_5,
     packs.Sum_9_5,
     packs.Sum_less,
     packs.Sum_none,
     packs.Third,
     packs.Tripled_1_2,
     packs.Truths_false,
     packs.Truths_false_true,
     packs.Truths_true,
     packs.Twice_over_1_2,
     packs.With_count_3,
     packs.Zipped_2,
     interfaces.C,
     Checks;


procedure Tester
--
--  The packs of a template, in the expressions and the types which its instances are declared with. A class which is derived
--  from an instance is taken for that instance by 'as_<instance>', which is there where the tool has worked the same arguments
--  out as C++ has; what the instance then gives is what C++ made of them.
--
is
   use packs,
       packs.Binding,
       Checks;

   package C renames interfaces.C;

   use type C.int,
            C.unsigned;

begin
   a_Pack_in_an_Expression :
   declare
      the_Plain_1_2      : aliased Plain_1_2     .Item;
      the_Plain_none     : aliased Plain_none    .Item;
      the_Next_1_2       : aliased Next_1_2      .Item;
      the_Next_4         : aliased Next_4        .Item;
      the_Next_none      : aliased Next_none     .Item;
      the_Doubled_1_2    : aliased Doubled_1_2   .Item;
      the_Tripled_1_2    : aliased Tripled_1_2   .Item;
      the_Negated_1_2    : aliased Negated_1_2   .Item;
      the_Chosen_1_2     : aliased Chosen_1_2    .Item;
      the_Cast_1_2       : aliased Cast_1_2      .Item;
      the_Above_one_1_2  : aliased Above_one_1_2 .Item;
   begin
      check (Sum_1_2.shown (Plain_1_2.as_Sum_1_2 (the_Plain_1_2).all) = 12,                                    "a pack of values is its values");
      check (Sum_none.count (Plain_none.as_Sum_none (the_Plain_none).all) = 0,                                 "or none");
      check (Sum_2_3.shown (Next_1_2.as_Sum_2_3 (the_Next_1_2).all) = 23,                                      "an expression is written for each, '(N + 1)...'");
      check (Sum_5.shown (Next_4.as_Sum_5 (the_Next_4).all) = 5,                                               "for one");
      check (Sum_none.count (Next_none.as_Sum_none (the_Next_none).all) = 0,                                   "and for none");
      check (Sum_2_4.shown (Doubled_1_2.as_Sum_2_4 (the_Doubled_1_2).all) = 24,                                "one which begins with a number, '2 * N...'");
      check (Sum_3_6.shown (Tripled_1_2.as_Sum_3_6 (the_Tripled_1_2).all) = 36,                                "or ends with one");
      check (Sum_less.total (Negated_1_2.as_Sum_less (the_Negated_1_2).all) = 1,                               "'-N...', of 1 and -2, is -1 and 2");
      check (Sum_8_2.shown (Chosen_1_2.as_Sum_8_2 (the_Chosen_1_2).all) = 82,                                  "one which names the pack twice");
      check (Sum_1_2.shown (Cast_1_2.as_Sum_1_2 (the_Cast_1_2).all) = 12,                                      "a cast");
      check (Truths_false_true.shown (Above_one_1_2.as_Truths_false_true (the_Above_one_1_2).all) = 21,        "and a comparison");
   end a_Pack_in_an_Expression;


   a_Pack_among_other_Arguments :
   declare
      the_Between_1_2    : aliased Between_1_2   .Item;
      the_Between_none   : aliased Between_none  .Item;
      the_Ahead_1_2      : aliased Ahead_1_2     .Item;
      the_Ahead_none     : aliased Ahead_none    .Item;
      the_Twice_over_1_2 : aliased Twice_over_1_2.Item;
      the_Spelt_a        : aliased Spelt_a       .Item;
   begin
      check (Sum_9_2_3_5.shown (Between_1_2.as_Sum_9_2_3_5 (the_Between_1_2).all) = 9_235,                     "a pack between two arguments");
      check (Sum_9_5.shown (Between_none.as_Sum_9_5 (the_Between_none).all) = 95,                              "which is none");
      check (Sum_1_2_5.shown (Ahead_1_2.as_Sum_1_2_5 (the_Ahead_1_2).all) = 125,                               "one ahead of an argument");
      check (Sum_5.shown (Ahead_none.as_Sum_5 (the_Ahead_none).all) = 5,                                       "which is none");
      check (Sum_2_3_1_2.shown (Twice_over_1_2.as_Sum_2_3_1_2 (the_Twice_over_1_2).all) = 2_312,               "one which is expanded twice");
      check (Letters_a_comma.total (Spelt_a.as_Letters_a_comma (the_Spelt_a).all) = 174,                       "and one of characters, of which one is a comma");
   end a_Pack_among_other_Arguments;


   the_Count_of_a_Pack_and_a_Fold :
   declare
      the_Counted_3      : aliased Counted_3     .Item;
      the_Counted_none   : aliased Counted_none  .Item;
      the_With_count_3   : aliased With_count_3  .Item;
      the_Folded_3       : aliased Folded_3      .Item;
      the_From_ten_2     : aliased From_ten_2    .Item;
      the_And_five_none  : aliased And_five_none .Item;
      the_All_above_2    : aliased All_above_2   .Item;
      the_All_above_less : aliased All_above_less.Item;
      the_All_above_none : aliased All_above_none.Item;
   begin
      check (Sum_3.shown (Counted_3.as_Sum_3 (the_Counted_3).all) = 3,                                         "'sizeof...' is how many there are");
      check (Sum_0.shown (Counted_none.as_Sum_0 (the_Counted_none).all) = 0,                                   "or 0");
      check (Sum_4_5_6.shown (With_count_3.as_Sum_4_5_6 (the_With_count_3).all) = 456,                         "within an expression which is expanded too");
      check (Sum_3.shown (Folded_3.as_Sum_3 (the_Folded_3).all) = 3,                                           "'(N - ...)' is 1 - (2 - 4)");
      check (Sum_7.shown (From_ten_2.as_Sum_7 (the_From_ten_2).all) = 7,                                       "'(10 - ... - N)' is (10 - 1) - 2");
      check (Sum_5.shown (And_five_none.as_Sum_5 (the_And_five_none).all) = 5,                                 "'(N + ... + 5)' of none is 5");
      check (Truths_true.shown (All_above_2.as_Truths_true (the_All_above_2).all) = 1,                         "'((N > 0) && ...)' is true");
      check (Truths_false.shown (All_above_less.as_Truths_false (the_All_above_less).all) = 2,                 "or false");
      check (Truths_true.shown (All_above_none.as_Truths_true (the_All_above_none).all) = 1,                   "and of none is true");
   end the_Count_of_a_Pack_and_a_Fold;


   a_Pack_of_Types :
   declare
      the_Sizes_2        : aliased Sizes_2       .Item;
      the_And_char_2     : aliased And_char_2    .Item;
      the_And_char_none  : aliased And_char_none .Item;
      the_Numbers_1_2    : aliased Numbers_1_2   .Item;
   begin
      check (Sum_1_4.shown (Sizes_2.as_Sum_1_4 (the_Sizes_2).all) = 14,                                        "the size of each type");
      check (Kinds_int_short_char.total (And_char_2.as_Kinds_int_short_char (the_And_char_2).all) = 421,       "a pack of types ahead of another");
      check (Kinds_char.total (And_char_none.as_Kinds_char (the_And_char_none).all) = 1,                       "which is none");
      check (Kinds_numbers.count (Numbers_1_2.as_Kinds_numbers (the_Numbers_1_2).all) = 2,                     "and an instance for each value");
   end a_Pack_of_Types;


   two_Packs :
   declare
      the_End_to_end     : aliased End_to_end    .Item;
      the_None_ahead     : aliased None_ahead    .Item;
      the_Added_2        : aliased Added_2       .Item;
      the_Zipped_2       : aliased Zipped_2      .Item;
      the_Scaled_2       : aliased Scaled_2      .Item;
   begin
      check (Sum_1_2_7_3_4.shown (End_to_end.as_Sum_1_2_7_3_4 (the_End_to_end).all) = 12_734,                  "two packs of a partial specialisation, each in its place");
      check (Sum_7_3_4.shown (None_ahead.as_Sum_7_3_4 (the_None_ahead).all) = 734,                             "of which the first is none");
      check (Sum_4_6.shown (Added_2.as_Sum_4_6 (the_Added_2).all) = 46,                                        "two in one expression");
      check (Kinds_pairs.count (Zipped_2.as_Kinds_pairs (the_Zipped_2).all) = 2,                               "or in one type");
      check (Sum_10_20.total (Scaled_2.as_Sum_10_20 (the_Scaled_2).all) = 30,                                  "and one beside a parameter which is a value");
   end two_Packs;


   a_Base_Class_for_each :
   declare
      the_Each : aliased Each_0_1   .Item := Each_0_1   .construct;
      Joined   : aliased Joined_2   .Item := Joined_2   .construct;
      Nothing  : aliased Joined_none.Item := Joined_none.construct;
   begin
      check (Number_1.get (Each_0_1.as_Number_1 (the_Each).all) = 1,                                           "the first of the base classes '(N + 1)...'");
      check (Number_2.get (Each_0_1.as_Number_2 (the_Each).all) = 2,                                           "and the second");
      check (the_Each.own = 7,                                                                                 "and the member after them is in its place");
      check (Joined.First.first = 1   and Joined.Second.second = 2,                                            "a pack of base classes stands after another base");
      check (Joined.Third.third = 3   and Joined.Last.last = 4   and Joined.own = 9,                           "and ahead of one");
      check (Nothing.First.first = 1   and Nothing.Last.last = 4   and Nothing.own = 9,                        "and is none between them");
   end a_Base_Class_for_each;


   the_Members_of_a_Class :
   declare
      use Holder_1_2;

      Holder : aliased Holder_1_2.Item := construct;
      Three  : aliased Sum_2_3 .Item;
      Two    : aliased Sum_1_2 .Item;
      One    : aliased Number_1.Item;
      Other  : aliased Number_2.Item;
   begin
      Holder.low := 3;

      check (Holder.held'Length = 2   and Holder_1_2.Item'Size / 8 = size_of (Holder),                         "an array whose length is 'sizeof... (N)'");
      check (set_high (Holder, 21) = 3   and Holder.high = 21,                                                 "bit fields whose widths are");
      check (COUNT = 2   and VALUES'Length = 2   and VALUES (0) = 1   and VALUES (1) = 2,                      "a constant of it, and one whose elements are the pack");
      check (SQUARES'Length = 2   and SQUARES (0) = 1   and SQUARES (1) = 4,                                   "or an expression of it");
      check (anonymous_enum_1'enum_Rep (SIZE) = 2   and anonymous_enum_1'enum_Rep (TOTAL) = 3,                 "the literals of an enumeration");
      check (Sum_2_3.shown (next (Holder).all) = 23,                                                           "a result, by a typedef");
      check (take (Holder, Three'unchecked_Access, 4) = 20   and take (Holder, Three'unchecked_Access) = 10,   "a parameter, and a default which is a fold");
      check (add (Holder, One'unchecked_Access, Other'unchecked_Access) = 3,                                   "a parameter for each");
      check (take_next (Three'unchecked_Access, Two'unchecked_Access) = 2_312,                                 "the parameters of a function which is a template");
      check (how_many (Holder) = 2   and in_code (Holder) = 12   and next_one (Holder) = 23,                   "and code which '%extend' gives");
   end the_Members_of_a_Class;


   the_Width_of_a_Bit_Field :
   declare
      Fields : constant Fields_5.Item := (low => 31,   high => 63,   last => 7);
   begin
      check (Fields_5.shown (Fields) = 316_307,                                                                "a parameter which is no pack gives the width of a bit field");
   end the_Width_of_a_Bit_Field;


   finish;
end Tester;
