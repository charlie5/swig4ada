with
     handles_c.Binding,
     handles_c.Kept,
     handles_c.Latched,
     handles_c.Pointers,

     Callbacks,

     interfaces.C,
     system.Storage_Elements,

     ada.unchecked_Conversion,

     Checks;


procedure Tester
--
--  Types which the interface file alone declares, taken and returned by value. Ada has an address for each. The
--  header, which the compiler alone reads, has some as a pointer or a number: the address is then the handle itself,
--  which one function returns and another takes. The others are structures: the address is that of an object, and
--  of a copy of its own where a function returns one, which the procedure of its type frees.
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

      --  Each type which a function returns has a procedure which frees the copy that Ada is given of an object. A
      --  handle is no copy: the procedure does nothing with one (the sanitizer says where it frees what is no storage
      --  of the heap).
      --
      free_Cell   (cell_of (1));
      free_Cell_t (no_cell);
      free_Ticket (ticket_of (5));
      free_Code   (code_of (-7));
      free_Colour (colour_of (2));
      free_Real   (real_of (25));
      free_Alias  (alias_of (77));
      check (held_in (cell_of (1)) = 11,                             "what frees a copy does nothing with a handle");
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

      free_Pack   (the_Pack);                                        -- Each copy is the caller's, and the procedure of its type frees it:
      free_Pack   (Another);                                         -- the sanitizer says where one is left.
      free_Small  (the_Small);
      free_Large  (the_Large);
      free_Either (the_Either);
   end the_Objects;


   where_no_Wrapper_stands :
   declare
      the_Kept : constant Kept.Pointer := kept_one;
   begin
      --  A variable, a member and what a pointer to a function takes or returns are the handle itself, with no function
      --  of the wrapper to ask what the type is: the wrapper holds, where it is compiled, that each such type of a
      --  variable or of a pointer to a function is a handle of the size of an address ('SWIG_ADA_HANDLE_CHECK').
      --
      check (Number_in (handles_c.the_ticket) = 1042,                "the value of a variable of the type is such a handle");

      check (read_through (Callbacks.thrice_held'Access, 1) = 33,    "a function of Ada which C calls is given a handle as it is");
      check (chosen_by (Callbacks.chosen'Access, 1) = 12,            "and what it returns is the handle which C is given");
      check (Number_in (changed_by (Callbacks.next_after'Access, ticket_of (5))) = 1006,
                                                                     "so it is with a number of the size of an address");
      check (the_reader.all (cell_of (2)) = 24,                      "a function of C is called through its pointer with a handle");
      check (held_in (the_chooser.all (3)) = 13,                     "and returns one");

      check (held_in (Kept.cell (the_Kept).all) = 12,                "a member of the type is reached, and holds a handle");
      check (Number_in (Kept.ticket (the_Kept).all) = 1009,          "and so does one which is a number");

      Kept.cell (the_Kept).all := cell_of (3);
      check (cell_kept_by (the_Kept) = 13,                           "a member is given a handle");
   end where_no_Wrapper_stands;


   a_Member_which_is_no_Handle :
   declare
      the_Latched : constant Latched.Pointer := latched_one;
   begin
      --  A member of a structure which the interface file alone declares is reached by its address, which a function of
      --  the wrapper returns. That is right whatever the structure is, so the wrapper checks nothing of it, and compiles
      --  with a member which is no handle: C is given the address, and reads and changes the object there. (Until
      --  2026-12-27 such a member was checked as a variable is, and the wrapper of this case would not have compiled.)
      --
      check (state_of (Latched.latch (the_Latched)) = 306,           "a member which is no handle is reached by its address, which C takes");

      turn (Latched.latch (the_Latched));
      check (state_of (Latched.latch (the_Latched)) = 406,           "and C changes the object there");

      check (state_of  (Latched.spare (the_Latched)) = 415,          "an array of them is reached by the address of its first");
      check (second_of (Latched.spare (the_Latched)) = 524,          "from which C reaches the next");
      check (Latched.after (the_Latched).all = 8,                    "and the member which follows them is where C has it");
   end a_Member_which_is_no_Handle;

   finish;
end Tester;
