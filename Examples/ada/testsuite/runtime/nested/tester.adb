with
     nested.Binding,
     nested.Engine,
     nested.Gauge,
     nested.Reading,
     nested.Pump,
     nested.Pump_Gauge,
     nested.Lexeme,
     nested.Holder,
     nested.Gate,
     nested.Castle,
     nested.Dial,
     nested.Gearbox,
     nested.Elm,
     nested.Shift,
     nested.Tank,
     nested.Pedal,
     nested.Clutch,
     nested.Sorter,
     nested.Report,
     nested.Timeline,
     nested.Event,
     nested.Events,
     nested.Watched,
     nested.Kept_to_itself,
     nested.Panel,
     nested.Panel_now_Cell,
     nested.Panel_now_Word,
     nested.Panel_kept,
     nested.Pointers,
     nested.secret,
     nested.Hidden_b_secret,
     nested.Catalogue,
     nested.Above,
     nested.Registry,
     nested.Over,
     nested.Stock,
     nested.Shelf,
     nested.Depot,

     interfaces.C.Strings,

     swig,

     interfaces.C,

     Checks;


procedure Tester
--
--  Declarations which are nested in a class: an enumeration,
--  typedefs, a structure and a class.
--
is
   use nested,
       nested.Binding,
       interfaces.C,
       Checks;

   use type Engine.State,
            Sorter.Fault,
            Timeline.Kind;

   the_Engine : aliased Engine.Item := Engine.construct;
