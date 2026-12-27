with
     refused_deletes.Binding,
     refused_deletes.Leaf,
     refused_deletes.Slab,
     refused_deletes.Chip,
     refused_deletes.Stamped,
     refused_deletes.Crumb,
     refused_deletes.Lent,
     refused_deletes.Kept,
     refused_deletes.Mixed,
     refused_deletes.Sized,

     Absent,

     interfaces.C,

     Checks;


procedure Tester
--
--  Classes of which C++ refuses a 'delete', for the 'operator delete' which each declares or inherits: the form which
--  'delete' calls is deleted, or the class declares the operator in forms of its own alone. No package of one has a
--  'delete', and its 'destruct' destructs an object where it is and frees nothing, as 'destruct_0' does. (Until
--  2026-12-27 the wrapper of such a class did not compile.) Beside them, classes which may be deleted.
--
--  'Absent' declares each 'delete' which the binding must not have, and is made visible beside the package of its
--  class: a call below is of what 'Absent' declares, and would be ambiguous were the binding to have one too.
--
is
   use refused_deletes,
       refused_deletes.Binding,
       interfaces.C,
       Checks;

   function Destructed return int is (counted (destructors));
   function Freed      return int is (counted (by_the_global_operator));     -- What the global 'operator delete' was given.

begin
   Made_only_in_a_Pool :
   declare
      use Leaf,
          Absent;

      Before   : constant int          := Destructed;
      At_first : constant int          := Freed;
      In_use   : constant int          := pool_used;
      the_Leaf : constant Leaf.Pointer := make_leaf;
   begin
      check (pool_used > In_use,                                    "C++ makes an object of a class which deletes its 'operator delete' in a pool");
      check (Leaf.kind (the_Leaf) = 1 and Leaf.weight (the_Leaf) = 7,
                                                                    "and Ada reads it");

      Leaf.destruct (the_Leaf.all);

      check (Destructed = Before + 1,                               "'destruct' of such a class runs the destructor");
      check (Freed = At_first,                                      "and frees nothing: the pool keeps the storage");

      delete (the_Leaf);

      check (Absent.Deletes = 1,                                    "the package of the class has no 'delete'");
   end Made_only_in_a_Pool;


   Declared_by_Ada :
   declare
      Before   : constant int := Destructed;
      At_first : constant int := Freed;
      the_Leaf : aliased Leaf.Item := Leaf.construct;
   begin
      check (Leaf.kind (the_Leaf'Access) = 1,                       "an object of such a class which Ada declares is constructed by C++");

      Leaf.destruct (the_Leaf);

      check (Destructed = Before + 1 and Freed = At_first,          "'destruct' destructs it where it is, as 'destruct_0' does");
   end Declared_by_Ada;


   A_Form_of_its_own_alone :
   declare
      use Slab,
          Absent;

      Before   : constant int          := Destructed;
      At_first : constant int          := Freed;
      the_Slab : constant Slab.Pointer := make_slab;
   begin
      check (Slab.kind (the_Slab) = 2,                              "a class which declares the operator in a form of its own alone is read");

      Slab.destruct (the_Slab.all);

      check (Destructed = Before + 1 and Freed = At_first,          "'destruct' runs its destructor and frees nothing");

      delete (the_Slab);

      check (Absent.Deletes = 2,                                    "and its package has no 'delete'");
   end A_Form_of_its_own_alone;


   With_no_Table :
   declare
      use Chip,
          Absent;

      Before   : constant int          := Destructed;
      At_first : constant int          := Freed;
      the_Chip : constant Chip.Pointer := make_chip;
   begin
      check (the_Chip.value = 3,                                    "a class with no table of virtual functions, which deletes the operator");

      Chip.destruct (the_Chip.all);

      check (Destructed = Before + 1 and Freed = At_first,          "is destructed where it is");

      delete         (the_Chip);
      free_make_chip (the_Chip);

      check (Absent.Deletes = 4,                                    "and has no 'delete', nor has its new object anything which frees it");
   end With_no_Table;


   A_Form_which_takes_a_Number :
   declare
      use Stamped,
          Absent;

      Before      : constant int             := Destructed;
      At_first    : constant int             := Freed;
      the_Stamped : constant Stamped.Pointer := make_stamped;
   begin
      check (the_Stamped.value = 4,                                 "a class whose form of its own takes a number which is no size");

      Stamped.destruct (the_Stamped.all);

      check (Destructed = Before + 1 and Freed = At_first,          "is destructed where it is");

      delete (the_Stamped);

      check (Absent.Deletes = 5,                                    "and has no 'delete'");
   end A_Form_which_takes_a_Number;


   By_a_Template :
   declare
      use Crumb,
          Absent;

      Before    : constant int           := Destructed;
      At_first  : constant int           := Freed;
      the_Crumb : constant Crumb.Pointer := make_crumb;
   begin
      check (Crumb.value (the_Crumb).all = 5,                       "a class which has the operator from a template with no instance");

      Crumb.destruct (the_Crumb.all);

      check (Destructed = Before + 1 and Freed = At_first,          "is destructed where it is");

      delete (the_Crumb);

      check (Absent.Deletes = 6,                                    "and has no 'delete'");
   end By_a_Template;


   As_the_Interface_says :
   declare
      Before   : constant int          := Destructed;
      At_first : constant int          := Freed;
      the_Lent : constant Lent.Pointer := make_lent;
   begin
      check (the_Lent.value = 8,                                    "a class which C++ refuses to delete, and whose interface file adds a destructor");

      Lent.delete (the_Lent);

      check (counted (by_lent) = 1 and Destructed = Before + 1,     "has a 'delete', which does what the interface file says");
      check (Freed = At_first,                                      "and names no 'operator delete'");

      declare
         the_Kept : constant Kept.Pointer := make_kept;
      begin
         check (the_Kept.value = 9,                                 "a class whose operator is not public, with such a destructor");

         Kept.delete (the_Kept);

         check (counted (by_kept) = 1 and Destructed = Before + 2,  "has a 'delete' too, which does what its interface file says");
         check (Freed = At_first,                                   "and names no operator either");
      end;
   end As_the_Interface_says;


   Deleted_all_the_same :
   declare
      Before    : constant int           := Destructed;
      At_first  : constant int           := Freed;
      the_Mixed : constant Mixed.Pointer := make_mixed;
      the_Other : constant Mixed.Pointer := make_mixed;
      the_Sized : constant Sized.Pointer := make_sized;
   begin
      check (Mixed.kind (the_Mixed) = 5 and Sized.kind (the_Sized) = 6,
                                                                    "classes with a form which 'delete' calls are read");

      Mixed.delete (the_Mixed);

      check (counted (by_mixed) = 1 and Destructed = Before + 1,    "a class with forms of its own which are deleted beside it is deleted by that form");

      free_make_mixed (the_Other);

      check (counted (by_mixed) = 2 and Destructed = Before + 2,    "and so is a new object of it, by what frees the result of its function");

      Sized.delete (the_Sized);

      check (counted (by_sized) = 1 and Destructed = Before + 3,    "a class with the form which is given the size alone is deleted by it");
      check (size_given_last = sized_size,                          "and that form is given the size of the object");
      check (Freed = At_first,                                      "none of them by the global operator");
   end Deleted_all_the_same;

   finish;
end Tester;
