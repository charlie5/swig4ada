with
     template_arguments.Row_6,
     template_arguments.Row_8,
     template_arguments.Row_2_of_6,
     template_arguments.a_row_of_six,
     template_arguments.Num_3_back,
     template_arguments.Num_1_back,
     template_arguments.Num_1,
     template_arguments.Num_2,
     template_arguments.Num_3,
     template_arguments.Num_4,
     template_arguments.Num_5,
     template_arguments.Num_8,
     template_arguments.Num_9,
     template_arguments.Num_16,
     template_arguments.Flag_on,
     template_arguments.Flag_off,
     template_arguments.Size_3,
     template_arguments.Count_3,
     template_arguments.Mark_b,
     template_arguments.Fixed_on,
     template_arguments.Fixed_6,
     template_arguments.Any_int,
     template_arguments.Any_unsigned,
     template_arguments.Any_long,
     template_arguments.Any_bool,
     template_arguments.Dye_green,
     template_arguments.Pack_3,
     template_arguments.Kind_4,
     template_arguments.Kind_5,
     template_arguments.Kind_8,
     template_arguments.Span_3,
     template_arguments.Mat_2_3,
     template_arguments.Mat_3_2,
     template_arguments.Offset_2,
     template_arguments.Pick_9,
     template_arguments.Nest,
     template_arguments.Bin_of_8,
     template_arguments.Tray,
     template_arguments.Longer,
     template_arguments.Binding,

     interfaces.C,

     Checks;


procedure Tester
--
--  The arguments of a template which are values. An instance is of the package which its '%template' names, whatever way
--  its arguments are written in, so most of what is checked here is that this compiles: until 2026-12-19 a function
--  which names its class otherwise than the '%template' does was left out, or was of another class.
--
is
   use template_arguments,
       template_arguments.Binding,
       interfaces.C,
       Checks;

   use type Row_6.Pointer;

