with
     standard_array_functions.Binding,
     standard_array_functions.gauge,
     standard_array_functions.point,

     Meters,

     swig.Pointers,
     swig.std_Strings,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Functions which take or return a 'std::array'. A pointer or a reference to one is a pointer to the first of its
--  elements, as one to an array of C is; one which is passed by value is given by such a pointer, from which the
--  function of the wrapper makes its argument; and one which is returned by value is put where the caller says, by
--  a last parameter 'Result'. (Until 2026-12-11 each such function was left out, as the interface does not show the
--  type. Found by the patterns of PoDoFo: 'const std::array<double, 4>& GetDomain () const'.) The places of the
--  virtual functions are held against the compiler by './check_vtables'.
--
is
   use standard_array_functions,
       standard_array_functions.Binding,
       interfaces.C,
       Checks;

   use type swig.bool_Array,
            swig.int_Array,
            swig.float_Array,
            swig.double_Array,
            swig.Pointers.double_Pointer;

   package C renames interfaces.C;

   True  : constant swig.bool := swig.bool'Val (1);
   False : constant swig.bool := swig.bool'Val (0);

begin
   by_a_Reference_or_a_Pointer :
   declare
      the_Numbers : aliased swig.double_Array := [1.5, 2.5, 3.5];
      the_Counts  : aliased swig.int_Array    := [10, 20, 30, 40];
      the_Ends    : aliased swig.bool_Array   := [True, True];
      the_Points  : aliased point.Item_Array  := [(x => 1.0, y => 2.0), (x => 4.0, y => 6.0)];
   begin
      check (first (the_Numbers (0)'unchecked_Access) = 1.5,        "a function takes a 'std::array' by a reference, as a pointer to the first of its elements");
      check (last  (the_Numbers (0)'unchecked_Access) = 3.5,        "by a pointer");
      check (last  (null) = -1.0,                                   "which may be null");
      check (taken (the_Numbers (0)'unchecked_Access) = 2.5,        "and by a reference to what may be moved from");

      fill (the_Numbers (0)'unchecked_Access, the_with => 7.0);
      check (the_Numbers = [7.0, 7.0, 7.0],                         "C++ writes the elements of the caller through one which is not constant");

      check (chosen (the_Counts (0)'unchecked_Access,
                     the_Ends   (0)'unchecked_Access) = 50,         "two of them, of whole numbers and of truth values");
      the_Ends (0) := False;
      check (chosen (the_Counts (0)'unchecked_Access,
                     the_Ends   (0)'unchecked_Access) = 40,         "each of which C++ reads as Ada has it");

      check (         edge (the_Numbers (0)'unchecked_Access)              =  7.0
             and then edge (the_Numbers (0)'unchecked_Access, plus => 1.0) =  8.0,
                                                                    "of forms which differ in the length alone the first is bound, and one which Ada tells from it");

      check (reach (the_Points (0)'unchecked_Access) = 3.0,         "one of structures");
      shift (the_Points (0)'unchecked_Access, by => 10.0);
      check (         the_Points (0).x = 11.0
             and then the_Points (1).x = 14.0
             and then the_Points (1).y = 6.0,                       "which C++ writes");
   end by_a_Reference_or_a_Pointer;

   by_Value :
   declare
      the_Three  : aliased swig.double_Array := [1.0, 2.0, 4.0];
      the_Two    : aliased swig.double_Array := [3.0, 8.0];
      the_Pair   : aliased swig.int_Array    := [30, 12];
      the_Shorts : aliased swig.short_Array  := [1, 2, 3];
      the_Chars  : aliased C.char_array      := ['c', 'e'];
      the_Points : aliased point.Item_Array  := [(x => 1.0, y => 2.0), (x => 4.0, y => 6.0)];
   begin
      --  Each function clears its own 'std::array', so that of the caller shows whether it was given a copy.
      --
      check (         total (the_Three (0)'unchecked_Access) = 7.0
             and then the_Three = [1.0, 2.0, 4.0],                  "a 'std::array' is passed by value: C++ has its own, and that of the caller is as it was");
      check (         width (the_Two (0)'unchecked_Access) = 5.0
             and then the_Two = [3.0, 8.0],                         "one which C++ takes in two registers");
      check (both (the_Pair (0)'unchecked_Access) = 42,             "one which it takes in one");
      check (mixed (100,
                    the_Shorts (0)'unchecked_Access,
                    C.Strings.to_chars_ptr (the_Chars'unchecked_Access),
                    1000) = 1112,                                   "two among other arguments");
      check (across (the_Points (0)'unchecked_Access) = 4.0,        "and one of structures");
   end by_Value;

   returned_by_Value :
   declare
      the_Wide   : aliased swig.double_Array (0 .. 4) := [others => -1.0];
      the_Two    : aliased swig.double_Array          := [9.0, 5.0];
      the_Half   : aliased swig.double_Array (0 .. 1) := [others => 0.0];
      the_Four   : aliased swig.int_Array    (0 .. 3) := [others => 0];
      the_Floats : aliased swig.float_Array  (0 .. 1) := [others => 0.0];
      the_Points : aliased point.Item_Array  (0 .. 1) := [others => (x => 0.0, y => 0.0)];
   begin
      made (the_Wide (1)'unchecked_Access);
      check (the_Wide = [-1.0, 1.0, 2.0, 3.0, -1.0],                "a function which returns a 'std::array' by value puts it where the caller says, and writes no more");

      halved (the_Two (0)'unchecked_Access, Result => the_Half (0)'unchecked_Access);
      check (         the_Half = [4.5, 2.5]
             and then the_Two  = [9.0, 5.0],                        "one which C++ returns in two registers, from one which is passed by value");

      halved (the_Two (0)'unchecked_Access, Result => the_Two (0)'unchecked_Access);
      check (the_Two = [4.5, 2.5],                                  "the result may take the place of the argument");

      counted (5, the_Four (0)'unchecked_Access);
      check (the_Four = [5, 6, 7, 8],                               "one which is declared constant");

      pair_of (1.5, the_Floats (0)'unchecked_Access);
      check (the_Floats = [1.5, 2.0],                               "one which C++ returns in one register");

      ends_of (10.0, the_Points (0)'unchecked_Access);
      check (         the_Points (0).x = 10.0
             and then the_Points (0).y = 11.0
             and then the_Points (1).x = 12.0
             and then the_Points (1).y = 13.0,                      "and one of structures");
   end returned_by_Value;

   returned_by_a_Reference :
   declare
      use swig.Pointers.c_double_Pointers;

      the_Kept    : constant swig.Pointers.double_Pointer := kept;
      the_Held    : constant swig.Pointers.double_Pointer := held;
      the_Second  : constant swig.Pointers.double_Pointer := the_Kept + 1;
      the_Corners : constant point.Item_Array             := point.C_Pointers.Value (corners, Length => 2);
   begin
      check (Value (the_Kept, 3) = [4.0, 5.0, 6.0],                 "a function which returns a reference to a 'std::array' gives a pointer to the first of its elements");
      check (the_Held = the_Kept,                                   "and so does one which returns a pointer to it");

      the_Kept  .all := 40.0;
      the_Second.all := 50.0;
      check (         kept_at (0) = 40.0
             and then kept_at (1) = 50.0
             and then kept_at (2) =  6.0,                           "through which Ada writes what C++ holds");
      check (first (the_Kept) = 40.0,                               "and which is given to a function that takes one");

      check (         the_Corners (0).x = 1.0
             and then the_Corners (1).y = 4.0,                      "one of structures is returned so");
   end returned_by_a_Reference;

   of_Strings :
   declare
      use swig.std_Strings;

      the_Words  : aliased std_string_Array (0 .. 1) := [others => to_std_String];
      the_Joined : aliased std_String                := to_std_String;
   begin
      --  A string is constructed by C++, so the array of the caller holds strings which are constructed, and the
      --  result takes their place.
      --
      words (the_Words (0)'unchecked_Access);
      check (         to_Ada (the_Words (0)) = "one"
             and then to_Ada (the_Words (1)) = "three",             "a 'std::array' of strings is returned by value, in the place of the strings of the caller");
      check (         letters (the_Words (0)'unchecked_Access) = 8
             and then to_Ada (the_Words (1)) = "three",             "is passed by value, which copies each string");

      assign (the_Words (0), to_C ("two"));
      joined (the_Words (0)'unchecked_Access, the_Joined'unchecked_Access);
      check (to_Ada (the_Joined) = "two-three",                     "and by a reference");

      destruct (the_Words (0));
      destruct (the_Words (1));
      destruct (the_Joined);
   end of_Strings;

   through_a_Typedef :
   declare
      the_Reals  : aliased triple := [2.0, 4.0, 8.0];
      the_Result : aliased triple := [others => 0.0];
   begin
      --  A typedef of an instance is a typedef of its array, a type of Ada (see the case 'standard_array_typedefs'):
      --  a pointer to it is one to that array, and by value it is the array.
      --
      check (middle (the_Reals'unchecked_Access) = 4.0,             "an instance which a typedef names is taken by a pointer to the typedef, which is its array");
      check (summed (the_Reals) = 14.0,                             "by value as that array");

      tripled (5.0, the_Result'unchecked_Access);
      check (the_Result = [5.0, 10.0, 15.0],                        "and is returned through a pointer to it");
   end through_a_Typedef;

   the_Functions_of_a_Class :
   declare
      use swig.Pointers.c_double_Pointers;

      the_Coords : aliased swig.double_Array := [10.0, 20.0, 30.0, 40.0];
      the_Extend : aliased swig.bool_Array   := [False, True];
      the_Domain : aliased swig.double_Array := [0.25, 0.75];
      the_Others : aliased swig.double_Array := [5.0, 6.0, 7.0, 8.0];

      the_Gauge  : aliased gauge.Item        := gauge.construct (the_Coords (0)'unchecked_Access,
                                                                 the_Extend (0)'unchecked_Access,
                                                                 the_Domain (0)'unchecked_Access);
      the_Plain  : aliased gauge.Item        := gauge.construct;

      got_Domain : aliased swig.double_Array (0 .. 1) := [others => 0.0];
      got_Bounds : aliased swig.double_Array (0 .. 1) := [others => 0.0];
      got_Limits : aliased swig.int_Array    (0 .. 1) := [others => 0];
   begin
      check (Value (gauge.coords (the_Gauge'Access), 4) = the_Coords,
                                                                    "a constructor takes 'std::array's by a reference, and a function of the class returns one so");
      check (swig.Pointers.c_bool_Pointers.Value (gauge.extend (the_Gauge'Access), Length => 2) = the_Extend,
                                                                    "one of truth values");
      gauge.domain (the_Gauge, got_Domain (0)'unchecked_Access);
      check (got_Domain = the_Domain,                               "the constructor takes one by value, and a function of the class returns it by value");

      gauge.set_coords (the_Gauge, the_Others (0)'unchecked_Access);
      check (Value (gauge.coords (the_Gauge'Access), 4) = the_Others,
                                                                    "a function of the class takes one by a reference");

      gauge.limits (got_Limits (0)'unchecked_Access);
      check (got_Limits = [10, 20],                                 "a static function returns one by value");
      check (gauge.widest (got_Limits (0)'unchecked_Access) = 10,   "and takes one by a reference");

      check (gauge.weigh (the_Plain'Access, the_Coords (0)'unchecked_Access) = 60.0,
                                                                    "a virtual function which takes one by a reference is called through the vtable");
      check (gauge.scale (the_Plain'Access, the_Domain (0)'unchecked_Access) = 0.1875,
                                                                    "one which takes one by value is called by its function of the wrapper");
      gauge.bounds (the_Plain, got_Bounds (0)'unchecked_Access);
      check (got_Bounds = [1.0, 4.0],                               "and so is one which returns one by value");
      check (gauge.after (the_Plain'Access) = 7,                    "what follows them in the vtable is in its place, and a form which is left out keeps its own");

      gauge.destruct_0 (the_Gauge);
      gauge.destruct_0 (the_Plain);
   end the_Functions_of_a_Class;

   overridden_in_Ada :
   declare
      the_Meter : aliased Meters.Item;
   begin
      check (weigh_of (the_Meter'unchecked_Access, 1.0, 2.0, 3.0) = 600.0,
                                                                    "C++ calls a function of Ada which overrides one that takes a 'std::array' by a reference");
      check (scale_of (the_Meter'unchecked_Access, 3.0, 4.0) = 7.0, "one which takes one by value, through the director of the class");
      check (bounds_of (the_Meter'unchecked_Access) = 100.0,        "and one which returns one by value");
      check (after_of (the_Meter'unchecked_Access) = 7,             "what is not overridden is as the class has it");
      check (the_Meter.Calls = 3,                                   "each with the object of Ada");

      gauge.destruct_0 (gauge.Item (the_Meter));
   end overridden_in_Ada;

   given_to_Cpp :
   begin
      check (apply (Meters.smallest'Access, 3.0, 1.0, 2.0) = 1.0,   "a function of Ada which takes one by a reference is given to C++");
      check (apply (longest'Access,         3.0, 1.0, 2.0) = 3.0,   "and so is a function of the binding");
   end given_to_Cpp;

   an_array_of_arrays :
   declare
      type Cells is array (interfaces.C.size_t range 0 .. 1, interfaces.C.size_t range 0 .. 2) of aliased interfaces.C.double
        with Convention => C;

      the_Cells : aliased Cells := [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]];
   begin
      --  (Until 2026-12-18 the function was left out, with a warning.)
      --
      check (cell (the_Cells (0, 0)'unchecked_Access) = 6.0,        "a reference to an array of arrays is a pointer to the first of its elements");
   end an_array_of_arrays;

   finish;
end Tester;
