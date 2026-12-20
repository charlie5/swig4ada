with
     smart_pointers.Binding,
     smart_pointers.Engine,
     smart_pointers.EnginePtr,
     smart_pointers.Amount,
     smart_pointers.Price,
     smart_pointers.PricePtr,
     smart_pointers.Gauge,
     smart_pointers.GaugePtr,
     smart_pointers.Pilot,
     smart_pointers.PilotPtr,
     smart_pointers.CrewmanPtr,
     smart_pointers.WatchedPtr,
     smart_pointers.LoggedPtr,
     smart_pointers.HeldPtr,
     smart_pointers.Crewman,

     swig,

     interfaces.C,

     Checks;


procedure Tester
--
--  A smart pointer: the functions of the class which it points to are reached
--  through it, it shares its object with its copies, and frees it with the last.
--
is
   use smart_pointers,
       smart_pointers.Binding,
       interfaces.C,
       Checks;

begin
   check (engines_alive = 0,                              "there are no engines at the start");

   declare
      First : aliased EnginePtr.Item := EnginePtr.construct (100);
   begin
      check (engines_alive = 1,                           "the pointer has made its engine");
      check (EnginePtr.use_count (First) = 1,             "which it alone uses");

      check (EnginePtr.get_power (First) = 100,           "a function of the engine is called through the pointer");
      EnginePtr.boost (First, 20);
      check (EnginePtr.get_power (First) = 120,           "the engine is changed through the pointer");
      check (EnginePtr.scaled (First, 2) = 240,           "a function with a parameter is called through the pointer");

      check (EnginePtr.dereference (First).power = 120, "the engine itself is reached by the pointer's operator");

      check (power_of (First) = 120,                      "the pointer is passed by value");
      check (EnginePtr.use_count (First) = 1,             "and the copy which C++ made of it is gone");

      declare
         Second : aliased EnginePtr.Item := EnginePtr.construct (First'unchecked_Access);     -- A copy.
      begin
         check (EnginePtr.use_count (First) = 2,          "a copy shares the engine");
         check (engines_alive = 1,                        "there is still one engine");

         EnginePtr.boost (Second, 5);
         check (EnginePtr.get_power (First) = 125,        "a change through the copy is seen through the original");

         EnginePtr.destruct (Second);
      end;

      check (EnginePtr.use_count (First) = 1,             "the copy is destructed");
      check (engines_alive = 1,                           "and the engine remains");

      declare
         Other : aliased EnginePtr.Item := EnginePtr.construct (1);
      begin
         make_engine (300, Other'unchecked_Access);       -- A smart pointer returned by value.

         check (EnginePtr.get_power (Other) = 300,        "a pointer returned by value replaces the object");
         check (engines_alive = 2,                        "the engine it replaced is freed");

         EnginePtr.destruct (Other);
      end;

      EnginePtr.destruct (First);
   end;

   check (engines_alive = 0,                              "the last pointer frees its engine");

   declare
      the_Engine : aliased Engine.Item := Engine.construct (7);
   begin
      check (Engine.scaled (the_Engine, 3) = 21,          "the class is also used with no smart pointer");
      Engine.destruct (the_Engine);
   end;

   operators_through_a_smart_Pointer :
   declare
      use type swig.bool,
               Price.Pointer,
               Amount.Pointer;

      the_Pointer : aliased PricePtr.Item := PricePtr.construct;
      the_Price   : aliased Price.Item    := Price.construct;
      the_Amount  : aliased Amount.Item   := Amount.construct;
      Yes         : constant swig.bool    := swig.bool'Val (1);
   begin
      the_Price.Amount.v := 5;

      check (PricePtr.assign (the_Pointer, the_Price'unchecked_Access) /= null,   "the assignment which the class pointed to declares is reached through the pointer");
      check (PricePtr.value (the_Pointer) = 105,                                  "and is that of the class itself");

      the_Amount.v := 105;
      check (PricePtr.same (the_Pointer, the_Amount'unchecked_Access) = Yes,      "a comparison which it inherits is reached through the pointer");
      check (PricePtr.same (the_Pointer, 105) = Yes,                              "as is an instance of a template of one, whose name begins as that of an assignment does");
      check (PricePtr.same (the_Pointer, 7) /= Yes,                               "which compares");

      check (Amount.assign_int (the_Amount, 9) /= null and then the_Amount.v = 9, "the assignment which is inherited is called on its own class");
   end operators_through_a_smart_Pointer;

   a_variable_which_the_interface_Adds :
   declare
      the_Pointer : aliased GaugePtr.Item := GaugePtr.construct;
   begin
      --  '%extend Gauge { int doubled; }' is read and set by functions which the interface file defines for 'Gauge',
      --  and there are none for 'GaugePtr': the variable is left out of the smart pointer (the warnings of this case
      --  say so), and is read and set through the class. (Until 2026-11-28 nothing said that it was left out.)
      --
      check (GaugePtr.level (the_Pointer) = 3,               "a member of the class is read through the smart pointer");
      check (Gauge.doubled (the_Pointer.held) = 6,           "a variable which the interface file adds is read through the class itself");

      Gauge.set_doubled (the_Pointer.held, 10);
      check (GaugePtr.level (the_Pointer) = 5,               "and set through it");

      GaugePtr.set_level (the_Pointer, 8);
      check (Gauge.doubled (GaugePtr.dereference (the_Pointer).all) = 16,   "and it is reached by the operator of the smart pointer");

      GaugePtr.destruct (the_Pointer);
   end a_variable_which_the_interface_Adds;

   a_smart_Pointer_to_a_Class_with_virtual_Functions :
   declare
      the_Pilot   : aliased Pilot     .Item := Pilot     .Item (Pilot.construct (40));
      the_Pointer : aliased PilotPtr  .Item := PilotPtr  .construct (the_Pilot'unchecked_Access);
      the_Crewman : aliased CrewmanPtr.Item := CrewmanPtr.construct (the_Pilot'unchecked_Access);
      the_Watched : aliased WatchedPtr.Item := WatchedPtr.Item (WatchedPtr.construct (the_Pilot'unchecked_Access));
      the_Logged  : aliased LoggedPtr .Item := LoggedPtr .Item (LoggedPtr .construct (the_Pilot'unchecked_Access));
      the_Held    : aliased HeldPtr   .Item := HeldPtr   .Item (HeldPtr   .construct (the_Pilot'unchecked_Access));
   begin
      --  Until 2026-12-20 the type of 'PilotPtr' was tagged, as each function of 'Pilot' which is not bound was given
      --  a place among its virtual functions, of which it has none; 'rank' of 'CrewmanPtr' was abstract; and the places
      --  of 'WatchedPtr' were two more than C++ has, so that each function which 'LoggedPtr' adds was another.
      --
      check (PilotPtr.Item'Size / 8 = size_of_pilot_ptr,              "a smart pointer to a class with virtual functions has no table");
      check (PilotPtr.marked (the_Pointer) = 7,                       "its own function is called");
      check (PilotPtr.flown  (the_Pointer) = 40,                      "and a virtual one through it");
      check (PilotPtr.rank   (the_Pointer, 3) = 120,                  "as is one which overrides");
      check (PilotPtr.pay    (the_Pointer) = 100,                     "and one which is inherited");
      check (PilotPtr.the_Flown (the_Pointer) = 3,                    "and one whose name is that of another but for the case, under a name of its own");
      check (         Pilot.flown     (the_Pilot'Access) = 40
             and then Pilot.the_Flown (the_Pilot'Access) = 3,         "the class itself has its places, and the same names");

      check (CrewmanPtr.rank (the_Crewman, 2) = 80,                   "a pure function is called through the pointer");

      check (WatchedPtr.watches (the_Watched'Access) = 10,                   "a smart pointer with virtual functions of its own has their places");
      check (WatchedPtr.watched (the_Watched'Access) = 12,                   "that of one after a function which is ignored among them");
      check (WatchedPtr.flown   (the_Watched'Access) = 40,                   "and calls those of its class");

      check (LoggedPtr.watched (the_Logged'Access) = 13,                     "a class which is derived from it overrides one");
      check (LoggedPtr.logged  (the_Logged'Access) = 14,                     "and each which it adds has the place after those of the smart pointer");
      check (LoggedPtr.closed  (the_Logged'Access) = 15,                     "as has the last");

      check (HeldPtr.rank (the_Held'Access, 3) = 120,                        "a smart pointer with a base class has the functions which override in the class it points to");
      check (         HeldPtr.Item'Class (the_Held).held = 16
             and then HeldPtr.Item'Class (the_Held).own  = 17,               "and its own places");
   end a_smart_Pointer_to_a_Class_with_virtual_Functions;

   finish;
end Tester;
