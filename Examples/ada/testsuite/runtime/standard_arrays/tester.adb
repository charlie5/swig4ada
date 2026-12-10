with
     standard_arrays.Binding,
     standard_arrays.plain,
     standard_arrays.span,
     standard_arrays.pixel,
     standard_arrays.named,
     standard_arrays.sized_3,
     standard_arrays.shape,
     standard_arrays.solid,
     standard_arrays.holder,
     standard_arrays.point,

     Boxes,

     swig.Pointers,
     swig.std_Strings,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Objects of 'std::array', which a class or the program holds: each is bound as the array which it is laid out as,
--  a member in its place and a variable by its symbol. (Until 2026-12-11 such a member was left out, as the interface
--  does not show its type, and its class was one which C++ alone makes; such a variable was not bound. Found by the
--  'PdfColor' of PoDoFo, which holds six numbers.) The layout of each class is held against the compiler by its
--  wrapper, and how each is passed by './check_calls'.
--
is
   use standard_arrays,
       standard_arrays.Binding,
       interfaces.C,
       Checks;

   use type swig.bool,
            swig.double_Array,
            swig.Pointers.double_Pointer,
            standard_arrays.point.Pointer;

   package C renames interfaces.C;

   True  : constant swig.bool := swig.bool'Val (1);
   False : constant swig.bool := swig.bool'Val (0);

