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
     nested.Sorter,
     nested.Report,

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
            Sorter.Fault;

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

   finish;
end Tester;
