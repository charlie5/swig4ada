with
     parser_forms_4.Binding,
     parser_forms_4.Crumb,
     parser_forms_4.Scale,
     parser_forms_4.Fixed_at_6,
     parser_forms_4.Pointers,
     parser_forms_4.Iterating,
     parser_forms_4.Thing,
     parser_forms_4.Counter,
     parser_forms_4.Ping,
     parser_forms_4.Pong,
     parser_forms_4.Handle,
     parser_forms_4.Outer,
     parser_forms_4.sequence_t,
     parser_forms_4.As_truth,
     parser_forms_4.As_text,
     parser_forms_4.As_address,
     parser_forms_4.As_marked,
     parser_forms_4.As_number,
     parser_forms_4.Asked_pooled,
     parser_forms_4.Asked_pools,
     parser_forms_4.Call_rvalue,
     parser_forms_4.Call_lvalue,
     parser_forms_4.Call_constant,
     parser_forms_4.Call_by_rvalue,
     parser_forms_4.Call_by_lvalue,
     parser_forms_4.Call_silent,
     parser_forms_4.Stream,
     parser_forms_4.Opened,
     parser_forms_4.Cord,
     parser_forms_4.Letters,
     parser_forms_4.Wide,
     parser_forms_4.Narrow,
     parser_forms_4.SharedFD,
     parser_forms_4.Container,
     parser_forms_4.Maker,
     parser_forms_4.Both,
     parser_forms_4.Holder_int,
     parser_forms_4.Spot,
     parser_forms_4.Gauge,
     parser_forms_4.Makers,
     parser_forms_4.Two_of_them,

     containers_4,

     swig,
     interfaces.C.Strings,
     ada.unchecked_Conversion,
     System,

     Checks,
     swig.Pointers;


procedure Tester
--
--  What the GUI's fourth list of faults holds: forms of C++ on which a run did not end, or which the parser refused, and a wrapper
--  and specs which did not compile. That the case is generated, and that its wrapper and its specs compile, is the most of it; the
--  checks are that what is bound of each form is what C++ has.
--
--  'map' and 'by_using' of 'Iterating' return a class which the tool is not shown, of which Ada has the address. The typemaps of the
--  interface file have them give one, of an object which is let go of here.
--
is
   use parser_forms_4,
       parser_forms_4.Binding,
       Checks;

   package C renames interfaces.C;

   True : constant swig.bool := swig.bool'Val (1);

   use type swig.bool,
            C.int,
            C.unsigned_char,
            C.double,
            C.unsigned_long,
            parser_forms_4.Char;

