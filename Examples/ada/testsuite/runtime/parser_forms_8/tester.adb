with
     parser_forms_8.Binding,
     parser_forms_8.five_Sized,
     parser_forms_8.Meter,
     parser_forms_8.meter_Gauge,
     parser_forms_8.meter_Shadowing,
     parser_forms_8.Probe,
     parser_forms_8.Num,
     parser_forms_8.the_In,
     parser_forms_8.Vec,

     swig.Pointers,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The types of calls, as 'decltype', 'auto' and 'sizeof' have them. That each name below is of the type which it is used as is checked
--  by the compiler of Ada; what it holds, and each size, are held against what C++ has.
--
is
   use parser_forms_8,
       parser_forms_8.Binding,
       Checks;

   package C renames interfaces.C;

   use type swig.bool,
            C.int,
            C.long,
            C.short,
            C.double,
            C.unsigned_long;

   function Value (Item : in C.Strings.chars_ptr) return String renames C.Strings.Value;

begin
   Variables_of_the_type_of_a_call :
   declare
      the_Count : constant swig.Pointers.int_Pointer := to_counter;
   begin
      check (from_ratio      = 2.5,                       "the result of a function");
      check (Value (from_name)    = "name",               "that of the overload which the argument chooses, where all agree");
      check (from_counter    = 9,                         "what a reference refers to");
      check (the_Count.all   = 9,                         "and the reference, by 'auto &'");
      check (from_member     = 3.0,                       "the result of a member function");
      check (from_chain      = 24,                        "that of a member of a result of a result");
      check (from_static     = 5,                         "that of a static member function");
      check (from_base       = 11,                        "that of a member function of a base class");
      check (Value (from_varying) = "varying",            "that of the form which an object calls");
      check (from_fixed      = 7,                         "and of that which a constant one calls");
      check (from_object.v   = 21,                        "an object which is made where it is named");
      check (from_scope.q    = 4,                         "the result of a function of a namespace");
      check (from_hue        = parser_forms_8.Green,      "an enumeration of a namespace");
      check (from_steady     = 8,                         "a number which is returned as constant");
      check (from_comma      = 4.5,                       "the right operand of a comma");
   end Variables_of_the_type_of_a_call;


   Functions_of_the_type_of_a_call :
   declare
      the_Object : constant Num.Item := by_object;
   begin
      check (by_decltype      = 1.5,                      "'decltype' of a call");
      check (by_reference.all = 9,                        "of one which returns a reference");
      check (the_Object.v     = 12,                       "of one which returns an object");
      check (by_chain         = 6.0,                      "of a call of what a call returns");
      check (by_comma         = 3.5,                      "of the right operand of a comma");
      check (by_alias         = 33,                       "of a member of an object which a typedef makes");
   end Functions_of_the_type_of_a_call;


   Sizes :
   begin
      check (size_of_ratio   = the_size (1),              "the size of a call");
      check (size_of_letter  = the_size (2),              "of one which returns a character");
      check (size_of_member  = the_size (3),              "of a call of a member function");
      check (size_of_whole   = the_size (4),              "of an array which a reference refers to");
      check (size_of_element = the_size (5),              "of an element of it");
      check (size_of_comma   = the_size (6),              "of the right operand of a comma");
      check (size_of_chain   = the_size (7),              "of a member which a base class has");
      check (size_of_next    = the_size (8),              "of a pointer and a number, which was that of an 'int'");
      check (size_of_sum     = the_size (9),              "of a variable and a number, likewise");
      check (size_of_negated = the_size (10),             "of a variable which is negated, likewise");
      check (size_of_cast    = the_size (11),             "of a cast to a class, likewise");
      check (size_of_made    = the_size (12),             "of an object of a class, likewise");
      check (size_of_choice  = the_size (13),             "of a choice of two types, likewise");
      check (size_of_decayed = the_size (14),             "of an array and a number, likewise");
      check (C.int (SIZE_OF_CALL) = the_size (15),        "a macro which is the size of a call");
   end Sizes;


   check (after_the_three = 10,                           "what follows an attribute ahead of a template function whose name is in brackets is bound");

   check (how_many = 10_000,                              "an enumeration of ten thousand literals is read");


   Operators_whose_names_are_in_brackets :
   declare
      a : aliased Vec.Item := (x => 7);
      b : aliased Vec.Item := (x => 3);
   begin
      check (Vec.minus   (a, b'Unchecked_Access) = 4,         "an operator whose name is in brackets, with a qualifier after it");
      check (Vec.less    (b, a'Unchecked_Access) = swig.bool'Val (1),
                                                              "and one which compares");
      check (Vec.call    (a, 2) = 14,                         "the operator '()' so written, which may not throw");
      check (Vec.element (a, 5) = 12,                         "and '[]'");
      check (Vec.times   (b, 4).x = 12,                       "one in a file which is included within the class");
      check (plus (a'Unchecked_Access, b'Unchecked_Access) = 10,
                                                              "and an operator which is no member");
   end Operators_whose_names_are_in_brackets;

   check (after_the_hash = 12,                            "what follows a macro whose value is a '#' alone is bound");

   what_typeof_gives :
   declare
      the_Unseen : aliased unseen_ptr := unseen_made;
      a_Number   : aliased C.int      := 40;
      the_Result : aliased C.int      := 0;
   begin
      check (unseen_value (the_Unseen'Unchecked_Access) = 7,
                                                          "'__typeof__' of a type which the tool is not shown is a type to the wrapper");
      check (typeof_deref (a_Number'Unchecked_Access, 2) = 42 and typeof_paren (6, 7) = 42,
                                                          "and of an expression which is an lvalue is of no reference, and is passed by value");
      check (decltype_deref (a_Number'Unchecked_Access, the_Result'Unchecked_Access) = 41 and the_Result = 41,
                                                          "where 'decltype' of one gives a reference");
   end what_typeof_gives;

   lengths_which_name_a_Parameter :
   declare
      a_Short : aliased C.short := 3;
   begin
      check (vl_sized (1, C.Strings.null_Ptr) = C.long'Size / 8,
                                                          "a length which names a parameter where it is not evaluated is of its type");
      check (vl_declared (a_Short'Unchecked_Access, null) = 3 + 2 * 2 * 4,
                                                          "through 'decltype' of a reference");
   end lengths_which_name_a_Parameter;

   decltypes_of_an_Instance :
   declare
      the_Gauge     :         meter_Gauge    .Item := meter_Gauge    .construct;
      the_Shadowing :         meter_Shadowing.Item := meter_Shadowing.construct;
      the_Sized     :         five_Sized     .Item := five_Sized     .construct;
      the_Meter     : aliased Meter          .Item := Meter          .construct;
   begin
      check (meter_reading = 3,                           "'std::declval' in a 'decltype' of a call");
      check (    meter_Gauge.const_reading (the_Gauge) = 3
             and meter_Gauge.plain_reading (the_Gauge) = 4,
                                                          "the 'decltype' of an instance, of a constant object and of one which is not, each of the overload which it calls");
      check (    meter_Gauge.scaled (the_Gauge) = 0.5
             and meter_Gauge.made   (the_Gauge) = 1.5,    "through a pointer, and of an object which is made");
      check (    meter_Gauge.notched (the_Gauge) = 6
             and meter_Gauge.based   (the_Gauge) = 7,     "of a member, and of a static member which the parameter names");
      check (    meter_Gauge.twice  (the_Gauge, 21) = 42
             and meter_Gauge.direct (the_Gauge)     = 14, "as the type of a parameter and of a result");
      check (meter_Shadowing.shadowed (the_Shadowing) = 4,  "of a parameter which has the name of a class, as the argument and not the class");
      check (Probe.reading (meter_Shadowing.made (the_Shadowing)) = 1.5,
                                                          "and of that class, where the instance names it");
      check (meter_reading_of (the_Meter'Unchecked_Access) = 4,
                                                          "the result of an instance of a function template");
      check (five_Sized.counted (the_Sized) = 5,          "of a parameter which is a value");
   end decltypes_of_an_Instance;

   Checks.finish;
end Tester;
