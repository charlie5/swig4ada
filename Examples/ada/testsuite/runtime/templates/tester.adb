with
     templates.Binding,
     templates.int_Pair,
     templates.double_Pair,
     templates.int_Ring,
     templates.long_Ring_8,
     templates.int_Source,
     templates.int_Source.Guards,
     templates.Counter,
     templates.Counter.Guards,
     templates.whole_Tracked,
     templates.Sorter,
     templates.backing_t,
     templates.Chest_of_int,
     templates.Tail_none,
     templates.Tail_of_two,
     templates.Row_none,
     templates.Pool_of_8,
     templates.Reader_of,
     templates.Held_apart_int,
     templates.Shelf_with_int,
     templates.whole_ref,
     templates.Pointers,

     interfaces.C,

     Checks;


procedure Tester
--
--  Templates which a library defines: function templates, a structure, a class with a default
--  argument, and a template with virtual functions which a class is derived from.
--
is
   use templates,
       templates.Binding,
       interfaces.C,
       Checks;

begin
   check (largest_int    (3,   7)   = 7,       "an instance of a function template");
   check (largest_double (2.5, 1.5) = 2.5,     "a second instance of it");

   a_structure :
   declare
      P : aliased int_Pair   .Item := (first => 3,   second => 4);
      Q : aliased double_Pair.Item := (first => 1.5, second => 2.0);
   begin
      check (int_Pair   .sum (P) = 7,          "a member function of a template instance");
      check (double_Pair.sum (Q) = 3.5,        "the same function of a second instance");

      int_Pair.swap (P);
      check (P.first = 4 and P.second = 3,     "a member function which changes the object");
   end a_structure;

   a_class_with_a_default_argument :
   declare
      R : aliased int_Ring   .Item := int_Ring   .construct;
      S : aliased long_Ring_8.Item := long_Ring_8.construct;
      X : aliased int  := 11;
      Y : aliased long := 22;
   begin
      check (int_Ring   .capacity (R) = 4,     "an instance which takes the default argument");
      check (long_Ring_8.capacity (S) = 8,     "an instance which gives the argument");

      int_Ring.put (R, X'unchecked_Access);
      X := 12;
      int_Ring.put (R, X'unchecked_Access);
      check (int_Ring.get (R, 0) = 11 and int_Ring.get (R, 1) = 12,   "elements are stored and read back");

      long_Ring_8.put (S, Y'unchecked_Access);
      check (long_Ring_8.get (S, 0) = 22,      "likewise in the second instance, of another element type");
      check (long_Ring_8.get (S, 7) = 0,       "whose last element is still as it was constructed");
   end a_class_with_a_default_argument;

   check (sources_alive = 0,                   "there are no sources at the start");

   a_virtual_template_instance :
   declare
      the_Source  : aliased int_Source.Item := int_Source.construct;
      the_Counter : aliased Counter   .Item := Counter   .construct;

      source_Guard  : int_Source.Guards.Guard (the_Source 'Access) with Unreferenced;
      counter_Guard : Counter   .Guards.Guard (the_Counter'Access) with Unreferenced;
   begin
      check (sources_alive = 2,                                 "both objects have been constructed");
      check (int_Source.next (the_Source'Access) = 0,           "the virtual function of the template instance");

      check (Counter.next (the_Counter'Access) = 1,             "the overriding function of the derived class");
      check (int_Source.twice (the_Counter'Access) = 5,         "a function of the template which calls the overriding function");
      check (drain (the_Counter'unchecked_Access, 2) = 9,       "C++ dispatches through a pointer to the template instance");
      check (drain (the_Source 'unchecked_Access, 2) = 0,       "and to the template instance itself");
   end a_virtual_template_instance;

   check (sources_alive = 0,                   "the guards have called the destructors of the template instance and of the derived class");

   a_virtual_instance_which_is_not_named_as_Cpp_names_it :
   declare
      the_Tracked : aliased whole_Tracked.Item    := whole_Tracked.construct (5);
      by_Cpp      : constant whole_Tracked.Pointer := new_tracked (8);
   begin
      check (tracked_count = 2,                              "an object is made by Ada, and one by C++");
      check (whole_Tracked.get (the_Tracked'Access) = 5,     "its virtual function is called");
      check (whole_Tracked.get (by_Cpp) = 8,                 "and that of the object which C++ made");

      whole_Tracked.destruct_0 (the_Tracked);
      check (tracked_count = 1,                              "its destructor is called, where its symbol cannot be made from its name");

      whole_Tracked.destruct (by_Cpp.all);
      check (tracked_count = 0,                              "and the destructor which frees an object made by C++");
   end a_virtual_instance_which_is_not_named_as_Cpp_names_it;

   instances_used_ahead_of_their_template_lines :
   declare
      the_Pair : aliased int_Pair.Item := pair_of (9, 4);
      the_Ring : aliased long_Ring_8.Item := long_Ring_8.construct;
      Value    : aliased long := 77;
   begin
      check (the_Pair.first = 9 and the_Pair.second = 4,     "an instance is returned by a function which is declared ahead of its '%template'");
      check (difference (the_Pair'unchecked_Access) = 5,     "and is taken by reference");

      long_Ring_8.put (the_Ring, Value'unchecked_Access);
      check (first_of (the_Ring'unchecked_Access) = 77,      "an instance with a default argument is taken by pointer");
   end instances_used_ahead_of_their_template_lines;

   Member_templates_named_as_reserved_Words :
   declare
      the_Sorter : aliased Sorter.Item := Sorter.construct;
   begin
      check (    Sorter.In_int  (the_Sorter,  4) =  5
             and Sorter.In_long (the_Sorter, 40) = 41,       "each instance of a member template named as a reserved word has the name which its '%template' gives");
      check (Sorter.the_End (the_Sorter, 4) = 15,            "and one which is named as the word is given the prefix");
   end Member_templates_named_as_reserved_Words;


   Instances_with_no_Argument :
   declare
      a_Backing : aliased  backing_t.Item           := backing (12);
      a_Fixed   : constant Pointers.fixed_t_Pointer := new_fixed;
      a_Chest   : aliased  Chest_of_int.Item        := (held => 5,   beside => null);
      a_Number  : aliased  interfaces.C.int         := 9;
   begin
      check (a_Backing.digits_held = 12 and digits_of (a_Backing'unchecked_Access) = 12,
                                                             "an instance with no argument, whose last default names the first two");
      check (backing_t.room (a_Backing) = 8,                 "and that default is the type which C++ has for it");
      check (room_of (a_Fixed) = 1,                          "which is another, where the two are given");
      let_go_of (a_Fixed);

      check (Chest_of_int.kind (a_Chest) = 104,              "one whose defaults each name the one before");
      check (held_in (a_Chest'unchecked_Access) = 5,         "is taken with no argument");
      a_Chest.beside := a_Number'unchecked_Access;
      check (held_in (a_Chest'unchecked_Access) = 9
             and held_by (a_Chest'unchecked_Access) = 5,     "and by its first one");
   end Instances_with_no_Argument;


   Arguments_which_are_left_to_their_Defaults :
   declare
      six       : aliased interfaces.C.int := 6;
      the_Tail  : aliased constant Tail_none  .item := (first => 8);
      of_Two    : aliased constant Tail_of_two.item := (first => 9);
      a_Row     :                  Row_none   .item;
   begin
      check (raised_by_3 (2.0) = 5 and raised_by_7 (2.0) = 9, "a function, whose argument is left to its default or given");
      check (points_at_int (six'unchecked_Access) = 6,       "one whose default names the argument which is given");
      check (kept_number = 5 and kept_nothing = 0,           "a variable");
      check (the_Tail.first = 8 and Tail_none.rest (the_Tail) = 0,
                                                             "a class which ends with a pack, with no argument");
      check (of_Two.first = 9 and Tail_of_two.rest (of_Two) = 2,
                                                             "and with each");
      check (a_Row.held'Length = 4 and a_Row.held'Size = 64, "one with two defaults ahead of its pack");
   end Arguments_which_are_left_to_their_Defaults;


   Constants_of_a_Reference :
   declare
      four      : aliased interfaces.C.int   := 4;
      the_Shelf : aliased Shelf_with_int.item := (held => 1);
   begin
      check (doubled_at (four'unchecked_Access) = 8 and four = 8,
                                                             "a parameter which is a constant typedef of a reference is that reference");
      check (Shelf_with_int.put (the_Shelf, four'unchecked_Access) = 8 and the_Shelf.held = 8,
                                                             "and so is one of a template");
   end Constants_of_a_Reference;

   Lengths_which_a_Member_gives :
   declare
      the_Pool   : aliased Pool_of_8.item;
      the_Reader : aliased Reader_of.item;
   begin
      check (    the_Pool.more'Length = 4
             and the_Pool.ends'Length = 9,                   "an array is of the length which an enumerator or a constant of its instance gives");
      check (Pool_of_8.item'Object_Size / 8 = size_of_a_pool,   "so that the record is of the size of the class");

      the_Reader.closed := 5;
      check (closed_of (the_Reader'unchecked_Access) = 5,    "and so is one whose length a private constant gives");
   end Lengths_which_a_Member_gives;


   Definition_by_a_Specialisation :
   begin
      check (Held_apart_int.first.all = 1,                   "a reference which a specialisation defines is there");
      Held_apart_int.first.all := 6;
      check (held_now = 6,                                   "and is what C++ has");
   end Definition_by_a_Specialisation;

   finish;
end Tester;
