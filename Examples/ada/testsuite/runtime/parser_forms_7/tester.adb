with
     parser_forms_7.Binding,
     parser_forms_7.Context,
     parser_forms_7.Steps,
     parser_forms_7.Giver,
     parser_forms_7.Once_of_int,
     parser_forms_7.Settings,
     parser_forms_7.Control,
     parser_forms_7.Wrapped_int,
     parser_forms_7.Stamp,
     parser_forms_7.Bundle,
     parser_forms_7.Env,
     parser_forms_7.Keeper,
     parser_forms_7.outer_vector,
     parser_forms_7.Holder,
     parser_forms_7.Encoded,
     parser_forms_7.Holds_made,
     parser_forms_7.Holds_valued,
     parser_forms_7.Holds_of_many,
     parser_forms_7.first_part,
     parser_forms_7.second_part,
     parser_forms_7.On_left_to_it,
     parser_forms_7.On_not_copied,
     parser_forms_7.normal_Hook,
     parser_forms_7.safe_Hook,
     parser_forms_7.Tally,
     parser_forms_7.Pointers,

     Encoders,

     swig.Pointers,
     interfaces.C.Strings,
     System,

     Checks;


procedure Tester
--
--  Forms which a survey of more headers of a system found: each was refused, had a wrapper which does not compile, or was bound as
--  something else. That the case is generated, and that its wrapper and its specs compile, is the most of it; the checks are that what
--  is bound of each form is what C++ has.
--
is
   use parser_forms_7,
       parser_forms_7.Binding,
       Checks;

   package C renames interfaces.C;

   use type swig.bool,
            C.unsigned_char,
            C.int,
            C.unsigned,
            C.unsigned_short,
            C.short,
            C.char,
            C.double;


   function Text (Pointer : in C.Strings.chars_ptr) return String renames C.Strings.Value;

