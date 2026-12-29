with
     moves.Binding,
     moves.Buffer,
     moves.Buffer_owner,
     moves.Holder,
     moves.Fixture,
     moves.Crate,
     moves.Keeper,
     moves.Outer,
     moves.Kin,
     moves.Lender,
     moves.Guarded,
     moves.Borrower,
     moves.Listed,
     moves.Shelf,
     moves.Rack,
     moves.Copier,
     moves.Mover,
     moves.Twin,
     moves.Safe,
     moves.Carton,
     moves.Bench,
     moves.Vice,
     moves.Labelled,
     moves.Token,
     moves.Assembly,
     moves.Mv_constructed,
     moves.Mv_assigned,
     moves.Mv_below,
     moves.Mv_held,
     moves.Cp_assigned,
     moves.Cp_by_value,
     moves.Cp_from_a_number,
     moves.Registry,
     moves.Held_map,
     moves.Copied_map,
     moves.Packable_map,
     moves.Packed_map,
     moves.Parcel,
     moves.Packet,
     moves.Pallet,
     moves.Bale_int,
     moves.Freight,
     moves.Casket,
     moves.Chest,
     moves.Trunk,

     Freights,

     swig,
     interfaces.C,

     Checks;


procedure Tester
--
--  Objects which can be moved and not copied: a result which is moved to the caller, a parameter which
--  is moved from the object of the caller, and a pointer which owns its object.
--
is
   use moves,
       moves.Binding,
       interfaces.C,
       Checks;

   use type swig.bool,
            moves.Buffer.Pointer;

   function is_Empty (the_Buffer : in Buffer.item) return Boolean
   is (Buffer.is_empty (the_Buffer) /= swig.bool'Val (0));

begin
   check (buffers_alive = 0,                              "there are no buffers at the start");

   results :
   declare
      the_Buffer : aliased Buffer.item := Buffer.construct (1);
   begin
      check (buffers_alive = 1,                           "a buffer is made");

      make_buffer (4, the_Buffer'unchecked_Access);       -- A buffer which is returned by value, and so moved.

      check (Buffer.length (the_Buffer) = 4,              "a buffer which is returned by value replaces that of the caller");
      check (Buffer.sum    (the_Buffer) = 10,             "with its storage");
      check (buffers_alive = 1,                           "and the storage of the one it replaced is freed");

      check (peek (the_Buffer'unchecked_Access) = 4,      "an rvalue reference is passed");
      check (not is_Empty (the_Buffer),                   "and the buffer is left alone where the function does not move it");

      check (take (the_Buffer'unchecked_Access) = 10,     "a function moves from an rvalue reference");
      check (is_Empty (the_Buffer),                       "which leaves the buffer of the caller empty");
      check (buffers_alive = 0,                           "and its storage freed by the function");

      Buffer.destruct (the_Buffer);
      check (buffers_alive = 0,                           "an empty buffer is destructed");
   end results;

   parameters :
   declare
      the_Buffer : aliased Buffer.item := Buffer.construct (3);
   begin
      check (consume (the_Buffer) = 6,                    "a buffer is passed by value");
      check (is_Empty (the_Buffer),                       "which moves it from the buffer of the caller");
      check (buffers_alive = 0,                           "and its storage is freed when the function returns");

      Buffer.destruct (the_Buffer);
   end parameters;

   moving_constructor :
   declare
      First  : aliased Buffer.item := Buffer.construct (5);
      Second : aliased Buffer.item := Buffer.construct (First'unchecked_Access);     -- Moved from the first.
   begin
      check (Buffer.length (Second) = 5,                  "a buffer is constructed from another");
      check (is_Empty (First),                            "which is left empty");
      check (buffers_alive = 1,                           "so there is one buffer with storage");

      Buffer.destruct (Second);
      Buffer.destruct (First);
      check (buffers_alive = 0,                           "and none when both are destructed");
   end moving_constructor;

   holders :
   declare
      First      : aliased Buffer.item := Buffer.construct (2);
      Second     : aliased Buffer.item := Buffer.construct (7);
      the_Holder : aliased Holder.item := Holder.construct (First);     -- Which keeps the buffer.
   begin
      check (Holder.length (the_Holder) = 2,              "a class is constructed with a buffer, passed by value");
      check (is_Empty (First),                            "which it has moved from that of the caller");
      check (buffers_alive = 2,                           "so no buffer is made or lost");

      Holder.adopt (the_Holder, Second'unchecked_Access);

      check (Holder.length (the_Holder) = 7,              "a member function moves from an rvalue reference");
      check (is_Empty (Second),                           "which is left empty");
      check (buffers_alive = 1,                           "and the buffer which the class held before is freed");

      Holder.destruct (the_Holder);
      check (buffers_alive = 0,                           "the class frees its buffer when it is destructed");

      Buffer.destruct (Second);
      Buffer.destruct (First);
   end holders;

   owners :
   declare
      the_Owner : aliased Buffer_owner.item;     -- Which owns nothing, as C++ constructs it.
   begin
      check (owned_length (the_Owner'unchecked_Access) = -1,   "a pointer which owns nothing is made");

      make_owned (6, the_Owner'unchecked_Access);

      check (buffers_alive = 1,                           "a pointer which owns a buffer is returned by value");
      check (owned_length (the_Owner'unchecked_Access) = 6,    "and is passed by reference");
      check (Buffer.sum (Buffer_owner.get (the_Owner).all) = 21,   "the buffer is reached through it");

      check (take_owned (the_Owner) = 21,                 "the pointer is passed by value");
      check (Buffer_owner.get (the_Owner) = null,         "which moves it, so that the pointer of the caller owns nothing");
      check (buffers_alive = 0,                           "and the function has freed the buffer");

      make_owned (2, the_Owner'unchecked_Access);
      check (buffers_alive = 1,                           "the pointer is given another buffer");

      Buffer_owner.destruct (the_Owner);
      check (buffers_alive = 0,                           "which it frees when it is destructed");
   end owners;

   what_can_be_neither_copied_nor_moved :
   declare
      the_Fixture : aliased Fixture.Item := Fixture.construct;
   begin
      check (fixtures_made = 1 and the_Fixture.id = 0,    "an object of a class which can be neither copied nor moved is declared");

      make_fixture (7, the_Fixture'unchecked_Access);     -- Which destructs the object, and has the function construct its result there.

      check (the_Fixture.id = 7,                          "a function returns one by value, which is constructed in the object of the caller");
      check (fixtures_made = 1,                           "whose own object was destructed first, so that there is one");

      Fixture.destruct (the_Fixture);
      check (fixtures_made = 0,                           "and none once it is destructed");
   end what_can_be_neither_copied_nor_moved;

   what_can_only_be_moved :
   declare
      the_Crate : aliased Crate.Item := Crate.construct;
   begin
      check (look (the_Crate'unchecked_Access) = 5,       "an object which can only be moved is passed by reference, and is left as it is");
      check (the_Crate.weight = 5,                        "which it then still is");

      check (weigh (the_Crate) = 5,                       "passed by value, it is moved, though the interface file does not say so");
      check (the_Crate.weight = 0,                        "so that the object of the caller is as its class leaves one which is moved from");

      Crate.destruct (the_Crate);
   end what_can_only_be_moved;

   what_cannot_be_copied_for_what_it_holds :
   declare
      function is_True (the_Flag : in swig.bool) return Boolean
      is (the_Flag /= swig.bool'Val (0));

      the_Keeper : aliased Keeper.Item := Keeper.construct;
      the_Outer  : aliased Outer .Item := Outer .construct;
      the_Kin    : aliased Kin   .Item := Kin   .construct;
      the_Lender : aliased Lender.Item := Lender.construct;
      Spare      : aliased Keeper.Item := Keeper.construct;
   begin
      --  None of these classes declares a copy or a move constructor, and none can be copied, as each holds a
      --  'std::unique_ptr'. The tool does not see into that, so the wrapper has the compiler say whether the object
      --  is copied or moved. (Until 2026-11-28 it copied, and did not compile, unless the interface file said that
      --  the parameter is moved.)
      --
      check (buffers_alive = 1 and not is_True (Keeper.is_empty (the_Keeper)),   "objects of classes which hold a pointer that owns are made");

      check (kept_by (the_Keeper) = 5,                    "one is passed by value, though its class says nothing of how");
      check (is_True (Keeper.is_empty (the_Keeper)),      "and is moved from, as the compiler says that it cannot be copied");

      check (outer_sum (the_Outer) = 7,                   "so is one which has a member of that class");
      check (is_True (Outer.is_empty (the_Outer)),        "which is left empty");

      check (kin_sum (the_Kin) = 8,                       "and one which is derived from it");
      check (is_True (kin_is_empty (the_Kin'unchecked_Access)),   "likewise");

      check (lent_sum (the_Lender) = 3,                   "one whose pointer the interface names is moved too");
      check (is_True (Lender.is_empty (the_Lender)) and buffers_alive = 0,   "and the function has freed what it owned");

      declare
         the_Safe : aliased Safe.Item := Safe.construct (Spare, 10);
      begin
         check (Safe.total (the_Safe) = 15,               "a class is constructed with one, passed by value");
         check (is_True (Keeper.is_empty (Spare)),        "which is moved from that of the caller");

         Safe.destruct (the_Safe);
      end;

      Keeper.destruct (Spare);
      Lender.destruct (the_Lender);
      Kin   .destruct (the_Kin);
      Outer .destruct (the_Outer);
      Keeper.destruct (the_Keeper);
   end what_cannot_be_copied_for_what_it_holds;

   what_is_copied_as_the_compiler_says :
   declare
      the_Carton : aliased Carton.Item := Carton.construct;
   begin
      --  The compiler is asked of a class which declares a move of its own too, and says of this one that it can be
      --  copied: it is copied, though it could be moved.
      --
      check (carton_weight (the_Carton) = 9,              "an object of a class which can be both copied and moved is passed by value");
      check (the_Carton.weight = 9,                       "and is copied, as the compiler says that it can be: that of the caller is as it was");

      Carton.destruct (the_Carton);
   end what_is_copied_as_the_compiler_says;

   what_is_seen_to_be_copied :
   declare
      the_Labelled : aliased Labelled.Item := Labelled.construct;
      its_Length   : constant int          := Labelled.length (the_Labelled);
   begin
      check (its_Length > 15 and the_Labelled.count = 4,  "an object of a class which holds a string is made");
      check (emptied (the_Labelled) = its_Length + 4,     "and is passed by value to a function which empties its own");
      check (Labelled.length (the_Labelled) = its_Length, "that of the caller is as it was, as the object was copied");

      Labelled.destruct (the_Labelled);
   end what_is_seen_to_be_copied;

   what_can_be_given_no_Object :
   declare
      the_Bench : aliased Bench.Item := Bench.Item (Bench.construct);
      a_Vice    : constant Vice.Pointer := new_vice;
   begin
      --  'Bench' has a constructor, a static function, a member function and two virtual functions which take a
      --  'Fixture' by value, to none of which an object of the caller can be given. Each is left out (the warnings
      --  of this case say so), and the virtual ones keep their places. (Until 2026-11-28 each was bound, and its
      --  wrapper did not compile.)
      --
      check (the_Bench.marks = 1,                         "a class with functions which take what can be neither copied nor moved is bound");
      check (the_Bench.first = 10 and the_Bench.second = 30 and the_Bench.third = 50,   "its other virtual functions are each reached");
      check (a_Vice.first = 10 and a_Vice.second = 30,    "and so are they in a class which is derived from it");
      check (a_Vice.third = 51,                           "where one which follows those that are left out is overridden");
      check (a_Vice.fourth = 60,                          "and one which the derived class adds follows them all");

      drop_vice (a_Vice);
      Bench.destruct_0 (the_Bench);
   end what_can_be_given_no_Object;

   what_holds_a_Lock :
   declare
      the_Guarded  : constant Guarded.Pointer := Guarded.new_Item;     -- Which C++ makes, as the size of a mutex is not known.
      the_Borrower : constant Borrower.Item   := (lent => the_Guarded, held => 9);
   begin
      --  'Guarded' holds a mutex, and so can be neither copied nor moved, though it declares nothing of it: the tool
      --  knows the mutex by its name. The four functions which take such a class by value are left out (the warnings
      --  of this case). (Until 2026-11-29 each was bound: the compiler was asked whether the class can be copied, and
      --  its object was then moved, which it cannot be either, so the wrapper did not compile.)
      --
      check (guarded_held (the_Guarded) = 5,       "a class which holds a mutex is reached through a pointer");
      check (Guarded.held (the_Guarded).all = 5,   "and its member after the mutex is read where C++ has it, through a function of the wrapper");
      check (borrowed_value (the_Borrower) = 9,    "and one which only points to such a class is passed by value");

      Guarded.delete (the_Guarded);
   end what_holds_a_Lock;

   what_holds_a_Container_of_Owners :
   declare
      the_Listed : constant Listed.Pointer := new_listed (2);
      the_Shelf  : constant Shelf .Pointer := new_shelf  (3);
      the_Rack   : constant Rack  .Pointer := new_rack   (4);
      the_Copier : constant Copier.Pointer := new_copier (5);
   begin
      --  'Listed' holds a vector of pointers which own their objects. The compiler says that it can be copied, as the
      --  copy constructor of a vector is declared whatever its elements are, and cannot make the copy. The tool
      --  knows the vector by its name, and moves. (Until 2026-11-29 the compiler was asked, and the wrapper copied
      --  and did not compile, unless the interface file said that the parameter is moved.)
      --
      check (listed_sum (the_Listed.all) = 3 + 2,      "a class which holds a vector of owning pointers is passed by value");
      check (listed_count (the_Listed)   = 0,          "and is moved: the object of the caller has no items left");

      check (shelf_sum (the_Shelf.all)   = 3 + 3,      "so is a class which holds such a class");
      check (shelf_count (the_Shelf)     = 0,          "which is moved too");

      check (rack_sum (the_Rack.all)     = 8 + 4,      "and a class which is derived from one");
      check (rack_count (the_Rack)       = 0,          "which is moved too");

      --  'Copier' writes its own copy constructor, so it is copied as it says: its copy has no items, and the object
      --  of the caller keeps its own. 'Ledger' declares a destructor, so C++ gives it no move constructor: its
      --  function is left out (the warnings of this case).
      --
      check (copier_sum (the_Copier.all) = 6 + 0,      "a class which writes its own copy constructor is copied by it");
      check (copier_count (the_Copier)   = 5,          "and the object of the caller is as it was");

      drop_listed (the_Listed);
      drop_shelf  (the_Shelf);
      drop_rack   (the_Rack);
      drop_copier (the_Copier);
   end what_holds_a_Container_of_Owners;

   what_has_no_Assignment :
   declare
      the_Mover : constant Mover.Pointer := Mover.new_Item;
      the_Twin  : constant Twin .Pointer := new_twin;
   begin
      --  Nothing can be assigned to a 'Mover', which declares its move constructor alone and holds a mutex: its
      --  argument is constructed in the wrapper. (The wrapper assigned to it, and did not compile.)
      --
      check (mover_sum (the_Mover.all) = 7,            "a class which is moved and has no assignment is passed by value");
      check (mover_held (the_Mover)    = 0,            "and is moved, by its own constructor");

      --  The copy constructor of 'Twin' is left to C++, which deletes it for the pointer that the class holds: it
      --  is left out (a warning of this case), and the class is moved by its other constructor.
      --
      check (twin_sum (the_Twin.all)   = 2,            "a class whose copy constructor C++ deletes is passed by value");
      check (twin_owns (the_Twin) = swig.bool'Val (0), "and is moved: its pointer owns nothing now");

      Mover.delete (the_Mover);
      drop_twin  (the_Twin);
   end what_has_no_Assignment;

   what_a_Base_declares_protected :
   declare
      the_Token : aliased Token.Item := Token.construct (7);
      Made      : aliased Token.Item;
   begin
      --  'Token' is derived from a class whose copy and move constructors are protected, and declares its own, which
      --  use them. (Until 2026-12-06 the tool took a protected constructor of a base for one which cannot be used,
      --  so that 'Token' could be neither copied nor moved, and a function which takes one by value was left out.
      --  Found by the handles of qpdf.)
      --
      check (token_value  (the_Token) = 7,              "a class whose base declares its constructors protected is passed by value");
      check (         token_shared  (the_Token) = 2
             and then Token.holders (the_Token) = 1,    "and is copied, as two hold what it holds while the copy lives");

      token_of (9, Made'unchecked_Access);
      check (Token.value (Made) = 9,                    "and one is returned");

      Token.destruct (Made);
      Token.destruct (the_Token);
   end what_a_Base_declares_protected;

   Members_which_are_not_assigned :
   declare
      the_Assembly : aliased  Assembly        .Item := Assembly.construct;
      Plain        : aliased  Cp_assigned     .Item := Cp_assigned.construct;
      by_Value     : aliased  Cp_by_value     .Item := Cp_by_value.construct;
      Numbered     : aliased  Cp_from_a_number.Item := Cp_from_a_number.construct;
   begin
      check (    Assembly.constructed   (the_Assembly'Access).v  = 1 and Assembly.assigned (the_Assembly'Access).v = 2
             and Assembly.deleted       (the_Assembly'Access).v  = 3 and Assembly.named    (the_Assembly'Access).v = 1
             and Assembly.from_a_number (the_Assembly'Access).v  = 4 and Assembly.by_value (the_Assembly'Access).v = 5
             and Assembly.made          (the_Assembly'Access).v  = 6 and Assembly.several  (the_Assembly'Access).v = 1,
                                                          "a member of a class which declares how it is moved, and not how it is copied, is read");
      check (    Assembly.holding (the_Assembly'Access).held.v          = 1
             and Mv_below.as_Mv_assigned (Assembly.below (the_Assembly'Access).all).v = 2,
                                                          "and so is one of a class which holds, or is derived from, such a class");
      Plain   .v := 70;
      by_Value.v := 80;
      Numbered.v := 90;
      Assembly.set_copied          (the_Assembly, Plain   'unchecked_Access);
      Assembly.set_copied_by_value (the_Assembly, by_Value'unchecked_Access);
      Assembly.set_copied_plainly  (the_Assembly, Numbered'unchecked_Access);

      check (    Assembly.copied          (the_Assembly'Access).v = 70
             and Assembly.copied_by_value (the_Assembly'Access).v = 80
             and Assembly.copied_plainly  (the_Assembly'Access).v = 90,
                                                          "and one of a class which C++ assigns is written too");
      Assembly.destruct_0 (the_Assembly);
   end Members_which_are_not_assigned;


   Classes_which_hold_a_Container_that_is_not_shown :
   declare
      the_Registry : constant Registry  .Pointer := Registry.new_Item;
      a_Map        : constant Held_map  .Pointer := Held_map.new_Item;
      a_Copy       : constant Copied_map.Pointer := Copied_map.new_Item (45);
   begin
      check (Held_map.count (Registry.held (the_Registry).all) = 31,
                                                          "a member whose class holds a container which is not shown, of what is not copied, is read");
      check (held_count (a_Map.all) = 31,                 "and a function which takes such a class by value moves it");
      Registry.set_copied (the_Registry.all, a_Copy);
      check (Copied_map.value (Registry.copied (the_Registry).all) = 45,
                                                          "one of numbers is set, as the compiler says that it is copied");
      Held_map  .delete (a_Map);
      Copied_map.delete (a_Copy);
      Registry  .delete (the_Registry);
   end Classes_which_hold_a_Container_that_is_not_shown;


   A_pure_Function_which_returns_a_Container_that_is_not_shown :
   declare
      the_Packed : aliased  Packed_map  .Item    := Packed_map.construct;
      the_Base   : constant Packable_map.Pointer := the_Packed'Unchecked_Access;
   begin
      check (the_Base.count = 23,                         "a pure virtual function which returns a container that is not shown holds its place");
      check (counted_by_its_base (the_Base) = 23,         "and C++ calls the function which follows it, where Ada does");
   end A_pure_Function_which_returns_a_Container_that_is_not_shown;


   --  A class which declares its move constructor ahead of its copy constructor: Ada has one profile for the two, and
   --  it is the copy constructor which is bound. (Until 2026-12-29 it was the first of the two, so each object which
   --  another is made of here was moved from.)
   --
   A_move_Constructor_ahead_of_the_copy_Constructor :
   declare
      the_Parcel  : aliased Parcel  .item := Parcel.construct;
      a_Parcel    : aliased Parcel  .item := Parcel.construct (the_Parcel'unchecked_Access);

      the_Packet  : aliased Packet  .item := Packet.construct;
      a_Packet    : aliased Packet  .item := Packet.construct (the_Packet'unchecked_Access);

      the_Pallet  : aliased Pallet  .item := Pallet.construct;
      a_Pallet    : aliased Pallet  .item := Pallet.construct (the_Pallet'unchecked_Access);

      the_Bale    : aliased Bale_int.item := Bale_int.construct;
      a_Bale      : aliased Bale_int.item := Bale_int.construct (the_Bale'unchecked_Access);

      the_Freight : aliased Freights.item := (Freight.construct with null record);
      a_Freight   : aliased Freights.item := (Freight.construct (the_Freight'unchecked_Access) with null record);

      the_Casket  : aliased Casket  .item := Casket.construct;
      a_Casket    : aliased Casket  .item := Casket.construct (the_Casket'unchecked_Access);
   begin
      check (a_Parcel.made_by = 1,                        "a class which declares its move constructor ahead of its copy constructor is made by the copy constructor");
      check (a_Parcel.weight = 7,                         "so what is made of an object is a copy of it");
      check (the_Parcel.weight = 7,                       "and that object is left as it is");

      check (a_Packet.made_by = 1,                        "so it is with a copy constructor which takes an object that is no constant");
      check (a_Packet.weight = 8 and the_Packet.weight = 8,
                                                          "which is left as it is too");

      check (a_Pallet.made_by = 1,                        "a move constructor with a default argument gives way in its form of one argument");
      check (a_Pallet.weight = 9 and the_Pallet.weight = 9,
                                                          "and the object is copied");
      declare
         moved : aliased Pallet.item := Pallet.construct (the_Pallet'unchecked_Access, 5);
      begin
         check (moved.made_by = 2,                        "its form of two arguments is bound, and is the move constructor");
         check (moved.weight = 14,                        "which is given both");
         check (the_Pallet.weight = 0,                    "and leaves the object as its class leaves one which is moved from");
      end;

      check (a_Bale.made_by = 1,                          "a class of a template is made by its copy constructor too");
      check (a_Bale.weight = 10 and the_Bale.weight = 10, "and the object is left as it is");

      check (a_Freight.made_by = 1,                       "the parent part of a type which is derived in Ada from an abstract class is made by the copy constructor");
      check (a_Freight.weight = 11 and the_Freight.weight = 11,
                                                          "and the object is left as it is");
      check (load_of (a_Freight'unchecked_Access) = 111,  "and C++ calls the function of Ada of what is so made");

      check (a_Casket.made_by = 1,                        "a private constructor which takes a pointer, ahead of the two, takes the place of neither");
      check (a_Casket.weight = 12 and the_Casket.weight = 12,
                                                          "and the object is left as it is");
   end A_move_Constructor_ahead_of_the_copy_Constructor;


   --  The move constructor is bound where no copy constructor takes its place.
   --
   A_move_Constructor_which_is_bound :
   declare
      the_Crate : aliased Crate.item := Crate.construct;
      a_Crate   : aliased Crate.item := Crate.construct (the_Crate'unchecked_Access);

      the_Chest : aliased Chest.item := Chest.construct;
      a_Chest   : aliased Chest.item := Chest.construct (the_Chest'unchecked_Access);

      the_Trunk : aliased Trunk.item := Trunk.construct;
      a_Trunk   : aliased Trunk.item := Trunk.construct (the_Trunk'unchecked_Access);
   begin
      check (a_Crate.weight = 5 and the_Crate.weight = 0, "a class which deletes its copy constructor is made by its move constructor");

      check (a_Chest.made_by = 2,                         "a public move constructor is bound beside a copy constructor which is protected");
      check (a_Chest.weight = 13 and the_Chest.weight = 0,
                                                          "and moves from the object which it is given");

      check (a_Trunk.made_by = 2,                         "a move constructor which a constructor that takes a pointer follows is bound, as it was");
      check (a_Trunk.weight = 14 and the_Trunk.weight = 0,
                                                          "and moves from the object which it is given");

      Crate.destruct (the_Crate);
      Crate.destruct (a_Crate);
   end A_move_Constructor_which_is_bound;

   finish;
end Tester;
