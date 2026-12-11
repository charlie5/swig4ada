with
     standard_array_typedefs.Binding,
     standard_array_typedefs.colour,
     standard_array_typedefs.fine,
     standard_array_typedefs.gauge,
     standard_array_typedefs.holder,
     standard_array_typedefs.int_shelf,
     standard_array_typedefs.point,
     standard_array_typedefs.Pointers,
     standard_array_typedefs.segment,

     Meters,

     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  Typedefs of a 'std::array'. Each is a typedef of the array which an object of it is laid out as, and is bound as
--  the typedef of an array of C is: a type of Ada which is that array. What is declared with it is of its type, a
--  pointer or a reference to it is a pointer to that array, a function which takes one by value takes the array
--  (which Ada gives by its address, and the function of the wrapper copies), and one which returns one by value puts
--  it where the caller says. (Until 2026-12-11 such a typedef was a class which is declared and not defined, of which
--  nothing was known. Found by PoDoFo: 'using PdfColorRaw = std::array<double, 6>;'.) The layout of each class and
--  the places of the virtual functions are held against the compiler by the checks of the wrapper and of the suite.
--
is
   use standard_array_typedefs,
       standard_array_typedefs.Binding,
       interfaces.C,
       Checks;

   use type swig.bool,
            point.Item,
            Pointers.triple_Pointer;

   True  : constant swig.bool := swig.bool'Val (1);
   False : constant swig.bool := swig.bool'Val (0);