begin
   ways_of_writing_a_number :
   declare
      type six_Rows is array (Positive range <>) of Row_6.Pointer;

      the_Rows : constant six_Rows := [six_1,  six_2,  six_3,  six_4,  six_5,  six_6,  six_7,  six_8,
                                       six_9,  six_10, six_11, six_12, six_13, six_14, six_15, six_16,
                                       six_17, six_18, six_19, six_20, six_21, six_22, six_23];
      Whole    : Row_2_of_6.Item renames nested.all;
   begin
      check (the_Rows'Length = 23
             and then (for all Each of the_Rows => Each = six_1),    "a number is written in twenty-three ways, and names one class");
      check (Row_6.extent (six_1.all) = 6,                           "whose function has the name which a '%rename' gives it by a product");

      six_1.cells (5) := 2.5;
      check (Row_6.last (six_2.all) = 2.5,                           "and which has the function that an '%extend' gives it by another");
      check (last_by_typemap (null) = 2.5,                           "as a typemap for it is found by a sum");

      check (Whole.cells'Length = 2,                                 "an instance of an instance, each by a product");
      check (which_of_six (six_1) = 6 and which (null) = 8,          "and two functions which differ in the argument alone");
   end ways_of_writing_a_number;

   types_of_a_parameter :
   begin
      check (Flag_on.truth (flag_1.all) = 2
             and Flag_on.truth (flag_2.all) = 2
             and Flag_on.truth (flag_3.all) = 2
             and Flag_on.truth (flag_4.all) = 2
             and Flag_on.truth (flag_5.all) = 2,                     "a truth value is a number, a constant or a comparison");
      check (Flag_off.get (flag_6.all) = 0,                          "and one which is false");
      check (Size_3.get (size_1.all) = 3
             and Size_3.get (size_2.all) = 3,                        "a size is a constant with no sign, or that of a type");
      check (Count_3.get (count_1.all) = 3,                          "a parameter of a typedef");
      check (Mark_b.get (mark_1.all) = 98
             and Mark_b.get (mark_2.all) = 98,                       "a character is a letter and one, or its number");
      check (Fixed_on.get (fixed_1.all) = 1
             and Fixed_6.get (fixed_2.all) = 6,                      "a parameter whose type is an argument too");
      check (Num_3_back.get (minus_3.all) = -3,                      "a number below zero");
      check (Num_5.get (hue_5.all) = 5
             and Num_4.get (hue_4.all) = 4
             and Num_2.get (depth_2.all) = 2,                        "a literal of an enumeration, for a number");
      check (Num_1.get (no_sign_1.all) = 1,                          "one which has no sign, as another of its enumeration is beyond 'int'");
      check (Num_2.get (within_2.all) = 2,                           "two whose values are of those ahead of them, each of its own type");
      check (Num_4.get (size_4.all) = 4,                             "the size of one");
      check (Dye_green.get (dye_1.all) = 4,                          "and a constant of one, for the enumeration");
      check (Pack_3.get (pack_1.all) = 6,                            "each of a pack");
      check (of_int.tag = 4 and of_unsigned.tag = 4
             and of_long.tag = 8 and of_bool.tag = 1,                "a parameter which is 'auto' has the type of its argument");
      check (of_a_choice.tag = 1,                                    "and the choice of two truth values is one");
   end types_of_a_parameter;

   specialisations :
   begin
      check (kind_of_4.two = 2,                                         "a partial specialisation is taken, whose argument is a sum");
      check (kind_of_5.one = 1,                                         "and not for another number");
      check (kind_of_8.six = 6,                                         "and a whole one, whose argument is a number of base sixteen");
      check (flag_2.high = 2,                                        "and one of a truth value, which is a comparison");
   end specialisations;

   defaults :
   begin
      check (Span_3.get (a_span_1.all) = 3
             and Span_3.get (a_span_2.all) = 3
             and Span_3.get (a_span_3.all) = 3,                        "a default which is twice another argument, given or not");
   end defaults;

   scopes_of_a_name :
   declare
      the_Nest : aliased constant Nest.Item := (others => <>);
      the_Bin  : aliased constant Bin_of_8.Item := (others => <>);
      the_Pick : aliased constant Pick_9.Item   := (others => <>);
   begin
      check (Num_3.get (here.all) = 3,                               "a constant of a namespace hides one of the same name");
      check (Num_4.get (Nest.own    (the_Nest).all) = 4
             and Num_5.get (Nest.more   (the_Nest).all) = 5,         "and one of a class hides that");
      check (Num_3.get (Nest.around (the_Nest).all) = 3
             and Num_2.get (Nest.outer  (the_Nest).all) = 2,         "each of which is named with its scope there");
      check (Num_8 .get (Bin_of_8.own  (the_Bin).all) = 8
             and Num_16.get (Bin_of_8.more (the_Bin).all) = 16,      "and one of an instance, which its argument gives");
      check (Num_3.get (as_there.all) = 3
             and Num_4.get (after.all) = 4,                          "a constant is worked out where it is declared");
      check (Num_3.get (its_own_3.all) = 3,                          "a parameter hides a constant of its name");
      check (Num_9.get (Pick_9.picked (the_Pick).all) = 9,           "and after the ':' of a conditional");
      check (Num_8.get (doubled_4.all) = 8,                          "a function which is a template, with a constant and its parameter");
   end scopes_of_a_name;

   arguments_of_a_template_within_it :
   declare
      Wide : aliased Mat_2_3.Item := Mat_2_3.construct;
      Tall : aliased Mat_3_2.Item := Mat_3_2.construct;
      Back : aliased constant Offset_2.Item := (others => <>);
   begin
      for Each in Wide.data.cells'Range
      loop
         Wide.data.cells (Each) := double (Each);
      end loop;

      check (Wide.data.cells'Length = 6 and Wide.flat'Length = 6,    "a member whose length is a product of two parameters");
      check (Row_6.last (Mat_2_3.row   (Wide).all) = 5.0
             and Row_6.last (Mat_2_3.by_constant (Wide).all) = 5.0,        "a function returns it, by the product and by a constant of it");
      check (Mat_2_3.takes (Wide, Wide.data'unchecked_Access) = 6,             "and another takes it");
      check (Num_5.get (Mat_2_3.last (Wide).all) = 5
             and Num_5.get (Mat_2_3.edge (Wide).all) = 5,            "a constant of the instance less one, and a literal of it");
      check (Num_1_back.get (Mat_2_3.less (Wide).all) = -1
             and Num_1.get (Mat_3_2.less (Tall).all) = 1,            "a difference, which is below zero in one and not in another");
      check (Flag_off.get (Mat_2_3.is_tall (Wide).all) = 0
             and Flag_on.truth (Mat_3_2.is_tall (Tall).all) = 2,     "a comparison of the two");
      check (Num_8.get (Mat_2_3.width (Wide).all) = 8,               "the size of a parameter which is a type");
      check (Num_5.get (Offset_2.above   (Back).all) = 5
             and Num_4.get (Offset_2.squared (Back).all) = 4,        "an argument below zero, taken away and multiplied");
      check (Mat_2_3.Cells = 6,                                      "a constant of the instance");
      check (Mat_3_2.Edges'Enum_Rep (Mat_3_2.Edge) = 5,                  "and a literal of its enumeration, which is a sum");
   end arguments_of_a_template_within_it;

   places_of_an_instance :
   declare
      the_Tray   : aliased Tray.Item   := Tray.construct;
      the_Longer : constant Longer.Item := Longer.construct;
      Filled     : constant a_row_of_six.Item := filled_with (1.5);
   begin
      check (the_Tray.whole.cells (5) = 5.5
             and the_Tray.after = 7,                                 "a member which is an instance, and what follows it");
      check (the_Tray.seen /= null,                                  "a pointer to one, by a constant of the class");
      check (the_Longer.Row_6.cells (5) = 5.5
             and the_Longer.more = 9,                                "a base class which is an instance");
      check (first_of (the_Tray.whole'unchecked_Access) = 0.5,       "a parameter which is a reference to one");
      check (sum_of (Filled) = 9.0,                                  "and one by value, with a result by value");
   end places_of_an_instance;

   finish;
end Tester;
