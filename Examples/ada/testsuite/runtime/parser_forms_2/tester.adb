with
     parser_forms_2.Binding,
     parser_forms_2.Place,
     parser_forms_2.Is_true,
     parser_forms_2.Is_false,
     parser_forms_2.Number_3,
     parser_forms_2.Number_7,
     parser_forms_2.Number_9,
     parser_forms_2.Number_less_8,
     parser_forms_2.Kinds_function,
     parser_forms_2.Kinds_functions,
     parser_forms_2.Narrow,
     parser_forms_2.Wide,
     parser_forms_2.In_order,
     parser_forms_2.Of_numbers,
     parser_forms_2.With_more,
     parser_forms_2.Two_of_them,
     parser_forms_2.Shifted,
     parser_forms_2.Three_below,
     parser_forms_2.Five_below,
     parser_forms_2.Char_small,
     parser_forms_2.Int_small,
     parser_forms_2.Nests_char,
     parser_forms_2.Nests_int,
     parser_forms_2.Default_char,
     parser_forms_2.Default_int,
     parser_forms_2.From_a_cast,
     parser_forms_2.From_a_negative,
     parser_forms_2.From_a_name,
     parser_forms_2.From_a_named,
     parser_forms_2.A_function,
     parser_forms_2.Two_functions,
     parser_forms_2.Functions_of_2,
     parser_forms_2.Pointer_int,
     parser_forms_2.One_to_int,
     parser_forms_2.Reference_int,
     parser_forms_2.More_int,
     parser_forms_2.Function_int,
     parser_forms_2.Callback_int,
     parser_forms_2.Null_int,
     parser_forms_2.Has_a_quiet,
     parser_forms_2.Output,
     parser_forms_2.Getter_int,
     parser_forms_2.One_template,
     parser_forms_2.Templates_3,
     parser_forms_2.Made,
     parser_forms_2_Callbacks,
     interfaces.C,
     Checks;


procedure Tester
--
--  Forms of C++ which upstream's parser refuses, as the GUI's second list of faults gave them ("Syntax error", mostly). Each is
--  shown to be read as what it is: a class which is derived from an instance is an object of that instance, so that the value
--  of an argument, and whether it is a type, is seen by which instance the class can be taken for.
--
is
   use parser_forms_2,
       parser_forms_2.Binding,
       parser_forms_2_Callbacks,
       Checks;

   package C renames interfaces.C;

   use type C.int,
            C.double;

