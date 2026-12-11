with
     declaration_order.Binding,
     declaration_order.Plain,
     declaration_order.Counted,
     declaration_order.Copied,
     declaration_order.Shape,
     declaration_order.Grown,
     declaration_order.Named,
     declaration_order.Holding,
     declaration_order.Sharing,
     declaration_order.Rowed,

     declaration_order.PairedInt,
     declaration_order.WrappedString,
     declaration_order.WrappedInt,
     declaration_order.Holder_1,
     declaration_order.Holder_2,
     declaration_order.Holder_3,
     declaration_order.Holder_4,
     declaration_order.BasedInt,
     declaration_order.ClonedInt,
     declaration_order.VirtualInt,
     declaration_order.Spanf,
     declaration_order.Tripled,
     declaration_order.Triplef,
     declaration_order.Counts,
     declaration_order.Pointers,

     declaration_order.Box,
     declaration_order.Size,
     declaration_order.Inset,

     declaration_order.Owner,
     declaration_order.Freed,
     declaration_order.Released,
     declaration_order.Moved,

     swig.std_Strings,
     interfaces.C,

     Checks;


procedure Tester
--
--  Classes which are used ahead of their definition, instances which are named after the functions that return
--  them, and classes which only the whole of their declaration shows to be ones that C++ constructs.
--
is
   use declaration_order,
       declaration_order.Binding,
       swig.std_Strings,
       interfaces.C,
       Checks;