begin
   Pointers_by_auto :
   begin
      check (to_a_number.all = 41 and to_it_again.all = 41,      "a variable which is a pointer by 'auto *'");
      to_a_number.all := 42;
      check (first_number = 42,                                  "it points to the variable of the program");
      check (to_a_ratio.all = 2.5,                               "and one to a constant");
   end Pointers_by_auto;


   Results_which_follow_the_parameters :
   declare
      the_Context : aliased  Context.Item := (the_at => 30);
      the_Steps   : constant Steps.Item   := steps_of (4);
   begin
      check (the_Steps.step (the_Context'unchecked_Access, 5) = 35,
                                                                 "a function by an alias whose result follows its parameters");
      check (Text (the_Steps.name (1)) = "some",                 "and one which returns a string");
      check (run_the (the_Steps, 10) = 14,                       "C++ calls the first");
   end Results_which_follow_the_parameters;


   check (Giver.twice (Giver.construct (21)) = 42,               "a class with a conversion to an instance for the type of a function");
   check (Once_of_int.Item'(from => 3).from = 3,                 "and that instance");


   Bit_fields :
   declare
      the_Settings : aliased Settings.Item := Settings.construct;
      the_Control  : aliased Control .Item := a_control;
   begin
      check (        the_Settings.web   = swig.bool'Val (1)
             and the_Settings.level = 5
             and the_Settings.other = 2
             and the_Settings.after = 8,                         "bit fields with an initial value");
      the_Settings.other := 9;
      check (sum_of (the_Settings'unchecked_Access) = 80_951,    "which C++ reads as Ada sets them");

      check (        the_Control.invalid = 1
             and the_Control.denorm  = 0
             and the_Control.precis  = 1
             and the_Control.pc      = 2
             and the_Control.rc      = 3
             and the_Control.low     = -7
             and the_Control.after   = 99,                       "bit fields with no name within a list, and ahead of one");
      the_Control.pc := 1;
      check (rounds (the_Control'unchecked_Access) = 13,         "and those which follow are where C++ has them");
   end Bit_fields;


   check (Wrapped_int.construct.value = 3,                       "a template whose constructors and functions a clause constrains");


   Objects_made_where_they_are_used :
   declare
      the_Path : C.Strings.chars_ptr := C.Strings.new_String ("A");
   begin
      check (Bundle.construct (the_Path).held = 66,              "a default which is an object that a cast makes");
      check (Bundle.construct (the_Path, (sec => 0, frac => 5)).held = 70,
                                                                 "and the constructor with the argument");
      check (Bundle.stamped (Bundle.construct (1)) = 34,         "and one of a member function");
      check (frac_of = 3 and frac_of ((7, 8)) = 10 and frac_of ((7, 8), 1) = 9,
                                                                 "and one ahead of another default");
      C.Strings.free (the_Path);
   end Objects_made_where_they_are_used;


   Friends :
   declare
      the_Env : aliased Env.Item := (n => 8);
   begin
      check (next_env (the_Env'unchecked_Access).n = 9 and the_Env.n = 9,
                                                                 "a friend which returns a pointer");
      check (same_env (0).n = 17,                                "one which returns a reference");
      check (Text (the_names (0).all) = "a",                     "and one which returns a pointer to pointers");
      check (Keeper.construct.count = 1,                         "and their class");
   end Friends;


   Classes_named_by_their_keyword :
   declare
      the_Hidden : constant Pointers.Hidden_Pointer := hidden_new (12);
      the_Vector : aliased  outer_vector.Item       := (base => 6);
      the_Holder : constant Holder.Item             := Holder.construct (the_Hidden, 100);
   begin
      check (hidden_value (the_Hidden) = 12,                     "a class which a namespace names by its keyword alone");
      check (the_Holder.size = 112,                              "a constructor which takes a reference to it");
      check (Holder.construct (4).size = 4,                      "and the other of its class");
      check (sum_so (the_Vector'unchecked_Access) = 7,           "and one which is declared outside the namespace");
      hidden_free (the_Hidden);
   end Classes_named_by_their_keyword;


   Constructors_of_an_abstract_class :
   declare
      --  Ada makes an object of a class which is derived from this one by the constructor with no argument. The functions of the
      --  wrapper for two of the others are called by themselves.
      --
      procedure copy_in_Place (Self : in System.Address;   From : in Encoded.Pointer)
        with Import,   Convention => C,   external_Name => "ada_new_Encoded_Encoded__SWIG_1";

      procedure make_of_Number (Self : in System.Address;   n : in swig.Pointers.int_Pointer)
        with Import,   Convention => C,   external_Name => "ada_new_Encoded_Encoded__SWIG_3";

      the_Encoder : aliased Encoders.Item;
      a_Copy      : aliased Encoders.Item;
      the_Number  : aliased C.int := 9;
   begin
      check (the_Encoder.how = 1,                                "an abstract class, two pairs of whose constructors take the same");
      check (encoded_by (the_Encoder'unchecked_Access, 5) = 1001,
                                                                 "whose function Ada defines, and C++ calls");
      copy_in_Place (a_Copy'Address, the_Encoder'unchecked_Access);
      check (a_Copy.how = 2,                                     "the constructor which copies");
      make_of_Number (a_Copy'Address, the_Number'unchecked_Access);
      check (a_Copy.how = 9 and the_Number = 4,                  "and the one which takes a reference to a number");
   end Constructors_of_an_abstract_class;


   check (Holds_made.construct.made.n = 6 and Holds_valued.construct.valued.n = 7,
                                                                 "classes which hold a constant of a class that gives itself a value");
   check (Holds_of_many.construct.held.n = 0,                    "and one whose member a template of a constructor makes of nothing");


   Bases_which_are_empty_and_not_public :
   declare
      the_Part : aliased second_part.Item := second_part.construct;
   begin
      check (size_of_parts = C.int (100 * (first_part.Item'Object_Size / 8) + second_part.Item'Object_Size / 8),
                                                                 "a class derived from one whose bases are empty and not public is of the size of C++");
      check (the_Part.m = 6,                                     "its own member is where C++ has it");
      the_Part.m := 2;
      check (sum_of_parts (the_Part'unchecked_Access) = 52,      "and C++ finds both");
   end Bases_which_are_empty_and_not_public;


   Constructors_left_to_the_compiler :
   declare
      the_Left : constant On_left_to_it.Item := On_left_to_it.construct;
   begin
      check (size_on_both = C.int (100 * (On_left_to_it.Item'Object_Size / 8) + On_not_copied.Item'Object_Size / 8),
                                                                 "classes of C++20, derived from ones whose constructors are left to the compiler");
      check (the_Left.d = 'd',                                   "and a member of one, where its class has it");
      check ((size_on_both = 808) = (the_tail_is_freed_by_the_abi = 1),
                                                                 "they begin in the tail of their base where the ABI of the compiler is one before that of GCC 16, and not else");
   end Constructors_left_to_the_compiler;



   Characters_of_UTF_8 :
   begin
      check (high_of_8 = 233 and high_of_8_is = 233,             "a character of UTF-8 has no sign in C++20");
      check (octet_of_8 = 255,                                   "nor has one which is the value of a number with none");
      check (of_marks'Enum_Rep (NEXT_MARK) = next_mark_is and next_mark_is = 241,
                                                                 "nor the value of a literal, and of the one after it");
      check (U8_HAS_NO_SIGN = 1,                                 "nor one in a conditional");
   end Characters_of_UTF_8;


   check (after_the_comparisons = 4_312,                         "an element of what a call gives, and a '<' after a template, among the arguments of one");



   Forms_of_the_16th_Round :
   declare
      the_Normal : normal_Hook.Item := normal_Hook.construct;
      the_Safe   : safe_Hook.Item   := safe_Hook.construct;
      the_Tally  : Tally.Item       := Tally.construct;
   begin
      check (    normal_Hook.value (the_Normal) = 10
             and safe_Hook.value   (the_Safe)   = 21,               "constructors whose requires-clause is followed by '= default', each chosen by C++");
      check (    safe_Hook.doubled (the_Safe) = 42
             and hooks_summed = 105,                              "functions whose requires-clause follows the type after the arrow");
      check (counted_sequence = 3,                                  "a template whose argument is GCC's '__integer_pack', through aliases");
      check (    tint_deep    = 200
             and tally_kept   = 4
             and the_Tally.kept = 4,                                "what stands beside a typedef of '__underlying_type', or of a 'decltype' which is not worked out");
   end Forms_of_the_16th_Round;


   Checks.finish;
end Tester;
