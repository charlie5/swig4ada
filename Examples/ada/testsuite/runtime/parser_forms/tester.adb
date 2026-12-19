with
     parser_forms.Binding,
     parser_forms.Held,
     parser_forms.Held_member,
     parser_forms.Owner,
     parser_forms.Base,
     parser_forms.From_a_variable,
     parser_forms.From_a_call,
     parser_forms.Chosen_int,
     parser_forms.Boxed_int,
     parser_forms.Boxed_twice,
     parser_forms.Number_3,
     parser_forms.Shifted_123,
     parser_forms.Plain_member,
     parser_forms.Member_twice,
     parser_forms.Selector,
     parser_forms.No_function,
     parser_forms.A_function,
     parser_forms.A_const_function,
     parser_forms.A_volatile_one,
     parser_forms.Quoted,
     parser_forms.Chain_of_none,
     parser_forms.Chain_of_one,
     parser_forms.Chain_of_three,
     parser_forms.Listed_one,
     parser_forms.Listed_two,
     parser_forms.Listed_three,
     parser_forms.Ranged_2,
     parser_forms.Plain_char,
     parser_forms.Plain_twice,
     parser_forms.Bits,
     parser_forms.Both_hold,
     parser_forms.One_holds,
     parser_forms.Counts,
     parser_forms.Forwards_int,
     parser_forms.Counted_out,
     parser_forms.Identity,
     parser_forms.Civil,
     parser_forms.Has_statics,
     parser_forms.Order,
     parser_forms.Has_an_order,
     parser_forms.Member_const,
     parser_forms.Member_const_to,
     parser_forms.Const_selector,
     parser_forms.Doubled_123,
     parser_forms.Doubled_less,
     parser_forms.Squared_123,
     parser_forms.Grid_2_3,
     parser_forms.Pointers_to_a,
     parser_forms.Table,
     parser_forms.Wide_table,
     parser_forms.Masked,
     parser_forms.Holder,
     parser_forms.Start,
     parser_forms.Order_of_words,
     parser_forms.Has_a_lambda,
     parser_forms.Has_a_tail,
     parser_forms.Pair,
     parser_forms.Pair_reader,

     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  Forms of C and C++ at each of which upstream's parser ended a run ("Syntax error", mostly), in headers which nobody
--  wrote as a test. Here each is read: what it declares is bound and has the value which C++ gives it, or is left out with
--  a warning of 'expected-warnings', and what follows it is bound. (Found by the GUI of the tool, 2026-12-19, which drafts
--  an interface of any header of a machine: 521 of 2,000 drafts ended at one of them, or at one of 'macro_forms'.)
--
is
   use parser_forms,
       parser_forms.Binding,
       interfaces,
       Checks;

   use type C.int,
            C.unsigned,
            C.unsigned_char,
            C.signed_char,
            C.double,
            swig.bool,
            swig.member_data_Pointer,
            swig.Pointers.int_Pointer,
            swig.Pointers.unsigned_char_Pointer;