begin
   Runs_which_did_not_end :
   declare
      a_Counter  : constant Counter.Item := Counter.construct (5);
      a_Ping     : constant Ping   .Item := (x => 6,   others => <>);
      a_Pong     : constant Pong   .Item := Ping.dereference (a_Ping);

      the_Thing  : aliased  Thing.Item   := (weight => 21,   others => <>);
      an_Outer   : constant Outer.Item   := outer_of (the_Thing'unchecked_Access);

      a_Sequence : constant sequence_t.Item := sequence_t.construct;
   begin
      check (row_contains     = 12,                                                       "a default argument of a template which names a 'decltype'");
      check (contains_Row (1) = 2,                                                        "and an instance of the overload beside it");

      check (Counter.dereference (a_Counter).x = 5,                                       "an 'operator ->' which returns its own class");
      check (a_Pong.y                          = 6,                                       "one which returns a class");
      check (Ping.Item'(Pong.dereference (a_Pong)).x = 6,                                 "whose own returns the first");
      check (Outer.doubled (an_Outer) = 42   and Outer.weight (an_Outer) = 21,            "and one which leads to a pointer by way of another");

      Outer.set_weight (an_Outer, 4);
      check (the_Thing.weight                                  = 4,                       "by which a member is set");
      check (Handle.doubled (Outer.dereference (an_Outer))     = 8,                       "as by the class between the two");

      check (a_Sequence.length = 8   and sequence_t.size_of_last (a_Sequence) = 4,        "a chain of aliases, each through the one before");
   end Runs_which_did_not_end;


   Operators_whose_Name_is_of_several_Words :
   declare
      the_Truth   : constant As_truth  .Item := As_truth  .construct;
      the_Text    : constant As_text   .Item := As_text   .construct;
      the_Address : constant As_address.Item := As_address.construct;
      the_Marked  : constant As_marked .Item := As_marked .construct;
      the_Number  : constant As_number .Item := As_number .construct;
   begin
      check (As_truth  .to_Truth   (the_Truth)                  = True,                   "a conversion to 'bool' by a using declaration with a namespace");
      check (C.Strings.Value (As_text.to_Text (the_Text))       = "seven",                "one to a pointer to a constant");
      check (As_text   .told       (the_Text)                   = 8,                      "with a function beside it");
      check (As_address.to_Address (the_Address).all            = 7,                      "one to a pointer");
      check (As_marked .to_Truth   (the_Marked)                 = True,                   "one which is named from the outermost scope");
      check (As_marked .told       (the_Marked)                 = 8,                      "with a function beside it, likewise");
      check (As_number .to_Number  (the_Number)                 = 5,                      "one of an instance of a template");
      check (As_number .has        (the_Number)                 = True,                   "with a function beside it, too");

      check (Asked_pooled.asked = 1,                                                      "the address of an 'operator new' as an argument of a template");
      check (Asked_pools .asked = 10,                                                     "that of an 'operator new[]'");
      check (given              = 3,                                                      "and that of a conversion as the value of a parameter");
   end Operators_whose_Name_is_of_several_Words;


   Types_of_Functions_for_an_Rvalue :
   declare
      by_Rvalue      : constant Call_rvalue   .Item := Call_rvalue   .construct;
      by_Lvalue      : aliased  Call_lvalue   .Item := Call_lvalue   .construct;
      by_Constant    : constant Call_constant .Item := Call_constant .construct;
      to_an_Rvalue   : aliased  Call_by_rvalue.Item := Call_by_rvalue.construct;
      to_an_Lvalue   : constant Call_by_lvalue.Item := Call_by_lvalue.construct;
      Silent         : constant Call_silent   .Item := Call_silent   .construct;

      the_Stream     : aliased  Opened.Item := Opened.construct;
      a_Stream       : constant access Stream.Item'Class := the_Stream'Access;
      the_Held       : constant Call_rvalue.Item := a_Stream.held (7);
   begin
      check (by_Rvalue   .kind = 1   and by_Lvalue   .kind = 2   and by_Constant.kind = 3, "the type of a function for an rvalue, for an lvalue and for a constant");
      check (to_an_Rvalue.kind = 4   and to_an_Lvalue.kind = 5,                           "which are not a reference to a function");
      check (Silent      .kind = 6,                                                       "nor is one which throws nothing");

      check (the_Held.kind = 1   and the_Held.n = 7,                                      "a virtual function returns an instance of one");
      check (a_Stream.back    (the_Held)                                       = 17,      "a pure one takes it");
      check (a_Stream.again   (by_Lvalue'unchecked_Access,
                               to_an_Rvalue'unchecked_Access)                  = 24,      "another takes two of them, by a reference and a pointer");
      check (a_Stream.further (by_Constant, to_an_Lvalue, Silent)              = 356,     "and one which is not pure takes three");
   end Types_of_Functions_for_an_Rvalue;


   a_static_Constant_of_a_nested_Class :
   declare
      a_Cord : constant Cord.Item := Cord.construct;
   begin
      check (a_Cord.after         = 9,                                                    "a class whose member is of a private class with static constants");
      check (Cord.long_one (a_Cord) = 17,                                                 "whose functions are called");
      check (C.int (Cord.Item'Size / 8) = cord_size,                                      "is of the size which it is in C++");
   end a_static_Constant_of_a_nested_Class;


   a_Class_which_the_Tool_is_not_shown :
   declare
      function to_Pointer is new ada.unchecked_Conversion (System.Address, Pointers.Float_Pointer);

      an_Iterating : constant Iterating.Item         := Iterating.construct;
      the_First    : constant Pointers.Float_Pointer := to_Pointer (Iterating.map      (an_Iterating, 2));
      the_Second   : constant Pointers.Float_Pointer := to_Pointer (Iterating.by_using (an_Iterating, 2));
   begin
      check (value_of (the_First)  = 3.0,                                                 "a class which is only declared is returned");
      check (value_of (the_Second) = 5.0,                                                 "and so it is by the name which a using declaration gives it");
      let_go_of (the_First);
      let_go_of (the_Second);
   end a_Class_which_the_Tool_is_not_shown;


   Names_which_differ_by_their_Case :
   begin
      check (Letters.the_the_x   = nought   and Letters.the_the_X_2 = single,             "constants of a class which has literals of their names");
      check (Letters.the_Y       = 4,                                                     "and a variable of it");
      check (    Letters.Enum'Pos (Letters.x)     = 0
             and Letters.Enum'Pos (Letters.the_X) = 1
             and Letters.Enum'Pos (Letters.y)     = 2,                                    "whose literals are there too");
   end Names_which_differ_by_their_Case;


   Classes_which_are_constructed_from_each_other :
   declare
      a_Wide   : constant Wide  .Item := Wide  .construct (5);
      a_Narrow : constant Narrow.Item := Narrow.construct (a_Wide);
      Another  : constant Wide  .Item := Wide  .construct (a_Narrow);
   begin
      check (a_Wide.x  = 5,                                                               "a class is constructed from a number");
      check (a_Narrow.y = 6,                                                              "another from the first");
      check (Another.x = 60,                                                              "and the first from the other");
   end Classes_which_are_constructed_from_each_other;


   Enumerations_with_the_same_Literals :
   begin
      check (marked_by  (parser_forms_4.c) = 0   and marked_by (s) = 1   and marked_by (plain) = 2, "the literals of an enumeration");
      check (marked     (the_c)            = 4   and marked (the_s) = 2 ** 18   and marked (other) = 1,
                                                                                          "those of one whose values the compiler alone knows");
      check (marked_two (the_c_2)          = 8   and marked_two (the_other) = 16,         "and of another such");
      check (marked_end (the_other_2)      = 0   and marked_end (last) = 1,               "and those of an enumeration after them");
   end Enumerations_with_the_same_Literals;


   Classes_which_the_Header_declares_alone :
   declare
      use type Pointers.UniqueFD_Pointer;

      a_shared_FD : constant SharedFD.Item := SharedFD.construct;
      a_Crate     : aliased containers_4.Crate := (Container.construct with null record);
   begin
      check (SharedFD.get (a_shared_FD) = 3,                                              "a class of whose functions three cannot be bound");
      check (no_fd = null,                                                                "a pointer to a class which is only declared");
      check (a_Crate.n = 7,                                                               "an abstract class whose result is only declared is constructed");
      check (a_Crate.first = 1   and a_Crate.last = 9,                                    "and its functions are in their places");
      check (use_of (a_Crate'unchecked_Access) = 1129,                                              "to C++ too, which calls that of Ada");
   end Classes_which_the_Header_declares_alone;


   Classes_which_the_Interface_gives_a_Typemap :
   declare
      function to_Pointer is new ada.unchecked_Conversion (System.Address, Pointers.Token_Pointer);

      a_Maker   : constant Maker.Pointer          := new_maker (swig.bool'Val (0));
      a_Doubler : constant Maker.Pointer          := new_maker (swig.bool'Val (1));
      the_Plain : constant Pointers.Token_Pointer := to_Pointer (Maker.made (a_Maker,   21));
      the_Twice : constant Pointers.Token_Pointer := to_Pointer (Maker.made (a_Doubler, 21));
   begin
      check (number_of (the_Plain) = 21,                                                  "a virtual function gives what the typemap says");
      check (number_of (the_Twice) = 42,                                                  "and so does the one which overrides it");
      check (Maker.before (a_Maker)   = 1   and Maker.after (a_Maker)   = 2,                              "the functions beside it are in their places");
      check (Maker.before (a_Doubler) = 1   and Maker.after (a_Doubler) = 22,                            "in each class");

      let_it_go    (the_Plain);
      let_it_go    (the_Twice);
      Maker.delete (a_Maker);
      Maker.delete (a_Doubler);
   end Classes_which_the_Interface_gives_a_Typemap;


   check (held_in (cell_of (1)) = 20,                                                     "a handle which the interface file declares as a class");

   check (moves_an_int = 1   and points_to_one = 1,                                       "a conversion operator which is called within the arguments of a template");

   using_Declarations_of_several_Names :
   declare
      use type interfaces.C.short;

      the_Both   : constant Both      .Item               := Both      .construct;
      the_Holder : constant Holder_int.Item               := Holder_int.construct;
      a_Text     :          interfaces.C.Strings.chars_ptr := interfaces.C.Strings.new_String ("A");
   begin
      check (Both.one         (the_Both, 1) = 2   and Both.two (the_Both, 1) = 3,          "a using declaration of several names: two functions");
      check (Both.shared      (the_Both, 4) = 4   and Both.shared (the_Both, a_Text) = 65, "two of one name, of two bases");
      check (Both.to_Number   (the_Both)    = 7,                                           "a conversion operator within the list");
      check (Both.called_with (the_Both, 3) = 15,                                          "an operator at its end");
      check (Both.own         (the_Both, 2) = 12,                                          "and what uses them");
      check (Holder_int.three (the_Holder, 2) = 6   and Holder_int.four (the_Holder, 2) = 8, "the functions which an instance of a template has so");
      check (Holder_int.twelve (the_Holder, 2) = 24,                                       "and the type beside them");
      check (moved_by ((x => 5), 2) = 7,                                                   "a structure of a namespace");
      check (other_one = low   and other_one (low) = high,                                 "an enumeration and its literals");
      check (cut_to (12) = 12,                                                             "a typedef");
      check (reached = 46   and reach (4) = 40   and reach (2, 3) = 6,                     "and the overloads of a function");

      interfaces.C.Strings.free (a_Text);
   end using_Declarations_of_several_Names;


   static_Pointers_to_constant_member_Functions :
   declare
      the_Gauge : aliased  Gauge.Item    := Gauge.construct;
      a_Gauge   : constant Gauge.Pointer := the_Gauge'unchecked_Access;
      the_Two   : aliased  Two_of_them.Item;
   begin
      check (is_read  (a_Gauge, Gauge.reads)         = 7,                                  "a static member which is a pointer to a constant member function");
      check (is_twice (a_Gauge, Gauge.twices, 3)     = 17,                                 "one which is 'constexpr'");
      check (is_read  (a_Gauge, Gauge.which (1))     = 7,                                  "a static function which returns one");
      check (is_read  (a_Gauge, Gauge.which (0))     = -1,                                 "and one which is null");
      check (is_read  (a_Gauge)                      = 7,                                  "a static variable which is one, as a default");

      fill_the_two (the_Two'unchecked_Access);
      check (is_twice (a_Gauge, the_Two.two, 1)      = 15,                                 "the second of two which one declaration has");

      check (is_called (a_Gauge, Gauge.resets)       = 1   and Gauge.read (the_Gauge) = 0, "and one to a function which is not constant");
   end static_Pointers_to_constant_member_Functions;


   Parameters_which_are_auto :
   declare
      a_Crumb   : aliased  Crumb     .Item  := Crumb     .construct (3, 4);
      five      : aliased  interfaces.C.int := 5;
      a_Pointer : constant swig.Pointers.int_Pointer := five'unchecked_Access;
      the_Scale : constant Scale     .Item  := Scale     .construct;
      the_Six   : constant Fixed_at_6.Item  := Fixed_at_6.construct;
   begin
      check (sum_after_Crumb  (a_Crumb'unchecked_Access) = 7,                              "a parameter which is 'auto const&'");
      check (sum_before_Crumb (a_Crumb'unchecked_Access) = 7,                              "as one which is 'const auto&'");
      check (at_the_first_int (a_Pointer, 3) = 15,                                         "one which is 'auto const*'");
      check (held_so_int      (9, 4)         = 5,                                          "one which is 'auto const'");
      check (both_sides_int   (a_Pointer)    = 8,                                          "one with a qualifier on either side of the word");
      check (counted_so_int   (a_Pointer)    = 6,                                          "one which a concept constrains");
      check (counted_both_int (2, 3)         = 23,                                         "two of those");
      check (Scale.times_int  (the_Scale, a_Pointer) = 20,                                 "one of a member function");
      check (Scale.less_int   (5)            = 4,                                          "and of a static one");
      check (Fixed_at_6.value (the_Six)      = 6,                                          "a parameter of a template which is 'auto const'");
      check (after_the_autos                 = 42,                                         "and what follows them is bound");
   end Parameters_which_are_auto;


   check (after_them_all = 99,                                                            "what follows them all is bound");


   Makers_of_what_is_declared_alone :
   declare
      use type system.Address;
      the_Makers : aliased parser_forms_4.Makers.Item;
   begin
      the_Makers.after := 9;
      check (after_the_makers (the_Makers'unchecked_Access) = 9,   "a structure with a pointer to a function which returns such a class has its layout");
      check (no_maker = system.null_Address and is_no_maker (no_maker) = 1,
                                                                   "and the pointer is taken and returned as an address");
   end Makers_of_what_is_declared_alone;

   Checks.finish;
end Tester;