begin
   the_Members_of_a_Structure :
   declare
      the_Plain : aliased plain.Item := made;
   begin
      check (plain.Item'Size / 8 = Integer (size_of_plain),         "a structure whose members are 'std::array's is of the size of its class");
      check (the_Plain.tag = 'x' and the_Plain.last = 42,           "and what is before them and after them is in its place");

      check (         the_Plain.parts (0) = 1.0
             and then the_Plain.parts (1) = 2.0
             and then the_Plain.parts (2) = 3.0,                    "a 'std::array' of numbers is read as an array");
      check (the_Plain.sides (2) = 6.0,                             "one which a typedef names");
      check (         the_Plain.grid (0, 2) = 3.0
             and then the_Plain.grid (1, 0) = 4.0,                  "one whose elements are 'std::array's in turn, as an array of two dimensions");
      check (         the_Plain.ends (1).x = 3.5
             and then the_Plain.ends (1).y = 4.5,                   "one of structures");
      check (         the_Plain.counts'Length = 3
             and then the_Plain.counts (2) = 9,                     "one whose length is an expression");
      check (the_Plain.rows (1, 2) = 12,                            "an array of them");
      check (the_Plain.every (2, 1) = 201,                          "an array of them which a typedef names");
      check (String'(C.Strings.Value (the_Plain.names (1))) = "second",
                                                                    "one of strings of C");
      check (         the_Plain.flags (0) = True
             and then the_Plain.flags (1) = False,                  "one of truth values");

      the_Plain.parts (1)    := 20.0;
      the_Plain.grid  (1, 2) := 60.0;
      the_Plain.ends  (0)    := (x => 10.0, y => 20.0);
      the_Plain.every (1, 0) := 7;
      the_Plain.last         := 43;

      check (sum_of_parts (the_Plain'unchecked_Access) = 24.0,      "C++ reads what Ada writes of one");
      check (cell_of (the_Plain'unchecked_Access, 1, 2) = 60.0,     "of one of two dimensions");
      check (end_of (the_Plain'unchecked_Access, 0) = 30.0,         "of one of structures");
      check (         pair_of (the_Plain'unchecked_Access, 1, 0) = 7
             and then last_of (the_Plain'unchecked_Access) = 43,    "and of what follows them");
      check (last_by_value (the_Plain) = 43 + 9,                    "such a structure is passed by value");
   end the_Members_of_a_Structure;

   small_Structures :
   declare
      the_Span  : constant span .Item := widened ((ends => [2.0, 5.0]), by => 1.0);
      the_Pixel : constant pixel.Item := moved   ((place => [1.0, 2.0],   colour => [10, 20, 30, 40]), by => 0.5);
   begin
      --  Each is small enough to be passed in registers, as C++ passes a class which holds a 'std::array'.
      --
      check (         the_Span.ends (0) = 1.0
             and then the_Span.ends (1) = 6.0,                      "a structure of one 'std::array' of two numbers is passed and returned by value");
      check (length (the_Span) = 5.0,                               "and is passed alone");
      check (         the_Pixel.place  (0) = 1.5
             and then the_Pixel.place  (1) = 1.5
             and then the_Pixel.colour (0) = 10
             and then the_Pixel.colour (3) = 255,                   "so is one of two, whose elements differ");
   end small_Structures;

   a_Structure_which_is_constructed :
   declare
      the_Named : aliased named.Item := named.construct;
   begin
      --  Its elements are strings, which C++ constructs: so it is constructed by C++, and is a limited record.
      --
      check (         swig.std_Strings.to_Ada (the_Named.words (0)) = "one"
             and then swig.std_Strings.to_Ada (the_Named.words (2)) = "three",
                                                                    "a 'std::array' of strings is constructed by C++, and read by Ada");
      check (the_Named.count = 3,                                   "and what follows it is in its place");

      swig.std_Strings.assign (the_Named.words (1), to_C ("second"));

      check (         String'(C.Strings.Value (word_of (the_Named'unchecked_Access, 1))) = "second"
             and then count_of (the_Named'unchecked_Access) = 3,    "C++ reads the string which Ada assigns to one of them");

      named.destruct (the_Named);
   end a_Structure_which_is_constructed;

   an_Instance_of_a_Template :
   declare
      the_Three : constant sized_3.Item := three;
   begin
      check (         the_Three.values'Length = 3
             and then the_Three.values (2) = 0.75
             and then the_Three.count = 3,                          "a 'std::array' whose length is a parameter of its template");
   end an_Instance_of_a_Template;

   a_Class_with_virtual_Functions :
   declare
      the_Shape : aliased shape.Item := shape.construct;
      the_Box   : aliased Boxes.Item := (shape.construct with null record);
   begin
      check (         the_Shape.sides (0) = 2.0
             and then the_Shape.sides (1) = 3.0
             and then the_Shape.seen = 9,                           "a class with virtual functions has its 'std::array' in its place, and what follows one which is not public");
      check (shape.kept_sum (the_Shape'Access) = 6.0,               "and the one which is not public keeps its storage");

      the_Shape.sides (1) := 5.0;
      check (         shape.area (the_Shape'Access) = 10.0
             and then area_of (the_Shape'unchecked_Access) = 10.0,  "its virtual function reads what Ada writes of it");

      the_Box.sides (0) := 4.0;
      check (area_of (the_Box'unchecked_Access) = 120.0,            "a type of Ada which is derived from it reads its members, where C++ dispatches to it");

      shape.destruct_0 (the_Shape);
      shape.destruct_0 (shape.Item (the_Box));
   end a_Class_with_virtual_Functions;

   a_derived_Class :
   declare
      use swig.Pointers.c_double_Pointers,
          standard_arrays.point.C_Pointers;

      the_Solid   : aliased solid.Item                := solid.construct;
      the_Edges   : constant swig.Pointers.double_Pointer := solid.edges   (the_Solid'Access);
      the_Corners : constant point.Pointer               := solid.corners (the_Solid'Access);
   begin
      --  C++ places the members of a derived class, so each is reached by a function, which for a 'std::array'
      --  gives a pointer to the first of its elements, as that of an array does.
      --
      check (         the_Edges /= null
             and then Value (the_Edges, 3) = [1.0, 2.0, 3.0],       "a 'std::array' of a derived class is read through a pointer to its first element");
      check (         the_Corners /= null
             and then point.Pointer'(the_Corners + 1).x = 3.0
             and then point.Pointer'(the_Corners + 1).y = 4.0,      "so is one of structures");

      swig.Pointers.double_Pointer'(the_Edges + 2).all := 30.0;
      the_Corners.all                                  := (x => 10.0, y => 20.0);

      check (         edge_of   (the_Solid'unchecked_Access, 2) = 30.0
             and then corner_of (the_Solid'unchecked_Access, 0) = 30.0,
                                                                    "and is written through it, as C++ then reads");
      check (         solid.faces (the_Solid'Access) = 6
             and then the_Solid.sides (0) = 2.0
             and then solid.area (the_Solid'Access) = 2.0 * (2.0 + 60.0 + 30.0),
                                                                    "what follows them is read, and the members of its base, and its virtual function is called");

      solid.destruct_0 (the_Solid);
   end a_derived_Class;

   Variables :
   begin
      check (         totals (0) = 1
             and then totals (2) = 3,                               "a variable which is a 'std::array' is read as an array");

      totals (1) := 20;
      check (sum_of_totals = 24,                                    "and written, as C++ then reads");

      table (1, 0) := 30;
      check (         table (0, 1) = 2
             and then table_at (1, 0) = 30,                         "one whose elements are 'std::array's is an array of two dimensions");

      check (         limits (0) = 10
             and then limits (1) = 20,                              "a constant one has its value");
      check (         bounds (1) = 1.5
             and then bound_at (1) = 1.5,                           "and one which has a symbol is read through it");

      corners (1).x := 30.0;
      check (         corners (0).y = 2.0
             and then corner_x (1) = 30.0,                          "one of a namespace is read and written");

      holder.counts (3) := 10;
      check (         holder.counts (0) = 4
             and then count_at (3) = 10,                            "and so is a static member of a class");
   end Variables;

   finish;
end Tester;