begin
   a_Comparison_in_an_Argument :
   declare
      the_Narrow : aliased Narrow     .Item;
      the_Wide   : aliased Wide       .Item;
      Ordered    : aliased In_order   .Item;
      Numbers    : aliased Of_numbers .Item;
      More       : aliased With_more  .Item;
      Two        : aliased Two_of_them.Item;
      the_Shift  : aliased Shifted    .Item;
      Below      : aliased Three_below.Item;
      Above      : aliased Five_below .Item;
      Small      : aliased Char_small .Item;
      Large      : aliased Int_small  .Item;
      the_Char   : aliased Default_char.Item;
      the_Int    : aliased Default_int .Item;
   begin
      check (Is_false.which (Narrow     .as_Is_false (the_Narrow).all) = 2,               "'sizeof (int) < 4' is false");
      check (Is_true .which (Wide       .as_Is_true  (the_Wide)  .all) = 1,               "'(sizeof (int)) < 8' is true");
      check (Is_true .which (In_order   .as_Is_true  (Ordered)   .all) = 1,               "one of two constants");
      check (Is_false.which (Of_numbers .as_Is_false (Numbers)   .all) = 2,               "one which begins with a number");
      check (Is_true .which (With_more  .as_Is_true  (More)      .all) = 1,               "two, with an '&&' between");
      check (Is_true .which (Two_of_them.as_Is_true  (Two)       .all) = 1,               "one between two 'sizeof'");
      check (Is_true .which (Shifted    .as_Is_true  (the_Shift) .all) = 1,               "one after a shift");
      check (Is_true .which (Three_below.as_Is_true  (Below)     .all) = 1,               "one of a parameter, which is 3");
      check (Is_false.which (Five_below .as_Is_false (Above)     .all) = 2,               "or 5");
      check (Is_true .which (Char_small .as_Is_true  (Small)     .all) = 1,               "one of the size of a parameter, which is 'char'");
      check (Is_false.which (Int_small  .as_Is_false (Large)     .all) = 2,               "or 'int'");
      check (Default_char.which (the_Char) = 1   and Default_int.which (the_Int) = 2,     "one which is the default of a parameter");
      check (Nests_char.size (Nests_char.construct) = 1
             and Nests_int.size (Nests_int.construct) = 8,                                "and one ahead of other arguments, of which a member has the type");
      check (Nests_char.Item'Size = 8   and Nests_int.Item'Size = 64,                     "so that each class has its layout");
   end a_Comparison_in_an_Argument;


   a_Call_or_a_Cast_in_an_Argument :
   declare
      the_Cast     : aliased From_a_cast    .Item;
      Negative     : aliased From_a_negative.Item;
      the_Name     : aliased From_a_name    .Item;
      Named        : aliased From_a_named   .Item;
      the_Function : aliased A_function     .Item;
      Functions    : aliased Two_functions  .Item;
      Pack         : aliased Functions_of_2 .Item;
   begin
      check (Number_7     .value (From_a_cast    .as_Number_7      (the_Cast).all) = 7,   "'int (7)' is 7");
      check (Number_less_8.value (From_a_negative.as_Number_less_8 (Negative).all) = -8,  "'int (-8)' is -8");
      check (Number_3     .value (From_a_name    .as_Number_3      (the_Name).all) = 3,   "'int (THREE)' is 3, as 'THREE' is a constant");
      check (Number_9     .value (From_a_named   .as_Number_9      (Named)   .all) = 9,   "and so is a 'static_cast'");
      check (Kinds_function .total (A_function   .as_Kinds_function  (the_Function).all) = 31,
                                                                                          "but 'int (int)' is the type of a function");
      check (Kinds_functions.total (Two_functions.as_Kinds_functions (Functions)   .all) = 61,
                                                                                          "as 'int (Place)' is, whose 'Place' is a class");
      check (Kinds_functions.total (Functions_of_2.as_Kinds_functions (Pack)       .all) = 61,
                                                                                          "and a pack of them is expanded");
      check (of_a_limit = 918   and of_a_limit (1) = 118   and of_a_limit (1, 2) = 102,   "a default argument calls a function whose name is in brackets");
   end a_Call_or_a_Cast_in_an_Argument;


   a_Default_with_a_Declarator :
   declare
      the_Value   : aliased C.int := 41;
      the_Pointer : Pointer_int  .Item;
      to_One      : One_to_int   .Item;
      Reference   : Reference_int.Item;
      More        : More_int     .Item;
      a_Function  : Function_int .Item;
      a_Callback  : Callback_int .Item;
      a_Null      : Null_int     .Item;
   begin
      the_Pointer.place    := the_Value'unchecked_Access;
      a_Callback .callback := doubled'Access;

      check (Pointer_int.get (the_Pointer) = 41,                                          "a default which is a pointer is the type of a member");
      check (One_to_int.kind (to_One) = 11,                                               "one of a template which is given no argument");
      check (Reference_int.kind (Reference) = 21
             and Reference_int.get (Reference, the_Value'unchecked_Access) = 41,          "one which is a reference is that of a parameter");
      check (More_int.count (More) = 3,                                                   "one with another default after it");
      check (Function_int.kind (a_Function) = 31,                                         "one which is the type of a function");
      check (Callback_int.call (a_Callback, 8) = 16,                                      "and a pointer to one, which Ada gives");
      check (Null_int.kind (a_Null) = 2,                                                  "and the default of a parameter which is a value is a value");
   end a_Default_with_a_Declarator;


   a_Function_which_raises_nothing :
   declare
      the_Object : aliased Has_a_quiet.Item := (call => doubled'Access,   loud => squared'Access);
   begin
      check (call_quiet       (doubled'Access, 4) = 8,                                    "the name of a type of a function with 'noexcept (true)'");
      check (call_quiet_place (doubled'Access, 5) = 10,                                   "of a pointer to one with 'noexcept'");
      check (call_quiet_again (squared'Access, 5) = 25,                                   "of one by a 'typedef'");
      check (call_unnamed     (squared'Access, 6) = 36,                                   "one which has no name");
      check (call_held (the_Object'unchecked_Access, 3) = 15,                             "and those which are members");
   end a_Function_which_raises_nothing;


   what_follows_them :
   declare
      the_Output : aliased Output.Item := (count => 1);
      the_Place  : aliased Place.Item  := (x => 5,   y => 6,   others => <>);
      Returned   : constant Output.Pointer := Output.put (the_Output, 7) with Unreferenced;
   begin
      check (the_Output.count = 108,                                                      "a specialisation of an operator whose name ends with a '<'");
      check (One_template.count = 11   and Templates_3.count = 3,                         "a pack of templates takes none, or two");
      check (size_of_it = 4   and size_of_it (9) = 9,                                     "a type which is a member of what 'decltype' gives");
      check (OF_A_NUMBER = 10   and OF_A_NAME = 3   and OF_A_SUM = 16   and AND_ANOTHER = 7,
                                                                                          "constants whose values stand in round brackets");
      check (OF_A_FRACTION = 2.5,                                                         "and one which is a fraction");
      check (a_variable = 17   and to_the_variable.all = 17,                              "variables which have theirs so");
      check (made_1.value = 21   and made_2.value = 22   and made_3.value = 23   and made_4.value = 24,
                                                                                          "and those which are classes");
      check (no_value (the_Place) = 5   and nor_this (the_Place'unchecked_Access, 10) = 16,
                                                                                          "but a function whose parameter has no name is a function");
      check (after_the_members = 7   and after_the_members (3) = 3,                       "what follows a member which is called in an argument, beside a declaration of its name");
      check (more (5) = 5   and spare = 9,                                                "and those declarations of the scope");
      check (after_them_all = 99,                                                         "what follows them all is bound");
   end what_follows_them;


   Checks.finish;
end Tester;
