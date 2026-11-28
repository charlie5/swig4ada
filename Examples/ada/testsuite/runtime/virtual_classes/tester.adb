with
     virtual_classes.Binding,
     virtual_classes.Shape,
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

     swig.Pointers,

     Triangles,
     Hexagons,
     Sieves,
     Seals,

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

   finish;
end Tester;