begin
   the_Types :
   declare
      a_Triple : constant triple := [1.0, 2.0, 3.0];
      a_Vec    : constant vec    := a_Triple;                -- A typedef of the typedef is a subtype of it.
      a_Grid   : constant grid   := [[1, 2, 3], [4, 5, 6]];
      some_Rows : constant rows  := [a_Triple, a_Vec];
   begin
      check (         triple'Length = 3
             and then triple'Size   = 3 * real'Size
             and then a_Triple (2)  = 3.0,                          "a typedef of a 'std::array' is an array type of Ada, of the length and the elements of the instance");
      check (a_Vec = a_Triple,                                      "a typedef of that typedef is a subtype of it");
      check (         grid'Length (1) = 2
             and then grid'Length (2) = 3
             and then grid'Size       = 6 * short'Size
             and then a_Grid (1, 2)   = 6,                          "one of instances of instances is an array of two dimensions");
      check (         rows'Length        = 2
             and then pair_of'Length     = 2
             and then some_Rows (1) (2)  = 3.0,                     "an array of the typedef, and an instance of it, are arrays of that type");
      check (         fixed'Length   = 2
             and then flags'Length   = 4
             and then raw'Length     = 6
             and then store'Length   = 4
             and then segment.Item'Length = 2,                      "of whole numbers, of truth values, of a class, of a template instance and of structures");
   end the_Types;

   the_Members :
   declare
      the_Holder : aliased holder.Item := holder.construct;
   begin
      fill_holder (the_Holder'unchecked_Access);

      check (         the_Holder.t = [1.0, 2.0, 3.0]
             and then the_Holder.v = [4.0, 5.0, 6.0]
             and then the_Holder.c = 'c',                           "a member which is declared with the typedef is of its type, in its place");
      check (the_Holder.g = [[1, 2, 3], [4, 5, 6]],                 "one of two dimensions");
      check (         the_Holder.r (1) = [13.0, 14.0, 15.0]
             and then the_Holder.p (0) = [20.0, 21.0, 22.0]
             and then the_Holder.q (1) = [33.0, 34.0, 35.0],        "an array of the typedef, an instance of it by a typedef and one which is written");
      check (         the_Holder.f       = [True, False, False, True]
             and then the_Holder.s (1).y = 4
             and then the_Holder.last    = 'z',                     "truth values, structures, and what follows them");

      the_Holder.t        := [100.0, 0.0, 200.0];
      the_Holder.g (1, 2) := 7;
      the_Holder.q (1)    := the_Holder.t;
      the_Holder.f (3)    := False;

      check (sum_of_holder (the_Holder'unchecked_Access) = 100.0 + 200.0 + 5.0 + 7.0 + 13.0 + 22.0 + 0.0 + 0.0 + 4.0 + 1000.0,
                                                                    "C++ reads what Ada writes to each");
      holder.destruct_0 (the_Holder);
   end the_Members;

   the_Variables :
   begin
      check (origin = [1.5, 2.5, 3.5],                              "a constant which is declared with the typedef has its value");
      check (         limits   = [10, 20]
             and then the_grid = [[1, 2, 3], [4, 5, 6]],            "one which is constant by its typedef, and one of two dimensions");
      check (         shared          = [4.0, 5.0, 6.0]
             and then shared_pair (1) = [4.0, 5.0, 6.0],            "a variable of the program is of the type of its typedef");

      shared (0)          := 10.0;
      shared_pair (1) (2) := 60.0;
      check (shared_sum = 10.0 + 5.0 + 6.0 + 60.0,                  "which C++ reads as Ada writes it");
   end the_Variables;

   by_a_Reference_or_a_Pointer :
   declare
      the_Triple  : aliased triple       := [1.5, 2.5, 3.5];
      the_Grid    : aliased grid         := [[1, 2, 3], [4, 5, 60]];
      the_Segment : aliased segment.Item := [(x => 1, y => 2), (x => 10, y => 20)];
      the_Fixed   : aliased fixed        := [3, 10];
      the_Pair    : aliased pair_of      := [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]];
   begin
      check (middle  (the_Triple'unchecked_Access) = 2.5,           "a function takes the typedef by a reference, as a pointer to the array");
      check (last_of (the_Triple'unchecked_Access) = 3.5,           "by a pointer");
      check (last_of (null) = -1.0,                                 "which may be null");

      scale (the_Triple'unchecked_Access, by => 2.0);
      check (the_Triple = [3.0, 5.0, 7.0],                          "C++ writes the array of the caller through one which is not constant");

      check (         corner  (the_Grid'unchecked_Access)    = 60
             and then reach   (the_Segment'unchecked_Access) = 9
             and then span    (the_Fixed'unchecked_Access)   = 7
             and then of_pair (the_Pair'unchecked_Access)    = 6.0, "one of two dimensions, of structures, a constant one, and one of the typedef");
   end by_a_Reference_or_a_Pointer;

   by_Value :
   declare
      the_Triple : constant triple := [1.0, 2.0, 4.0];
      the_Vec    : constant vec    := [2.0, 3.0, 4.0];
      the_Flags  : constant flags  := [True, False, True, True];
      the_Grid   : constant grid   := [[10, 2, 3], [4, 5, 6]];
   begin
      check (summed (the_Triple) = 7.0,                             "a function takes the typedef by value, as the array itself");
      check (the_Triple = [1.0, 2.0, 4.0],                          "which it has a copy of: the array of the caller is as it was");
      check (summed (origin) = 7.5,                                 "a constant is given");
      check (summed ([0.5, 0.25, 0.25]) = 1.0,                      "and a value which is written where it is given");
      check (         of_vec  (the_Vec)   = 24.0
             and then counted (the_Flags) = 3
             and then of_grid (the_Grid)  = 16,                     "a typedef of the typedef, truth values, and two dimensions");
      check (mixed (1, the_Triple, 0.5, the_Flags, 'c') = 1.0 + 7.0 + 0.5 + 1000.0 + 10000.0,
                                                                    "two among other arguments");
   end by_Value;

   returned_by_Value :
   declare
      the_Triple  : aliased triple       := [others => 0.0];
      the_Grid    : aliased grid         := [others => [others => 0]];
      the_Segment : aliased segment.Item := [others => (x => 0, y => 0)];
      the_Rows    : aliased rows         := [others => [others => -1.0]];
   begin
      tripled (2.0, the_Triple'unchecked_Access);
      check (the_Triple = [2.0, 4.0, 6.0],                          "a function which returns the typedef by value puts it where the caller says");

      a_grid (10, the_Grid'unchecked_Access);
      check (the_Grid = [[10, 11, 12], [13, 14, 15]],               "one of two dimensions");

      a_segment (3, 4, the_Segment'unchecked_Access);
      check (         the_Segment (0) = (x => 3, y => 4)
             and then the_Segment (1) = (x => 4, y => 5),           "one of structures");

      swapped (the_Triple, the_Triple'unchecked_Access);
      check (the_Triple = [6.0, 4.0, 2.0],                          "the result may take the place of the argument");

      tripled (1.0, the_Rows (1)'unchecked_Access);
      check (         the_Rows (0) = [-1.0, -1.0, -1.0]
             and then the_Rows (1) = [ 1.0,  2.0,  3.0],            "or be an element of an array of them: no more is written");
   end returned_by_Value;

   returned_by_a_Reference :
   declare
      the_Kept : constant Pointers.triple_Pointer := kept;
   begin
      check (the_Kept.all = [7.0, 8.0, 9.0],                        "a function which returns the typedef by a reference returns a pointer to the array");
      check (held = the_Kept,                                       "which is the one that a pointer gives");

      the_Kept (1) := 80.0;
      check (kept_at (1) = 80.0,                                    "Ada writes what C++ holds through it");
   end returned_by_a_Reference;

   arrays_of_them :
   declare
      the_Rows   : aliased rows              := [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]];
      the_Pair   : aliased pair_of           := [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]];
      the_Triple : aliased triple            := [1.0, 2.0, 4.0];
      the_Four   : aliased swig.double_Array := [1.0, 2.0, 3.0, 4.0];
   begin
      check (of_rows (the_Rows (0)'unchecked_Access) = 4.0,         "a parameter which is an array of the typedef is a pointer to the first of them");
      check (of_two  (the_Pair (0)'unchecked_Access) = 9.0,         "and so is a reference to an instance of them which no typedef names");
      check (unnamed (the_Triple (0)'unchecked_Access) = 7.0,       "the instance as it is written is a pointer to its first element still, which an array of the typedef gives");
      check (of_plain (the_Rows (0) (0)'unchecked_Access) = 5.0,    "as is an array of such instances");

      check (         form (the_Triple)                       = 1
             and then form (the_Triple'unchecked_Access, 0)   = 2
             and then form (flags'[others => True])           = 3
             and then form (the_Pair'unchecked_Access)        = 4
             and then form (the_Four (0)'unchecked_Access)    = 5,  "forms of a function are told apart by the types of the typedefs");
   end arrays_of_them;

   of_a_Class_and_a_Template :
   declare
      the_Colour : aliased colour.Item    := colour.construct;
      the_Shelf  : aliased int_shelf.Item := (kept => [1, 2, 3, 4], used => 4);
      the_Half   : aliased raw            := [others => 0.0];
      also_Half  : constant also          := [others => 0.5];     -- A typedef of the typedef, of the class too.
   begin
      check (         the_Colour.values (0) = 0.1
             and then the_Colour.values (5) = 0.6
             and then the_Colour.count      = 6,                    "a typedef which a class declares is an array type, and the member of it is in its place");
      check (colour.whole (the_Colour).all (2) = 0.3,               "a function of the class returns it by a reference");
      check (abs (colour.total (the_Colour, the_Colour.values) - 2.1) < 1.0e-9,
                                                                    "and takes it by value");
      check (the_Colour.values (0) = 0.1,                           "leaving the member which it was given as it was");

      colour.halved (the_Colour, the_Half'unchecked_Access);
      check (         the_Half (1) = 0.1
             and then the_Half (5) = 0.3,                           "and returns it by value");
      check (colour.total (the_Colour, also_Half) = 3.0,            "a typedef of it is a subtype");
      check (colour.unit = [1.0, 1.0, 1.0, 1.0, 1.0, 1.0],          "a static member of it is of its type");

      check (         int_shelf.sum   (the_Shelf, the_Shelf.kept)  = 10
             and then int_shelf.whole (the_Shelf).all (3)          = 4,
                                                                    "a typedef of a template instance, whose length is an argument, is an array of that length");
      colour   .destruct_0 (the_Colour);
      int_shelf.destruct_0 (the_Shelf);
   end of_a_Class_and_a_Template;

   virtual_Functions :
   declare
      the_Place  : aliased triple     := [10.0, 20.0, 30.0];
      the_Marks  : constant flags     := [False, True, True, False];
      the_Gauge  : aliased gauge.Item := gauge.construct (the_Place'unchecked_Access, the_Marks);
      the_Plain  : aliased gauge.Item := gauge.construct;
      the_Spread : aliased triple     := [others => 0.0];
   begin
      check (         the_Gauge.place = the_Place
             and then the_Gauge.marks = the_Marks,                  "a constructor takes one by a reference and one by value, and the members of the class are of their types");
      check (         the_Plain.place = [1.0, 2.0, 3.0]
             and then the_Plain.marks = [True, False, True, False], "as C++ initialises them");

      check (gauge.weigh (the_Plain'Access, [1.0, 2.0, 3.0]) = 6.0, "a virtual function which takes the typedef by value is called by its function of the wrapper");

      gauge.spread (the_Gauge, 2.0, the_Spread'unchecked_Access);
      check (the_Spread = [20.0, 40.0, 60.0],                       "and so is one which returns it by value");
      check (gauge.read (the_Plain'Access, the_Place'unchecked_Access) = 30.0,
                                                                    "one which takes it by a reference is called through the vtable");
      check (gauge.after (the_Plain'Access) = 7,                    "what follows them in the vtable is in its place");
      check (gauge.unit = [1.0, 0.0, 0.0],                          "a static member of the class");

      gauge.destruct_0 (the_Gauge);
      gauge.destruct_0 (the_Plain);
   end virtual_Functions;

   a_derived_Class :
   declare
      use Pointers.C_triple_Pointers;

      the_Fine : aliased fine.Item := fine.construct;
   begin
      check (         fine.more (the_Fine'Access).all = [0.5, 0.25, 0.125]
             and then fine.extra (the_Fine'Access)    = 42,         "a member of a class which C++ places is reached by a pointer to its array");

      fine.more (the_Fine'Access) (1) := 9.0;
      check (fine.more (the_Fine'Access).all = [0.5, 9.0, 0.125],   "through which Ada writes it");

      declare
         the_Both : constant triple_Array := Value (fine.both (the_Fine'Access), Length => 2);
      begin
         check (         the_Both (0) = [1.0, 2.0, 3.0]
                and then the_Both (1) = [4.0, 5.0, 6.0],            "one which is an instance of the typedef, by a pointer to the first of them");
      end;

      check (         the_Fine.place = [1.0, 2.0, 3.0]
             and then gauge.weigh (the_Fine'Access, [1.0, 1.0, 1.0]) = 3.0,
                                                                    "and it has the members and the functions of its base");
      fine.destruct_0 (the_Fine);
   end a_derived_Class;

   overridden_in_Ada :
   declare
      the_Meter : aliased Meters.Item;
   begin
      check (weigh_of  (the_Meter'unchecked_Access, 1.0, 2.0, 3.0) = 600.0,
                                                                    "C++ calls a function of Ada which overrides one that takes the typedef by value, through the director");
      check (spread_of (the_Meter'unchecked_Access, 5.0) = 18.0,    "one which returns it by value");
      check (read_of   (the_Meter'unchecked_Access, 1.0, 2.0, 3.0) = 1.0,
                                                                    "and one which takes it by a reference, through the vtable");
      check (after_of  (the_Meter'unchecked_Access) = 7,            "what is not overridden is as the class has it");
      check (the_Meter.Calls = 3,                                   "each with the object of Ada");

      gauge.destruct_0 (gauge.Item (the_Meter));
   end overridden_in_Ada;

   given_to_Cpp :
   begin
      check (apply (Meters.smallest'Access, 3.0, 1.0, 2.0) = 1.0,   "a function of Ada which takes the typedef by a reference is given to C++");
      check (apply (longest'Access,         3.0, 1.0, 2.0) = 3.0,   "and so is a function of the binding");
   end given_to_Cpp;

   finish;
end Tester;
