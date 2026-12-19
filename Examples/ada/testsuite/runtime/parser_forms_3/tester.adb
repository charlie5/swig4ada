with
     parser_forms_3.Binding,
     parser_forms_3.Place,
     parser_forms_3.Other,
     parser_forms_3.Is_true,
     parser_forms_3.Is_false,
     parser_forms_3.Number_3,
     parser_forms_3.Number_5,
     parser_forms_3.Number_9,
     parser_forms_3.Number_11,
     parser_forms_3.Number_12,
     parser_forms_3.Over_lines,
     parser_forms_3.With_a_comment,
     parser_forms_3.Starred,
     parser_forms_3.Bounds_int,
     parser_forms_3.Bounds_double,
     parser_forms_3.Kept,
     parser_forms_3.Answers,
     parser_forms_3.Element_of_char,
     parser_forms_3.Adds_int,
     parser_forms_3.Shifts_int,
     parser_forms_3.Counts_int,
     parser_forms_3.Walks_pointer,
     parser_forms_3.Shape_int,
     parser_forms_3.Shape_constant,
     parser_forms_3.Root,
     parser_forms_3.Leaf,
     parser_forms_3.Values_3,
     parser_forms_3.Values_none,
     parser_forms_3.Values_of_int,
     parser_forms_3.Two_values,
     parser_forms_3.By_a_comma,
     parser_forms_3.By_its_last,
     parser_forms_3.In_brackets,
     parser_forms_3.Greater,
     parser_forms_3.Of_a_shift,
     parser_forms_3.Of_the_bits,
     parser_forms_3.By_itself,
     parser_forms_3.Asked,
     parser_forms_3.Loose,
     parser_forms_3.Owner,
     parser_forms_3.Tree,
     parser_forms_3.Element,
     parser_forms_3.the_Entry,
     parser_forms_3.the_Entry_2,
     parser_forms_3_Callbacks,

     swig,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Forms of C++ which upstream's parser refuses, as the GUI's third list of faults gave them, and functions of which the
--  wrapper did not compile: overloads of which C++ cannot tell a call, or which have one name in two namespaces, and a pointer
--  to a member of the class itself. What a name in brackets declares is shown by a call of it, and the value of an argument of a
--  template by the instance which a class can be taken for.
--
is
   use parser_forms_3,
       parser_forms_3.Binding,
       parser_forms_3_Callbacks,
       Checks;

   package C         renames interfaces.C;
   package the_Asked renames parser_forms_3.Asked;

   use type C.int,
            C.unsigned_long,
            C.double,
            C.char;