begin
   results_of_classes_which_are_defined_later :
   declare
      the_Plain   :         Plain  .Item := make_plain (3);     -- A plain structure is the result of a function.
      the_Counted : aliased Counted.Item;                       -- Each of the others is constructed by C++, and replaced by a result.
      the_Tally   : aliased Counted.Item;
      the_Copied  : aliased Copied .Item;
      the_Shape   : aliased Shape  .Item;
      the_Grown   : aliased Grown  .Item;
      the_Named   : aliased Named  .Item;
      the_Holding : aliased Holding.Item;
      the_Sharing : aliased Sharing.Item;
      the_Rowed   : aliased Rowed  .Item;
   begin
      check (the_Plain.a = 3 and the_Plain.b = 4,          "a plain structure which is defined later is returned by a function");
      check (alive = 5,                                    "each object which Ada declares is constructed by C++");

      make_counted (5, the_Counted'unchecked_Access);
      check (the_Counted.a = 5,                            "a class with a destructor, defined later, replaces the object of the caller");

      make_tally (5, the_Tally'unchecked_Access);
      check (the_Tally.a = 6,                              "so does one which is named through a typedef");

      make_copied (7, the_Copied'unchecked_Access);
      check (the_Copied.a mod 1000 = 7,                    "so does a class with a copy constructor alone, returned as a constant");

      make_shape (4, the_Shape'unchecked_Access);
      check (the_Shape.a = 4,                              "so does a class with a virtual function");
      check (Shape.area (the_Shape'unchecked_Access) = 16, "whose virtual function is called");

      make_grown (8, the_Grown'unchecked_Access);
      check (the_Grown.Counted.a = 8 and the_Grown.b = 9,  "so does a class with a base class which C++ constructs");

      make_named (2, the_Named'unchecked_Access);
      check (the_Named.a = 2,                              "so does a class with a string as a member");
      check (to_Ada (the_Named.name) = "named",            "whose string is that which C++ made");

      make_holding (1, the_Holding'unchecked_Access);
      check (the_Holding.a = 1,                            "so does a class with a member which C++ constructs");
      check (the_Holding.c.a mod 1000 = 2,                 "whose member is that which C++ made");

      make_sharing (6, the_Sharing'unchecked_Access);
      check (the_Sharing.a = 6,                            "so does a class with a smart pointer as a member");
      check (Sharing.detail (the_Sharing) = 11,            "whose smart pointer is that which C++ made");

      make_rowed (20, the_Rowed'unchecked_Access);
      check (the_Rowed.a = 20,                             "so does a class with an array of a class which C++ constructs");
      check (    the_Rowed.row (0).a = 21
             and the_Rowed.row (1).a = 22,                 "whose array is that which C++ made");

      check (alive = 5,                                    "each result took the place of one object");

      Counted.destruct (the_Counted);
      Counted.destruct (the_Tally);
      Copied .destruct (the_Copied);
      Shape  .destruct_0 (the_Shape);     -- That of a class with a virtual destructor which does not free the object.
      Grown  .destruct (the_Grown);
      Named  .destruct (the_Named);
      Holding.destruct (the_Holding);
      Sharing.destruct (the_Sharing);
      Rowed  .destruct (the_Rowed);

      check (alive = 0,                                    "and each is destructed once");
   end results_of_classes_which_are_defined_later;


   results_of_instances_which_are_named_later :
   declare
      the_Paired  : aliased PairedInt    .Item;
      the_Wrapped : aliased WrappedString.Item;
      the_Simple  :         WrappedInt   .Item := make_simple (4);     -- An instance which is a plain structure.
      the_Based   : aliased BasedInt     .Item;
      the_Cloned  : aliased ClonedInt    .Item;
      the_Virtual : aliased VirtualInt   .Item;
   begin
      check (the_Simple.n = 4 and the_Simple.v = 5,        "an instance which is a plain structure is returned by a function");

      make_paired (3, the_Paired'unchecked_Access);
      check (the_Paired.v = 3,                             "an instance with a string as a member replaces the object of the caller");
      check (to_Ada (the_Paired.name) = "paired",          "whose string is that which C++ made");

      make_wrapped (5, the_Wrapped'unchecked_Access);
      check (the_Wrapped.n = 5,                            "so does an instance whose argument is a string");
      check (to_Ada (the_Wrapped.v) = "wrapped",           "whose string is that which C++ made");

      make_based (7, the_Based'unchecked_Access);
      check (the_Based.v = 7 and the_Based.Counted.a = 8,  "so does an instance with a base class which C++ constructs");

      make_cloned (9, the_Cloned'unchecked_Access);
      check (the_Cloned.v = 9,                             "so does an instance with a copy constructor");

      make_virtual (6, the_Virtual'unchecked_Access);
      check (VirtualInt.get (the_Virtual'unchecked_Access) = 6,   "so does an instance with a virtual function, which is called");

      PairedInt    .destruct (the_Paired);
      WrappedString.destruct (the_Wrapped);
      BasedInt     .destruct (the_Based);
      ClonedInt    .destruct (the_Cloned);
      VirtualInt   .destruct_0 (the_Virtual);

      check (alive = 0,                                    "and each is destructed once");
   end results_of_instances_which_are_named_later;


   virtual_functions_which_take_a_structure_that_is_defined_later :
   declare
      the_Box   : aliased  Box.Item;
      the_Crate : constant Box.Pointer := new_crate;     -- Of a class which is derived from it in C++.
      the_Size  : constant Size .Item  := (w    => 3, h     => 4);
      the_Inset : constant Inset.Item  := (left => 1, right => 2);
   begin
      check (Box.area   (the_Box'unchecked_Access, the_Size)  = 12,   "a virtual function is given a structure which is defined after its class");
      check (Box.extent (the_Box'unchecked_Access, the_Size)  =  7,   "and one which is named through a typedef of the class");
      check (Box.inner  (the_Box'unchecked_Access, the_Inset) =  3,   "and one which is nested in the class");
      check (Box.scale  (the_Box'unchecked_Access, 5)         =  5,   "the virtual function which follows them is in its place");

      check (Box.area   (the_Crate, the_Size)  = 24,       "each is a virtual call: that of a derived class is reached, for a structure");
      check (Box.extent (the_Crate, the_Size)  = 14,       "for one which is named through a typedef");
      check (Box.inner  (the_Crate, the_Inset) =  6,       "and for one which is nested");
      check (Box.scale  (the_Crate, 5)         = 50,       "a dispatching call of the function which follows them reaches that of the derived class");

      Box.destruct_0 (the_Box);
      delete_box (the_Crate);
   end virtual_functions_which_take_a_structure_that_is_defined_later;


   classes_which_cpp_constructs :
   declare
      the_Owner    : aliased Owner   .Item;     -- Each is given its values by its constructor in C++.
      the_Freed    : aliased Freed   .Item;
      the_Released : aliased Released.Item;
      the_Moved    : aliased Moved   .Item;

      pragma Warnings (Off, the_Owner);        -- None is assigned by Ada.
      pragma Warnings (Off, the_Freed);
      pragma Warnings (Off, the_Released);
      pragma Warnings (Off, the_Moved);
   begin
      check (the_Owner.a = 1 and the_Owner.z = 2,          "a class with a 'unique_ptr' which is not written 'std::' is constructed by C++");
      check (Owner.detail (the_Owner) = 11,                "and its pointer holds what the constructor gave it");

      check (the_Freed.a = 3 and the_Freed.z = 4,          "so is one whose 'unique_ptr' has a deleter which is a class");
      check (Freed.detail (the_Freed) = 11,                "and its pointer holds what the constructor gave it");

      check (the_Released.a = 5 and the_Released.z = 6,    "so is one whose 'unique_ptr' has a deleter which is a pointer to a function");
      check (Released.detail (the_Released) = 11,          "and its pointer holds what the constructor gave it");

      check (the_Moved.v = 7,                              "so is a class which declares a move assignment alone");

      Owner   .destruct (the_Owner);
      Freed   .destruct (the_Freed);
      Released.destruct (the_Released);
      Moved   .destruct (the_Moved);
   end classes_which_cpp_constructs;

   an_instance_which_a_typedef_names_through_another :
   declare
      the_Span : aliased Spanf.Item := Spanf.construct;
   begin
      --  'Spanf' is a typedef of 'Span<Pointf>', where 'Pointf' is a typedef too, and the interface names the
      --  instance 'Span<Point<float> >' after it. (Until 2026-11-29 the typedef was a structure of its own which is
      --  not defined, so 'width' took a pointer to that, and the class of the instance was 'Spanf_2'. Found by the
      --  boxes of Imath.)
      --
      the_Span.lower.x := 2.0;
      the_Span.upper.x := 5.0;

      check (width (the_Span'unchecked_Access) = 3.0,      "a function which takes the typedef of an instance takes the class of the instance");
   end an_instance_which_a_typedef_names_through_another;

   an_instance_which_two_typedefs_name :
   declare
      use type declaration_order.Pointers.Triplex_Pointer;

      the_Triple : constant Tripled.Item             := Tripled.construct (1.0, 2.0, 3.0);
      Twice      : constant Triplef.Item             := twice_of (the_Triple);
      Wide       : constant Pointers.Triplex_Pointer := new_widened (2.0);
   begin
      --  'Tripled' is a typedef of 'Triple<real>', which the interface names, and 'Triplef' one of 'Triple<float>':
      --  the two are one class. (Until 2026-12-06 'Triplef' stayed a structure which is not defined, and 'twice_of'
      --  was given an address where C++ takes the three numbers. Found by the vectors of Assimp.)
      --
      check (Twice.x = 2.0 and Twice.y = 4.0 and Twice.z = 6.0,
                                                           "a function which takes an instance by another typedef of it takes the class, by value");

      --  'Triplex' is a typedef of an instance which the interface does not make: what takes or returns one as it
      --  is, is left out, and it is used through a pointer. (Until 2026-12-06 such a function was bound, and read
      --  an address where C++ returns the three numbers. Found by the rectangles of Poppler.)
      --
      check (Wide /= null and then sum_of (Wide) = 9.0,    "an instance which the interface does not make is used through a pointer to it");

      free_widened (Wide);
   end an_instance_which_two_typedefs_name;

   an_instance_which_is_named_ahead_of_its_typedef :
   declare
      the_Counts : aliased Counts.Item := Counts.construct;
   begin
      --  The interface names 'std::vector<int>' ahead of the header, by the name of the typedef which the header
      --  has for it: there is one package of that name. (Until 2026-12-06 the typedef had a package of its own,
      --  'Counts_2', and the function returned that. Found by the vector of bytes of Poppler.)
      --
      counted_to (4, the_Counts'unchecked_Access);

      check (Counts.size (the_Counts) = 4 and then Counts.get (the_Counts, 3).all = 4,
                                                           "an instance which is named ahead of its typedef, by the name of that typedef, is returned as its class");
      Counts.destruct (the_Counts);
   end an_instance_which_is_named_ahead_of_its_typedef;

   an_argument_named_from_the_outermost_Scope :     -- 'Wrapped< ::std::string>'.
   declare
      the_Wrapped : aliased WrappedString.Item;
   begin
      make_outer_wrapped (8, the_Wrapped'unchecked_Access);
      check (the_Wrapped.n = 8 and then to_Ada (the_Wrapped.v) = "outer",
                                                           "an instance whose argument is named from the outermost scope is the instance which the interface names");
      WrappedString.destruct (the_Wrapped);
   end an_argument_named_from_the_outermost_Scope;

   instances_named_from_the_outermost_Scope_or_not :     -- '%template (Holder_1) Held< ::Seat_1 >;', used as '::Held< ::Seat_1 >' and as 'Held<Seat_1>'.
   declare
      the_First  : aliased Holder_1.Item := held_1 (1);
      the_Second : aliased Holder_2.Item := held_2 (2);
      the_Third  : aliased Holder_3.Item := held_3 (3);
      the_Fourth : aliased Holder_4.Item := held_4 (4);
   begin
      check (the_First.n = 1 and the_First.v.v = 11,       "an instance which is named with a mark within it is returned by a function which is ahead of its line");
      check (the_Second.n = 2 and the_Second.v.v = 22,     "so is one which is named with no mark and used with one");
      check (the_Third.n = 3 and the_Third.v.v = 33,       "one which is named with a mark and used with none");
      check (the_Fourth.n = 4 and the_Fourth.v.v = 44,     "and one which is used with a mark of its own too");

      check (seat_of_1 (the_First) = 11,                   "the first is taken by value where it is named from the outermost scope itself");
      check (seat_of_2 (the_Second'unchecked_Access) = 22, "the second by a reference, with no mark");
      check (seat_of_3 (the_Third'unchecked_Access) = 33,  "the third by a pointer, with both marks");
      check (seat_of_4 (the_Fourth) = 44,                  "and the fourth by value, with none");
   end instances_named_from_the_outermost_Scope_or_not;

   finish;
end Tester;
