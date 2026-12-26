with
     handles_c.Binding,
     handles_c.Pointers,

     interfaces.C,
     system.Storage_Elements,

     ada.unchecked_Conversion,

     Checks;


procedure Tester
--
--  Types which the interface file alone declares, taken and returned by value. Ada has an address for each. The
--  header, which the compiler alone reads, has some as a pointer or a number: the address is then the handle itself,
--  which one function returns and another takes. The others are structures: the address is that of an object, and
--  of a copy of its own where a function returns one.
--
is
   use handles_c,
       handles_c.Binding,
       interfaces.C,
       Checks;

   use type System.Address;
   use type System.Storage_Elements.Integer_Address;

   function Number_in (the_Address : in System.Address) return System.Storage_Elements.Integer_Address
     renames System.Storage_Elements.to_Integer;

   function to_Pack_Pointer is new ada.unchecked_Conversion (System.Address, handles_c.Pointers.Pack_Pointer);

begin
   the_Handles :
   begin
      check (cell_of (2) = raw_cell (2).all'Address,                 "a result which is a pointer in truth is that pointer");
      check (held_in (cell_of (3)) = 13,                             "and another function takes it as it is");
      check (held_in (const_cell (1)) = 11,                          "so it is with one which is constant");
      check (both_cells (cell_of (0), const_cell (1)) = 21,          "and with two of them");
      check (no_cell = System.null_Address,                          "one which is null is the null address");
      check (is_no_cell (no_cell) = 1,                               "which C takes for null, through a typedef of the type");
      check (held_in (cell_variable.all) = 12,                       "the value of a variable of the type is such a handle");

      check (Number_in (ticket_of (5)) = 1005,                       "a result which is a number of the size of an address is that number");
      check (number_of (ticket_of (5)) = 5,                          "and is taken as it is");
      check (number_of (System.Storage_Elements.to_Address (1042)) = 42,   "as one which Ada makes is");

      check (value_of (code_of (-7)) = -7,                           "a number which is smaller than an address is held in one");
      check (code_of (-7) = code_of (-7),                            "which holds nothing else");
      check (code_of (-7) /= code_of (7),                            "and differs where the number does");
      check (index_of (colour_of (2)) = 2,                           "an enumeration is such a number");
      check (tenths_of (real_of (25)) = 25,                          "and so is a number which is no integer");
      check (aliased_by (alias_of (77)) = 77,                        "a typedef of a name which nothing declares is taken so too");
   end the_Handles;


   the_Objects :
   declare
      the_Pack   : constant Pack   := pack_of (1, 2, 3);
      Another    : constant Pack   := pack_of (1, 2, 3);
      the_Small  : constant Small  := small_of (9);
      the_Large  : constant Large  := large_of (1.5);
      the_Either : constant Either := either_of (31);
   begin
      check (sum_of (the_Pack) = 6,                                  "a result which is a structure in truth is the address of one");
      check (third_of (to_Pack_Pointer (the_Pack)) = 3,              "which a pointer to it reads");
      check (the_Pack /= Another,                                    "each result is a copy of its own");
      check (sum_of_two (the_Pack, Another) = 12,                    "two of them are taken");
      check (sum_of (pack_variable.all'Address) = 15,                "the address of any object of the type is taken");

      check (only_of (the_Small) = 9,                                "a structure which is smaller than an address is an object all the same");
      check (total_of (the_Large) = 12.0,                            "one which C returns in storage of the caller is copied whole");
      check (whole_of (the_Either) = 31,                             "a union is an object too");

      drop (the_Pack);                                               -- Each copy is the caller's: the sanitizer says where one is left,
      drop (Another);                                                -- or where what is freed is no storage of the heap.
      drop (the_Small);
      drop (the_Large);
      drop (the_Either);
   end the_Objects;

   finish;
end Tester;
