with
     variable_lengths.Binding,

     interfaces.C,
     System,

     Checks;


procedure Tester
--
--  Parameters of C which are arrays of variable length, whose lengths name parameters ahead of them.
--
is
   use variable_lengths.Binding,
       Checks;

   package C renames interfaces.C;

   use type C.int,
            C.double;

   type Plane is array (1 .. 2, 1 .. 3)         of aliased C.double with Convention => C;     -- Not 'Grid', which would hide 'grid'.
   type Block is array (1 .. 2, 1 .. 3, 1 .. 4) of aliased C.double with Convention => C;
   type Rows  is array (1 .. 2, 1 .. 4)         of aliased C.int    with Convention => C;
   type Wide  is array (1 .. 2, 1 .. 5)         of aliased C.int    with Convention => C;
   type Fixed is array (1 .. 2, 1 .. 4)         of aliased C.double with Convention => C;
   type Line  is array (1 .. 3)                 of aliased C.int    with Convention => C;

   the_Grid  : aliased Plane          := [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]];
   the_Cube  : aliased Block          := [others => [others => [others => 0.0]]];
   the_Rows  : aliased Rows           := [[1, 2, 3, 4], [5, 6, 7, 8]];
   the_Wide  : aliased Wide           := [[1, 2, 3, 4, 5], [6, 7, 8, 9, 10]];
   the_Fixed : aliased Fixed          := [[1.0, 2.0, 3.0, 4.0], [5.0, 6.0, 7.0, 8.0]];
   the_Line  : aliased Line           := [7, 8, 9];
   the_Place : aliased System.Address := the_Rows'Address;
begin
   the_Cube (2, 3, 4) := 9.5;

   check (grid    (2, 3, the_Grid'Address) = 6.0,       "an array of two dimensions whose second length is a parameter is passed as its address");
   check (rows_of (4, the_Rows'Address)    = 8,         "and so is a pointer to an array whose length is one");
   check (cube    (2, 3, 4, the_Cube'Address) = 9.5,    "an array of three dimensions");
   check (with_more (4, the_Wide'Address)  = 5,         "a length which is an expression of a parameter");
   check (through (4, the_Place'Address)   = 4,         "a pointer to a pointer to such an array");
   check (lone    (3, the_Line (1)'unchecked_Access) = 9,
                                                        "an array which is the parameter itself is a pointer to its element, as it was");
   check (fixed_last (2, the_Fixed (1, 1)'unchecked_Access) = 8.0,
                                                        "and so is one whose second length names no parameter");
   finish;
end Tester;
