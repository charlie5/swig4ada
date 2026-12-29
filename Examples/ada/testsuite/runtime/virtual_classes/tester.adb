with
     virtual_classes.Plugin,
     virtual_classes.Binding,
     virtual_classes.Shape,
     virtual_classes.Reading,
     virtual_classes.Circle,
     virtual_classes.Circle.Guards,
     virtual_classes.Square,
     virtual_classes.Square.Guards,
     virtual_classes.Grid,
     virtual_classes.Scaler,
     virtual_classes.Tripler,
     virtual_classes.Guarded,
     virtual_classes.Opened,
     virtual_classes.Shown,
     virtual_classes.Worded,
     virtual_classes.Vault,
     virtual_classes.Keeper,
     virtual_classes.Filter,
     virtual_classes.Maker,
     virtual_classes.Token,
     virtual_classes.Ring,
     virtual_classes.Band,
     virtual_classes.Door,
     virtual_classes.House,
     virtual_classes.Chest,
     virtual_classes.Street,
     virtual_classes.Staged,
     virtual_classes.Upstaged,
     virtual_classes.Drawn,
     virtual_classes.Returned,
     virtual_classes.Slotted,
     virtual_classes.Racked,
     virtual_classes.Measured,
     virtual_classes.Lined,
     virtual_classes.Sealed,
     virtual_classes.Fronted,
     virtual_classes.Crated_int,
     virtual_classes.Dial,
     virtual_classes.Knob,
     virtual_classes.Spoken,
     virtual_classes.Voiced,
     virtual_classes.Totalled,
     virtual_classes.Summed,
     virtual_classes.Termed,
     virtual_classes.Reserved,
     virtual_classes.Destination,
     virtual_classes.Unmoved,
     virtual_classes.Weighed_int,
     virtual_classes.Sketch,
     virtual_classes.Waged,
     virtual_classes.Salaried,
     virtual_classes.Met,
     virtual_classes.Rounded,
     virtual_classes.Wrecked,
     virtual_classes.Salvaged,
     virtual_classes.Flagged,
     virtual_classes.Reflagged,
     virtual_classes.Glance,
     virtual_classes.Gaze,
     virtual_classes.Loud,
     virtual_classes.Heavy,
     virtual_classes.Flame,
     virtual_classes.Lantern,
     virtual_classes.Shaded,
     virtual_classes.Dimmed,
     virtual_classes.Hooded,
     virtual_classes.Capped,
     virtual_classes.Relit,
     virtual_classes.Rekindled,
     virtual_classes.Stoked,
     virtual_classes.Smoky,
     virtual_classes.Unnamed_one,
     Wages,
     Flags,
     Tunings,
     Lamps,
     virtual_classes.Drawing,
     virtual_classes.Inked,
     virtual_classes.Penned,
     virtual_classes.Latched,
     virtual_classes.Bolted,
     virtual_classes.Hinged,
     virtual_classes.Gauged,
     virtual_classes.Metered,
     virtual_classes.Finished,
     virtual_classes.Stemmed,
     virtual_classes.Twined,
     virtual_classes.Ended,
     virtual_classes.Closed,
     virtual_classes.Sounded,
     virtual_classes.Plumbed,
     virtual_classes.Fathomed,
     virtual_classes.Scribed,
     virtual_classes.Etched,
     virtual_classes.Tuned,
     virtual_classes.Tempered,
     virtual_classes.Hollowed,
     virtual_classes.Brimmed,
     virtual_classes.Posted,
     virtual_classes.Sorted,
     virtual_classes.Carried,
     virtual_classes.Retuned,
     virtual_classes.Girded,
     virtual_classes.Belted,
     virtual_classes.Probed,
     virtual_classes.Masked,
     virtual_classes.Unmasked,
     virtual_classes.Spanned,
     virtual_classes.Anchored,
     virtual_classes.Berthed,
     virtual_classes.Berthed.Guards,
     virtual_classes.Docked,
     virtual_classes.Towed,
     virtual_classes.Hulled,
     virtual_classes.Caulked,
     virtual_classes.Braced,
     virtual_classes.Heeled,
     virtual_classes.Riddled,
     virtual_classes.Meshed,
     virtual_classes.Woven,
     virtual_classes.Felted,
     virtual_classes.Spun,
     virtual_classes.Sprout,
     virtual_classes.Planted,
     virtual_classes.Stalked,
     virtual_classes.Bloomed,

     swig.Pointers,

     Triangles,
     Hexagons,
     Readings,
     Sieves,
     Seals,
     Phrases,
     Gauges,
     Screens,

     interfaces.C,

     Checks;


procedure Tester
--
--  Classes with virtual functions: an Ada object is dispatched to by C++, a C++ object is
--  dispatched to by Ada, a class derived in Ada overrides a C++ function, and every object
--  which is made is destructed.
--
is
   use virtual_classes,
       virtual_classes.Binding,
       interfaces.C,
       Checks;

