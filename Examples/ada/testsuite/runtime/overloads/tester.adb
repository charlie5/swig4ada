with
     overloads.Binding,
     overloads.Money,
     overloads.Mint,
     overloads.Speller,
     overloads.Lexicon,
     overloads.Addr,
     overloads.Box,
     overloads.Watched,
     overloads.va_derived,
     overloads.Gauge,
     overloads.Scaler,
     overloads.Finer,

     Scalers,

     swig.Pointers,
     interfaces.C.Strings,
     System,

     Checks;


procedure Tester
--
--  Overloaded functions, constructors and member functions, default
--  arguments, operators given a name, and a static member function.
--
is
   use overloads,
       overloads.Binding,
       interfaces.C,
       Checks;

   use type swig.bool;

   function is_True (Value : in swig.bool) return Boolean
   is (Value /= swig.bool'Val (0));

   Text : Strings.chars_ptr := Strings.new_String ("text");

begin
   check (describe (int'(7))    = 1,     "the overload which takes an int");
   check (describe (double'(7.0)) = 2,   "the overload which takes a double");
   check (describe (Text)       = 3,     "the overload which takes a string");
   check (describe (1, 2)       = 4,     "the overload which takes two ints");

   check (scale (5)        = 51,         "a call which uses both default arguments");
   check (scale (5, 2)     = 11,         "a call which uses one default argument");
   check (scale (5, 2, 3)  = 13,         "a call which uses no default argument");

   declare
      A : aliased Money.Item := Money.construct;
      B : aliased Money.Item := Money.construct (3);
      C : aliased Money.Item := Money.construct (3, 50);
   begin
      check (A.cents = 0,                "the constructor with no parameter");
      check (B.cents = 300,              "the constructor with one parameter");
      check (C.cents = 350,              "the constructor with two parameters");

      Money.add (A, 2);
      check (A.cents = 200,              "the member overload with one parameter");

      Money.add (A, 1, 25);
      check (A.cents = 325,              "the member overload with two parameters");

      Money.add (A, B'unchecked_Access);
      check (A.cents = 625,              "the member overload which takes an object");

      check (Money.plus (B, C'unchecked_Access).cents = 650,           "an operator which returns its class");
      check (is_True (Money.equals (B, B'unchecked_Access)),           "the equality operator, where equal");
      check (not is_True (Money.equals (B, C'unchecked_Access)),       "the equality operator, where not");
      check (is_True (Money.less_than (B, C'unchecked_Access)),        "the ordering operator");

      check (Money.of_cents (1234).cents = 1234,                       "a static member function");
   end;

   names_which_differ_only_in_Case :
   begin
      --  'twice', 'Twice' and 'TWICE' are three functions of C++, and one name in Ada. (Until 2026-11-28 they were
      --  bound as forms of one function, which did not compile, as their parameters are the same.)
      --
      check (twice (5) = 10,                                           "of functions whose names differ only in case, the first keeps its name");
      check (the_Twice (int'(5)) = 15,                                 "the second is prefixed");
      check (the_Twice (double'(5.0)) = 6,                             "with each of its forms");
      check (the_TWICE_2 (5) = 20,                                     "and the third is told apart from both");
      check (Mint.coin = 1 and Mint.the_Coin = 2,                      "as are static member functions which differ so");
   end names_which_differ_only_in_Case;

   a_function_which_is_named_as_that_of_a_Class :
   declare
      the_Speller : aliased Speller.Item := Speller.construct;
      the_Lexicon : aliased Lexicon.Item;
   begin
      --  The core names the function 'add' of 'Speller' by its class too, 'Speller_add', which is the name of a
      --  function of no class. (Until 2026-12-06 the later of the two was left out, as one whose name is taken.
      --  Found by hunspell, whose interface of C is named so beside its class.)
      --
      check (Speller.add (the_Speller, 2) = 5,                         "a function of a class is bound");
      check (Speller_add (the_Speller'unchecked_Access, 4) = 109,      "and so is a function of no class which has its name with that of the class");
      check (Speller.version = 7 and Speller_version = 70,             "as is one of the name of a static function of the class");
      check (Lexicon.size (the_Lexicon) = 5 and Lexicon_size (4) = 40, "and one which is declared ahead of the class");
   end a_function_which_is_named_as_that_of_a_Class;

   --  'kind_of' has four forms in C++, which Ada tells apart, and each answers for itself. (Until 2026-12-28 'swig.bool'
   --  was a number of the type of an 'unsigned char', and the later of those two forms was left out, with a warning;
   --  until 2026-12-18 the spec did not compile.)
   --
   forms_which_a_Truth_tells_apart :
   declare
      Yes : constant swig.bool                  := interfaces.C.True;
      One : constant interfaces.C.unsigned_char := 1;
      Low : constant interfaces.C.signed_char   := -1;
   begin
      check (kind_of (Yes, Yes) = 1,                                   "the form of a function which takes a 'bool' is bound");
      check (kind_of (One, One) = 2,                                   "and the one which takes an 'unsigned char' beside it");
      check (kind_of (interfaces.C.char'('a'), interfaces.C.char'('b')) = 3,
                                                                       "as is that of a 'char'");
      check (kind_of (Low, Low) = 4,                                   "and that of a 'signed char'");
   end forms_which_a_Truth_tells_apart;

   --  'width_of' has a form for each length of an integer, and 'sized_as' one for a sized integer of 64 bits beside
   --  that of a 'long long'. Each is another type of Ada, and each form is bound. (Until 2026-12-18 the form of a
   --  'long' was left out beside that of an 'int', as were three more of these ten.)
   --
   forms_which_differ_in_the_Length_of_an_Integer :
   begin
      check (         width_of (interfaces.C.int'(0))  = 1
             and then width_of (interfaces.C.long'(0)) = 2
             and then width_of (swig.long_long'(0))    = 3,            "a function has a form for an 'int', a 'long' and a 'long long'");
      check (         width_of (interfaces.C.unsigned'(0))      = 4
             and then width_of (interfaces.C.unsigned_long'(0)) = 5
             and then width_of (swig.unsigned_long_long'(0))    = 6,   "and for each of them with no sign");
      check (         sized_as (interfaces.Integer_64'(0))  = 7
             and then sized_as (swig.long_long'(0))         = 8
             and then sized_as (interfaces.Unsigned_64'(0)) = 9
             and then sized_as (swig.unsigned_long_long'(0)) = 10,     "a sized integer of 64 bits has a form beside that of a 'long long'");
   end forms_which_differ_in_the_Length_of_an_Integer;

   --  An overload is imported by a twin, 'make_v1' and so on, whose name something else of the package may have.
   --
   twins_whose_Name_is_taken :
   declare
      the_Addr    : aliased Addr   .Item := (a => 3);
      the_Box     : aliased Box    .Item := (others => 0);     -- Aliased, as 'put' writes to it: GNAT may else keep it where nothing is written.
      the_Watched : aliased Watched.Item;
   begin
      check (         make (interfaces.C.int'(7))      = 7
             and then make (interfaces.C.double'(7.0)) = 8
             and then make (the_Addr'unchecked_Access) = 5,                  "each form of a function whose twins' names are taken");
      check (         make_v3 (the_Addr'unchecked_Access) = 23
             and then make_v1 (7)                         = 37,              "and the functions which have them");
      check (         Box.put    (the_Box, interfaces.C.int'(4)) = 4
             and then Box.put_v1 (the_Box, 4)                    = 44
             and then Box.put    (the_Box, 1.0)                  = 2,
                                                                             "those of a class");
      check (         Watched.get    (the_Watched'unchecked_Access, interfaces.C.int'(4)) = 4
             and then Watched.get    (the_Watched'unchecked_Access, 4.0)                  = 2
             and then Watched.get_v1 (the_Watched'unchecked_Access, 4)                    = 54
             and then Watched.get_v2 (the_Watched'unchecked_Access, 4)                    = 64,
                                                                             "and those of a class with virtual functions");
   end twins_whose_Name_is_taken;


   variadic_Functions_beside_a_Template_of_their_Name :
   declare
      use type swig.Pointers.void_ptr_Pointer,
               System.Address;

      the_Slots : constant swig.Pointers.void_ptr_Pointer := va_slots;
   begin
      check (va_pick = 2,                                 "a variadic function is called, and not a template of its name which a using declaration brings in");
      check (         the_Slots     /= null
             and then the_Slots.all /= System.null_Address,
                                                          "and so is one which returns a reference to an array");
   end variadic_Functions_beside_a_Template_of_their_Name;


   variadic_member_Functions_beside_those_of_a_Base :
   declare
      the_Derived : aliased va_derived.Item;
   begin
      check (    va_derived.pick (the_Derived, 1) = 2
             and va_derived.peek (the_Derived, 1) = 3,
                                                                   "a variadic member function is called, and not one of a base which a using declaration brings in");
      check (    va_derived.pick (the_Derived, 1, System.null_Address) = 101
             and va_derived.peek (the_Derived, 1, System.null_Address) = 201,
                                                                   "and that one is called by its own profile");
   end variadic_member_Functions_beside_those_of_a_Base;

   --  Each type of 'interfaces.C' is a type of its own to Ada, so a function has a form for each: the model has a
   --  'double' and a 'long double' as subtypes of one type, and a 'wchar_t' and a 'char16_t'.
   --
   forms_which_differ_as_two_Types_of_one_Type_of_the_Model :
   declare
      use type long_double,
               wchar_t,
               char16_t,
               char32_t;

      Fine : constant long_double := 1.0 + 2.0 ** (-60);     -- Which a 'double' does not hold.
   begin
      check (         real_kind (c_float'(1.0))     = 1
             and then real_kind (double'(1.0))      = 2
             and then real_kind (long_double'(1.0)) = 3,               "a function has a form for a 'float', a 'double' and a 'long double'");

      check (         halved (double'(3.0))         = 1.5
             and then halved (long_double'(3.0))    = 1.5,             "one which returns what it takes has each");

      if long_double'Machine_Mantissa > double'Machine_Mantissa
      then
         check (         Fine /= 1.0
                and then halved (Fine) * 2.0 = Fine,                   "and the 'long double' is passed and returned at its width");
      end if;

      check (         wide_kind (wchar_t'('a'))     = 1
             and then wide_kind (char16_t'('a'))    = 2
             and then wide_kind (char32_t'('a'))    = 3,               "a function has a form for a 'wchar_t', a 'char16_t' and a 'char32_t'");

      check (         after (wchar_t'('a'))         = 'b'
             and then after (char16_t'('a'))        = 'c'
             and then after (char32_t'('a'))        = 'd',             "one which returns what it takes has each");

      check (         typed_kind (overloads.real_t'(1.0))     = 2
             and then typed_kind (overloads.extended_t'(1.0)) = 3
             and then typed_kind (wchar_t'('a'))              = 4
             and then typed_kind (overloads.unit_t'('a'))     = 5,     "a typedef of one is that one, and has its form");

      check (         both_kinds (double'(1.0),      wchar_t'('a'))  = 1
             and then both_kinds (double'(1.0),      char16_t'('a')) = 2
             and then both_kinds (long_double'(1.0), wchar_t'('a'))  = 3
             and then both_kinds (long_double'(1.0), char16_t'('a')) = 4,
                                                                       "a function of two such parameters has four forms");
   end forms_which_differ_as_two_Types_of_one_Type_of_the_Model;


   such_Forms_of_a_Class :
   declare
      by_Double      : aliased Gauge.Item := Gauge.construct (double'(1.5));
      by_long_Double : aliased Gauge.Item := Gauge.construct (long_double'(2.5));

      use type long_double;
   begin
      check (         by_Double     .made_by = 2   and then by_Double     .level = 1.5
             and then by_long_Double.made_by = 3   and then by_long_Double.level = 2.5,
                                                                       "a class has a constructor for a 'double' and one for a 'long double'");
      check (         Gauge.set (by_Double, double'(4.5))      = 2   and then by_Double.level = 4.5
             and then Gauge.set (by_Double, long_double'(5.5)) = 3   and then by_Double.level = 5.5,
                                                                       "a member function for each");
      check (         Gauge.kind (double'(1.0))      = 2
             and then Gauge.kind (long_double'(1.0)) = 3,              "and a static one");
   end such_Forms_of_a_Class;


   such_Forms_of_a_virtual_Function :
   declare
      the_Scaler : aliased Scaler .Item;
      the_Finer  : aliased Finer  .Item;
      of_Ada     : aliased Scalers.Item;

      function by_Class (the_Object : access Scaler.Item'Class) return Boolean
      --
      --  Whether a dispatching call of each form reaches the function which C++ calls for it.
      --
      is (         the_Object.scale (double'(1.0))      = scaled_as_double      (Scaler.Pointer (the_Object))
          and then the_Object.scale (long_double'(1.0)) = scaled_as_long_double (Scaler.Pointer (the_Object))
          and then the_Object.mark  (wchar_t'('a'))     = marked_as_wchar       (Scaler.Pointer (the_Object))
          and then the_Object.mark  (char16_t'('a'))    = marked_as_char16      (Scaler.Pointer (the_Object))
          and then the_Object.last                      = last_of               (Scaler.Pointer (the_Object)));
   begin
      check (         scaled_as_double      (the_Scaler'unchecked_Access) = 2
             and then scaled_as_long_double (the_Scaler'unchecked_Access) = 3
             and then marked_as_wchar       (the_Scaler'unchecked_Access) = 4
             and then marked_as_char16      (the_Scaler'unchecked_Access) = 5
             and then last_of               (the_Scaler'unchecked_Access) = 6
             and then by_Class              (the_Scaler'unchecked_Access),
                                                                       "virtual functions which differ so each have their place");
      check (         scaled_as_double      (the_Finer'unchecked_Access)  = 12
             and then scaled_as_long_double (the_Finer'unchecked_Access)  = 13
             and then marked_as_wchar       (the_Finer'unchecked_Access)  = 4
             and then marked_as_char16      (the_Finer'unchecked_Access)  = 15
             and then last_of               (the_Finer'unchecked_Access)  = 6
             and then by_Class              (the_Finer'unchecked_Access),
                                                                       "a class which overrides some of them overrides those");
      check (         scaled_as_double      (of_Ada'unchecked_Access)     = 22
             and then scaled_as_long_double (of_Ada'unchecked_Access)     = 23
             and then marked_as_wchar       (of_Ada'unchecked_Access)     = 24
             and then marked_as_char16      (of_Ada'unchecked_Access)     = 25
             and then last_of               (of_Ada'unchecked_Access)     = 6
             and then by_Class              (of_Ada'unchecked_Access),
                                                                       "and a type of Ada overrides each, which C++ then calls");
   end such_Forms_of_a_virtual_Function;

   Strings.free (Text);
   finish;
end Tester;
