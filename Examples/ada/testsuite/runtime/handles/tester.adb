with
     handles.Binding,
     handles.Holder,
     handles.Later,
     handles.Vault,
     handles.Watcher,

     Watchers,

     interfaces.C,
     system.Storage_Elements,

     Checks;


procedure Tester
--
--  Types which the interface file alone declares, taken and returned by value. Ada has an address for each. The
--  header, which the compiler alone reads, has some as a pointer or a number: the address is then the handle itself,
--  which one function returns and another takes. The others are classes: the address is that of an object, and of
--  a copy of its own where a function returns one.
--
is
   use handles,
       handles.Binding,
       interfaces.C,
       Checks;

   use type System.Address;
   use type System.Storage_Elements.Integer_Address;

   function Number_in (the_Address : in System.Address) return System.Storage_Elements.Integer_Address
     renames System.Storage_Elements.to_Integer;

begin
   the_Handles :
   begin
      check (cell_of (2) = raw_cell (2).all'Address,                 "a result which is a pointer in truth is that pointer");
      check (held_in (cell_of (3)) = 13,                             "and another function takes it as it is");
      check (held_in (const_cell (1)) = 11,                          "so it is with one which is constant");
      check (both_cells (cell_of (0), const_cell (1)) = 21,          "and with two of them");
      check (no_cell = System.null_Address,                          "one which is null is the null address");
      check (held_in (handles.the_cell) = 12,                        "the value of a variable of the type is such a handle");

      check (Number_in (ticket_of (5)) = 1005,                       "a result which is a number of the size of an address is that number");
      check (number_of (ticket_of (5)) = 5,                          "and is taken as it is");

      check (index_of (colour_of (2)) = 2,                           "an enumeration which is smaller than an address is held in one");
      check (colour_of (1) = colour_of (1),                          "which holds nothing else");
      check (colour_of (1) /= colour_of (2),                         "and differs where the literal does");

      check (marked (mark_of (1)) = 11,                              "a type of a namespace is taken so too");
   end the_Handles;


   the_Objects :
   declare
      the_Pack  : constant Pack  := pack_of (1, 2, 3);
      Another   : constant Pack  := pack_of (1, 2, 3);
      the_Small : constant Small := small_of (9);
      the_Crate : constant Crate := crate_of (8);
   begin
      check (sum_of (the_Pack) = 6,                                  "a result which is a class in truth is the address of an object");
      check (the_Pack /= Another,                                    "each result is a copy of its own");
      check (sum_of_two (the_Pack, Another) = 12,                    "two of them are taken, one of them constant");
      check (sum_of (handles.the_pack'Address) = 15,                 "the address of any object of the type is taken");
      check (only_of (the_Small) = 9,                                "a class which is smaller than an address is an object all the same");
      check (load_of (the_Crate) = 8,                                "and so is one of a namespace");

      drop_pack  (the_Pack);                                         -- Each copy is the caller's: the sanitizer says where one is left,
      drop_pack  (Another);                                          -- or where what is freed is no storage of the heap.
      drop_small (the_Small);
      drop_crate (the_Crate);
   end the_Objects;


   what_Cpp_constructs :
   begin
      check (live_count = 0,                                         "no object of the counted class lives ahead of the first call");

      declare
         the_Counted : constant Counted := counted_of (7);
      begin
         check (live_count = 1,                                      "a result of a class which C++ constructs is one object, on the heap");
         check (copy_count > 0,                                      "which its copy constructor made");
         check (count_of (the_Counted) = 7,                          "a function takes a copy of it");
         check (live_count = 1,                                      "which is destructed when the call is done");

         drop_counted (the_Counted);
         check (live_count = 0,                                      "and the object is the caller's to delete");
      end;

      declare
         the_Moved : constant Only_moved := moved_of (5);
      begin
         check (left_in (the_Moved) = 5,                             "a result of a class which can only be moved is moved to the heap");
         check (taken_from (the_Moved) = 5,                          "and is moved from where a function takes it by value");
         check (left_in (the_Moved) = -1,                            "which leaves it as its class leaves an object that is moved from");

         drop_moved (the_Moved);
      end;
   end what_Cpp_constructs;


   the_Members :
   declare
      the_Holder : aliased  Holder.Item    := Holder.construct (cell_of (1));
      the_Keeper : constant Holder.Pointer := new_keeper;
      the_Pack   : constant Pack           := pack_of (1, 2, 3);
   begin
      check (the_Holder.offset = 11,                                              "a constructor takes a handle as it is");
      check (held_in (Holder.shifted (the_Holder'Access, cell_of (1))) = 12,      "a member function takes one and returns one");
      check (held_in (Holder.first) = 10,                                         "and so does a static one");
      check (Holder.unpacked (the_Holder'Access, the_Pack) = 17,                  "a member function takes the address of an object");

      declare
         Packed : constant Pack := Holder.packed (the_Holder'Access);
      begin
         check (sum_of (Packed) = 33,                                             "and returns that of a copy");
         drop_pack (Packed);
      end;

      --  A virtual function is called through its function of the wrapper, which asks the compiler what the type is,
      --  and makes the virtual call.
      --
      check (held_in (Holder.v_cell (the_Holder'Access, 2)) = 12,                 "a virtual function returns a handle");
      check (Holder.v_held (the_Holder'Access, cell_of (0)) = 21,                 "and takes one");
      check (Holder.v_unpacked (the_Holder'Access, the_Pack) = 6,                 "one takes the address of an object");

      declare
         Packed : constant Pack := Holder.v_packed (the_Holder'Access);
      begin
         check (sum_of (Packed) = 13,                                             "and returns that of a copy");
         drop_pack (Packed);
      end;

      check (held_in (Holder.v_cell (the_Keeper, 0)) = 13,                        "the override of a class below is called, for a handle which is returned");
      check (Holder.v_held (the_Keeper, cell_of (1)) = 22,                        "and for one which is taken");
      check (Holder.v_unpacked (the_Keeper, the_Pack) = 60,                       "for an object which is taken");

      declare
         Packed : constant Pack := Holder.v_packed (the_Keeper);
      begin
         check (sum_of (Packed) = 6,                                              "and for one which is returned");
         drop_pack (Packed);
      end;

      drop_pack     (the_Pack);
      Holder.delete (the_Keeper);
   end the_Members;


   a_Class_derived_in_Ada :
   declare
      the_Watcher : aliased Watchers.Item := (Watcher.construct with null record);     -- The parent part is made by its C++ constructor.
   begin
      check (counted_by (the_Watcher'unchecked_Access) = 2,               "Ada overrides a function of a class whose other virtual function takes such a type");
      check (seen_by (the_Watcher'unchecked_Access, cell_of (1)) = 11,    "and that one stays the function of C++, which C++ calls with the handle");
      check (Watcher.seen (the_Watcher'Access, cell_of (2)) = 12,         "and Ada by its function of the wrapper");

      Watcher.destruct_0 (Watcher.Item (the_Watcher));
   end a_Class_derived_in_Ada;


   what_is_as_it_was :
   declare
      the_Later  : constant Later.Item := later_of (4);
      the_Tagged : aliased  handles.the_Tagged := tagged_of (3);
   begin
      check (the_Later.number = 4,                                   "a class which is defined after the function that returns it is a record");
      check (in_later (the_Later) = 4,                               "which a function takes");

      check (the_Tagged = raw_cell (3).all'Address,                  "a type which the interface file gives a typemap is returned as it was");
      check (tag_in (the_Tagged'Address) = 13,                       "and is taken as that typemap takes it");

      --  A class which a type names by its keyword alone is no such type: what returns one is left out, of a
      --  function and of a member function (the warnings of the case), and the rest of the class is bound.
      --
      check (Vault.doors (Vault.construct) = 2,                      "a class whose function returns one which a keyword alone declares is bound but for that function");
   end what_is_as_it_was;

   finish;
end Tester;
