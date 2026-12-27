with
     arrays.Binding,
     arrays.Vec3,
     arrays.Grid,
     arrays.Board,
     arrays.Rowed,
     arrays.Trailing,
     arrays.Trailed_item,
     arrays.Tail,
     arrays.Kept_rows,
     arrays.Sided,
     arrays.Reaching,
     arrays.trio_ref,
     arrays.table_ref,

     row_Functions,

     swig.Pointers,
     interfaces.C.Strings,
     system,

     Checks;


procedure Tester
--
--  Arrays and pointers, as parameters, results, members and variables,
--  the standard types which the other cases do not use, and variables of C++.
--
is
   use arrays,
       arrays.Binding,
       interfaces.C,
       Checks;

   use type swig.bool,
            swig.long_long,
            swig.Pointers.int_Pointer;

   True  : constant swig.bool := swig.bool'Val (1);
   False : constant swig.bool := swig.bool'Val (0);

begin
   parameters :
   declare
      Three  : aliased swig.int_Array    := [1, 2, 3];
      Values : aliased swig.double_Array := [0.5, 1.5, 2.0];
      Vecs   : aliased Vec3.Item_Array   := [(v => [1.0, 0.0, 0.0]),
                                             (v => [4.0, 0.0, 0.0])];
   begin
      check (sum3 (Three (0)'unchecked_Access) = 6,                 "an array of a fixed length is passed");
      check (total (Values (0)'unchecked_Access, 3) = 4.0,          "a pointer to constant values, with their count");

      scale (Values (0)'unchecked_Access, 3, 2.0);
      check (Values (2) = 4.0,                                      "C++ changes an array of the caller");

      check (length2 ((v => [1.0, 2.0, 2.0])) = 9.0,                "a structure with an array member is passed by value");
      check (unit (1).v (1) = 1.0 and unit (1).v (0) = 0.0,         "and returned by value");
      check (sum_vecs (Vecs (0)'unchecked_Access, 2) = 5.0,         "an array of structures is passed");
   end parameters;

   members :
   declare
      the_Grid : aliased Grid.Item;
   begin
      grid_fill (the_Grid'unchecked_Access, 10);

      check (the_Grid.cells (0, 0) = 10,                            "an array of two dimensions: its first element");
      check (the_Grid.cells (0, 2) = 12,                            "the last of its first row");
      check (the_Grid.cells (1, 0) = 13,                            "the first of its second row");
      check (the_Grid.cells (1, 2) = 15,                            "its last element");

      the_Grid.cells (1, 1) := 100;
      check (grid_sum (the_Grid'unchecked_Access) = 161,            "C++ reads what Ada wrote to it");

      check (to_Ada (the_Grid.label) = "g",                         "the member which follows it is where C++ has it");
      check (the_Grid.corners (1).v (2) = 9.0,                      "as is an array of structures");
   end members;

   pointers :
   declare
      the_Values : aliased swig.Pointers.int_Pointer;
      the_Count  : aliased int := 0;
      the_Name   : aliased Strings.chars_ptr;
      the_Entry  : aliased swig.Pointers.int_Pointer := table_start;
   begin
      get_table (the_Values'unchecked_Access, the_Count'unchecked_Access);
      check (the_Count = 4,                                         "a count is returned through a pointer");
      check (the_Values = table_start,                              "a pointer is returned through a pointer to it");
      check (the_Values.all = 2,                                    "and points to the values of C++");

      next_entry (the_Entry'unchecked_Access);
      check (the_Entry.all = 4,                                     "a pointer is changed through a reference to it");

      get_name (the_Name'unchecked_Access);
      check (String'(Strings.Value (the_Name)) = "table",           "a string is returned through a pointer");
   end pointers;

   text :
   declare
      the_Buffer : aliased char_array := [0 .. 15 => nul];
      the_Text   :         Strings.chars_ptr := Strings.new_String ("banana");
   begin
      check (write_text (Strings.to_chars_ptr (the_Buffer'unchecked_Access), 16) = 7,   "C++ writes text to a buffer of the caller");
      check (to_Ada (the_Buffer) = "written",                       "which Ada reads");
      check (count_char (the_Text, 'a') = 3,                        "a character is passed");

      Strings.free (the_Text);
   end text;

   standard_types :
   declare
      the_Flag  : aliased swig.bool := False;
      the_Float : aliased c_float   := 5.0;
   begin
      check (negate (False) = True and negate (True) = False,       "bool");
      check (big (3) = 3_000_000_000,                               "long long");
      check (high_bit (1) = 129,                                    "unsigned char");
      check (half (3.0) = 1.5,                                      "float");
      check (shorten (70_000) = 4_464,                              "short");
      check (mask (16#FF00#, 16#0FF0#) = 16#0F00#,                  "unsigned long");

      toggle (the_Flag'unchecked_Access);
      check (the_Flag = True,                                       "a reference to a bool");

      halve (the_Float'unchecked_Access);
      check (the_Float = 2.5,                                       "a pointer to a float");
   end standard_types;

   the_integer_types_of_POSIX :
   declare
      use type arrays.off_t,
               arrays.time_t,
               arrays.uid_t,
               arrays.ino_t;

      the_Place : aliased arrays.off_t     := 4_000_000_000;
      the_Nodes : aliased arrays.ino_t_array := [7, 16#FFFF_FFFF_FFFF_FFF0#];
   begin
      --  The types which <sys_types.i> declares, in C++. (Until 2026-12-05 each was a type which is not known.)
      --
      check (skip (4_000_000_000, -5) = 3_999_999_995,              "off_t, which is of 64 bits and has a sign");

      advance (the_Place'unchecked_Access, 10);
      check (the_Place = 4_000_000_010,                             "a reference to an off_t");
      check (a_day_after (1_000) = 87_400,                          "time_t");
      check (no_user = arrays.uid_t'Last,                           "uid_t, which has no sign");
      check (node_of (the_Nodes (0)'unchecked_Access, 1) = 16#FFFF_FFFF_FFFF_FFF0#,
                                                                    "a pointer to an array of ino_t, which is of 64 bits and has no sign");
   end the_integer_types_of_POSIX;

   the_integer_types_of_its_Sockets :
   declare
      use type arrays.socklen_t,
               arrays.sa_family_t;

      the_Length : aliased arrays.socklen_t := 4_000_000_000;
   begin
      --  The types which <sys_socket.i> declares, in C++, where the interface includes <sys_types.i> too. (Until
      --  2026-12-27 the tool had no such file, and each was a type which is not known.)
      --
      check (longer (4_000_000_000, 5) = 4_000_000_000,             "socklen_t, which is of 32 bits and has no sign");

      lengthen (the_Length'unchecked_Access, 10);
      check (the_Length = 4_000_000_010,                            "a reference to a socklen_t");
      check (no_family = arrays.sa_family_t'Last,                   "sa_family_t, which is of 16 bits and has no sign");
   end the_integer_types_of_its_Sockets;

   variables :
   begin
      check (limit = 10,                                            "a variable of C++ is read");
      limit := 25;
      check (read_limit = 25,                                       "and C++ sees what Ada writes to it");

      check (weights (2) = 2.5,                                     "an array variable");
      weights (0) := 8.0;
      check (read_weight (0) = 8.0,                                 "which Ada changes");

      check (origin.v (1) = 2.0,                                    "a variable which is a structure");
      check (fixed = 42,                                            "a constant of C++, which has no symbol, by its value");
      check (String'(Strings.Value (title)) = "arrays",             "a variable which is a string");
      check (cursor = table_start,                                  "a variable which is a pointer");

      the_range := 4;
      check (read_range = 4,                                        "a variable whose name is a reserved word of Ada");
   end variables;


   pointers_to_arrays :
   declare
      type Matrix is array (size_t range 0 .. 2, size_t range 0 .. 2)                    of aliased int with Convention => C;
      type Rows   is array (size_t range 0 .. 1, size_t range 0 .. 2)                    of aliased int with Convention => C;
      type Cube   is array (size_t range 0 .. 1, size_t range 0 .. 2, size_t range 0 .. 3) of aliased int with Convention => C;

      the_Matrix : aliased Matrix := [[1, 2, 3], [4, 5, 6], [7, 8, 9]];
      the_Rows   : aliased Rows   := [others => [others => 0]];
      the_Cube   : aliased Cube   := [others => [others => [others => 0]]];
      the_Grid   : aliased Grid.Item;
      the_Board  : aliased Board.Item;
      the_Row    : swig.Pointers.int_Pointer;
   begin
      --  (Until 2026-12-18 each of these functions was left out, with a warning, and the member reserved its storage.)
      --
      check (trace_of (the_Matrix (0, 0)'unchecked_Access) = 15,    "a parameter which is an array of arrays takes a pointer to its first element");

      set_rows (the_Rows (0, 0)'unchecked_Access, 2, 5);
      check (         the_Rows (0, 0) = 5  and then the_Rows (0, 2) = 7
             and then the_Rows (1, 0) = 15 and then the_Rows (1, 2) = 17,
                                                                    "a pointer to an array, which the function writes through");

      the_Cube (1, 2, 3) := 123;
      check (corner_of  (the_Cube   (0, 0, 0)'unchecked_Access) = 123, "an array of arrays of arrays");
      check (sum_of_row (the_Matrix (1, 0)'unchecked_Access)    = 15,  "a reference to an array");

      grid_fill (the_Grid'unchecked_Access, 10);
      the_Row := row_of (the_Grid'unchecked_Access, 1);
      check (         the_Row.all = 13
             and then the_Row = the_Grid.cells (1, 0)'unchecked_Access,
                                                                    "a function which returns a pointer to an array gives the first element of that row");

      point_at (the_Board'unchecked_Access);
      check (the_Board.view.all = 0,                                "a member which is a pointer to an array points to the first element");
      the_Board.view.all := 77;
      check (         the_Board.cells (0, 0) = 77
             and then Board.second (the_Board).all = 100,           "and is written through, as is what a member function returns");
   end pointers_to_arrays;

   --  A variable which is an array of more than one dimension is of a type which states its bounds, and is indexed as
   --  C indexes it. The first dimension of one may have no length. (Until 2026-12-18 the spec of a module with such a
   --  one did not compile.)
   --
   arrays_of_several_Dimensions :
   declare
      use interfaces.C.Strings;
      use type arrays.Tail.Pointer;

      the_Tail : constant arrays.Tail.Pointer := tail_made (4);
   begin
      check (font_rows (1, 2) = 12 and font_rows (2, 7) = 27,       "a constant array of two dimensions whose first has no length is read");
      check (cube (1, 1, 2) = 12.0 and cube (0, 1, 0) = 4.0,        "and one of three");

      cube (1, 0, 1) := 9.5;
      check (cube_at (1, 0, 1) = 9.5 and cube_at (1, 0, 2) = 9.0,   "which is written, as C++ then reads it");

      check (lattice (2, 3) = 23 and lattice_at (1, 2) = lattice (1, 2),
                                                                    "an array of two dimensions whose lengths are both given is read");
      check (String'(Value (name_pairs (1, 0))) = "two" and String'(Value (name_pairs (0, 1))) = "first",
                                                                    "and an array of pointers to strings");

      check (arrays.Tail.Item'Object_Size / 8 = Integer (size_of_tail),
                                                                    "a structure which ends in an array of two dimensions with no first length has its size");
      check (the_Tail /= null and then the_Tail.count = 4 and then tail_at (the_Tail, 3, 2) = 32,
                                                                    "and its members ahead of the array");
      tail_freed (the_Tail);
   end arrays_of_several_Dimensions;

   constant_Functions_within_the_Brackets_of_a_Declarator :
   declare
      the_Rowed : aliased Rowed.Item := Rowed.construct;
   begin
      --  A member function which is constant and returns a pointer to an array, or to a function, has its qualifier
      --  within the brackets of its declarator ('const int (*last () const) [3]'). (Until 2026-12-18 it was a syntax
      --  error, which ended the run.)
      --
      check (         Rowed.last (the_Rowed).all             = 10
             and then rowed_at (Rowed.last (the_Rowed), 2)   = 12,  "a constant member function which returns a pointer to an array gives the first of its row");
      check (         rowed_call (Rowed.chosen (the_Rowed, 1), 5) = 10
             and then rowed_call (Rowed.chosen (the_Rowed, 0), 5) = 15,
                                                                    "and one which returns a pointer to a function gives the function");
   end constant_Functions_within_the_Brackets_of_a_Declarator;

   return_Types_which_follow_an_Arrow :
   declare
      the_Trailing : aliased Trailing.Item;     -- Which its constructor of C++ makes.
      the_Item     : aliased Trailed_item.Item   := trailing_item (7);
   begin
      --  A function whose return type follows an arrow ('auto first () -> int*') is bound as one whose type stands
      --  ahead of it. (Until 2026-12-18 the parser of the core took few types there, and a pointer, a qualifier or
      --  the keyword of a class was a syntax error, which ended the run.)
      --
      check (         Trailing.first          (the_Trailing'Access).all = 1
             and then Trailing.first_constant (the_Trailing'Access).all = 1,
                                                                    "a return type which follows an arrow may be a pointer, and a pointer to a constant");
      check (String'(Strings.Value (Trailing.title (the_Trailing'Access))) = "trailing",
                                                                    "a pointer to characters");
      check (         Trailing.whole (the_Trailing'Access).all        = 1
             and then Trailing.same  (the_Trailing'Access).cells (2)  = 3,
                                                                    "a reference to an array, and to a constant class");
      check (         trailing_call (Trailing.chosen (the_Trailing'Access, 1), 5) = 10
             and then trailing_call (Trailing.chosen (the_Trailing'Access, 0), 5) = 15,
                                                                    "a pointer to a function");
      check (the_Trailing.last.all = 3,                             "a pointer which 'final' follows");
      check (         the_Item.v                             = 7
             and then trailing_same (the_Item'unchecked_Access).v = 7
             and then trailing_count                         = 3,   "a class which is named with its keyword, a pointer to a class, and a constant number");
   end return_Types_which_follow_an_Arrow;

   typedefs_of_References_to_Arrays :
   declare
      use swig.Pointers;
      use type system.Address,
               swig.int_Array;

      Three     : aliased swig.int_Array    := [1, 2, 3];
      Halves    : aliased swig.double_Array := [0.25, 0.5];
      Letters   : aliased char_array        := [0 => 'a', 1 => 'b', 2 => 'c', 3 => 'd'];
      Table     : aliased swig.int_Array    := [1, 2, 3, 4, 5, 6];
      Vecs      : aliased Vec3.Item_Array   := [(v => [1.0, 2.0, 3.0]), (v => [4.0, 5.0, 6.5])];
      Places    : aliased int_pointer_Array := [Three (0)'unchecked_Access, Three (2)'unchecked_Access];
      Shorts    : aliased swig.short_Array  := [20, 30];

      a_Trio    : constant trio_ref .Item   := the_trio;
      a_Table   : constant table_ref.Item   := the_table;
      the_Rows  : constant unshown_ref      := the_unshown;

      the_Kept  : aliased  Kept_rows.Item   := Kept_rows.construct (Three (0)'unchecked_Access, Halves (0)'unchecked_Access, the_Rows);
   begin
      --  A typedef of a reference to an array is a typedef of the pointer to the first of its elements, as a parameter
      --  which is such a reference is. (Until 2026-12-27 it was a structure which is declared and not defined: an
      --  address, of which the compiler was asked what it is wherever no function of the wrapper stands.)
      --
      check (trio_sum (Three (0)'unchecked_Access) = 6,                 "a typedef of a reference to an array is given the first of its elements");
      check (trio_size (Three (0)'unchecked_Access) = 12,               "and is the whole of the array to C++");

      trio_fill (Three (0)'unchecked_Access, 7);
      check (Three = [7, 8, 9],                                         "which C++ writes through it");

      check (pair_sum (Halves (0)'unchecked_Access) = 0.75,             "one to an array of constants");
      check (letters_ends (Strings.to_chars_ptr (Letters'unchecked_Access, nul_Check => Standard.False)) = 97 + 100 * 100,
                                                                        "one to an array of characters, which is the pointer to them");
      check (moved_sum (Three (0)'unchecked_Access) = 24,               "an rvalue reference to an array");
      check (table_corner (Table (0)'unchecked_Access) = 6,             "one to an array of two dimensions");
      check (vecs_last (Vecs (0)'unchecked_Access) = 6.5,               "one to an array of a class");
      check (places_sum (Places (0)'unchecked_Access) = 16,             "one to an array of pointers");
      check (again_sum (Three (0)'unchecked_Access) = 24,               "and a typedef of such a typedef");
      check (given_twice (Three (0)'unchecked_Access) = 14,             "the type itself is the pointer still, after its typedef");

      check (a_Trio.all = 4 and trio_sum (a_Trio) = 15,             "a function returns one as the first of the elements");
      check (c_int_Pointers.Value (a_Trio, Length => 3) = [4, 5, 6],  "from which Ada reads the others");
      check (a_Table.all = 1 and table_corner (a_Table) = 60,       "and so with one of two dimensions");

      check (unshown_sum (the_Rows) = 15 and the_Rows /= system.null_Address,
                                                                        "one to an array of a type which is not shown is an address, handed back as it came");
      check (unshown_value (unshown_second) = 8,                        "and so is a reference to such a type");

      check (summed_by (the_summer, a_Trio) = 15,                     "a pointer to a function which takes one is given by C++ and called by it");
      check (the_summer.all (a_Trio) = 15,                            "and called by Ada");
      check (summed_by (row_Functions.sum_of'Access, a_Trio) = 1_015, "a function of Ada of that profile is called by C++ with the array");
      check (given_by (row_Functions.row_of'Access, 1) = 50,            "and one which returns such a reference gives C++ its array");
      check (unshown_by (row_Functions.sum_through'Access) = 115,       "and one which takes an address for the array which is not shown");

      check (the_Kept.before = 1 and the_Kept.after = 2,                "a class which holds such references has its other members in their places");
      check (    the_Kept.row   .all'Address = Three  (0)'Address
             and the_Kept.halves.all'Address = Halves (0)'Address
             and the_Kept.unshown            = the_Rows,                "and each reference as the address of its array");
      check (Kept_rows.Item'Object_Size / 8 = Integer (kept_size),      "and is of the size which C++ has");
      check (kept_sum (the_Kept'unchecked_Access) = 1 + 20 + 800 + 8_000 and kept_halves (the_Kept'unchecked_Access) = 0.75,
                                                                        "as C++ reads it");
      check (Kept_rows.with_shorts (the_Kept, Shorts (0)'unchecked_Access) = 59,
                                                                        "and a typedef of its own is one too");
   end typedefs_of_References_to_Arrays;


   an_Array_which_ends_in_an_Object_of_Zeros :
   declare
      the_Sided : constant Sided.Pointer    := Binding.the_sided;
      Read      : constant Sided.Item_Array := Sided.C_Pointers.Value (the_Sided);
   begin
      check (Sided.C_Pointers.Virtual_Length (the_Sided) = 3,           "an array of a class with a base is as long as C++ has it, up to its object of zeros");
      check (Read'Length = 4,                                           "and is read whole, with that object");
      check (Read (0).Marked.id = 1 and Read (0).Marked.tag = 'a' and Read (0).side = right and Read (0).extra = 2,
                                                                        "its first object is as C++ has it, the base among its members");
      check (Read (1).Marked.id = 0 and Read (1).extra = 3,             "an object whose base is of zeros does not end it");
      check (Read (2).Marked.tag = 'b' and Read (2).extra = 0,          "nor does one whose base alone is not");
      check (Read (3).Marked.id = 0 and Read (3).Marked.tag = nul and Read (3).side = left and Read (3).extra = 0,
                                                                        "the object of zeros does");
   end an_Array_which_ends_in_an_Object_of_Zeros;


   an_Array_of_Pointers_to_Members :
   declare
      use type system.Address;

      the_Reaching : constant Reaching.Pointer    := Binding.the_reaching;
      Read         : constant Reaching.Item_Array := Reaching.C_Pointers.Value (the_Reaching);
   begin
      check (Reaching.C_Pointers.Virtual_Length (the_Reaching) = 2,     "an array of a structure with pointers to members is as long as C++ has it");
      check (Read (0).where.Offset = 4 and Read (0).how.Code /= system.null_Address and Read (0).count = 1,
                                                                        "its first object points to a member and to a function");
      check (Read (1).where.Offset = 0 and Read (1).how.Code = system.null_Address and Read (1).count = 0,
                                                                        "one which points to the first member, and is of zeros, does not end it");
      check (Read (2).where.Offset = -1 and Read (2).how.Code = system.null_Address and Read (2).how.Adjustment = 0,
                                                                        "the one which C++ gives no value does: its pointer to a data member is -1");
   end an_Array_of_Pointers_to_Members;

   finish;
end Tester;