begin
   check (the_Engine.state = Engine.Off,                   "a member whose type is a nested enumeration");
   check (the_Engine.gauge.value = 50,                     "a member whose type is a nested class");

   Engine.start (the_Engine);
   check (Engine.the_mode (the_Engine) = Engine.Idle,         "a function which returns a typedef of the nested enumeration");
   check (as_number (Engine.Idle) = 3,                     "a literal of the nested enumeration with a value of its own");

   Engine.run (the_Engine, 120);
   check (the_Engine.speed = 120,                          "a parameter whose type is a nested typedef");

   declare
      the_Reading : constant Reading.Item := Engine.read (the_Engine);
   begin
      check (the_Reading.speed = 120,                      "a nested structure is returned by value");
      check (the_Reading.state = Engine.Running,           "with its member of the nested enumeration type");
      check (as_number (the_Reading.state) = 4,            "whose literal follows one with a value of its own");
      check (reading_total (the_Reading) = 124,            "and the nested structure is passed by value");
   end;

   --  The class holds the structure which it returns, and the structure holds an enumeration of the class.
   --  (The two packages would need each other, so the enumeration is declared in the top package.)
   --
   check (the_Engine.last.speed = 120,                     "a member which is the nested structure");
   check (the_Engine.last.state = Engine.Running,          "whose member is an enumeration of the class");

   the_Engine.last.state := Engine.Idle;
   check (as_number (the_Engine.last.state) = 3,           "which C++ reads after Ada has set it");

   --  Members whose types are nested and have no name. (The interface file asks for nested classes to be flattened.)
   --
   check (the_Engine.sensor.raw = 77,                      "a member which is a union with no name");
   check (the_Engine.range_of.low = -5 and the_Engine.range_of.high = 5,   "and one which is a structure with no name");

   the_Engine.range_of.high := 10;
   check (Engine.span (the_Engine) = 10 + 5 + 77,          "which C++ reads after Ada has set it");

   declare
      the_Gauge : constant Gauge.Pointer := Engine.get_gauge (the_Engine);
   begin
      check (Gauge.doubled (the_Gauge.all) = 100,          "a function of a nested class, reached by a pointer");
      check (gauge_value (the_Gauge) = 50,                 "a pointer to a nested class is passed to C++");
   end;

   a_nested_class_of_a_name_which_is_taken :
   declare
      the_Pump  : aliased Pump.Item := Pump.construct;
      its_Gauge : aliased Pump_Gauge.Item := Pump.read_gauge (the_Pump);
   begin
      --  'Pump::Gauge' cannot be the package 'Gauge', which is that of 'Engine::Gauge', so it is named after its class too.
      --
      check (its_Gauge.pressure = 2.5,                             "a nested class whose name is taken by another is bound under its own");
      check (the_Pump.gauge.pressure = 2.5,                        "and is the type of a member of the class which holds it");
      check (pressure_of (its_Gauge'unchecked_Access) = 2.5,       "and of a parameter");
   end a_nested_class_of_a_name_which_is_taken;

   private_nested_Types :
   declare
      the_Lexeme : aliased Lexeme.Item := Lexeme.construct;
      the_Holder : aliased Holder.Item := Holder.construct;
   begin
      --  A member whose type is a private enumeration of its class, and an anonymous union one of whose members names a
      --  private structure of the class by its plain name: neither was bound, and each record lost the member.
      --
      check (Lexeme.Item'Size / 8 = size_of_lexeme,                "a class with a member of a private enumeration has the size of its class");
      check (Lexeme.size (the_Lexeme) = 3,                         "and C++ finds the member after it");
      Lexeme.make_number (the_Lexeme);
      check (Lexeme.kind_of (the_Lexeme) = 1,                      "and the member itself");

      check (Holder.Item'Size / 8 = size_of_holder,                "a class with an anonymous union of a private structure has the size of its class");
      check (Holder.policy (the_Holder) = 4,                       "and C++ finds the structure");
      check (Holder.count_of (the_Holder) = 9,                     "and the member after the union");
   end private_nested_Types;

   a_nested_class_which_is_not_public_and_has_a_base :
   declare
      the_Castle : aliased Castle.Item := Castle.construct;
   begin
      --  The core does not work out the base classes of a nested class which is not public, so that such a class had
      --  none: one derived from a class with virtual functions was an empty record, with no pointer to its table.
      --
      check (the_Castle.the_entry_storage'Length = Castle.size_of_portcullis,
                                                                   "a member of a protected nested class which is derived from a virtual one has the storage of its class");
      check (the_Castle.towers = 4,                                "and the member after it is in its place");
      check (Castle.bars (the_Castle'Access) = 7,                  "C++ finds the member of the nested class");
      check (Castle.gate (the_Castle'Access).kind = 2,             "which dispatches as an object of its base class");
      check (Castle.gate (the_Castle'Access).width = 3.0,          "and whose part that is the base is read as one");

      --  A private nested structure which is written on one line had its members in another order than C++ has.
      --
      check (the_Castle.stores.grain_storage = 'g' and the_Castle.stores.water_storage = 1.5,   "the members of a private nested structure on one line are in their order");
      check (the_Castle.stores.salt_storage  = 's' and the_Castle.stores.arrows_storage = 60,   "each where C++ has it");

      Castle.destruct_0 (the_Castle);
   end a_nested_class_which_is_not_public_and_has_a_base;

   a_nested_structure_which_its_class_points_to :
   declare
      the_Sorter : aliased Sorter.Item := Sorter.construct;
      the_Report : aliased Report.Item := (fault => Sorter.Unsorted,   examined => 0);
   begin
      --  'Report' is nested in 'Sorter' and has a member of its enumeration 'Fault', and a function of 'Sorter' takes
      --  a pointer to a report. (Until 2026-11-29 the specs of the two named each other, and neither compiled: the
      --  class was given a limited view of the structure only where it took one by value. Found by 'Set' of RE2.)
      --
      check (swig.bool'Pos (Sorter.examine (the_Sorter, 3, the_Report'Access)) = 1,
                                                                   "a function of a class takes a pointer to a structure which is nested in it");
      check (the_Report.fault = Sorter.None,                       "whose member is of an enumeration of the class");
      check (the_Report.examined = 3,                              "and the member after it is filled too");

      check (swig.bool'Pos (Sorter.examine (the_Sorter, 0, the_Report'Access)) = 0,
                                                                   "and again");
      check (the_Report.fault = Sorter.Empty,                      "with another literal");
   end a_nested_structure_which_its_class_points_to;

   a_conversion_to_a_type_of_the_outermost_Scope :
   declare
      the_Dial : aliased Dial.Item := Dial.construct (Warm);
   begin
      --  'Dial' has 'operator ::Reading () const'. (Until 2026-11-29 the core read it as a function 'Reading' of a type
      --  '::', and the wrapper of the module did not compile. Found by the states of FLAC++.)
      --
      check (Dial.number (the_Dial) = 4,                           "a class with a conversion to a type of the outermost scope is bound, and its wrapper compiles");
      check (Dial.as_reading (the_Dial) = Warm,                    "and the conversion, which the interface names, gives the value");
   end a_conversion_to_a_type_of_the_outermost_Scope;

   types_of_the_outermost_scope_named_as_those_of_a_Class :
   declare
      use type nested.Gear,
               Gearbox.Gear,
               nested.Selector_2;

      the_Gearbox : aliased Gearbox.Item := Gearbox.construct;
      the_Shift   : aliased Shift.Item   := shift_of (1.5, 2.5);
      the_Teeth   : aliased Teeth_2      := [3.0, 4.0];
   begin
      --  'Gearbox' declares 'Ratio', 'Gear', 'Shift', 'Teeth' and 'Selector', and a type of each name is declared after
      --  it, outside any class. (Until 2026-12-05 a type of a class kept its name alone for itself: the second 'Ratio'
      --  and 'Gear' were not bound, and a function which took one took that of the class, an 'int' where C takes a
      --  'double'; the structure 'Shift' took the place of the enumeration; and the second 'Teeth' and 'Selector' were
      --  passed over. Found on 2026-11-29, by the making of a check for FLAC++.)
      --
      check (halved_ratio (7.0) = 3.5,                             "a typedef which is declared outside any class, after one of its name in a class, is its own type");
      check (doubled_ratio (7) = 14 and the_Gearbox.ratio = 3,     "and that of the class is its own");
      check (Gearbox.geared (the_Gearbox, 5) = 15,                 "which a function of the class takes and returns");

      check (gear_number (Crawl) = 4 and crawling = Crawl,         "an enumeration likewise, with its own literals");
      check (gearbox_gear (Gearbox.Top) = 20 and top_gear = Gearbox.Top,
                                                                   "and that of the class has its own");

      check (shift_sum (the_Shift'unchecked_Access) = 4.0,                   "a structure by the name of an enumeration of a class is a structure, which a function returns by value");
      check (gearbox_shift (Gearbox.Automatic) = 2,                "and the enumeration is an enumeration still");

      check (teeth_sum (the_Teeth) = 7.0,                          "a typedef of an array likewise, of two of 'double'");
      check (gearbox_teeth (the_Gearbox.teeth) = 10,               "and that of the class, of four of 'int', is the type of a member of the class");

      check (selected (halver, 9.0) = 4.5,                         "a typedef of a pointer to a function likewise");
      check (Gearbox.selected (the_Gearbox, tripler) = 9,          "and that of the class");
      check (halver /= null,                                       "each of which a function returns");
   end types_of_the_outermost_scope_named_as_those_of_a_Class;

   types_of_a_class_named_as_those_of_the_outermost_Scope :
   declare
      use type Tank.Fuel;

      the_Tank   : aliased Tank.Item := Tank.construct;
      the_Levels : aliased Levels    := [1.5, 2.0];
   begin
      --  The other order: 'Torque', 'Fuel' and 'Levels' are declared outside any class, and then in 'Tank'. (The first
      --  two were bound so already. Until 2026-12-05 a typedef of an array, or of a pointer to a function, of a class
      --  was passed over where a type of its name was known: the member 'levels' was left out, and 'Tank' was a class
      --  whose layout is not known.)
      --
      check (halved_torque (9.0) = 4.5 and tank_torque (9) = 18,   "a typedef of a class which is declared after one of its name is its own type, and so is the other");
      check (the_Tank.torque = 6,                                  "and is the type of a member of the class");
      check (fuel_number (Diesel) = 2 and tank_fuel (Tank.Brimming) = 40,
                                                                   "an enumeration likewise");
      check (the_Tank.fuel = Tank.Brimming,                        "which is the type of a member");
      check (levels_sum (the_Levels) = 3.5,                        "a typedef of an array likewise");
      check (tank_levels (the_Tank.levels) = 6,                    "and that of the class is the type of a member, so that the class is a plain record");
   end types_of_a_class_named_as_those_of_the_outermost_Scope;

   a_class_used_ahead_by_the_name_of_a_type_of_another :
   declare
      the_Clutch : aliased Clutch.Item := (plate => 2.5,   spring => 4.0);
   begin
      --  'Pedal' has an enumeration 'Clutch'; a structure 'Clutch' is then declared, used by a function, and defined
      --  after it. (Until 2026-12-05 the name stood for the enumeration where the function was met, and the structure
      --  then took the enumeration's place.)
      --
      check (clutch_sum (the_Clutch'unchecked_Access) = 6.5,                 "a class which is used ahead of its definition, by the name of an enumeration of another class, is the class");
      check (pedal_clutch (Pedal.Down) = 6,                        "and the enumeration is an enumeration still");
   end a_class_used_ahead_by_the_name_of_a_type_of_another;

   a_ring_of_three :
   declare
      the_Timeline : aliased Timeline.Item := Timeline.construct;
      the_Events   : aliased Events  .Item := Events  .construct;
      the_Start    : aliased Event   .Item := (time => 1,   kind => Timeline.Start);
   begin
      --  'Timeline' takes a pointer to 'Events', a list of its 'Event', which holds and takes 'Event', which has a
      --  member of the enumeration 'Kind' of 'Timeline'. (Until 2026-12-06 a ring was looked for through the classes
      --  which a package needs the whole of, and not through an enumeration which a class declares: each of the three
      --  was given the whole of the next, and none of the specs compiled. Found by the frames of TagLib.)
      --
      Events  .add  (the_Events,   the_Start 'unchecked_Access);
      Timeline.fill (the_Timeline, the_Events'Access);

      check (Events.size (the_Events) = 2,                         "a class fills a list of a structure which is nested in it, of which it has a limited view");
      check (Timeline.stops (the_Timeline, the_Events'Access) = 1, "and reads it");
      check (         Events.the_item (the_Events, 0).kind = Timeline.Start
             and then Events.the_item (the_Events, 1).kind = Timeline.Stop
             and then Events.the_item (the_Events, 1).time = 5,    "whose members are of an enumeration of the class");
   end a_ring_of_three;

   --  A typedef which names a typedef of a class that is not made, as another class has one of its name, is the type
   --  which that stands for. (Until 2026-12-18 it was a structure which is declared and not defined: an address.)
   --
   Typedefs_of_a_typedef_which_another_Class_has_the_Name_of :
   declare
      use type Elm.fibre;

      the_Elm : aliased Elm.Item  := Elm.construct;
      the_Cut : aliased Elm.fibre := Elm.wavy;
   begin
      check (the_Elm.sawn = Elm.crossed and the_Elm.rings = 70,   "a member of a typedef of a typedef which another class has the name of is where C++ has it");
      check (elm_cut_of (Elm.crossed) = 9,                        "a typedef of that typedef, outside the class, is the number which C++ is passed");
      check (elm_rings_of (70) = 71,                              "and so is one of a number, which is constant");
      check (elm_sawn (the_Elm'unchecked_Access) = Elm.crossed,   "and the enumeration is returned");

      elm_turn (the_Cut'unchecked_Access);
      check (the_Cut = Elm.crossed,                               "and a typedef of a pointer to it points to the enumeration");
   end Typedefs_of_a_typedef_which_another_Class_has_the_Name_of;

   Types_of_a_nested_Class_with_no_Name :
   declare
      the_Watched : aliased nested.Watched.Item := nested.Watched.construct;
   begin
      the_Watched.now.state               := nested.BUSY;
      the_Watched.before.state            := nested.ON;
      the_Watched.outer.inner.grades (2)  := 6;
      the_Watched.outer.inner.mark        := nested.GOOD;
      the_Watched.after                   := 11;

      check (nested.Binding.state_now    (the_Watched'unchecked_Access) = 4,    "an enumeration of a nested structure with no name");
      check (nested.Binding.state_before (the_Watched'unchecked_Access) = 7,    "and one of the same name, of another");
      check (nested.Binding.grade_of     (the_Watched'unchecked_Access) = 62,   "and types of one within another");
      check (nested.Binding.after_all    (the_Watched'unchecked_Access) = 11,   "and what follows them, with no room for a static one");
   end Types_of_a_nested_Class_with_no_Name;


   Enumerations_which_are_not_public :
   declare
      the_Kept : aliased nested.Kept_to_itself.Item := nested.Kept_to_itself.construct;
   begin
      check (the_Kept.after = 5 and nested.Kept_to_itself.told (the_Kept) = 391,   "a class with enumerations of no tag which are private");
   end Enumerations_which_are_not_public;



   Classes_with_a_Name_within_one_with_none :
   declare
      the_Panel : aliased nested.Panel.Item := nested.Panel.construct;
      the_Cell  : aliased nested.Panel_now_Cell.Item;
   begin
      the_Cell.level                  := 4;
      the_Panel.now.first.level       := 3;
      the_Panel.now.first.tone        := nested.LIGHT;
      the_Panel.now.first.next        := the_Cell'unchecked_Access;
      the_Panel.now.first.parts.r     := 5.0;
      the_Panel.now.held              := the_Panel.now.rows (1)'unchecked_Access;
      the_Panel.now.rows (1).level    := 20;
      the_Panel.now.word              := (union_Variant => nested.Panel_now_Word.bytes_variant,   bytes => (7, 0, 0, 0));
      the_Panel.now.leaf.veins (2).n  := 8;
      the_Panel.before.one.c          := interfaces.C.nul;
      the_Panel.slots (1)             := (the_in => (a => 1,   b => 2),   c => 3);
      the_Panel.last                  := 9;

      check (nested.Binding.panel_first (the_Panel'unchecked_Access) = 365,   "a structure with a name, which one with no name declares, and its enumeration");
      check (nested.Binding.panel_next  (the_Panel'unchecked_Access) = 24,    "pointers to it, of its own and of the structure");
      check (nested.Binding.panel_rest  (the_Panel'unchecked_Access) = 789,   "a union and a structure which holds an array of another");
      check (nested.Binding.panel_slots (the_Panel'unchecked_Access) = 123,   "and an array of a structure with no name, which holds another");
   end Classes_with_a_Name_within_one_with_none;


   One_which_is_more_than_its_Members :
   declare
      the_Kept : constant nested.Panel_kept.Pointer := nested.Panel_kept.new_Item;
   begin
      check (nested.Panel_kept.told (the_Kept.all) = 43,                      "a class whose nested one has a constructor is made by C++");
      check (nested.Panel_kept.after (the_Kept).all = 5,                      "which reaches what is public of it");
      nested.Panel_kept.delete (the_Kept);
   end One_which_is_more_than_its_Members;


   nested_Classes_of_one_Name_whose_Classes_are_ignored :
   declare
      the_First  : aliased nested.secret         .Item := nested.secret         .construct;
      the_Second : aliased nested.Hidden_b_secret.Item := nested.Hidden_b_secret.construct;
   begin
      check (the_First.a  = 1 and secret_of_a (the_First 'unchecked_Access) = 1,   "a nested class of a class which is ignored is bound");
      check (the_Second.b = 2 and secret_of_b (the_Second'unchecked_Access) = 2,   "and one of its name, of another which is, after the class which holds it");
   end nested_Classes_of_one_Name_whose_Classes_are_ignored;


   Members_of_the_Names_of_Literals :
   --
   --  A member whose name is that of a literal of an enumeration of its class, but for its case: the enumeration is declared
   --  in the top package, and the package of the class has a renaming of each literal, which is a function. (GNAT did not
   --  end on the spec of such a class.)
   --
   declare
      use type nested.Catalogue_Call,
               nested.Registry_Step;

      the_Catalogue :         nested.Catalogue.Item := nested.Catalogue.construct;
      the_Text      :         interfaces.C.Strings.chars_ptr := interfaces.C.Strings.new_String ("a");

      a_Call        : constant nested.Catalogue.Call := nested.Catalogue.IndexOfMethod;
      a_Step        : constant nested.Registry.Step  := nested.Registry.CreateInstance;

      the_Registry  : aliased nested.Registry.Item;
   begin
      check (a_Call = nested.IndexOfMethod and nested.Catalogue.Call'Pos (a_Call) = 1,
                                                                               "a literal is named as one of its class, where a function of the class has its name");
      check (nested.Catalogue.indexOfMethod (the_Catalogue, the_Text) = 104,   "and the function is called by that name");
      check (nested.Catalogue.Call'Pos (nested.Catalogue.InvokeMethod) = 0 and nested.Catalogue.invokeMethod (21) = 42,
                                                                               "so with a static function");
      check (nested.Catalogue.Call'Pos (nested.Catalogue.ReadProperty) = 2 and nested.Catalogue.the_readProperty = 31,
                                                                               "a static variable of such a name is prefixed");

      nested.Catalogue.the_readProperty := 32;
      check (nested.Catalogue.the_readProperty = 32,                           "and is the variable of C++");
      nested.Catalogue.the_readProperty := 31;

      check (    nested.Catalogue.chosen (the_Catalogue, 0) = nested.Catalogue.the_Item
             and nested.Catalogue.chosen (the_Catalogue, 1) = nested.Catalogue.the_Pointer
             and nested.Catalogue.chosen (the_Catalogue, 2) = nested.Catalogue.IndexOfMethod,
                                                                               "a literal of the name of a type of the package of its class is prefixed");
      check (    nested.the_Item = nested.Catalogue.the_Item
             and nested.Catalogue_Call'Pos (nested.the_Pointer) = 4,           "in the package which declares the enumeration too");
      check (nested.Above.metacall (the_Catalogue.superdata, nested.Catalogue.ReadProperty) = 102,
                                                                               "and what the class holds takes one");

      interfaces.C.Strings.free (the_Text);

      check (a_Step = nested.CreateInstance and nested.Registry.Step'Pos (nested.Registry.ResetProperty) = 1,
                                                                               "the literals of a class with virtual functions are named so too");
      check (nested.Registry.createInstance (the_Registry'Access, 4) = 5,      "beside a virtual function of the name of one");
      check (nested.Registry.resetProperty  (the_Registry'Access, 4) = 6,      "and a function which is not virtual");
      check (nested.Over.metacall (the_Registry.superdata, nested.Registry.ResetProperty) = 201,
                                                                               "and what that class holds takes one");
   end Members_of_the_Names_of_Literals;


   Functions_of_the_Names_of_Constants :
   --
   --  A literal of an enumeration whose values the compiler alone knows is a constant, and a function of its name is prefixed.
   --
   declare
      use type nested.Stock_Rank,
               nested.Depot.Grade;

      the_Stock : nested.Stock.Item := nested.Stock.construct;
      the_Depot : nested.Depot.Item := nested.Depot.construct;
   begin
      check (nested.Stock.Reorder = 6 and nested.Stock.Surplus = 7,            "the constants of an enumeration which is declared in the top package are named as those of its class");
      check (nested.Stock.the_reorder (the_Stock, 1) = 11,                     "beside a function of the name of one, which is prefixed");
      check (nested.Shelf.ranked (the_Stock.shelf, nested.Stock.Surplus) = 7,  "and what the class holds takes one");
      check (nested.Stock.the_surplus = 41,                                    "and a static member of the name of one, which is prefixed");

      check (nested.Depot.Scarce = 9 and nested.Depot.Ample = 10,              "the constants of an enumeration of the package of its class");
      check (nested.Depot.the_scarce (the_Depot, 1) = 21,                      "beside a function of the name of one, which is prefixed too");
      check (nested.Depot.graded (the_Depot, nested.Depot.Ample) = 10,         "and a function of the class takes one");
      check (nested.Depot.the_ample = 43,                                      "and a static member of the name of one, which is prefixed too");
   end Functions_of_the_Names_of_Constants;


   finish;
end Tester;
