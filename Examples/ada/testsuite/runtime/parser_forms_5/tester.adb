with
     parser_forms_5.Binding,
     parser_forms_5.Teller,
     parser_forms_5.Numbered_9,
     parser_forms_5.Folded_234,
     parser_forms_5.Painted,
     parser_forms_5.Ordered,
     parser_forms_5.Packed_bits,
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
            C.unsigned;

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


   check (after_them_all = 43,                                                                "what follows them all is bound");
   Checks.finish;
end Tester;