begin
   check (shape_count = 0,   "there are no shapes at the start");

   objects_made_by_Ada :
   declare
      the_Circle : aliased Circle.Item := Circle.construct (2.0);
      the_Square : aliased Square.Item := Square.construct (5.0);

      circle_Guard : Circle.Guards.Guard (the_Circle'Access) with Unreferenced;
      square_Guard : Square.Guards.Guard (the_Square'Access) with Unreferenced;

      the_Shapes : constant array (1 .. 2) of access Shape.Item'Class := [the_Circle'unchecked_Access,
                                                                          the_Square'unchecked_Access];
   begin
      check (shape_count = 2,                  "C++ has constructed two shapes");
      check (Circle.radius (the_Circle'Access) = 2.0,   "the constructor of a derived class sets its member");
      check (the_Circle.x = 0.0,               "the constructor of the base class sets its member");

      Shape.move (the_Square, 3.0, 4.0);
      check (the_Square.x = 3.0 and the_Square.y = 4.0,   "a function of the base class changes a derived object");

      check (the_Shapes (1).area  = 12.0,      "Ada dispatches to the area of a circle");
      check (the_Shapes (2).area  = 25.0,      "Ada dispatches to the area of a square");
      check (the_Shapes (1).sides = 0,         "Ada dispatches to a function which the circle inherits");
      check (the_Shapes (2).sides = 4,         "Ada dispatches to a function which the square overrides");

      check (area_of  (the_Circle'unchecked_Access) = 12.0,   "C++ dispatches to the area of an object made by Ada");
      check (sides_of (the_Square'unchecked_Access) = 4,      "C++ dispatches to an overriding function of an object made by Ada");
   end objects_made_by_Ada;

   check (shape_count = 0,   "the guards have destructed both shapes");

   an_object_made_by_Cpp :
   declare
      the_Shape : constant Shape.Pointer := new_square (3.0);
   begin
      check (shape_count = 1,                  "C++ has made a shape");
      check (the_Shape.area  = 9.0,            "Ada dispatches to an object made by C++");
      check (the_Shape.sides = 4,              "Ada dispatches to its overriding function");

      dispose (the_Shape);
      check (shape_count = 0,                  "C++ has deleted the shape");
   end an_object_made_by_Cpp;

   an_object_which_Ada_deletes :
   declare
      the_Shape : constant Shape.Pointer := new_square (3.0);
   begin
      check (shape_count = 1,                  "C++ has made another shape");

      Shape.delete (the_Shape);                -- Through the class which it is known by, as 'delete' of C++.
      check (shape_count = 0,                  "which 'delete' of the package of its base class destructs and frees");
   end an_object_which_Ada_deletes;

   a_class_derived_in_Ada :
   declare
      the_Triangle : aliased Triangles.Item := (Square.construct (1.0) with Base   => 4.0,     -- The parent part is made by its C++ constructor.
                                                                           Height => 3.0);
   begin

      check (shape_count = 1,                                   "the C++ constructor of the parent has run");
      check (area_of  (the_Triangle'unchecked_Access) = 6.0,    "C++ dispatches to a function overridden in Ada");
      check (sides_of (the_Triangle'unchecked_Access) = 3,      "C++ dispatches to a second function overridden in Ada");

      Square.destruct_0 (Square.Item (the_Triangle));
      check (shape_count = 0,                                   "the shape is destructed");
   end a_class_derived_in_Ada;

   members_of_a_derived_class :
   declare
      use swig.Pointers,
          swig.Pointers.c_int_Pointers;     -- For its pointer arithmetic.

      the_Grid : aliased Grid.Item := Grid.construct;
      Values   : aliased swig.int_Array := [1, 2, 3];
   begin
      --  The members which a derived class adds are read and written through functions, as C++ lays the
      --  first of them in the unused tail of the base class, where Ada cannot place a component.
      --
      check (Grid.kind  (the_Grid'Access) = 'g',             "a member which fits in the tail of the base class");
      check (Grid.scale (the_Grid'Access) = 1.5,             "a member which follows it");
      check (Grid.visible (the_Grid'Access) = 1,             "a bit field of one bit");
      check (Grid.depth   (the_Grid'Access) = 9,             "a bit field of four bits");
      check (Grid.hidden  (the_Grid'Access) = 77,            "a protected member");

      Grid.set_kind  (the_Grid, 'k');
      Grid.set_depth (the_Grid, 5);
      check (Grid.get_kind  (the_Grid'Access) = 'k',         "C++ sees a member which Ada wrote");
      check (Grid.get_depth (the_Grid'Access) = 5,           "C++ sees a bit field which Ada wrote");
      check (Grid.visible   (the_Grid'Access) = 1,           "the bit field beside it is unchanged");

      check (Grid.cells (the_Grid'Access).all = 10,          "the first element of an array member");
      check (int_Pointer'(Grid.cells (the_Grid'Access) + 2).all = 30,   "its last element");

      Grid.set_cells (the_Grid, Values (Values'First)'unchecked_Access);
      check (Grid.cell_sum (the_Grid'Access) = 6,            "C++ sees an array member which Ada wrote");

      Shape.destruct_0 (Shape.Item (the_Grid));
   end members_of_a_derived_class;

   a_class_derived_from_an_abstract_class :
   declare
      the_Hexagon : aliased Hexagons.Item;     -- Its abstract parent is constructed by C++.
   begin
      the_Hexagon.Side := 2.0;

      check (shape_count = 1,                                 "the constructor of the abstract parent has run");
      check (the_Hexagon.x = 0.0 and the_Hexagon.y = 0.0,     "and has set the members of the parent");

      Shape.move (the_Hexagon, 1.0, 2.0);
      check (the_Hexagon.x = 1.0 and the_Hexagon.y = 2.0,     "a function of the abstract parent is called");

      check (area_of  (the_Hexagon'unchecked_Access) = 10.0,  "C++ dispatches to the function which was pure virtual");
      check (sides_of (the_Hexagon'unchecked_Access) = 6,     "C++ dispatches to a second function overridden in Ada");

      Shape.destruct_0 (Shape.Item (the_Hexagon));
      check (shape_count = 0,                                 "the shape is destructed");
   end a_class_derived_from_an_abstract_class;

   virtual_functions_with_a_default_Argument :
   declare
      the_Tripler : aliased Tripler.Item   := Tripler.Item (Tripler.construct);
      as_Scaler   : constant Scaler.Pointer := the_Tripler'unchecked_Access;
   begin
      --  Each such function is one virtual function, and those which follow it are in their own places.
      --
      check (as_Scaler.scaled (5, 2) = 11,                "a virtual function with a default argument dispatches, with all its arguments");
      check (Scaler.scaled (as_Scaler, 5) = 11,           "and with the default one left out");
      check (as_Scaler.after = 70,                        "the virtual function which follows it dispatches to its own function");
      check (as_Scaler.offset (4) = 104,                  "a pure virtual function with a default argument");
      check (Scaler.offset (as_Scaler) = 101,             "and with the argument left out");
      check (as_Scaler.last = 90,                         "the last virtual function of the class is in its place");

      check (call_scaled (as_Scaler) = 11,                "C++ calls the first");
      check (call_after  (as_Scaler) = 70,                "the one which follows it");
      check (call_offset (as_Scaler) = 101,               "the pure one");
      check (call_last   (as_Scaler) = 90,                "and the last");
   end virtual_functions_with_a_default_Argument;

   virtual_functions_which_are_not_bound :
   declare
      as_Guarded : constant Guarded.Pointer := new_opened;
      an_Opened  : aliased  Opened.Item     := Opened.Item (Opened.construct);
   begin
      --  'Guarded::hidden' is ignored and the destructor of 'Guarded' is protected. Each keeps its place,
      --  so the functions about them dispatch to their own.
      --
      check (as_Guarded.first = 10,                       "the virtual function before one which is ignored dispatches");
      check (as_Guarded.third = 30,                       "and so does the one after it");
      check (call_first (as_Guarded) = 10,                "as C++ finds");
      check (call_third (as_Guarded) = 30,                "of each");

      check (an_Opened.first = 10 and an_Opened.third = 30,   "an object which Ada makes has them in their places too");
      check (an_Opened.fourth = 40,                       "a function which the derived class adds follows the destructor's places");
      check (call_fourth (an_Opened'unchecked_Access) = 40,   "as C++ finds");

      drop_opened (as_Guarded);
      Opened.destruct_0 (an_Opened);
   end virtual_functions_which_are_not_bound;

   a_class_whose_base_class_is_ignored :
   declare
      the_Shown : aliased Shown.Item := Shown.Item (Shown.construct);
   begin
      --  'Hidden' is ignored, and is bound for its shape alone: 'Shown' has its storage and its virtual functions.
      --
      check (the_Shown.mine = 7,                          "its own member is where C++ has it, after those of its base");

      the_Shown.set_mine (8);
      check (mine_of (the_Shown'unchecked_Access) = 8,    "and C++ reads what Ada sets there");
      check (secret_of (the_Shown'unchecked_Access) = 41, "and C++ finds the member of the base in an object which Ada made");

      check (the_Shown.first  = 1,                        "a virtual function of the ignored base is called");
      check (the_Shown.second = 20,                       "one which the class overrides dispatches to its own");
      check (the_Shown.third  = 30,                       "and one which it adds follows those of its base");
      check (call_second (the_Shown'unchecked_Access) = 20,   "as C++ finds");
      check (call_third  (the_Shown'unchecked_Access) = 30,   "of each");

      Shown.destruct_0 (the_Shown);
   end a_class_whose_base_class_is_ignored;

   a_virtual_function_which_is_overloaded_in_a_derived_Class :
   declare
      the_Longer : constant Worded.Pointer := new_longer;
      a_Worded   : aliased  Worded.Item    := Worded.Item (Worded.construct);
   begin
      --  'Worded' adds 'label (double)' to the 'label (int)' of its base, which it names by 'using'. The new
      --  function is no override: it has a place of its own, and 'tail' the place after it.
      --
      check (the_Longer.label (int'(1))    =   21,        "the virtual function of the base dispatches");
      check (the_Longer.label (double'(1.5)) = 2000,      "its overload in the derived class dispatches to its own place");
      check (the_Longer.tail               =   50,        "and the function which follows the overload to its own");

      check (a_Worded.label (int'(1))      =   11,        "an object which Ada makes has the function of its base");
      check (a_Worded.label (double'(1.5)) = 1000,        "the overload");
      check (a_Worded.tail                 =    5,        "and the function after it");
      check (call_label (a_Worded'unchecked_Access) = 1000,   "as C++ finds");
      check (call_tail  (a_Worded'unchecked_Access) =    5,   "of each");

      drop_worded (the_Longer);
      Worded.destruct_0 (a_Worded);
   end a_virtual_function_which_is_overloaded_in_a_derived_Class;

   private_virtual_Functions :
   declare
      the_Keeper : aliased  Keeper.Item   := Keeper.Item (Keeper.construct);
      as_Vault   : constant Vault.Pointer := the_Keeper'unchecked_Access;
      a_Vault    : aliased  Vault.Item    := Vault.Item (Vault.construct);
      Five       : aliased  Count         := 5;
   begin
      --  'Vault::hidden' is private and virtual: it is not bound, and has its place between 'shown' and 'last'.
      --  'Keeper' overrides it and 'shown' privately, which adds nothing to its type: the functions of 'Vault'
      --  have the places, and a call of one dispatches.
      --
      check (a_Vault.shown = 10 and a_Vault.last = 30,    "the virtual functions about a private one are in their places");
      check (a_Vault.through_hidden = 20,                 "and the private one is reached by C++");

      check (as_Vault.shown = 1000,                       "a function which a derived class overrides privately is dispatched to");
      check (as_Vault.through_hidden = 2000,              "as is a private one which it overrides privately");
      check (as_Vault.last = 300,                         "the function after the private one dispatches to its own override");
      check (the_Keeper.more = 400,                       "and one which the derived class adds follows them all");
      check (call_last (as_Vault) = 300,                  "as C++ finds");
      check (call_more (the_Keeper'unchecked_Access) = 400,   "of each");

      --  'Vault::open' takes a 'const Count&' and 'Keeper::open' a 'const int&', which is the same type.
      --
      check (a_Vault.open (Five'unchecked_Access) = 6,    "a function with a parameter which is named by a typedef");
      check (as_Vault.open (Five'unchecked_Access) = 105, "is overridden by one which names the type itself");
      check (call_open (as_Vault) = 105,                  "as C++ finds");

      Keeper.destruct_0 (the_Keeper);
      Vault.destruct_0 (a_Vault);
   end private_virtual_Functions;

   an_abstract_class_with_an_inherited_pure_virtual_Function :
   declare
      the_Sieve : aliased Sieves.Item;     -- Its abstract parent is constructed by C++.
   begin
      --  'Filter' has 'refine' of its own and 'produce' of 'Source'. Its constructor is that of a concrete class
      --  of the wrapper, which must define both.
      --
      check (call_produce (the_Sieve'unchecked_Access) = 77,   "C++ dispatches to the pure virtual function of the base's base, overridden in Ada");
      check (call_refine  (the_Sieve'unchecked_Access) = 88,   "and to that of the base");

      Filter.destruct_0 (Filter.Item (the_Sieve));
   end an_abstract_class_with_an_inherited_pure_virtual_Function;

   virtual_functions_which_are_called_through_the_Wrapper :
   declare
      the_Doubler : constant Maker.Pointer := new_doubler;
      a_Maker     : aliased  Maker.Item    := Maker.Item (Maker.construct);
      the_Token   : aliased  Token.Item    := Token.construct (0);
   begin
      --  'make' returns a 'Token', which C++ constructs, and 'total' takes a 'Couple' by value. A call of either
      --  through the vtable would give C++ its arguments in the wrong places, so each is a function of the
      --  class-wide type whose function of the wrapper makes the virtual call.
      --
      Maker.make (a_Maker, 3, the_Token'unchecked_Access);
      check (the_Token.id = 3,                            "a virtual function which returns a class that C++ constructs gives its result");

      Maker.make (the_Doubler.all, 3, the_Token'unchecked_Access);
      check (the_Token.id = 6,                            "and reaches the function of the derived class");

      check (Maker.total (a_Maker'Access, (a => 1, b => 2)) = 3,   "a virtual function which takes a plain structure by value is given it");
      check (Maker.total (the_Doubler, (a => 1, b => 2)) = 6,      "and reaches the function of the derived class");

      check (a_Maker.after = 7,                           "the virtual function after them is in its own place");
      check (the_Doubler.after = 70,                      "and dispatches");

      Token.destruct (the_Token);
      Maker.destruct_0 (a_Maker);
      drop_maker (the_Doubler);
   end virtual_functions_which_are_called_through_the_Wrapper;

   an_object_of_the_class_itself_by_Value :
   declare
      the_Ring  : aliased Ring.Item  := Ring.construct;
      the_Third : aliased Ring.Item  := Ring.construct (the_Ring, 2);     -- A constructor which takes an object of its class.
      the_Band  : aliased Band.Item  := Band.construct;
      the_Seal  : aliased Seals.Item := (Ring.construct with null record);

      procedure ask (the_Object : access Ring.Item'Class;   Joined, Last : in int;   Name : in String)
      is
      begin
         check (the_Object.first = 1,                     Name & ": the virtual function after those which take the class by value is in its place");
         check (the_Object.joined (the_Third) = Joined,   Name & ": one which takes the class by value dispatches, and is given an object");
         check (the_Object.last = Last,                   Name & ": and the one after it is in its place");
         check (the_Object.plus (the_Third) = the_Object.n + 3,
                                                          Name & ": a function which is not virtual takes an object of its class");
      end ask;

   begin
      check (the_Third.n = 3,                             "a constructor takes an object of its own class by value");
      check (Ring.size_of (the_Third) = 3,                "as does a function of the class which has no object");
      check (Ring.size_of (the_Band)  = 1,                "which is given an object of a derived class as C++ is");

      ask (the_Ring'unchecked_Access,  Joined => 103,  Last => 9,    Name => "a ring");
      ask (the_Band'unchecked_Access,  Joined => 203,  Last => 99,   Name => "a band");
      ask (the_Seal'unchecked_Access,  Joined => 303,  Last => 999,  Name => "a seal of Ada");

      check (ring_first  (the_Seal'unchecked_Access) = 1,                              "C++ calls the function of the class through the vtable of an Ada type");
      check (ring_joined (the_Seal'unchecked_Access, the_Third'unchecked_Access) = 303, "and its override which takes the class by value");
      check (ring_last   (the_Seal'unchecked_Access) = 999,                            "and the override after it");
      check (ring_joined (the_Band'unchecked_Access, the_Ring'unchecked_Access)  = 201, "as it does that of a derived class of C++");

      Ring.destruct_0 (the_Ring);
      Ring.destruct_0 (the_Third);
      Ring.destruct_0 (Ring.Item (the_Band));
      Ring.destruct_0 (Ring.Item (the_Seal));
   end an_object_of_the_class_itself_by_Value;

   a_member_whose_class_is_larger_in_Ada :
   declare
      the_House : aliased House.Item := House.construct;
      the_Chest : aliased Chest.Item := Chest.construct;
   begin
      --  'Door' is derived from 'Hinge', which has virtual functions, and its member lies in the tail of that base: the
      --  Ada record of 'Door' is larger than the class, so a member of it is bytes of the size of the class. (Until
      --  2026-11-27 it was of the Ada type, and 'rooms' was eight bytes beyond its place, which nothing said.)
      --
      check (int (House.Item'Object_Size / 8) = size_of_house,           "a class with a member of a derived virtual class has the size of C++");
      check (int (the_House.front_storage'Length) = size_of_door,        "the storage of that member is of the size of its class");
      check (the_House.letter = 'h' and the_House.rooms = 4,             "and the members about it are where C++ has them");
      check (House.front (the_House).bars = 7,                           "the member is reached by a function, and its own members through it");
      check (House.front (the_House).kind = 2,                           "and it dispatches as an object of its class");

      the_House.rooms := 40;
      Door.set_bars (House.front (the_House).all, 70);
      check (house_rooms (the_House'unchecked_Access) = 40,              "C++ reads what Ada wrote after it");
      check (house_bars  (the_House'unchecked_Access) = 70,              "and what Ada wrote within it");

      --  A member which is storage alone is bytes, which GNAT does not align as C++ aligns the class: after a member
      --  of one byte it was at the next byte, and the member after it four bytes ahead of its place.
      --
      check (int (Chest.Item'Object_Size / 8) = size_of_chest,           "a class with a member which is storage alone, after one of a byte, has the size of C++");
      check (the_Chest.label = 'c' and the_Chest.coins = 7,              "and the members about it are where C++ has them");

      the_Chest.coins := 70;
      check (chest_coins  (the_Chest'unchecked_Access) = 70,             "where C++ reads what Ada wrote");
      check (chest_weight (the_Chest'unchecked_Access) = 1.5,            "and the member which is storage is as C++ made it");
      check (Chest.held (the_Chest'unchecked_Access).weight = 1.5,       "which a function reaches, by a pointer to it");

      Chest.held (the_Chest'unchecked_Access).weight := 2.5;

      check (chest_weight (the_Chest'unchecked_Access) = 2.5,            "through which Ada writes into it");

      House.destruct (the_House);
      Chest.destruct (the_Chest);
   end a_member_whose_class_is_larger_in_Ada;

   a_type_extension_of_the_size_of_its_Class :
   declare
      the_Street : aliased Street.Item := Street.construct;

      the_Doors  : Door.Item_Array (0 .. 2);     -- Those which C++ has, one after another.
      pragma Import (Ada, the_Doors);
      for the_Doors'Address use three_doors.all'Address;
   begin
      --  The record of a class which is derived from one with virtual functions reserves the bytes which the class
      --  has beyond its parent, and no more. (Until 2026-11-27 it had a component for each member, after the whole
      --  of its parent, and 'Door' was of 24 bytes where its class is of 16: the second of several was read eight
      --  bytes beyond its place.)
      --
      check (int (Door.Item'Object_Size / 8) = size_of_door,             "the record of a class whose member lies in the tail of its base has the size of the class");
      check (int (Door.Item_Array'Component_Size / 8) = size_of_door,    "and an array of them has the stride of C++");
      check (the_Doors (0).bars = 20,                                    "the first of several which C++ has is read");
      check (the_Doors (1).bars = 21 and the_Doors (2).bars = 22,        "and so are those after it, each in its place");
      check (the_Doors (2).kind = 2,                                     "each of which dispatches");

      check (int (Street.Item'Object_Size / 8) = size_of_street,         "a class with an array of them as a member has the size of C++");
      check (the_Street.number = 5,                                      "and the member after the array is where C++ has it");
      check (the_Street.doors (1).bars = 11 and the_Street.doors (2).bars = 12,   "the elements of that array are read, each in its place");

      Door.set_bars (the_Street.doors (2), 120);
      the_Street.number := 50;
      check (street_bars (the_Street'unchecked_Access, 2) = 120,         "C++ reads what Ada wrote to one of them");
      check (street_number (the_Street'unchecked_Access) = 50,           "and what Ada wrote after them");

      Street.destruct (the_Street);
   end a_type_extension_of_the_size_of_its_Class;

   classes_which_are_not_deleted :
   declare
      the_Staged   : aliased Staged  .Item := Staged  .construct;
      the_Upstaged : aliased Upstaged.Item := Upstaged.construct;
      the_Drawn    : aliased Drawn   .Item := Drawn   .Item (Drawn   .construct);
      the_Returned : aliased Returned.Item := Returned.Item (Returned.construct);
   begin
      --  'delete' of an object names the 'operator delete' which its class finds: its own, or that of a base. Where
      --  that is not public the wrapper has no 'delete' of the class. (Until 2026-11-28 the class alone was asked, so
      --  the wrapper deleted an 'Upstaged', which has from its base an operator that is never defined, and this
      --  program was not linked; neither that wrapper nor that of 'Drawn' compiled where access is not opened.)
      --
      check (staged_count = 4,                                           "classes whose 'operator delete' is not public are constructed");
      check (the_Staged.marks = 1,                                       "one which declares it so");
      check (the_Upstaged.more = 2,                                      "one which has it from its base");
      check (Drawn.taken (the_Drawn'Access) = 4,                         "one whose base has it protected");
      check (kind_of (the_Drawn'unchecked_Access) = 2,                   "which dispatches");
      check (kind_of (the_Returned'unchecked_Access) = 3,                "and one which makes it public again");

      Staged.destruct (the_Staged);
      check (staged_count = 3,                                           "an object of the first is destructed where it is");

      Upstaged.destruct (the_Upstaged);
      check (staged_count = 2,                                           "and so is one of the class which is derived from it");

      Drawn   .destruct_0 (the_Drawn);
      Returned.destruct_0 (the_Returned);
      check (staged_count = 0,                                           "as are those of the classes with virtual functions");
   end classes_which_are_not_deleted;

   classes_with_an_Allocator_of_their_own :
   begin
      --  The destructor of each of these classes is defined in its class, so the wrapper makes the function which
      --  destructs an object and frees it, and which a call that does not dispatch reaches. It frees as C++ does, by
      --  the 'operator delete' which the class has. (Until 2026-11-28 it called the global one whatever the class
      --  declares: each object here was then freed by another allocator than made it, which the address sanitizer
      --  reports, and the class was never given it back.)
      --
      check (arena_given = 0,                                            "no class has given out an object at the start");

      declare
         the_Slotted : constant Slotted.Pointer := new_slotted;
      begin
         check (arena_given = 1 and the_Slotted.kind = 1,                "C++ makes an object by the 'operator new' of its class");

         Slotted.destruct (Slotted.Item (the_Slotted.all));              -- A call which does not dispatch.
         check (arena_given = 0,                                         "which Ada destructs by a call that does not dispatch, and its class frees it");
      end;

      declare
         the_Slotted : constant Slotted.Pointer := new_racked;           -- Of a class which is derived from it.
      begin
         check (arena_given = 1 and the_Slotted.kind = 2,                "C++ makes one of a class which is derived from it");

         Slotted.destruct (the_Slotted.all);                             -- A call which dispatches, to the destructor of C++.
         check (arena_given = 0,                                         "which a call that dispatches destructs, and its class frees it");
      end;

      declare
         the_Racked : constant Racked.Pointer := a_new_racked;
      begin
         Racked.destruct (Racked.Item (the_Racked.all));
         check (arena_given = 0,                                         "a class which has the operator from its base class frees by it");
      end;

      declare
         the_Measured : constant Measured.Pointer := new_measured;
      begin
         Measured.destruct (Measured.Item (the_Measured.all));
         check (arena_given = 0,                                         "an operator which takes the size of the object is called");
         check (arena_sized = size_of_measured,                          "and is told the size of the class");
      end;

      declare
         the_Lined : constant Lined.Pointer := new_lined;
      begin
         Lined.destruct (Lined.Item (the_Lined.all));
         check (arena_given = 0 and arena_lined = alignment_of_lined,    "one which takes the alignment of the class, and no other, is told it");
      end;

      declare
         the_Sealed : constant Sealed.Pointer := Sealed.make;
      begin
         Sealed.destruct (Sealed.Item (the_Sealed.all));
         check (arena_given = 0,                                         "one which is protected is called, as the destructor of C++ calls it");
      end;

      declare
         the_Fronted : constant Fronted.Pointer := new_fronted;
      begin
         Fronted.destruct (Fronted.Item (the_Fronted.all));
         check (arena_given = 0,                                         "that of a base class which the interface does not show is found by the compiler");
      end;

      declare
         the_Crated : constant Crated_int.Pointer := new_crated;
      begin
         Crated_int.destruct (Crated_int.Item (the_Crated.all));
         check (arena_given = 0,                                         "and an instance of a template frees by its own");
      end;
   end classes_with_an_Allocator_of_their_own;

   an_override_of_a_function_which_is_Prefixed :
   declare
      the_Dial : aliased Dial.Item := Dial.Item (Dial.construct);
      the_Knob : aliased Knob.Item := Knob.Item (Knob.construct);
   begin
      --  'Dial::mode ()' is 'the_mode', as 'Dial' has an enumeration 'Mode'. 'Knob' has none, and overrides it under
      --  that name. (Until 2026-11-28 the function which 'Knob::mode ()' overrides was sought by its Ada name, was
      --  not found, and 'Knob' was left without it, with a warning that the function of 'Dial' is not bound.)
      --
      check (the_Dial.the_mode = 2,                          "a virtual function which is prefixed, as its class has a type of its name");
      check (the_Knob.the_mode = 20,                         "is overridden in a derived class under the name which it has in the base");
      check (mode_of (the_Knob'unchecked_Access) = 20,       "as C++ calls it");
      check (Dial.Item'Class (the_Knob).the_mode = 20,       "and a call through the class of the base dispatches to it");
      check (the_Knob.first = 1 and the_Knob.last = 3,       "the functions about it keep their places");
      check (last_of (the_Knob'unchecked_Access) = 3,        "in C++ too");
      check (the_Knob.extra = 40,                            "and one which the derived class adds follows them");

      Knob.destruct_0 (the_Knob);
      Dial.destruct_0 (the_Dial);
   end an_override_of_a_function_which_is_Prefixed;

   operators_which_have_no_Name :     -- 'virtual operator int () const;', which the interface file does not rename.
   declare
      the_Spoken   : aliased Spoken     .Item := Spoken     .construct;
      the_Voiced   : aliased Voiced     .Item := Voiced     .construct;
      the_Summed   : aliased Summed     .Item := Summed     .construct;     -- Which is no abstract type, as C++ constructs its class.
      the_Termed   : aliased Termed     .Item := Termed     .construct;
      the_Reserved : aliased Reserved   .Item := Reserved   .construct;
      the_Unmoved  : aliased Unmoved    .Item := Unmoved    .construct;
      the_Weighed  : aliased Weighed_int.Item := Weighed_int.construct;
      the_Phrase   : aliased Phrases    .Item := (Spoken.construct with null record);
      the_Sum      : aliased Phrases    .Sum  := (Summed.construct with null record);
   begin
      check (         Spoken.Item'Class (the_Spoken).first = 1
             and then Spoken.Item'Class (the_Spoken).last  = 3,   "the virtual functions about a conversion which has no name dispatch, each in its place");
      check (last_of_spoken (the_Spoken'unchecked_Access) = 3,    "as C++ finds");
      check (converted (the_Spoken'unchecked_Access) = 7,         "and the conversion is in its own");

      check (Voiced.Item'Class (the_Voiced).more = 4,             "a function which a derived class adds follows the place of the conversion");
      check (Voiced.Item'Class (the_Voiced).last = 3,             "and those of the base keep theirs");
      check (         more_of_voiced (the_Voiced'unchecked_Access) = 4
             and then last_of_spoken (the_Voiced'unchecked_Access) = 3,
                                                             "as C++ finds of each");

      check (         Summed.Item'Class (the_Summed).first = 1
             and then Summed.Item'Class (the_Summed).last  = 3,   "the functions about three operators, one of them pure, dispatch in a class which defines it");
      check (Summed.Item'Class (the_Summed).extra = 5,            "one which that class adds follows them");
      check (         extra_of_summed  (the_Summed'unchecked_Access) = 5
             and then last_of_totalled (the_Summed'unchecked_Access) = 3,
                                                             "as C++ finds");
      check (summed_with (the_Summed'unchecked_Access, 10) = 27,  "and C++ calls the operator which the class overrides, through its place");

      check (         Termed.Item'Class (the_Termed).after = 6
             and then after_of_termed (the_Termed'unchecked_Access) = 6,
                                                             "a class whose operator has a name, where that of its base has none, has no place more for it");
      check (summed_with (the_Termed'unchecked_Access, 10) = 37,  "and its operator is in the place of its base");

      check (         Reserved.Item'Class (the_Reserved).last = 3
             and then last_of_reserved (the_Reserved'unchecked_Access) = 3,
                                                             "an assignment, a protected and a private operator each hold a place");
      check (         Unmoved.Item'Class (the_Unmoved).last = 3
             and then last_of_unmoved (the_Unmoved'unchecked_Access) = 3,
                                                             "an operator which is not virtual holds none");
      check (         Weighed_int.Item'Class (the_Weighed).first = 7
             and then Weighed_int.Item'Class (the_Weighed).last  = 10,
                                                             "an operator of an instance of a template holds one");

      check (last_of_spoken (the_Phrase'unchecked_Access) = 33,   "C++ calls an override of Ada of the function after the conversion");
      check (converted (the_Phrase'unchecked_Access) = 7,         "and the conversion of C++ still, for the object of Ada");
      check (extra_of_summed (the_Sum'unchecked_Access) = 55,     "an override of Ada of a function which follows the operators of a base");
      check (last_of_totalled (the_Sum'unchecked_Access) = 3,     "beside the function of C++ before it");

      Summed     .destruct_0 (Summed.Item (the_Sum));
      Spoken     .destruct_0 (Spoken.Item (the_Phrase));
      Weighed_int.destruct_0 (the_Weighed);
      Unmoved    .destruct_0 (the_Unmoved);
      Reserved   .destruct_0 (the_Reserved);
      Termed     .destruct_0 (the_Termed);
      Summed     .destruct_0 (the_Summed);
      Voiced     .destruct_0 (the_Voiced);
      Spoken     .destruct_0 (the_Spoken);
   end operators_which_have_no_Name;

   a_pure_Function_which_is_ignored :     -- '%ignore Sketch::outline;', which 'Drawing' defines.
   declare
      the_Drawing : aliased Drawing.Item := Drawing.construct;     -- Which is no abstract type.
   begin
      check (         Drawing.Item'Class (the_Drawing).sides   = 4
             and then Drawing.Item'Class (the_Drawing).corners = 44,
                                                             "a class which defines a pure function that is ignored is declared in Ada, and its functions dispatch");
      check (         outline_of (the_Drawing'unchecked_Access) = 12
             and then sides_of   (the_Drawing'unchecked_Access) = 4
             and then corners_of (the_Drawing'unchecked_Access) = 44,
                                                             "as C++ finds, with the function which is ignored in its place");
      Drawing.destruct_0 (the_Drawing);
   end a_pure_Function_which_is_ignored;

   two_pure_Functions_which_differ_by_Case :     -- 'sc' and 'SC', neither of which can be bound, which 'Penned' defines.
   declare
      the_Penned : aliased Penned.Item := Penned.construct;     -- Which is no abstract type.
   begin
      check (         Penned.Item'Class (the_Penned).first = 1
             and then Penned.Item'Class (the_Penned).last  = 3
             and then Penned.Item'Class (the_Penned).extra = 5,   "a class which defines two pure functions that differ by case alone is declared in Ada, and its functions dispatch");
      check (         last_of_inked   (the_Penned'unchecked_Access) = 3
             and then extra_of_penned (the_Penned'unchecked_Access) = 5,
                                                             "as C++ finds");

      stroke_twice (the_Penned'unchecked_Access);
      check (the_Penned.strokes = 11,                             "and C++ calls each of the two in its place, for the object of Ada");

      Penned.destruct_0 (the_Penned);
   end two_pure_Functions_which_differ_by_Case;

   overrides_which_are_not_handed_on :     -- An operator with no name, or a function which is ignored, which overrides one of a base.
   declare
      the_Latched : aliased Latched.Item := Latched.construct;
      the_Bolted  : aliased Bolted .Item := Bolted .construct;
      the_Hinged  : aliased Hinged .Item := Hinged .construct;
   begin
      check (         Latched.Item'Class (the_Latched).more = 4
             and then Latched.Item'Class (the_Latched).last = 3,  "a protected operator which overrides a protected one of the parent has the place of that one");
      check (         more_of_latched (the_Latched'unchecked_Access)    = 4
             and then times_of        (the_Latched'unchecked_Access, 5) = 10,
                                                             "as C++ finds, which calls the operator through that place");

      check (         Bolted.Item'Class (the_Bolted).more = 4
             and then Bolted.Item'Class (the_Bolted).last = 3,    "so has a public operator, and a function which is ignored, where the one of the parent is protected");
      check (         more_of_bolted (the_Bolted'unchecked_Access)    = 4
             and then times_of       (the_Bolted'unchecked_Access, 5) = 15
             and then turn_of        (the_Bolted'unchecked_Access, 5) = 20,
                                                             "as C++ finds of each");

      check (         Hinged.Item'Class (the_Hinged).more  = 4
             and then Hinged.Item'Class (the_Hinged).first = 1
             and then Hinged.Item'Class (the_Hinged).last  = 3,   "one which overrides a function of the second base has a place of its own, ahead of the function after it");
      check (         more_of_hinged (the_Hinged'unchecked_Access) = 4
             and then flank_of   (Hinged.as_Sided (the_Hinged'Access))     = 8
             and then taken_from (Hinged.as_Sided (the_Hinged'Access), 30) = 50,
                                                             "as C++ finds, which calls each through the second base");

      Hinged .destruct_0 (the_Hinged);
      Bolted .destruct_0 (the_Bolted);
      Latched.destruct_0 (the_Latched);
   end overrides_which_are_not_handed_on;

   pure_Functions_which_are_bound_and_defined_by_ignored_ones :     -- '%ignore Metered::reading;', which 'Gauged' declares pure.
   declare
      the_Metered  : aliased Metered .Item := Metered .construct;     -- Which is no abstract type.
      the_Finished : aliased Finished.Item := Finished.construct;     -- Nor is one whose parent leaves the functions undefined.
      the_Plain    : aliased Gauges.Plain  := (Metered.construct with null record);
      the_Own      : aliased Gauges.Own    := (Metered.construct with null record);
   begin
      check (         Metered.reading (the_Metered'Access)           = 2
             and then Metered.ranged  (the_Metered'Access, 2.0, 3)   = 6.0,
                                                             "a class which defines pure functions by ignored ones is declared in Ada, and each is called by its name");
      check (         Gauged.Item'Class (the_Metered).reading        = 2
             and then Gauged.Item'Class (the_Metered).ranged (2.0, 3) = 6.0,
                                                             "and through the class of its base, which dispatches");
      check (         reading_of (the_Metered'unchecked_Access) = 2
             and then ranged_of  (the_Metered'unchecked_Access) = 6.0,
                                                             "as C++ calls each");
      check (         Metered.Item'Class (the_Metered).steady = 1
             and then Metered.Item'Class (the_Metered).ticks  = 3
             and then ticks_of (the_Metered'unchecked_Access) = 3,
                                                             "the functions about them keep their places");

      check (         Finished.reading (the_Finished'Access)         = 7
             and then Finished.ranged  (the_Finished'Access, 2.0, 3) = 5.0
             and then Gauged.Item'Class (the_Finished).reading       = 7
             and then reading_of (the_Finished'unchecked_Access)     = 7
             and then ranged_of  (the_Finished'unchecked_Access)     = 5.0,
                                                             "so it is in a class whose parent leaves them undefined");
      check (         Finished.Item'Class (the_Finished).half = 6
             and then Finished.Item'Class (the_Finished).done = 8
             and then done_of (the_Finished'unchecked_Access) = 8,
                                                             "whose own functions keep their places");

      check (         Gauges.reading (the_Plain'Access)       = 2
             and then Gauged.Item'Class (the_Plain).reading   = 2
             and then reading_of (the_Plain'unchecked_Access) = 2,
                                                             "a type of Ada which overrides nothing has the definition of C++");
      check (         reading_of (the_Own'unchecked_Access)   = 22
             and then ticks_of   (the_Own'unchecked_Access)   = 33
             and then ranged_of  (the_Own'unchecked_Access)   = 6.0,
                                                             "and C++ calls the overrides of one which overrides, beside the definition which it leaves");
      check (Metered.reading (Metered.Item (the_Own)'Access) = 22,    "the function of its parent makes the virtual call, and so reaches the override");

      Metered .destruct_0 (Metered.Item (the_Own));
      Metered .destruct_0 (Metered.Item (the_Plain));
      Finished.destruct_0 (the_Finished);
      Metered .destruct_0 (the_Metered);
   end pure_Functions_which_are_bound_and_defined_by_ignored_ones;

   a_pure_Function_which_the_second_Base_defines :     -- 'Twined : Budded, Grafted', whose virtual base declares 'sap' pure.
   declare
      the_Twined : aliased Twined.Item := Twined.construct;     -- Which is no abstract type, though its parent is one.
   begin
      check (         Twined.sap (the_Twined'Access)         = 5
             and then Stemmed.Item'Class (the_Twined).sap    = 5
             and then sap_of (the_Twined'unchecked_Access)   = 5,
                                                             "a class which has the definition of a pure function from its second base is declared in Ada, and has the function");
      check (         Twined.Item'Class (the_Twined).stem    = 1
             and then Twined.Item'Class (the_Twined).bud     = 3
             and then Twined.Item'Class (the_Twined).twine   = 4
             and then twine_of (the_Twined'unchecked_Access) = 4,
                                                             "and its other functions keep their places");

      Twined.destruct_0 (the_Twined);
   end a_pure_Function_which_the_second_Base_defines;

   a_pure_Destructor_whose_Definition_is_ignored :     -- '%ignore Closed::~Closed;', where 'Ended' declares its destructor pure.
   declare
      the_Closed : aliased Closed.Item := Closed.construct;     -- Which is no abstract type.
      Before     : constant int        := closings (0);
   begin
      check (         Closed.Item'Class (the_Closed).first       = 1
             and then Closed.Item'Class (the_Closed).more        = 4
             and then more_of_closed (the_Closed'unchecked_Access) = 4,
                                                             "a class whose destructor is ignored, where that of its base is pure, is declared in Ada, and its functions dispatch");

      Ended.destruct_0 (Ended.Item'Class (the_Closed));
      check (Before = 0 and then closings (0) = 1,                "and its destructor is reached through the place which is held");
   end a_pure_Destructor_whose_Definition_is_ignored;

   Classes_which_define_a_pure_Function_that_a_place_Holder_stands_for :     -- Each base is an abstract type, which the compiler is asked of.
   declare
      the_Plumbed  : aliased Plumbed .Item := Plumbed .construct;     -- 'Sounded' has two 'fathoms', one 'const', the other pure.
      the_Fathomed : aliased Fathomed.Item := Fathomed.construct;     -- Below 'Charted', which is abstract still.
      the_Etched   : aliased Etched  .Item := Etched  .construct;     -- 'Scribed' has a private pure function.
      the_Tempered : aliased Tempered.Item := Tempered.construct;     -- 'Tuned' has 'pitch', and 'Pitch', which is pure.
   begin
      check (         fathoms_of (the_Plumbed'unchecked_Access)   = 2
             and then Sounded.Item'Class (the_Plumbed).cord       = 3
             and then Plumbed.Item'Class (the_Plumbed).lead       = 4
             and then lead_of (the_Plumbed'unchecked_Access)      = 4,
                                                             "a class which defines a pure overload that Ada cannot tell from another is declared in Ada, and dispatches");
      check (         fathoms_of (the_Fathomed'unchecked_Access)  = 6
             and then Sounded .Item'Class (the_Fathomed).cord     = 3
             and then Fathomed.Item'Class (the_Fathomed).chart    = 5,
                                                             "and so is one below a class which leaves it undefined");
      check (         Scribed.scribe (the_Etched'Access)          = 7
             and then scribe_of (the_Etched'unchecked_Access)     = 7
             and then Scribed.Item'Class (the_Etched).margin      = 3
             and then Etched .Item'Class (the_Etched).burr        = 4,
                                                             "a class which defines a private pure function is declared in Ada, and dispatches");
      check (         upper_pitch_of (the_Tempered'unchecked_Access) = 2
             and then Tuned   .Item'Class (the_Tempered).pitch       = 1
             and then Tempered.Item'Class (the_Tempered).temper      = 3,
                                                             "a class which defines a pure function that differs from another by its case alone is declared in Ada, and dispatches");
   end Classes_which_define_a_pure_Function_that_a_place_Holder_stands_for;

   a_Class_which_the_Interface_says_to_be_no_abstract_one :     -- '%feature ("notabstract") Brimmed;', whose 'fill' is not shown.
   declare
      the_Brimmed : aliased Brimmed.Item := Brimmed.construct;
   begin
      check (         Brimmed.fill (the_Brimmed'Access)           = 9
             and then Hollowed.Item'Class (the_Brimmed).fill      = 9
             and then fill_of (the_Brimmed'unchecked_Access)      = 9,
                                                             "a class which the interface file says to be no abstract one is declared in Ada, and has the pure function of its base");
      check (         Brimmed.Item'Class (the_Brimmed).rim        = 1
             and then Brimmed.Item'Class (the_Brimmed).brim       = 2,
                                                             "and its other functions keep their places");
   end a_Class_which_the_Interface_says_to_be_no_abstract_one;

   Classes_which_define_a_pure_Function_that_has_a_default_Argument :     -- 'virtual int post (int piece, unsigned grade = 3) = 0;'
   declare
      the_Sorted  : aliased Sorted .Item := Sorted .construct;     -- Which is 'final', and no abstract type.
      the_Carried : aliased Carried.Item := Carried.construct;     -- Whose base is an instance of a template.
   begin
      check (         Sorted.post (the_Sorted'Access, 4, 5)       = 9
             and then Posted.post (the_Sorted'Access, 4)          = 7
             and then post_of (the_Sorted'unchecked_Access)       = 7,
                                                             "a class which defines a pure function that is declared with a default argument is declared in Ada, and has the function");
      check (         Posted.Item'Class (the_Sorted).tray         = 1
             and then Sorted.Item'Class (the_Sorted).bin          = 2,
                                                             "and its other functions keep their places");
      check (         Carried.relay (the_Carried'Access, 4, 3)    = 12
             and then relay_of (the_Carried'unchecked_Access)     = 8,
                                                             "and so is one whose base is an instance of a template");
   end Classes_which_define_a_pure_Function_that_has_a_default_Argument;

   Functions_which_differ_by_Case_from_a_Primitive_that_their_Class_inherits :     -- Each is prefixed, and both are called by their names.
   declare
      the_Tempered  : aliased Tempered .Item := Tempered .construct;     -- 'Pitch', beside the 'pitch' of 'Tuned'.
      the_Retuned   : aliased Retuned  .Item := Retuned  .construct;     -- Which defines both.
      the_Belted    : aliased Belted   .Item := Belted   .construct;     -- 'Girth ()', which is not virtual, and 'GIRTH ()', with no object.
   begin
      check (         Tempered.the_Pitch (the_Tempered'Access)          = 2
             and then Tempered.pitch     (the_Tempered'Access)          = 1
             and then lower_pitch_of (the_Tempered'unchecked_Access)    = 1,
                                                             "a function which differs by its case alone from a primitive which its class inherits is prefixed, and each is called by its name");
      check (         Retuned.the_Pitch (the_Retuned'Access)            = 4
             and then Tempered.the_Pitch (Tempered.Item'Class (the_Retuned)'Access) = 4
             and then upper_pitch_of (the_Retuned'unchecked_Access)     = 4,
                                                             "that of a class below it is prefixed too, and the function of the class above makes the virtual call");
      check (         Retuned.pitch (the_Retuned'Access)                = 5
             and then Tuned.Item'Class (the_Retuned).pitch              = 5
             and then lower_pitch_of (the_Retuned'unchecked_Access)     = 5,
                                                             "and the class overrides the primitive, by its name");
      check (         Belted.the_Girth (the_Belted'Access)              = 2
             and then Belted.girth     (the_Belted'Access)              = 1
             and then Belted.GIRTH                                      = 3
             and then girth_of (the_Belted'unchecked_Access)            = 1,
                                                             "a function which is not virtual, of the name of a primitive, is prefixed, and one with no object keeps its name");
   end Functions_which_differ_by_Case_from_a_Primitive_that_their_Class_inherits;

   Functions_which_hide_a_Primitive_that_their_Class_inherits :     -- Each is prefixed, and both are called by their names.
   declare
      the_Masked   : aliased Masked  .Item := Masked  .construct;     -- 'probe () const', beside the 'probe' of 'Probed'.
      the_Unmasked : aliased Unmasked.Item := Unmasked.construct;     -- Which overrides the virtual one, past it.
      the_Spanned  : aliased Spanned .Item := Spanned .construct;     -- To which the interface file adds 'reach'.
   begin
      check (         Masked.the_probe (the_Masked'Access)              = 2
             and then Masked.probe     (the_Masked'Access)              = 1
             and then probe_of (the_Masked'unchecked_Access)            = 1,
                                                             "a function which hides a primitive which its class inherits is prefixed, and each is called by its name");
      check (         Unmasked.probe (the_Unmasked'Access)              = 3
             and then Probed.Item'Class (the_Unmasked).probe            = 3
             and then probe_of (the_Unmasked'unchecked_Access)          = 3,
                                                             "a class below it overrides the primitive, past the function which hides it");
      check (         Masked.the_probe (Masked.Item'Class (the_Unmasked)'Access) = 2,
                                                             "and the function which hides it is called for an object of that class");
      check (         Spanned.the_reach (the_Spanned'Access)            = 24
             and then Spanned.reach     (the_Spanned'Access)            = 10
             and then reach_of (the_Spanned'unchecked_Access)           = 10,
                                                             "and so is one which the interface file adds to a class");
   end Functions_which_hide_a_Primitive_that_their_Class_inherits;

   Destructors_below_one_which_is_not_handed_on :     -- Each overrides the places which its type inherits, and is called by its name.
   declare
      function Ended (Times : in int) return Boolean     -- Each of the three destructors of a 'Berthed' has run so many times.
      is (         cast_off (2, 0) = Times
          and then cast_off (1, 0) = Times
          and then cast_off (0, 0) = Times);
   begin
      declare
         the_Berthed : aliased Berthed.Item := Berthed.construct;     -- 'Moored', between, has '~Moored ()' protected.
      begin
         check (         Anchored.Item'Class (the_Berthed).anchor = 1
                and then Berthed .Item'Class (the_Berthed).moor   = 2
                and then Berthed .Item'Class (the_Berthed).berth  = 3,
                                                             "the functions of a class below one whose destructor is not public keep their places");
         Berthed.destruct_0 (the_Berthed);
         check (Ended (1),                                   "its destructor is called by its name, and ends each of its classes");
      end;

      declare
         the_Berthed : aliased Berthed.Item := Berthed.construct;
      begin
         Anchored.destruct_0 (Anchored.Item'Class (the_Berthed));
         check (Ended (2),                                   "and is dispatched to through the class of its base");
      end;

      declare
         the_Berthed : aliased Berthed.Item := Berthed.construct;
         the_Guard   : Berthed.Guards.Guard (the_Berthed'Access) with Unreferenced;
      begin
         null;
      end;

      check (Ended (3),                                      "the class has a guard, which destructs its object");

      Berthed.delete (new_berthed);
      scuttle (Anchored.Pointer (new_berthed));
      check (Ended (5),                                      "one which C++ made is deleted, by Ada and by C++ through its base");

      declare
         the_Docked : aliased Docked.Item := Docked.construct;     -- Whose destructor is the compiler's.
      begin
         check (Docked.Item'Class (the_Docked).dock = 4,     "a class further below has its functions in their places");
         Docked.destruct_0 (the_Docked);
         check (Ended (6),                                   "and its destructor is called by its name too");
      end;

      declare
         the_Towed : aliased Towed.Item := Towed.construct;     -- 'Lashed', between, has its destructor ignored.
      begin
         check (         Towed.Item'Class (the_Towed).lash = 5
                and then Towed.Item'Class (the_Towed).tow  = 6,
                                                             "the functions of a class below one whose destructor is ignored keep their places");
         Towed.destruct_0 (the_Towed);
         check (         cast_off (4, 0) = 1
                and then cast_off (3, 0) = 1
                and then cast_off (0, 0) = 7,
                                                             "and its destructor is called by its name, and ends each of its classes");
      end;
   end Destructors_below_one_which_is_not_handed_on;

   Destructors_which_are_virtual_by_another_Base_than_the_Parent :     -- Each has two places of its own, handed on or not.
   declare
      the_Hulled  : aliased Hulled .Item := Hulled .construct;     -- 'Decked', between, has '~Decked ()' protected.
      the_Caulked : aliased Caulked.Item := Caulked.construct;     -- 'Planked' has its destructor ignored, ahead of 'plank'.
      the_Braced  : aliased Braced .Item := Braced .construct;     -- 'Ribbed' declares none, and is given none.
      the_Heeled  : aliased Heeled .Item := Heeled .construct;     -- 'Stowed' has its own by a virtual base, and no parent.
   begin
      check (         Hulled.Item'Class (the_Hulled).keel = 1
             and then Hulled.Item'Class (the_Hulled).deck = 3
             and then Hulled.Item'Class (the_Hulled).hull = 4,
                                                             "a destructor which is virtual by a second base, and is not public, has its places: the functions of a class below are in theirs");
      Hulled.destruct_0 (the_Hulled);
      check (sunk (0) = 1,                                   "and the destructor of that class overrides them");

      check (         Caulked.Item'Class (the_Caulked).keel  = 1
             and then Caulked.Item'Class (the_Caulked).plank = 5
             and then Caulked.Item'Class (the_Caulked).caulk = 6,
                                                             "one which is ignored has its places where it is declared, ahead of a function of its class");
      Caulked.destruct_0 (the_Caulked);
      check (sunk (0) = 2,                                   "and is overridden so");

      check (         Braced.Item'Class (the_Braced).keel  = 1
             and then Braced.Item'Class (the_Braced).rib   = 7
             and then Braced.Item'Class (the_Braced).brace = 8,
                                                             "a class which declares no destructor, and is given none, has the places of the compiler's after its functions");
      Braced.destruct_0 (the_Braced);
      check (sunk (0) = 3,                                   "and they are overridden so");

      check (         Heeled.Item'Class (the_Heeled).stow = 9
             and then Heeled.Item'Class (the_Heeled).heel = 10,
                                                             "one which is virtual by a virtual base has its places in a class whose type has no parent");
      Heeled.destruct_0 (the_Heeled);
      check (sunk (0) = 4,                                   "and is overridden so");
   end Destructors_which_are_virtual_by_another_Base_than_the_Parent;

   Functions_which_override_one_of_an_ignored_Base :     -- Each is a primitive, declared virtual or not.
   declare
      the_Riddled : aliased Riddled.Item := Riddled.construct;     -- 'int sift ();', where the ignored 'Screened' has 'virtual int sift ();'.
      the_Meshed  : aliased Meshed .Item := Meshed .construct;     -- Which overrides it in turn.
      the_Screen  : aliased Screens.Item := (Riddled.construct with null record);     -- A type of Ada, which overrides it too.
      the_Woven   : aliased Woven  .Item := Woven  .construct;     -- 'weft' overrides that of its second base, which is ignored.
      the_Felted  : aliased Felted .Item := Felted .construct;
      the_Spun    : aliased Spun   .Item := Spun   .construct;     -- Two ignored classes above it, of which the nearer overrides too.
   begin
      check (         Riddled.sift (the_Riddled'Access)                 = 4
             and then Riddled.Item'Class (the_Riddled).sift             = 4
             and then sift_of (the_Riddled'unchecked_Access)            = 4,
                                                             "a function which overrides one of an ignored base, and is not declared virtual, is a primitive, and is called by its name");
      check (         Meshed.sift (the_Meshed'Access)                   = 8
             and then Riddled.Item'Class (the_Meshed).sift              = 8
             and then sift_of (the_Meshed'unchecked_Access)             = 8
             and then Riddled.sift (Riddled.Item (the_Meshed)'Access)   = 4,
                                                             "a call of it for an object of a class below is dispatched, and one of the function as such is not");
      check (         Meshed.Item'Class (the_Meshed).strain             = 5
             and then Meshed.Item'Class (the_Meshed).mesh               = 7
             and then Meshed.Item'Class (the_Meshed).weave              = 9,
                                                             "one which is declared virtual, and which Ada cannot tell from another, has no place of its own: the functions after it are in theirs");
      check (         sift_of (the_Screen'unchecked_Access)             = 100
             and then Riddled.Item'Class (the_Screen).sift              = 100
             and then Riddled.Item'Class (the_Screen).mesh              = 7,
                                                             "a type of Ada overrides the function, and C++ dispatches to it");
      check (         Woven.weft (the_Woven'Access)                     = 3
             and then Felted.Item'Class (the_Felted).warp               = 1
             and then Woven .Item'Class (the_Felted).weft               = 5
             and then Felted.Item'Class (the_Felted).cloth              = 4
             and then Felted.Item'Class (the_Felted).felt               = 6,
                                                             "one which overrides a function of an ignored second base has a place of its own, which a class below overrides");
      check (         Spun.card (the_Spun'Access)                       = 4
             and then Spun.Item'Class (the_Spun).card                   = 4
             and then Spun.Item'Class (the_Spun).comb                   = 5
             and then Spun.Item'Class (the_Spun).spin                   = 6,
                                                             "and so it is below two ignored classes, of which the nearer overrides the function of the other");
   end Functions_which_override_one_of_an_ignored_Base;

   Classes_below_a_virtual_Base :     -- Which the class of an object makes itself, whatever the classes between do.
   declare
      the_Sprout  : aliased Sprout .Item := Sprout .construct;     -- 'Sprout () : Seeded (3)', where 'Seeded' takes an argument.
      the_Planted : aliased Planted.Item := Planted.construct;     -- 'Planted () : Seeded (5)', below 'Sprout'.
      the_Stalked : aliased Stalked.Item := Stalked.construct;     -- 'Stalked () : Bulbed (4)', where 'Bulbed' has a default argument.
      the_Bloomed : aliased Bloomed.Item := Bloomed.construct;     -- Which declares no constructor, below 'Stalked'.
   begin
      --  A class below one whose virtual base cannot be made with no argument has no default constructor, though
      --  its own base has one: 'Shoot', 'Twig', 'Potted' and 'Forked' of the header have no 'construct'. (Until
      --  2026-12-18 each was given one, which the wrapper could not call: the case did not compile.) One which
      --  names the virtual base in a constructor of its own is made as that says, and one whose virtual base can be
      --  made with no argument is made, and makes that base itself.
      --
      check (         sprout_grown (the_Sprout'unchecked_Access)   = 3
             and then Sprout.as_Seeded (the_Sprout'Access).grown   = 3,
                                                             "a class makes its virtual base with the argument which its constructor names");
      check (         planted_grown (the_Planted'unchecked_Access) = 52
             and then Planted.Item'Class (the_Planted).grown       = 52,
                                                             "a class below it, which names the virtual base in its own constructor, makes it with that argument");
      check (         stalked_depth (the_Stalked'unchecked_Access) = 4
             and then bloomed_depth (the_Bloomed'unchecked_Access) = 76
             and then Bloomed.Item'Class (the_Bloomed).depth       = 76,
                                                             "a class below one whose virtual base is made with no argument has its constructor, and makes that base itself");
   end Classes_below_a_virtual_Base;

   A_Copy_of_an_abstract_Parent :
   declare
      the_First : aliased Readings.Item := (Reading.construct (5) with Factor => 3);
      the_Copy  : aliased Readings.Item := (Reading.construct (Reading.Item (the_First)'unchecked_Access) with Factor => 4);
   begin
      --  'Reading (const Reading&) = default;', which the class declares protected. (Until 2026-12-18 it was left
      --  out, with a warning that the class holds what cannot be copied, which it does not: a type of Ada could
      --  not copy its parent.)
      --
      check (         the_First.level = 5
             and then scaled_of (the_First'unchecked_Access) = 15,
                                                             "the abstract parent of a type of Ada is made by a constructor which takes an argument");
      check (the_Copy.level = 5,                             "and by the copy constructor which its class declares protected and leaves to C++");

      the_First.level := 6;
      check (         scaled_of (the_Copy'unchecked_Access)  = 20
             and then scaled_of (the_First'unchecked_Access) = 18,
                                                             "the copy is an object of its own, to whose function of Ada C++ dispatches");

      Reading.destruct_0 (Reading.Item (the_First));
      Reading.destruct_0 (Reading.Item (the_Copy));
   end A_Copy_of_an_abstract_Parent;

   Functions_which_Ada_would_take_for_an_Override :     -- Of a function which C++ has beside them, in a base class.
   declare
      the_Waged    : aliased Waged   .Item := Waged   .construct;
      the_Salaried : aliased Salaried.Item := Salaried.construct;
      the_Met      : aliased Met     .Item := Met     .construct;
      the_Rounded  : aliased Rounded .Item := Rounded .construct;
      the_Wrecked  : aliased Wrecked .Item := Wrecked .construct;
      the_Salvaged : aliased Salvaged.Item := Salvaged.construct;
      the_Wages    : aliased Wages   .Item := (Waged.construct with null record);
   begin
      check (         Waged.Item'Class (the_Waged).the_Pay                                  = 10
             and then Waged.Item'Class (the_Waged).pay                                      = 1,
                                                             "a virtual function whose name is that of an inherited one but for its case has a place of its own");
      check (         Waged.Item'Class (the_Waged).the_rate                                 = 20
             and then Waged.Item'Class (the_Waged).rate                                     = 2,
                                                             "so has one which is not constant, where the inherited one is");
      check (         Waged.Item'Class (the_Waged).the_cost (5.0)                           = 95
             and then Waged.Item'Class (the_Waged).cost (1.0)                               = 7,
                                                             "and one whose parameter is of a type which is the same type of Ada");
      check (         Waged.Item'Class (the_Waged).owed (interfaces.C.char16_t'Val (5))     = 35
             and then Waged.Item'Class (the_Waged).owed (interfaces.C.wchar_t'Val (1))      = 3,
                                                             "one whose parameter is of a type which Ada tells from the other has a place of its own by its own name");
      check (Waged.Item'Class (the_Waged).wage                                              = 40,
                                                             "and the function after them is called at its own place");
      check (         Salaried.Item'Class (the_Salaried).the_Pay                                  = 11
             and then Salaried.Item'Class (the_Salaried).pay                                      = 1
             and then Salaried.Item'Class (the_Salaried).the_rate                                 = 21
             and then Salaried.Item'Class (the_Salaried).rate                                     = 2
             and then Salaried.Item'Class (the_Salaried).owed (interfaces.C.wchar_t'Val (1))      = 5
             and then Salaried.Item'Class (the_Salaried).owed (interfaces.C.char16_t'Val (5))     = 35
             and then Salaried.Item'Class (the_Salaried).the_cost (5.0)                           = 195
             and then Salaried.Item'Class (the_Salaried).cost (1.0)                               = 7
             and then Salaried.Item'Class (the_Salaried).wage                                     = 40
             and then Salaried.Item'Class (the_Salaried).salary                                   = 50,
                                                             "a class below overrides each of them, and no other");
      check (         Met.Item'Class (the_Met).the_Pay              = 5
             and then Met.Item'Class (the_Met).pay                  = 1
             and then Met.Item'Class (the_Met).due                  = 65
             and then Met.Item'Class (the_Met).met                  = 70,
                                                             "one which is pure is defined below");
      check (         Rounded.Item'Class (the_Rounded).pay          = 1
             and then Rounded.Item'Class (the_Rounded).tips         = 81
             and then Rounded.Item'Class (the_Rounded).round        = 82,
                                                             "a protected function which overrides has the place of the one which it overrides");

      Wrecked.Item'Class (the_Wrecked).the_destruct;
      check (Wrecked.Item'Class (the_Wrecked).wreck                 = 91,
                                                             "a virtual function of the name which the binding gives a destructor is another");
      Salvaged.Item'Class (the_Salvaged).the_destruct;
      check (         Salvaged.Item'Class (the_Salvaged).wreck      = 92
             and then Salvaged.Item'Class (the_Salvaged).salvage    = 95
             and then wrecked_by (the_Salvaged'unchecked_Access)    = 94,
                                                             "and is overridden as any other is");

      check (         paid_pay   (the_Wages'unchecked_Access)       = 101
             and then waged_Pay  (the_Wages'unchecked_Access)       = 102
             and then waged_wage (the_Wages'unchecked_Access)       = 40,
                                                             "C++ calls each of the two which a type of Ada overrides");
      Waged.destruct_0 (Waged.Item (the_Wages));
   end Functions_which_Ada_would_take_for_an_Override;

   Functions_which_a_Truth_tells_apart :     -- 'mark (bool)' beside 'mark (unsigned char)', of one class.
   declare
      Five          : constant interfaces.C.unsigned_char := 5;
      the_Flagged   : aliased Flagged  .Item := Flagged  .construct;
      the_Reflagged : aliased Reflagged.Item := Reflagged.construct;
      the_Flags     : aliased Flags    .Item := (Flagged.construct with null record);
   begin
      check (         Flagged.Item'Class (the_Flagged).mark (interfaces.C.True)      = 1
             and then Flagged.Item'Class (the_Flagged).mark (interfaces.C.False)     = 2
             and then Flagged.Item'Class (the_Flagged).mark (Five)                   = 15
             and then Flagged.Item'Class (the_Flagged).marked                        = 3,
                                                             "a virtual function which takes a 'bool' is bound beside one of its name which takes an 'unsigned char'");
      check (         Reflagged.Item'Class (the_Reflagged).mark (interfaces.C.True)  = 1
             and then Reflagged.Item'Class (the_Reflagged).mark (Five)               = 25
             and then Reflagged.Item'Class (the_Reflagged).marked                    = 3
             and then Reflagged.Item'Class (the_Reflagged).remarked                  = 4,
                                                             "a class below overrides one of the two, and the function after them is called at its own place");
      check (         flagged_marks (the_Flagged'unchecked_Access)                   = 1215
             and then flagged_marks (the_Reflagged'unchecked_Access)                 = 1225
             and then flagged_marks (the_Flags'unchecked_Access)                     = 7845,
                                                             "and C++ calls each of the two which a type of Ada overrides");
      Flagged.destruct_0 (Flagged.Item (the_Flags));
   end Functions_which_a_Truth_tells_apart;

   Functions_whose_Name_is_anothers_but_for_its_Case :     -- Of one class.
   declare
      the_Gaze   : aliased Gaze   .Item := Gaze .construct;
      the_Loud   : aliased Loud   .Item := Loud .construct;
      the_Heavy  : aliased Heavy  .Item := Heavy.construct;
      the_Tuning : aliased Tunings.Item;
   begin
      Gaze.peek (the_Gaze);
      check (Glance.Peek (the_Gaze'Access)                        = 5,
                                                             "an override of one whose result tells it from the other is called with no dispatching");
      Glance.peek (Glance.Item'Class (the_Gaze));
      check (         Glance.Peek (the_Gaze'Access)               = 10
             and then Gaze.Item'Class (the_Gaze).seen             = 20
             and then Gaze.Item'Class (the_Gaze).gazed            = 20,
                                                             "and with it, and each function after it is at its own place");
      check (         Loud.tone (the_Loud'Access)                 = 4
             and then Loud.Item'Class (the_Loud).tone             = 4
             and then Loud.Item'Class (the_Loud).hum              = 3
             and then Loud.Item'Class (the_Loud).boom             = 5,
                                                             "so is an override of one beside which the other is private");
      check (         Heavy.the_weigh (the_Heavy'Access, 2)       = 200
             and then Heavy.Item'Class (the_Heavy).the_weigh (2)  = 200
             and then Heavy.Item'Class (the_Heavy).mass           = 6
             and then Heavy.Item'Class (the_Heavy).bulk           = 7,
                                                             "and one whose parameter is named by a typedef in the other");
      check (         upper_pitch_of (the_Tuning'unchecked_Access) = 103
             and then lower_pitch_of (the_Tuning'unchecked_Access) = 1,
                                                             "a type of Ada defines a pure function which follows another of its name, and C++ calls it");
      Tuned.destruct_0 (Tuned.Item (the_Tuning));
   end Functions_whose_Name_is_anothers_but_for_its_Case;

   Functions_which_override_and_are_not_shown :     -- Each call of 'glow' is one with no dispatching, but where 'Class says otherwise.
   declare
      use type Flame.Pointer;

      the_Shaded    : aliased Shaded   .Item   := Shaded   .construct;
      the_Dimmed    : aliased Dimmed   .Item   := Dimmed   .construct;
      the_Hooded    : aliased Hooded   .Item   := Hooded   .construct;
      the_Capped    : aliased Capped   .Item   := Capped   .construct;
      the_Relit     : aliased Relit    .Item   := Relit    .construct;
      the_Rekindled : aliased Rekindled.Item   := Rekindled.construct;
      the_Stoked    : aliased Stoked   .Item   := Stoked   .construct;
      the_Smoky     : aliased Smoky    .Item   := Smoky    .construct;
      the_Unnamed   : aliased Unnamed_one.Item := Unnamed_one.construct;
      the_Sooty     : aliased Lamps    .Sooty  := (Smoky .construct with null record);
      the_Lamp      : aliased Lamps    .Item   := (Hooded.construct with null record);
      the_Plain     : aliased Lamps    .Plain  := (Hooded.construct with null record);
      the_Bright    : aliased Lamps    .Bright := (Shaded.construct with null record);
   begin
      check (         Shaded.glow (the_Shaded'Access)                = 2
             and then Shaded.glow (the_Shaded'Access, 3)             = 30,
                                                             "a private function which overrides is the one which is called, and so is its overload");
      check (         Lantern.Item'Class (the_Shaded).glow           = 2
             and then Lantern.Item'Class (the_Shaded).glow (3)       = 30
             and then Lantern.Item'Class (the_Shaded).wick           = 10
             and then Shaded .Item'Class (the_Shaded).shade          = 20,
                                                             "a call which dispatches finds them too, and the functions after them");
      check (         Dimmed.glow (the_Dimmed'Access)                = 2
             and then Dimmed.Item'Class (the_Dimmed).dim             = 30,
                                                             "a class below inherits them");
      check (         Hooded.glow   (the_Hooded'Access)              = 3
             and then Hooded.spread (the_Hooded'Access, 1, 4)        = 50
             and then Lantern.Item'Class (the_Hooded).glow           = 3
             and then Hooded .Item'Class (the_Hooded).hood           = 40,
                                                             "so it is with functions which the interface file ignores");
      check (Hooded.glow (the_Hooded'Access, 3)                      = 3,
                                                             "and an overload which the class does not override is that of the base");
      check (         Capped.glow (the_Capped'Access)                = 9
             and then Capped.Item'Class (the_Capped).hood            = 40,
                                                             "that of a class below is ignored with it, and is called too");
      check (         Relit.glow (the_Relit'Access)                  = 4
             and then Relit.Item'Class (the_Relit).hood              = 40,
                                                             "or is shown again");
      check (         Rekindled.glow (the_Rekindled'Access)          = 5
             and then Rekindled.Item'Class (the_Rekindled).snuff     = 50,
                                                             "one which is made pure again is defined below");
      check (         Stoked.warm (the_Stoked'Access)                = 6
             and then Stoked.Item'Class (the_Stoked).soot            = 60,
                                                             "a private definition of a pure function is called");
      check (         Flame.Item'Class (Smoky.lit (the_Smoky'Access).all).hue   = 8
             and then Smoky.lit (the_Smoky'Access)                             /= the_Smoky.flame'unchecked_Access,
                                                             "so is one which returns a class that is not known");
      check (         Flame.Item'Class (Lamps.lit (the_Sooty'Access).all).hue   = 8
             and then Lamps.Count                                               = 1,
                                                             "which a type of Ada overrides, and whose own calls that of its parent");
      check (         Unnamed_one.glow (the_Unnamed'Access)          = 12
             and then Unnamed_one.Item'Class (the_Unnamed).ash       = 70,
                                                             "one which is ignored is called, and the wrapper does not name it");
      check (         Lamps.glow   (the_Lamp'Access)                 = 103
             and then lantern_glow (the_Lamp'unchecked_Access)       = 103,
                                                             "a type of Ada overrides one which is ignored, and C++ calls it");
      check (         Lamps.glow   (the_Plain'Access)                = 3
             and then lantern_glow (the_Plain'unchecked_Access)      = 3,
                                                             "and inherits it, where it does not");
      check (         Lamps.glow   (the_Bright'Access)               = 200
             and then lantern_glow (the_Bright'unchecked_Access)     = 200,
                                                             "a type of Ada overrides one which is private, and C++ calls it");
      Hooded.destruct_0 (Hooded.Item (the_Lamp));
      Hooded.destruct_0 (Hooded.Item (the_Plain));
      Shaded.destruct_0 (Shaded.Item (the_Bright));
      Smoky .destruct_0 (Smoky .Item (the_Sooty));
   end Functions_which_override_and_are_not_shown;

   An_abstract_class_whose_base_is_not_known :
   begin
      check (    Destination.start (a_destination, 4) = 7
             and Destination.twice (a_destination, 4) = 8,   "an abstract class whose base is an instance which nothing names is bound, and its functions are called");
   end An_abstract_class_whose_base_is_not_known;

   An_abstract_class_whose_functions_take_what_is_not_shown :
   begin
      check (    virtual_classes.Plugin.Item'Class (a_plugin.all).after (3) = 7
             and virtual_classes.Plugin.twice (a_plugin, 3)                 = 14,
                                                             "an abstract class whose pure functions take what is not shown is bound, and the one which follows them is at its place");
   end An_abstract_class_whose_functions_take_what_is_not_shown;

   finish;
end Tester;
