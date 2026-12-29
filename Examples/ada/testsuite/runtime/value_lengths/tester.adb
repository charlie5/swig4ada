with
     value_lengths.Binding,
     value_lengths.Steps,
     value_lengths.Outside,

     swig.Pointers,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Arrays whose first length is not written, and which have a value ('int primes [] = { 2, 3, 5 };'): each is imported
--  by its symbol, and has the length of its value, which the tool counts.
--
--  Until 2026-12-29 such an array had no bounds (its last index was the last of 'size_t'), as one which a header
--  declares with no length and defines elsewhere must have: each element was read and written rightly, and its
--  ''Length', its ''Last' and a loop over it were not those of the array.
--
--  The length of each is held against the number of elements which the compiler gives it, by a function of the
--  header. An array whose value the tool cannot count keeps no bounds, and is held to keep none: the compiler's
--  number of each shows why its items are not its elements.
--
is
   use value_lengths,
       value_lengths.Binding,
       interfaces.C,
       Checks;

   use type interfaces.C.Strings.chars_ptr;


   procedure counted (Length : in Natural;   by_the_Compiler : in interfaces.C.int;   Name : in String)
   is
   begin
      check (Length = Natural (by_the_Compiler),
             "'" & Name & "' is of the" & by_the_Compiler'Image & " elements which the compiler gives it");
   end counted;


   procedure not_counted (Last : in interfaces.C.size_t;   by_the_Compiler : in interfaces.C.int;   Expected : in Natural;   Name : in String)
   is
   begin
      check (Last = interfaces.C.size_t'Last,
             "'" & Name & "' keeps no bounds");
      check (Natural (by_the_Compiler) = Expected,
             "   and the compiler gives it" & Expected'Image & " elements");
   end not_counted;

begin
   Numbers_in_each_Form :
   declare
      Sum : interfaces.C.int := 0;
   begin
      counted (primes     'Length,   length_of_primes,        "primes");
      counted (reals      'Length,   length_of_reals,         "reals");
      counted (trailing   'Length,   length_of_trailing,      "trailing");
      counted (braced_each'Length,   length_of_braced_each,   "braced_each");
      counted (commented  'Length,   length_of_commented,     "commented");
      counted (exprs      'Length,   length_of_exprs,         "exprs");
      counted (flags      'Length,   length_of_flags,         "flags");
      counted (listed     'Length,   length_of_listed,        "listed");
      counted (mixed      'Length,   length_of_mixed,         "mixed");
      counted (separated  'Length,   length_of_separated,     "separated");
      counted (functional 'Length,   length_of_functional,    "functional");
      counted (truths     'Length,   length_of_truths,        "truths");
      counted (longs      'Length,   length_of_longs,         "longs");
      counted (unequalled 'Length,   length_of_unequalled,    "unequalled");

      for Each of primes
      loop
         Sum := Sum + Each;
      end loop;

      check (Sum = 10,                                                 "a loop over 'primes' is over its three elements");
      check (primes (primes'Last) = 5,                                 "and its last element is the last of the value");
      check (commented (2) = 3,                                        "an element after a comment is where the value has it");
      check (exprs (1) = 4 and then exprs (3) = 2,                     "and one which is an expression with commas in brackets");
      check (listed (3) = 4,                                           "and one after a macro which stands for three");
      check (separated (1) = 2000,                                     "and one whose digits a quote parts");
      check (         Boolean (truths (0))
             and then not Boolean (truths (1))
             and then Boolean (truths (2)),                            "and each truth");

      primes (2) := 7;
      check (element_of_primes (2) = 7,                                "an element which Ada sets is the one which C++ reads");
      primes (2) := 5;
   end Numbers_in_each_Form;


   Characters :
   begin
      counted (name        'Length,   length_of_name,           "name");
      counted (bytes       'Length,   length_of_bytes,          "bytes");
      counted (signed_bytes'Length,   length_of_signed_bytes,   "signed_bytes");
      counted (wide        'Length,   length_of_wide,           "wide");
      counted (utf_16      'Length,   length_of_utf_16,         "utf_16");
      counted (utf_32      'Length,   length_of_utf_32,         "utf_32");
      counted (quotes      'Length,   length_of_quotes,         "quotes");
      counted (letters     'Length,   length_of_letters,        "letters");
      counted (no_text     'Length,   length_of_no_text,        "no_text");
      counted (with_nul    'Length,   length_of_with_nul,       "with_nul");
      counted (raw         'Length,   length_of_raw,            "raw");

      check (to_Ada (name) = "abc",                                    "a string is read to its nul, which is its last element");
      check (name (name'Last) = nul,                                   "   which is a nul");
      check (wide (wide'Last) = wide_nul,                              "and so is the last of a wide string");
      check (         char16_t'Pos (utf_16 (1)) = 16#D83D#
             and then char16_t'Pos (utf_16 (2)) = 16#DE00#
             and then utf_16 (3) = char16_nul,                         "a character beyond 65,535 is the two of its pair");
      check (quotes (1) = ',' and then quotes (4) = '{',               "characters which part nothing are elements");
      check (no_text (0) = nul,                                        "a string of no characters is its nul");
      check (with_nul (3) = 'c' and then with_nul (5) = nul,           "a string with a nul within is all its characters");
      check (to_Ada (raw) = "a ""b"", c",                              "and a raw string is its characters");
   end Characters;


   Pointers_an_Enumeration_and_a_Structure :
   begin
      counted (words    'Length,   length_of_words,       "words");
      counted (ended    'Length,   length_of_ended,       "ended");
      counted (joined   'Length,   length_of_joined,      "joined");
      counted (addresses'Length,   length_of_addresses,   "addresses");
      counted (doers    'Length,   length_of_doers,       "doers");
      counted (hues     'Length,   length_of_hues,        "hues");
      counted (points   'Length,   length_of_points,      "points");

      check (String'(interfaces.C.Strings.Value (words (0))) = "a,b",    "a string with a comma is one element");
      check (String'(interfaces.C.Strings.Value (words (2))) = "d",      "   and the one after a string with a brace is the last");
      check (ended (2) = interfaces.C.Strings.null_Ptr,                  "the null pointer of the standard is an element");
      check (String'(interfaces.C.Strings.Value (joined (0))) = "ab",    "two literals which are one string are one element");
      check (addresses (1).all = 2,                                      "an address is an element");
      check (doers (1) (2) = 6,                                          "and so is a function");
      check (hues (1) = green,                                           "and a literal of an enumeration");
      check (points (1).x = 3 and then points (1).y = 4,                 "an item in braces is a whole structure");
   end Pointers_an_Enumeration_and_a_Structure;


   More_Dimensions :
   begin
      counted (grid   'Length (1),   length_of_grid,      "grid");
      counted (flat   'Length (1),   length_of_flat,      "flat");
      counted (cube   'Length (1),   length_of_cube,      "cube");
      counted (names  'Length (1),   length_of_names,     "names");
      counted (numbers'Length,       length_of_numbers,   "numbers");
      counted (rows   'Length (1),   length_of_rows,      "rows");
      counted (pairs  'Length,       length_of_pairs,     "pairs");
      counted (paired 'Length,       length_of_paired,    "paired");
      counted (worded 'Length,       length_of_worded,    "worded");

      check (grid (2, 1) = 6,                                          "the last row in braces is the last of the array");
      check (flat (1, 0) = 3 and then flat (1, 1) = 0,                 "items with no braces fill the rows in order, and the last is ended with zero");
      check (cube (1, 0, 0) = 5 and then cube (1, 1, 1) = 0,           "and those of three dimensions");
      check (names (2, 0) = 'e' and then names (2, 2) = nul,           "a string is a row of characters");
      check (numbers (2) = 3,                                          "an array which a typedef declares has the length of its value");
      check (rows (1, 1) = 4,                                          "and one of two dimensions");
      check (pairs (1) (0) = 3 and then paired (2) (1) = 6,            "an element which is an array by its typedef is as many items as it holds, or one in braces");
      check (worded (1) (0) = 'c' and then worded (1) (2) = nul,       "   and a string where it is one of characters");
   end More_Dimensions;


   Declared_ahead_and_within :
   begin
      counted (later  'Length,   length_of_later,     "later");
      counted (message'Length,   length_of_message,   "message");
      counted (levels 'Length,   length_of_levels,    "inner::levels");

      counted (value_lengths.Steps.steps'Length,   value_lengths.Steps.length_of_steps,   "Steps::steps");

      check (later (2) = 3,                                            "an array which is declared ahead of its value has the length of that value");
      check (to_Ada (message) = "hello",                               "and so has a constant one");
      check (levels (1) = 2,                                           "one of a namespace is read");
      check (value_lengths.Steps.steps (2) = 3,                        "and a member of a class");
   end Declared_ahead_and_within;


   What_is_not_Counted :
   begin
      not_counted (flat_points'Last,      length_of_flat_points,   2,   "flat_points");     -- Four items.
      not_counted (made_points'Last,      length_of_made_points,   2,   "made_points");
      not_counted (unseen_list'Last,      length_of_unseen_list,   3,   "unseen_list");     -- One item.
      not_counted (unseen_rows'Last,      length_of_unseen_rows,   4,   "unseen_rows");     -- Two items.
      not_counted (unseen_one 'Last,      length_of_unseen_one,    2,   "unseen_one");
      not_counted (in_braces  'Last,      length_of_in_braces,     4,   "in_braces");       -- One item.
      not_counted (mixed_rows 'Last (1),  length_of_mixed_rows,    2,   "mixed_rows");      -- Three items.
      not_counted (templated  'Last,      length_of_templated,     2,   "templated");       -- Three commas' worth.
      not_counted (compared   'Last,      length_of_compared,      2,   "compared");
      not_counted (raw_words  'Last,      length_of_raw_words,     2,   "raw_words");

      not_counted (value_lengths.Outside.steps'Last,   value_lengths.Outside.length_of_steps,   3,   "Outside::steps");

      check (elsewhere'Last = interfaces.C.size_t'Last,                "an array which has its value where the tool is not shown it keeps no bounds");
      check (elsewhere (3) = 4,                                        "   and each element of it is read");
      check (unseen_list (2) = 9,                                      "and so is each of one whose value is not counted");
   end What_is_not_Counted;

   finish;
end Tester;