begin
   a_Decltype_which_is_not_read :
   declare
      the_Held   : aliased Held.Item           := (x => 3,   y => 4);
      the_Member :         Held_member.Pointer := new_member;
   begin
      check (counted = 1                and y_of (the_Held'unchecked_Access) = 4,        "what surrounds a 'decltype (auto)', and a 'decltype' of two expressions, is bound");
      check (Held_member.size (the_Member.all) = 4,                                      "and a class which has a '.*' within a 'decltype'");
      Held_member.delete (the_Member);
   end a_Decltype_which_is_not_read;


   a_Conversion_to_a_Decltype :
   declare
      the_Owner : constant Owner.Item := Owner.construct (12);
   begin
      check (Owner.held (the_Owner) = 12,                                                "a class with a conversion to a 'decltype' has the members after it");
   end a_Conversion_to_a_Decltype;


   a_Base_of_a_Decltype :
   declare
      use type From_a_call.Pointer;

      Derived : From_a_variable.Item;
      Called  : From_a_call.Pointer := From_a_call.new_Item;
   begin
      Derived.Base.b := 9;
      Derived.d      := 2;

      check (From_a_variable.Item'Size = 64,                                             "a class whose base is the 'decltype' of a variable has that base");
      check (Base.twice_b (Derived.Base) = 18,                                           "which is an object of its class");
      check (Base.twice_b (the_base)     = 42   and make_base.b = 5,                     "as the variable is");
      check (From_a_call.sum (Called.all) = 7,                                           "one whose base is not known is an object which C++ makes");
      From_a_call.delete (Called);
   end a_Base_of_a_Decltype;


   two_which_one_Token_closes :
   declare
      the_Chosen : Chosen_int.Item;
      the_Twice  : Boxed_twice.Item;
   begin
      the_Chosen.first          := 5;
      the_Twice.content.content := 6;

      check (Chosen_int.which (the_Chosen) = 1   and the_Chosen.first = 5,               "a '>>' after a 'decltype' closes two templates");
      check (Boxed_twice.Item'Size = Boxed_int.Item'Size and Boxed_twice.Item'Size = 32, "and so does that of their instances");
      check (a_number = 3,                                                               "and what is declared between them is bound");
   end two_which_one_Token_closes;


   a_Cast_with_a_Name :
   declare
      Number : Number_3.Item;
   begin
      check (Number_3.value = 3   and Number_3.twice (Number) = 6,                       "a template of which a cast is an argument");
      check (cast_default   = 4   and cast_default (9)        = 9,                       "one which is a default argument");
      check (CAST_VALUE     = 7,                                                         "and one which is the value of a constant");
   end a_Cast_with_a_Name;


   the_Expansion_of_an_Expression :
   declare
      Shifted : Shifted_123.Item;
   begin
      check (Shifted_123.sum (Shifted) = 9,                                              "a pack which is expanded within an expression");
   end the_Expansion_of_an_Expression;


   a_Pointer_to_a_Pointer_to_a_Member :
   declare
      Plain    : Plain_member.Item;
      Twice    : Member_twice.Item;
      Selected : Selector.Item;
   begin
      check (Plain_member.which (Plain) = 1   and Member_twice.which (Twice) = 2,        "a pointer to a pointer to a member chooses a specialisation");
      Selected.after := 3;
      check (Selector.Item'Size = 128         and Selected.after'Position = 8,           "and one which is a member has its place");
   end a_Pointer_to_a_Pointer_to_a_Member;


   the_Type_of_a_constant_Function :
   declare
      No       : No_function.Item;
      A        : A_function.Item;
      Const    : A_const_function.Item;
      Volatile : A_volatile_one.Item;
   begin
      check (No_function.which (No) = 1   and A_function.which (A) = 2,                  "the type of a function chooses a specialisation");
      check (A_const_function.which (Const) = 3,                                         "that of a constant one chooses another");
      check (A_volatile_one.which (Volatile) = 4,                                        "and that of a volatile one a third");
   end the_Type_of_a_constant_Function;


   a_Template_of_a_Parameter :
   declare
      the_Quoted : Quoted.Pointer := Quoted.new_Item;
   begin
      check (Quoted.doubled (the_Quoted.all) = 16,                                       "a member template of a parameter is the argument of a template");
      Quoted.delete (the_Quoted);
   end a_Template_of_a_Parameter;


   the_Specialisations_of_a_Pack :
   declare
      None  : Chain_of_none.Item;
      One   : Chain_of_one.Item;
      Three : Chain_of_three.Item;

      Listed_1 : Listed_one.Item;
      Listed_2 : Listed_two.Item;
      Listed_3 : Listed_three.Item;
   begin
      One  .head := 4;
      Three.head := 2.5;

      check (Chain_of_none .length (None)  = 0,                                          "a pack of no arguments is the template itself");
      check (Chain_of_one  .length (One)   = 1   and One.head   = 4,                     "one argument is the specialisation, whose own pack is empty");
      check (Chain_of_three.length (Three) = 3   and Three.head = 2.5,                   "and so are three");

      Listed_1.head   := 1;
      Listed_2.second := 1.5;
      Listed_3.more   := 7;

      check (Listed_one.kind (Listed_1) = 2   and Listed_one.Item'Size = 32,             "a specialisation of one argument, of a template which has two");
      check (Listed_two.kind (Listed_2) = 3   and Listed_2.second = 1.5,                 "one of two arguments");
      check (Listed_three.kind (Listed_3) = 1 and Listed_3.more   = 7,                   "and three arguments, of which there is none");
   end the_Specialisations_of_a_Pack;


   Comparisons :
   declare
      use type Ranged_2.anonymous_enum_4;

      the_Bits  : Bits.Item;
      the_Twice : aliased Plain_twice.Item;
   begin
      check (anonymous_enum_1'enum_Rep (IS_LESS) = 1,                                    "a '<' is the value of an enumerator");
      check (anonymous_enum_2'enum_Rep (IS_MORE) = 0,                                    "and a '>'");
      check (anonymous_enum_2'enum_Rep (LAST_OF_THEM) = 1,                               "and the next enumerator follows it");
      check (anonymous_enum_3'enum_Rep (BOTH_OF_THEM) = 1,                               "and both, with an '&&' between them");
      check (anonymous_enum_3'enum_Rep (PICKED_BY_IT) = 10,                              "a '>' chooses");
      check (SHIFTED = BOTH_OF_THEM,                                                     "and compares a number which is shifted");

      check (LESS_AS_AN_INT = 1   and MORE_AS_A_BOOL = 0   and OF_THREE = 30,            "a comparison is the value of a constant");

      check (Ranged_2.within = 1,                                                        "one of a parameter of a template, which the wrapper works out");
      check (Ranged_2.Item'Size = 4 * 8,                                                 "and one which is the bound of an array");
      check (Plain_char.size = 1,                                                        "one of a member of an instance is read, and the next member");

      check (compared = 15        and compared (2) = 25   and compared (2, 3) = 23,      "one which is a default argument, with the next parameter after it");
      check (nested_closes (the_Twice'unchecked_Access) = 1,                             "a '>>' closes two templates, as it did");

      the_Bits := (low => 31,   high => 9);
      check (the_Bits.low = 31    and the_Bits.high = 9    and Bits.Item'Size = 32,      "and one which chooses the width of a bit field");
   end Comparisons;


   a_Conjunction :
   declare
      Both  : Both_hold.Pointer := Both_hold.new_Item;
      One   : One_holds.Pointer := One_holds.new_Item;
      Third : Counts   .Pointer := Counts   .new_Item;
      Value : Forwards_int.Item;
   begin
      check (YES = 1   and NO = 0,                                                       "the constants of an '&&' in the arguments of a template");
      check (Both_hold.which (Both .all) = 1,                                            "which a '!' follows");
      check (One_holds.which (One  .all) = 2,                                            "or a bracket");
      check (Counts   .which (Third.all) = 3,                                            "or a comparison");
      check (Forwards_int.which (Value)  = 5,                                            "and the '&&' of a reference is read as it was");

      Both_hold.delete (Both);
      One_holds.delete (One);
      Counts   .delete (Third);
   end a_Conjunction;


   a_Destructor_on_two_Lines :
   declare
      Count : aliased C.int := 0;
   begin
      declare
         the_Object : Counted_out.Item := Counted_out.Item (Counted_out.construct (Count'unchecked_Access));
      begin
         check (the_Object.total.all = 0,                                                "a class whose destructor has its '::' at the end of a line");
         Counted_out.destruct_0 (the_Object);
      end;

      check (Count = 1,                                                                  "which is called");
   end a_Destructor_on_two_Lines;


   the_Words_of_a_Type :
   declare
      Bytes : constant swig.Pointers.unsigned_char_Pointer := get_id;
   begin
      check (A_BYTE = 200   and A_SIGNED = -5,                                           "constants which are 'unsigned const' and 'signed const'");
      check (Bytes.all = 250,                                                            "a function which returns a pointer to an array of them");
      check (byte_at (Bytes, 3) = 253,                                                   "and one which takes a pointer to them");
      check (Identity.Item'Size = 128,                                                   "and a class with members of them has its layout");
   end the_Words_of_a_Type;


   a_Name_in_Brackets :
   declare
      the_Civil : constant Civil.Item := (year => 1970);
   begin
      check (Civil.max = 9_999,                                                          "a static function whose name stands in brackets, with a trailing type");
      check (Civil.min (the_Civil, 2026) = 1970,                                         "a member function");
      check (greatest (3, 8) = 8,                                                        "and a function");
   end a_Name_in_Brackets;


   Const_ahead_of_Static :
   declare
      Statics : Has_statics.Item;
   begin
      Statics.value := 1;
      check (CONST_STATIC = 4   and const_extern = 11,                                   "'const static' and 'const extern'");
      check (Has_statics.n = 5  and Has_statics.m = 6   and Statics.value = 1,           "and the members of a class");
   end Const_ahead_of_Static;


   a_Label :
   begin
      check (labelled = 17,                                                              "a variable is imported by the symbol which its label names");
      labelled := 20;
      check (labelled_function (2) = 22,                                                 "and a function with one is called");
   end a_Label;


   a_List_in_Braces :
   declare
      the_Object : constant Has_an_order.Item := Has_an_order.construct;
   begin
      check (sorted (4)                             = 415,                               "default arguments which are lists in braces");
      check (sorted (4, (by => 2, the_then => 0))   = 423,                               "of which one is given");
      check (sorted (4, (by => 2, the_then => 0), 1) = 421,                              "and all");
      check (the_Object.order.by = 6   and the_Object.after = 8,                         "and the values of members");
   end a_List_in_Braces;


   a_Pointer_to_a_constant_Pointer_to_a_Member :
   declare
      One   : Member_const   .Item;
      Other : Member_const_to.Item;
   begin
      check (Member_const.which (One) = 3,                                                "a pointer to a constant pointer to a member chooses a specialisation");
      check (Member_const_to.which (Other) = 4,                                           "and one to a member which is a pointer");
      check (Const_selector.Item'Size = 128,                                              "and a class with a member of such a type has its layout");
   end a_Pointer_to_a_constant_Pointer_to_a_Member;


   a_Product_in_the_Arguments_of_a_Template :
   declare
      Doubled   : Doubled_123  .Item;
      Less      : Doubled_less .Item;
      Squared   : Squared_123  .Item;
      the_Grid  : Grid_2_3     .Item;
      Pointers  : Pointers_to_a.Item;
      the_Table : Table     .Pointer := Table     .new_Item;
      Wide      : Wide_table.Pointer := Wide_table.new_Item;
      the_Mask  : Masked    .Pointer := Masked    .new_Item;
      the_Held  : Holder    .Item;
   begin
      check (Doubled_123.sum (Doubled) = 12,                                              "a pack which is expanded within a product, without brackets");
      check (Doubled_less.sum (Less) = 14,                                                "and within more, with another argument after it");
      check (Squared_123.sum (Squared) = 14,                                              "and within a product of two names");
      check (Grid_2_3.cells (the_Grid) = 6,                                               "the product of two parameters");
      check (Table.size (the_Table.all) = 20,                                             "of two constants");
      check (Wide_table.size (Wide.all) = 21,                                             "and of a constant and what stands in brackets");
      check (Masked.size (the_Mask.all) = 6,                                              "an '&' of two names");
      check (Holder.held (the_Held) = 23,                                                 "and the '*' of a parameter which has a name is that of a pointer");
      check (Pointers_to_a.which (Pointers) = 11,                                         "as is that of a pointer, and of a pointer to a member");

      Table     .delete (the_Table);
      Wide_table.delete (Wide);
      Masked    .delete (the_Mask);
   end a_Product_in_the_Arguments_of_a_Template;


   a_Storage_Class_after_a_Type :
   declare
      the_Object : aliased Order_of_words.Item := Order_of_words.Item (Order_of_words.construct);
      the_Start  : aliased Start.Item          := (x => 6);
   begin
      the_Object.value := 40;

      check (OF_THREE_WORDS = 4   and OF_A_TYPE = 5   and OF_FOUR_WORDS = 6,              "constants whose 'static' stands after their type");
      check (extern_after_its_type = 2.5,                                                 "a variable whose 'extern' does");
      check (Order_of_words.a = 7   and Order_of_words.b = 8,                             "the constants of a class");
      check (Order_of_words.of_the_class (4) = 5,                                         "a static function of it");
      check (Order_of_words.overridden (the_Object'Access) = 40,                          "a virtual one");
      check (Order_of_words.in_line (the_Object'Access) = 41,                             "and one which is inline");
      check (after_its_type (the_Start'unchecked_Access) = 6,                             "a function, with the name of a 'typedef' which stands after its type");
      check (of_an_int (9) = 9,                                                           "and an instance of a template");

      Order_of_words.destruct_0 (the_Object);
   end a_Storage_Class_after_a_Type;


   a_Lambda_of_Statements :
   declare
      the_Object : constant Has_a_lambda.Item := Has_a_lambda.construct;
   begin
      check (with_a_lambda = 34   and with_a_lambda (2) = 24   and with_a_lambda (2, 5) = 25,"a default argument which calls a lambda of two statements");
      check (with_a_call = 5,                                                             "one which is a lambda, with brackets in its literals");
      check (within_a_sum = 7   and within_a_sum (1) = 1,                                 "and one which is a sum with a lambda in it");
      check (OF_A_LAMBDA = 12,                                                            "the value of a constant");
      check (the_Object.first = 9   and the_Object.second = 8,                            "and of a member");
      check (Has_a_lambda.get (the_Object) = 2,                                           "a default argument of a member function");
      check (Has_a_tail.Item'Size = 64,                                                   "and a '[' which begins the value of a macro begins none");
   end a_Lambda_of_Statements;


   a_Member_of_a_Parameter :
   declare
      the_Pair   : aliased Pair.Item       := (left => 3,   right => 4);
      the_Reader :         Pair_reader.Item := Pair_reader.construct (the_left);
   begin
      check (Pair_reader.read (the_Reader, the_Pair'unchecked_Access) = 3,                "a constructor of a template takes a pointer to a member of its parameter");

      Pair_reader.choose (the_Reader, the_right);

      check (Pair_reader.read (the_Reader, the_Pair'unchecked_Access) = 4,                "and a member function");
      check (Pair_reader.call (the_Reader, the_total, the_Pair'unchecked_Access) = 7,     "and one which takes a pointer to a member function");
      check (Pair_reader.chosen (the_Reader) = the_right,                                 "and one returns such a pointer");
   end a_Member_of_a_Parameter;


   check (after_them_all = 99,                                                           "what follows them all is bound");
   Checks.finish;
end Tester;
