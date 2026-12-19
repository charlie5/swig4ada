with
     parser_forms_5.Binding,
     parser_forms_5.Teller,
     parser_forms_5.Numbered_9,
     parser_forms_5.Folded_234,
     parser_forms_5.Painted,
     parser_forms_5.Ordered,
     parser_forms_5.Packed_bits,
     parser_forms_5.Real_3,
     parser_forms_5.Real_25,
     parser_forms_5.Grams_3,
     parser_forms_5.Cup_int,
     parser_forms_5.Counts,
     parser_forms_5.Uses_literals,
     parser_forms_5.Braced,
     parser_forms_5.Defined_then,
     parser_forms_5.Settled,
     parser_forms_5.Pair_of,
     parser_forms_5.Has_aliases,
     parser_forms_5.p_f_int_ret_p_int,

     swig.Pointers,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Forms which upstream's parser refuses, each of which ended the reading of the header. That the case is generated, and that its
--  wrapper and its specs compile, is the most of it; the checks are that what is bound of each form is what C++ has.
--
is
   use parser_forms_5,
       parser_forms_5.Binding,
       Checks;

   package C renames interfaces.C;

   True : constant swig.bool := swig.bool'Val (1);

   use type swig.bool,
            C.int,
            C.double;

begin
   Concepts :
   declare
      eleven : aliased C.int := 11;
   begin
      check (size_of_char    ('a')                     = 1,                                   "a template which requires a truth value");
      check (wide_size_int   (1)                       = 14,                                  "one which requires a concept, ahead of it and after it");
      check (constrained_int (eleven'unchecked_Access) = 22,                                  "a parameter which a concept of many operators constrains");
   end Concepts;


   Packs_of_auto :
   declare
      use C.Strings;

      one  : aliased C.int    := 1;
      two  : aliased C.double := 2.0;
      text :         chars_ptr := new_String ("c");
   begin
      check (how_many_none = 0,                                                               "a pack of 'auto' with no element");
      check (how_many_3  (one'unchecked_Access, two'unchecked_Access, text) = 3,              "one with three, of three types");
      check (bytes_of_2  (5, 'b')                                           = 5,              "one which is passed by value");
      check (adds_them_3 (20, 30, 40)                                       = 90,             "one which a concept constrains");

      free (text);
   end Packs_of_auto;


   Folds :
   declare
      use Folded_234;

      the_Folded : constant Folded_234.item := Folded_234.construct;
   begin
      check (anonymous_enum_1'enum_Rep (sum)     = 9,                                         "a fold of '+' whose pack is on its right");
      check (anonymous_enum_1'enum_Rep (product) = 24,                                        "one of '*'");
      check (anonymous_enum_1'enum_Rep (bits)    = 7,                                         "one of '|'");
      check (anonymous_enum_1'enum_Rep (any)     = 1,                                         "one of '||'");
      check (the_all                             = any,                                       "and one of '&&', which has the value of the last");
      check (the_Folded.held'Length              = 9,                                         "a fold which is the length of an array");
      check (the_Folded.held (0)                 = 9,                                         "whose first element is where C++ has it");
      check (Numbered_9.number (the_Folded.its_sum) = 9,                                      "and one which is the argument of a template");
   end Folds;


   Functions_which_return_functions :
   declare
      the_Teller : aliased Teller.item         := Teller.construct;
      here       :         Teller.Pointer renames Teller.Pointer'(the_Teller'unchecked_Access);
   begin
      check (asked_of  (here, Teller.asks    (the_Teller))     = 1,                           "a pointer to a constant member function, which one gives");
      check (raised_by (here, Teller.raises  (the_Teller), 4)  = 9,                           "a pointer to one which is not constant");
      check (the_Teller.level                                  = 9,                           "which was called with the object");
      check (reached   (here, Teller.reaches (the_Teller)).all = 9,                           "a pointer to one which returns a pointer");
      check (Teller.places (the_Teller).all (2).all            = 30,                          "a pointer to a function which returns a pointer");
      check (Teller.adds   (the_Teller).all (3)                = 10,                          "and one to a function which returns a number");
      check (the_places (1).all                                = 20,                          "a reference to a function which returns a pointer");
      check (the_seven  (1)                                    = 8,                           "and one to a function which returns a number");
      check (through (Teller.places (the_Teller), 3)           = 40,                          "a function which takes a reference to one");
      check (the_places_again.all (0).all                      = 10,                          "and one which returns such a reference");
      check (through (the_places_again, 1)                     = 20,                          "which is the address that the other takes");
   end Functions_which_return_functions;


   Literals_which_are_used :
   declare
      the_Painted : constant Painted.item := Painted.construct;
      a_red_One   : constant Painted.item := Painted.construct (red);
   begin
      check (the_Painted.now = green,                                                         "a literal of an enumeration which 'using enum' names");
      check (Painted.the_is (the_Painted, green) = 1,                                         "as C++ has it");
      check (Painted.the_is (the_Painted)        = 0,                                         "another, which is a default");
      check (a_red_One.now = red,                                                             "and a third");
      check (shade_number        = 7,                                                         "a literal of one with no scope of its own");
      check (shade_number (pale) = 2,                                                         "and another");
   end Literals_which_are_used;


   check (Ordered.doubled (Ordered.construct (21)) = 42,                                      "a class with a comparison which is defaulted");


   A_width_which_is_not_worked_out :
   declare
      the_Bits : constant Packed_bits.Pointer := Packed_bits.new_Item;
   begin
      check (Packed_bits.sum (the_Bits.all)   = 32,                                           "a class with a bit field whose width is not worked out");
      check (Packed_bits.c   (the_Bits).all   = 9,                                            "and the member after it");

      Packed_bits.c (the_Bits).all := 10;
      check (Packed_bits.sum (the_Bits.all)   = 33,                                           "which may be set");

      Packed_bits.delete (the_Bits);
   end A_width_which_is_not_worked_out;


   Arguments_with_a_point :
   begin
      check (Real_3 .tells (Real_3 .construct) = 3.0,                                         "an instance whose argument is a real number");
      check (Real_25.tells (Real_25.construct) = 25.0,                                        "one with an exponent");
      check (Grams_3.tells (Grams_3.construct) = 3,                                           "and one which names a member of an object");
   end Arguments_with_a_point;


   Names_in_brackets :
   declare
      use C.Strings;

      text    :         chars_ptr := new_String ("A");
      numbers : aliased swig.int_Array := (7, 8);
   begin
      check (first_of (3, text, numbers (0)'unchecked_Access) = 373,                          "parameters whose names are in brackets");
      check (asked_by (null, 12)                               = 12,                          "where one in brackets which is a type is a function's");

      free (text);
   end Names_in_brackets;


   Pointers_to_members_of_an_instance :
   declare
      the_Cup : aliased constant Cup_int.item    := Cup_int.construct (30);
      here    :         constant Cup_int.Pointer := the_Cup'unrestricted_Access;
   begin
      check (held_at  (Cup_int.place  (the_Cup), here) = 30,                                  "a pointer to a data member of an instance");
      check (told_by  (Cup_int.teller (the_Cup), here) = 30,                                  "and one to a member function of it");
      check (added_by (an_adder, here, 4)              = 34,                                  "and a typedef of one to a function which is 'noexcept'");
   end Pointers_to_members_of_an_instance;


   check (Counts.first = 11 and Counts.second = 12,                                           "two static members which one declaration defines");

   check (five_more = 10,                                                                     "a constant of the interface file which a function gives");
   check (half_more = 1.5,                                                                    "and one of a real number");


   check (after_them_all = 43,                                                                "what follows them all is bound");


   check (after_the_shift (3) = 4,                           "what follows a '>>' within a 'decltype' is bound");

   Literals_of_the_program :
   declare
      the_Use : aliased Uses_literals.Item := Uses_literals.construct;
   begin
      the_Use.after := 8;
      check (length_of_four = 4 and length_of_both = 5 and after_an_a = 98,                   "constants which are literals of the program's own");
      check (half_of_3 = 1.5,                                                                 "and one of a real number");
      check (held_in_a_tag = 12 and twice_a_tag = 32,                                         "and a member of one, and a function of one");
      check (C.int (THREE_LONG) = 3 and C.int (FOUR_LONG) = 4,                                "and literals of an enumeration");
      check (one_beyond = 6 and one_beyond (1) = 2,                                           "and a default argument");
      check (the_Use.held = 2 and Uses_literals.count = 4 and after_the_literals (the_Use'unchecked_Access) = 8,
                                                                                              "and the members of a class");
   end Literals_of_the_program;


   Values_in_braces :
   declare
      use type C.char;
      the_Braced : aliased Braced.Item := Braced.construct;
   begin
      check (sizes_in_braces (0) = 1 and sizes_in_braces (2) = 3 and sizes_in_braces'Length = 3,   "an array with its value in braces alone");
      check (two_in_braces (1) = 5 and rows_in_braces (1, 0) = 3,                                  "and one with a length, and one of two dimensions");
      check (letters_in_braces (1) = 'b' and letters_in_braces'Length = 2,                         "and one of characters");
      check (one_in_braces = 7 and real_in_braces = 1.5 and none_in_braces = 0,                    "and a number");
      check (first_in_braces = 11 and second_in_braces (1) = 13 and third_in_braces = 14,          "and three which one declaration declares");
      check (Braced.in_class (2) = 8 and Braced.alone = 9,                                         "and static members");
      check (after_the_braces (the_Braced'unchecked_Access) = 123,                                 "and members of each object");
   end Values_in_braces;


   After_a_closing_brace :
   declare
      the_First : aliased Defined_then.Item;
   begin
      the_First.a := 5;
      check (held_by (the_First'unchecked_Access) = 6,       "a typedef whose keyword follows the definition");
   end After_a_closing_brace;


   check (after_the_comparisons (3) = 7,                     "what follows a '>=' within the arguments of a template is bound");
   check (ready_at_once = 5 and Settled.same (Settled.construct) = 1,   "a class of which the compiler alone calls a part");

   Aliases_of_what_they_define :
   declare
      the_Pair : aliased Pair_of.Item;
      the_Has  : aliased Has_aliases.Item;
   begin
      the_Pair.first    := 3;
      the_Pair.second   := 4;
      the_Has.slot.low  := 1;
      the_Has.slot.high := 2;
      the_Has.after     := 3;
      check (sum_of (the_Pair'unchecked_Access) = 7,         "an alias of a structure which it defines");
      check (chosen (CHOICE_B) = 5,                          "and of an enumeration");
      check (after_aliases (the_Has'unchecked_Access) = 123, "and one within a class");
   end Aliases_of_what_they_define;

   check (told_by_it = 13,                                   "a constant object of a class with no name and a base");
   check (after_the_namespaces = 8,                          "what follows a namespace which is not shown");


   check (sum_of_spans = 108,                                "constants of a structure, directly after the body of a function");
   check (after_the_packs = 9 and after_the_lambda = 10,     "a class of a template with a pack, defined outside it");


   Checks.finish;
end Tester;