begin
   a_Line_End_in_an_Argument :
   declare
      Lines     : aliased Over_lines    .Item;
      a_Comment : aliased With_a_comment.Item;
      the_Star  : aliased Starred       .Item;
   begin
      check (Is_true .which (Over_lines    .as_Is_true  (Lines)    .all) = 1,             "an argument which goes on after an '&&'");
      check (Is_true .which (With_a_comment.as_Is_true  (a_Comment).all) = 1,             "with a comment after it, and a line end ahead of a '<'");
      check (Number_9.get   (Starred       .as_Number_9 (the_Star) .all) = 9,             "or after a '*'");
   end a_Line_End_in_an_Argument;


   a_Name_in_Brackets :
   declare
      the_Bounds  : aliased Bounds_int   .Item := (held => 4);
      Fractions   : aliased Bounds_double.Item := (held => 1.5);
      the_Kept    : aliased Kept.Item := Kept.Item (Kept.construct);
      a_Product   : aliased Kept.Item := Kept.Item (Kept.construct (6, 7));
      an_Answer   : aliased Answers.Item := Answers.Item (Answers.construct);
   begin
      check (Bounds_int.smallest = 1   and Bounds_double.smallest = 1.0,                  "a static function of the name of a macro");
      check (Bounds_int.largest (the_Bounds, 3, 8) = 8,                                   "a member function which is constant");
      check (Bounds_int.address (the_Bounds).all = 4,                                     "one which returns a pointer");
      check (Bounds_int.the_constant (the_Bounds).all = 4,                                "a reference");
      check (Bounds_int.doubled (the_Bounds).held = 8
             and Bounds_double.doubled (Fractions).held = 3.0,                            "and the class itself");

      check (the_Kept.value = 5   and a_Product.value = 42,                               "the constructors of a class");
      check (the_Kept.more  = 7   and the_Kept.more (4) = 9,                              "a default argument");
      check (the_Kept.wide  = 40_000_000_000,                                             "one which is defined outside its class");
      check (C.Strings.Value (the_Kept.text) = "kept",                                    "one whose result is constant");
      check (the_Kept.shared = 1   and Kept.common (3) = 9,                               "a virtual one, and a static one");
      check (an_Answer.asked (2) = 102,                                                   "and one which overrides");

      check (smallest (9, 4) = 5   and same_int (6) = 6   and of_the_language (1) = 8,    "functions, one of them a template and one of C");
      check (a_variable = 12,                                                             "a variable");
      check (called_back (trebled'Access, 5) = 15,                                        "and a parameter, which is a function of Ada");

      the_Kept.field := 77;
      check (the_Kept.field = 77   and the_Kept.value = 5,                                "a member which is a number has a place of its own");
   end a_Name_in_Brackets;


   within_a_decltype :
   declare
      the_Number : aliased C.int := 41;
   begin
      check (Element_of_char.size (Element_of_char.construct) = 1,                        "'typename' stands ahead of a 'decltype'");
      check (Adds_int     .which (Adds_int     .construct) = 21,                          "a '+=' stands within one");
      check (Shifts_int   .which (Shifts_int   .construct) = 22,                          "a '<<='");
      check (Counts_int   .which (Counts_int   .construct) = 23,                          "a '++' ahead of its operand");
      check (Walks_pointer.which (Walks_pointer.construct) = 24,                          "and a '--' after it");

      taken_up_int (the_Number'unchecked_Access);
      check (the_Number = 0,                                                              "and a '=' within a 'noexcept'");
   end within_a_decltype;


   an_Instantiation :
   begin
      check (address_of_int (6).all = 7,                                                  "a function which is instantiated, whose result is a pointer");
      check (as_number_int  (6)     = 12,                                                 "and one whose result follows its parameters");
   end an_Instantiation;


   the_Qualifiers_of_a_Function :
   begin
      check (Shape_int     .which (Shape_int     .construct) = 1,                         "a template with specialisations for functions");
      check (Shape_constant.which (Shape_constant.construct) = 3,                         "that of a constant one, with 'noexcept (false)'");
   end the_Qualifiers_of_a_Function;


   a_pure_Destructor :
   declare
      a_Root : aliased Root.Item := Root.Item (Root.construct);
      a_Leaf : aliased Leaf.Item := Leaf.Item (Leaf.construct);
   begin
      check (a_Root.kind = 1   and a_Leaf.kind = 3,                                       "a class below one whose destructor overrides and is pure");
      check (a_Leaf.only = 2,                                                             "has the functions of that");
   end a_pure_Destructor;


   a_Pack_of_auto :
   declare
      the_Values : Values_of_int.Item;
   begin
      check (Values_3     .count (Values_3   .construct) = 3,                             "a pack of values of any type takes three");
      check (Values_none  .count (Values_none.construct) = 0,                             "none");
      check (Two_values   .count (Two_values .construct) = 2,                             "two of different types");
      check (Values_of_int.count (the_Values)            = 12,                            "or two after a type");
      check (how_many_2                                  = 2,                             "in a function, too");
   end a_Pack_of_auto;


   Brackets_in_an_Argument :
   declare
      the_Comma : aliased By_a_comma .Item;
      the_Last  : aliased By_its_last.Item;
      Both      : aliased In_brackets.Item;
      Not_both  : aliased Greater    .Item;
      the_Shift : aliased Of_a_shift .Item;
      the_Bits  : aliased Of_the_bits.Item;
      the_Name  : aliased By_itself  .Item;
   begin
      check (Is_true  .which (By_a_comma .as_Is_true   (the_Comma).all) = 1,              "a comma has the value of what follows it");
      check (Number_5 .get   (By_its_last.as_Number_5  (the_Last) .all) = 5,              "the last, where there are more");
      check (Is_true  .which (In_brackets.as_Is_true   (Both)     .all) = 1,              "a comparison in brackets after an '&&'");
      check (Is_false .which (Greater    .as_Is_false  (Not_both) .all) = 2,              "and a '>' there");
      check (Number_12.get   (Of_a_shift .as_Number_12 (the_Shift).all) = 12,             "a shift");
      check (Number_11.get   (Of_the_bits.as_Number_11 (the_Bits) .all) = 11,             "an '|'");
      check (Number_3 .get   (By_itself  .as_Number_3  (the_Name) .all) = 3,              "and a name by itself");

      check (OF_A_CALL = 9   and OF_TWO = 4,                                              "a function in brackets is called, and is no type of a cast");
      check (OF_A_CELL = 7   and OF_A_CAST = 2,                                           "what a class is made of is no comma, and what is cast is");
   end Brackets_in_an_Argument;


   Overloads_which_C_cannot_tell_apart :
   declare
      a_Place  : aliased Place.Item := (x => 10,   y => 20,   others => <>);
      another  : aliased Other.Item := (z => 30);
      the_Text : C.Strings.chars_ptr := C.Strings.new_String ("abc");
      by_Way  : constant the_Asked.Item := the_Asked.construct (4);
      by_None : constant the_Asked.Item := the_Asked.construct (Other.Pointer' (null));
   begin
      check (Binding.asked (a_Place'unchecked_Access)   = 'p',                            "each of two overloads with defaults is called with its argument");
      check (Binding.asked (another'unchecked_Access)   = 'o',                            "and the other with its own");
      check (Binding.asked (Place.Pointer' (null))      = 'n',                            "or with none");
      check (counted (2, 3)                     = 5,                                      "one is called with the arguments which no other takes");
      check (plain = 6   and plain (7)          = 7,                                      "one which stands alone keeps its default");
      check (written (the_Text, 4)              = 101,                                    "one which takes a constant text is told from one which does not");
      check (written (the_Text, 4, 5)           = 9,                                      "which keeps its call with each argument");

      check (by_Way.its_way = 4   and by_None.its_way = -1,                               "so is each constructor");
      check (the_Asked.by (by_Way, 3)               = 7,                                  "each member function");
      check (the_Asked.by (by_Way, another'unchecked_Access) = 50,                        "by the type of its argument");
      check (the_Asked.the_of (8) = 8   and the_Asked.the_of (Other.Pointer' (null)) = 61,        "and each static one");
      check (Loose.construct (5).its_way         = 5,                                     "a constructor beside one of any arguments, which is left out");
      C.Strings.free (the_Text);
   end Overloads_which_C_cannot_tell_apart;


   one_Name_in_two_Namespaces :
   declare
      a_Place : aliased Place.Item := (x => 10,   y => 20,   others => <>);
   begin
      check (told (C.int' (1))             = 2,                                           "the first overload of one namespace");
      check (told (C.double' (1.0))        = 3,                                           "and its second");
      check (told (C.char' ('A'))          = 68,                                          "the first of the other");
      check (told (a_Place'unchecked_Access) = 14,                                        "its second");
      check (told (6, 7)                   = 42,                                          "and its third");
   end one_Name_in_two_Namespaces;


   a_Pointer_to_a_Member_of_the_Class :
   declare
      an_Owner : constant Owner.Item := Owner.construct;
      Another  : constant Owner.Item := Owner.construct (the_second);
   begin
      check (Owner.the_of (an_Owner, the_second) = 32,                                    "a pointer to a member of the class whose function takes it");
      check (Another.first = 0   and Another.second = 33,                                 "and whose constructor does");
   end a_Pointer_to_a_Member_of_the_Class;


   a_Typedef_of_the_Name_of_a_nested_Class :
   declare
      of_the_Tree : aliased the_Entry  .Item := (letter => 'e');
      the_Element : aliased the_Entry_2.Item := (a => 5,   b => 0.5);
   begin
      check (Tree.letter_of (Tree.construct, of_the_Tree) = 101,                          "a class which is nested in another");
      check (letter_in (of_the_Tree'unchecked_Access)     = 101,                          "by a pointer, too");
      check (a_of (the_Element) = 5   and a_of_it (the_Element'unchecked_Access) = 6,     "and a typedef of its name, which is of another class");
   end a_Typedef_of_the_Name_of_a_nested_Class;


   check (after_them_all = 99,                                                            "what follows them all is bound");
   Checks.finish;
end Tester;
