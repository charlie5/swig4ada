with
     imports.Binding,
     imports.Horse,
     imports.Logged,
     imports.Gauge,
     imports.Dial,
     imports.Horse.Guards,
     imports.Vec3,
     imports.More,
     imports.Panel,
     imports.Wider,
     imports.Tally,
     imports.Rider,
     imports.Crate,
     imports.Turnstile,
     imports.Sentry,
     imports.Board,
     imports.Ledger,
     imports.Mule,
     imports.Donkey,

     imports_base.Binding,
     imports_base.Animal,
     imports_base.Tag,
     imports_base.Vec,
     imports_base.Courier,
     imports_base.Parcel,
     imports_base.Gate,
     imports_base.Guard,

     interfaces.C,

     Checks;


procedure Tester
--
--  Two modules, the second of which imports the first: it uses the first's enumeration,
--  structure and classes, and derives a class from one of them.
--
is
   use imports,
       imports.Binding,
       imports_base,
       imports_base.Binding,
       interfaces.C,
       Checks;

begin
   the_imported_module_alone :
   declare
      A : constant Vec.Item := (x => 1.0, y => 2.0);
      B : constant Vec.Item := (x => 3.0, y => 4.0);
   begin
      check (dot (A, B) = 11.0,                           "a function of the imported module");
   end the_imported_module_alone;

   types_of_the_imported_module :
   declare
      V : constant Vec.Item := scaled ((x => 1.5, y => -2.0), 2.0);
      T : aliased  Tag.Item := Tag.construct (5);
      U : aliased  Tag.Item;
   begin
      check (V.x = 3.0 and V.y = -4.0,                    "a structure of the imported module is passed and returned");
      check (brightest (Red, Blue) = Blue,                "an enumeration of the imported module is passed and returned");
      check (id_of (T) = 5,                               "a class of the imported module is passed by value");

      make_tag (9, U'unchecked_Access);
      check (U.id = 9,                                    "a class of the imported module is returned by value");

      Tag.destruct (T);
      Tag.destruct (U);
   end types_of_the_imported_module;

   a_class_derived_from_an_imported_class :
   declare
      the_Horse : aliased Horse.Item := Horse.construct (Green);
      the_Guard : Horse.Guards.Guard (the_Horse'Access) with Unreferenced;
      an_Animal : constant Animal.Pointer := the_Horse'unchecked_Access;
   begin
      check (the_Horse.legs = 4,                          "the constructor of the imported base class has run");

      --  The members which the derived class adds are read and written through functions. C++ places the first of
      --  them in the unused tail of the base class, where GNAT begins a type extension after the whole of its parent,
      --  so the components of the Ada record are not where the members are.
      --
      check (Horse.coat (the_Horse'Access) = Green,       "a member which the derived class adds is read");
      check (Horse.tag  (the_Horse'Access).id = 17,       "a member of a class type is reached");

      Horse.set_coat (the_Horse, Blue);
      check (Horse.coat     (the_Horse'Access) = Blue,    "the member is written");
      check (Horse.get_coat (the_Horse'Access) = Blue,    "and C++ sees the value which Ada wrote");
      Horse.set_coat (the_Horse, Green);

      check (Animal.get_legs (the_Horse'Access) = 4,      "a function of the imported base class is called on the derived object");
      check (Horse.get_coat  (the_Horse'Access) = Green,  "a function of the derived class");

      check (an_Animal.speed = 60,                        "Ada dispatches through a pointer to the imported base class");
      check (speed_of (an_Animal) = 60,                   "C++ dispatches through a pointer to the imported base class");
   end a_class_derived_from_an_imported_class;

   an_object_of_the_imported_class :
   declare
      the_Animal : aliased Animal.Item := Animal.construct (6);
   begin
      check (speed_of (the_Animal'unchecked_Access) = 6,  "an object of the imported class is used by the importing module");
      Animal.destruct_0 (the_Animal);
   end an_object_of_the_imported_class;

   a_structure_derived_from_an_imported_structure :
   declare
      the_Vec : aliased Vec3.Item;
   begin
      fill3 (the_Vec'unchecked_Access);

      check (the_Vec.Vec.x = 1.0 and the_Vec.Vec.y = 2.0, "the members of the imported base structure are where C++ has them");
      check (the_Vec.z = 3.0,                             "and the member which the structure adds follows them");

      the_Vec.Vec.y := 20.0;
      the_Vec.z     := 30.0;
      check (sum3 (the_Vec'unchecked_Access) = 51.0,      "C++ reads what Ada wrote to both");
   end a_structure_derived_from_an_imported_structure;

   a_class_which_uses_the_tail_of_an_imported_Base :
   declare
      the_More : aliased More.Item := More.construct;
   begin
      --  'Odd' is an 'int' and a 'char', and no plain structure, so C++ has the 'char' which 'More' adds at 5,
      --  within the size of 'Odd'. The members of 'Odd' are known here though its module is imported.
      --
      check (More.Item'Size / 8 = size_of_more,           "a class derived from an imported class has the size which C++ gives it");
      check (the_More.d = 'z',                            "the member which it adds is where C++ has it, in the tail of its base");
      check (More.as_Odd (the_More).i = 7,                "the imported base is reached");
      check (More.as_Odd (the_More).c = 'a',              "with each of its members");

      the_More.d := 'q';
      check (d_of (the_More'unchecked_Access) = 'q',      "C++ reads what Ada writes to the member");
      check (i_of (the_More'unchecked_Access) = 7,        "which has not lain over the base");
   end a_class_which_uses_the_tail_of_an_imported_Base;

   a_member_of_an_imported_structure_with_bit_Fields :
   declare
      the_Panel : aliased Panel.Item;
   begin
      fill_panel (the_Panel'unchecked_Access);

      check (the_Panel.kind = 'p',                        "the member before one of an imported structure");
      check (the_Panel.flags.ready = 1 and the_Panel.flags.level = 9,   "the bit-fields of the imported structure");
      check (the_Panel.flags.count = 44,                  "and its member after them");
      check (the_Panel.after = 55,                        "and the member which follows it");

      the_Panel.after := 66;
      check (after_of (the_Panel'unchecked_Access) = 66,  "C++ reads what Ada writes after the imported structure");
   end a_member_of_an_imported_structure_with_bit_Fields;

   functions_which_override_those_of_an_imported_Class :
   declare
      the_Horse : aliased  Horse.Item      := Horse.construct (Green);
      an_Animal : constant Animal.Pointer  := the_Horse'unchecked_Access;
      Three     : aliased  Paces           := 3;
   begin
      --  The virtual functions of 'Animal' are known here though its module is imported, so one of 'Horse' which
      --  overrides has the types of the one which it overrides: 'stride' takes a 'const int&' where that of
      --  'Animal' takes a 'const Paces&', and 'self' returns a 'Horse*' where that of 'Animal' returns an 'Animal*'.
      --
      check (an_Animal.stride (Three'unchecked_Access) = 6,   "a function whose parameter is written otherwise than in the imported base overrides it");
      check (stride_of (an_Animal) = 6,                       "as C++ finds");
      check (an_Animal.self.legs = 4,                         "a function whose result is of the derived class overrides one of the imported base");
      check (legs_of_self (an_Animal) = 4,                    "as C++ finds");

      Horse.destruct_0 (the_Horse);
   end functions_which_override_those_of_an_imported_Class;

   a_class_derived_from_an_imported_class_with_a_pointer_and_an_Array :
   declare
      the_Wider : aliased Wider.Item := Wider.construct;
   begin
      --  'Mixed' is a 'char', a pointer and three 'short's: 24 bytes of which two are unused, where C++ has 'extra'.
      --
      check (Wider.Item'Size / 8 = size_of_wider,             "the size of the imported base is worked out from a pointer and an array");
      check (the_Wider.extra = 'w',                           "and the member which is added is in its tail");

      the_Wider.extra := 'x';
      check (extra_of (the_Wider'unchecked_Access) = 'x',     "C++ reads what Ada writes there");
      check (codes_of (the_Wider'unchecked_Access) = 6,       "which has not lain over the array of the base");
   end a_class_derived_from_an_imported_class_with_a_pointer_and_an_Array;

   functions_which_using_Declarations_name :
   declare
      the_Tally : aliased Tally.Item := Tally.construct;
   begin
      check (Tally.add (the_Tally, 3) = 3,                    "a function of an imported base which a 'using' declaration names is one of the class");
      check (Tally.add (the_Tally, 1, 2) = 6,                 "and so is each of its overloads");
      check (Tally.add (the_Tally, 0.5) = 11,                 "beside one which the class adds");
      check (Tally.total (the_Tally) = 11,                    "and a constant function which a 'using' declaration names");
   end functions_which_using_Declarations_name;

   overrides_of_an_imported_Ring :
   declare
      the_Rider   : aliased Rider  .Item := Rider  .Item (Rider  .construct);
      the_Crate   : aliased Crate  .Item := Crate  .Item (Crate  .construct);
      a_Courier   : aliased Courier.Item := Courier.Item (Courier.construct);
      a_Parcel    : aliased Parcel .Item := Parcel .Item (Parcel .construct);
   begin
      --  'Courier' and 'Parcel' of the imported module name each other, so each has a limited view of the other,
      --  and writes a pointer to it as an access to its class-wide type. 'Rider' and 'Crate' override their
      --  functions, and must write the parameters so too. (Until 2026-11-28 an override of a function of an imported
      --  class chose its own view, which was another, and neither spec of these two classes compiled.)
      --
      check (not Boolean (the_Rider.take (a_Parcel'Access)) and the_Rider.carried = 20,   "a class overrides a function of an imported class which takes a pointer to another of that module");
      check (Boolean (give (the_Crate'unchecked_Access, the_Rider'unchecked_Access)) and the_Rider.trips = 2,   "C++ dispatches to both overrides");
      check (the_Rider.carried = 70,                           "each of which has done its work");

      a_Courier.carried := 4;
      check (the_Rider.share (a_Courier) = 6,                  "and one overrides a function which takes an object of the imported class by value");
      check (a_Courier.share (the_Rider) = 74,                 "which is given an object of the class which is derived from it, too");

      Parcel .destruct_0 (a_Parcel);
      Courier.destruct_0 (a_Courier);
      Crate  .destruct_0 (the_Crate);
      Rider  .destruct_0 (the_Rider);
   end overrides_of_an_imported_Ring;

   overrides_which_every_member_decides :
   declare
      the_Turnstile : aliased Turnstile.Item := Turnstile.Item (Turnstile.construct);
      the_Sentry    : aliased Sentry   .Item := Sentry   .Item (Sentry   .construct);
      a_Gate        : aliased Gate     .Item := Gate     .Item (Gate     .construct);
      a_Guard       : aliased Guard    .Item := Guard    .Item (Guard    .construct);
   begin
      --  'Gate' of the imported module has the whole of the package of 'Guard', for a function which is not virtual and
      --  takes an enumeration of it, so 'admit' takes a 'Guard.Pointer'; 'Guard' has a limited view of 'Gate', and
      --  'check' takes an access to its class-wide type. 'Turnstile' and 'Sentry' override them, and write them so
      --  only where this module knows every member of the two, as their own module did. (Until 2026-11-28 it knew the
      --  member variables and the virtual functions of an imported class, and the spec of one of the two did not
      --  compile, whichever way an override chose.)
      --
      check (not Boolean (the_Turnstile.admit (a_Guard'unchecked_Access)),   "a class overrides a function of an imported class which names the pointer type of another");
      check (the_Turnstile.passes = 10 and a_Guard.checked = 1,     "and has done its work, with that of the function which it called");

      check (not Boolean (a_Gate.admit (the_Sentry'unchecked_Access)),   "and another overrides one which takes an access to the class of the first");
      check (the_Sentry.checked = 100 and a_Gate.passes = 1,        "which a function of the imported module calls");

      check (not Boolean (pass (the_Turnstile'unchecked_Access, the_Sentry'unchecked_Access)),   "C++ dispatches to both");
      check (the_Turnstile.passes = 20 and the_Sentry.checked = 200,                             "each of which has done its work");

      Gate.set_mode (a_Gate, Guard.Strict);
      check (not Boolean (a_Guard.check (a_Gate'Access)) and a_Guard.checked = 2,   "the function which is not virtual, and decides the view, is called too");

      Guard    .destruct_0 (a_Guard);
      Gate     .destruct_0 (a_Gate);
      Sentry   .destruct_0 (the_Sentry);
      Turnstile.destruct_0 (the_Turnstile);
   end overrides_which_every_member_decides;

   constants_of_the_imported_Module :
   declare
      the_Board : aliased Board.Item;
   begin
      --  The arrays of 'Board' are of lengths which a '#define', a constant variable and a literal of an enumeration
      --  of the imported module give. (Until 2026-11-28 a module knew no value of a module which it imports: each
      --  array was of a length which is not known, and the record was not laid out.) The wrapper checks the layout.
      --
      check (BASE_SLOTS = 6 and base_rows = 3,                      "the constants of the imported module");
      check (twice_the_slots = 2 * BASE_SLOTS,                      "are as C has them");

      check (the_Board.slots'Length = 6,                            "an array is of the length which a '#define' of the imported module gives");
      check (the_Board.rows 'Length = 3,                            "and which a constant variable of it gives");
      check (the_Board.cells'Length = 4,                            "and a literal of an enumeration of it");
      check (Board.Item'Size = 8 * size_of_board,                   "so the record is of the size of its structure");

      fill_board (the_Board'unchecked_Access);

      check (the_Board.slots (5) = 6 and the_Board.rows (2) = 30,   "whose members are each where C++ has it");
      check (the_Board.cells (3) = 'z' and the_Board.after = 77,    "to the last");
   end constants_of_the_imported_Module;

   members_which_this_module_Adds :
   declare
      the_Horse : aliased Horse.Item := Horse.construct (Green);
      the_Tag   : aliased Tag  .Item := Tag  .construct (5);
   begin
      --  This module adds members, by '%extend', to 'Animal' and to 'Tag' of the imported one. Their packages are
      --  the other module's, which this run does not write, so each member is a function of this module which takes
      --  the object, and a static constant is a constant of this module. (Until 2026-11-28 none was bound.) A
      --  constructor which is added so is left out, as the warning of this case says.
      --
      check (legs_twice (Animal.Item (the_Horse)) = 8,       "a function which this module adds to a class of the imported one");
      check (more_legs (Animal.Item (the_Horse), 2) = 6,     "and one with a parameter");
      check (kinds = 3,                                      "and a static one, which takes no object");
      check (reach (Animal.Item (the_Horse)) = 40,           "a variable which it adds is read");

      set_reach (Animal.Item (the_Horse), 60);
      check (the_Horse.legs = 6 and reach (Animal.Item (the_Horse)) = 60,   "and set");

      check (next_id (the_Tag) = 6,                          "and a function which it adds to a class with no virtual function");
      check (most_legs = 100,                                "and a static constant which it adds is a constant of this module");
      check (prior_id (the_Tag) = 4,                         "and a function which it adds ahead of the import of the class");

      Tag  .destruct   (the_Tag);
      Horse.destruct_0 (the_Horse);
   end members_which_this_module_Adds;

   a_class_which_the_imported_module_declares :
   declare
      the_Ledger : aliased imports.Ledger.Item := (mark => 'm', balance => 2.5, pages => 4);     -- By its whole name: the imported module has a 'Ledger' too, the name alone.
   begin
      --  'Ledger' is declared by the imported module, which has a pointer to it, and defined by this one: it is a
      --  class of this module, with its record here, whose layout the wrapper of this module checks. (Until
      --  2026-11-29 the layout of such a class was not checked, as its package is among those of the module which
      --  declares it.)
      --
      check (balance_of (the_Ledger) = 6.5,   "a class which the imported module declares, and this one defines, is passed as C++ lays it out");
   end a_class_which_the_imported_module_declares;

   numbers_below_Zero_of_typedefs_of_the_imported_Module :
   begin
      --  Each is written by its position, as the spec does not see the operators of its type, and of the typedef
      --  as this module names it ('imports_base.span_t'Val (-32)'): the spec need not see 'swig', which declares
      --  the type of the first.
      --
      check (int (a_span_back)  = value_of_a_span_back,    "a constant of a typedef of the imported module, of an 'intptr_t' below zero, has its value");
      check (int (a_span_back)  = -32,                     "which is -32");
      check (int (a_notch_down) = value_of_a_notch_down,   "as has one of a typedef of an 'int16_t'");
      check (         int (spans_back (0)) = one_of_spans_back (0)
             and then int (spans_back (1)) = one_of_spans_back (1),
                                                           "and the elements of an array of the first");
      check (int (spanned) = spanned_by_default,           "the defaults of a function, of both typedefs, are what C++ passes");
      check (int (spanned (and_by => 4)) = 0,              "of which one may be given");
   end numbers_below_Zero_of_typedefs_of_the_imported_Module;

   --  A header which is imported with no module name has no binding of its own: its types are bound with this module,
   --  each in full. (Until 2026-12-18 a structure of it had no member, an enumeration no literal and a class no
   --  function: 'Logged' failed its check of layout in the wrapper, and 'Dial' overrode nothing.)
   --
   Types_of_a_File_which_is_imported_with_no_Module_name :
   declare
      use type interfaces.C.long;

      the_Logged : aliased Logged.Item := (mark    => 'm',
                                           reading => (unit => 'u', value => 1_000),
                                           scale   => imports.scale_high,
                                           after   => 9);
      the_Gauge  : aliased Gauge.Item := Gauge.construct;
      the_Dial   : aliased Dial .Item := Dial .construct;
   begin
      check (logged_sum (the_Logged'unchecked_Access) = character'Pos ('m') + character'Pos ('u') + 1_000 + 7 + 9,
                                                           "a structure and an enumeration of a file which is imported with no module name have their members and literals");
      check (         Gauge.shown (the_Gauge'Access)       = 5
             and then shown_by (the_Gauge'unchecked_Access) = 5,
                                                           "a class of such a file has its members and its functions");
      the_Dial.level := 6;
      check (         Dial.shown (the_Dial'Access)         = 60
             and then shown_by (the_Dial'unchecked_Access) = 60,
                                                           "and a class of this module which is derived from it overrides them");
      Dial .destruct_0 (the_Dial);
      Gauge.destruct_0 (the_Gauge);
   end Types_of_a_File_which_is_imported_with_no_Module_name;

   Functions_which_override_an_imported_one_and_are_not_shown :
   declare
      the_Mule   : aliased Mule  .Item := Mule  .construct;
      the_Donkey : aliased Donkey.Item := Donkey.construct;
   begin
      check (         Mule.speed (the_Mule'Access)                 = 5
             and then speed_of   (the_Mule'unchecked_Access)       = 5,
                                                           "a private function which overrides one of an imported class is the one which is called");
      check (         Donkey.speed (the_Donkey'Access)             = 6
             and then speed_of     (the_Donkey'unchecked_Access)   = 6,
                                                           "and so is one which the interface file ignores");
      Mule  .destruct_0 (the_Mule);
      Donkey.destruct_0 (the_Donkey);
   end Functions_which_override_an_imported_one_and_are_not_shown;

   finish;
end Tester;
