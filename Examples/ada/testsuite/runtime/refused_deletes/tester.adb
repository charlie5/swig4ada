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
     refused_deletes.Below_pooled,
     refused_deletes.Below_stamped,
     refused_deletes.Below_counted,
     refused_deletes.Below_plain,
     refused_deletes.Deeper,
     refused_deletes.Beside_plain,
     refused_deletes.Beside_counted,
     refused_deletes.Hider,

     Absent,

     swig.Exceptions,

     ada.Strings.fixed,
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
--  A class with a base class which the interface file does not show has a 'delete' whatever that base declares, as
--  the tool does not see it, and the wrapper has the compiler say: where C++ refuses the 'delete', the object is left
--  as it is and an exception is pending, and where it does not the object is deleted as C++ deletes it. (Until
--  2026-12-28 the wrapper of a class of the first kind did not compile.)
--
is
   use refused_deletes,
       refused_deletes.Binding,
       interfaces.C,
       Checks;

   function Destructed return int is (counted (destructors));
   function Freed      return int is (counted (by_the_global_operator));     -- What the global 'operator delete' was given.

   function was_Refused return Boolean
   --
   --  Whether the wrapper has left the exception pending which says that C++ refuses a 'delete', which is then forgotten.
   --
   is
      Refused : constant Boolean :=          swig.Exceptions.is_Pending
                                    and then ada.Strings.fixed.Index (swig.Exceptions.pending_Message, "C++ refuses a 'delete'") /= 0;
   begin
      swig.Exceptions.clear;
      return Refused;
   end was_Refused;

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


   By_a_Base_which_is_not_shown :
   declare
      Before      : constant int                   := Destructed;
      At_first    : constant int                   := Freed;
      the_Pooled  : constant Below_pooled .Pointer := make_below_pooled;
      the_Second  : constant Below_pooled .Pointer := make_below_pooled;
      the_Stamped : constant Below_stamped.Pointer := make_below_stamped;
      the_Deeper  : constant Deeper       .Pointer := make_deeper;
      the_Counted : constant Below_counted.Pointer := make_below_counted;
      the_Plain   : constant Below_plain  .Pointer := make_below_plain;
      the_Other   : constant Below_plain  .Pointer := make_below_plain;
   begin
      check (         Below_pooled .value (the_Pooled) .all = 11
             and then Below_stamped.value (the_Stamped).all = 12
             and then Below_counted.value (the_Counted).all = 13
             and then Below_plain  .value (the_Plain)  .all = 14
             and then Deeper       .more  (the_Deeper) .all = 15,
                                                                    "objects of classes with a base class which the interface file does not show are read");
      check (not swig.Exceptions.is_Pending,                        "and nothing is pending");

      Below_pooled.delete (the_Pooled);

      check (was_Refused,                                           "'delete' of a class whose base deletes the operator leaves an exception pending, which says that C++ refuses it");
      check (Destructed = Before and Freed = At_first,              "and neither destructs the object nor frees it");
      check (Below_pooled.value (the_Pooled).all = 11,              "which is as it was");

      Below_pooled.destruct (the_Pooled.all);

      check (Destructed = Before + 1 and Freed = At_first,          "'destruct' destructs it where it is");

      free_make_below_pooled (the_Second);

      check (was_Refused,                                           "what frees a new object of that class leaves the exception pending too");
      check (Destructed = Before + 1 and Freed = At_first,          "and frees nothing");

      Below_stamped.delete (the_Stamped);

      check (was_Refused,                                           "so does 'delete' of a class whose base declares the operator in a form of its own alone");
      check (Destructed = Before + 1 and Freed = At_first,          "with nothing destructed or freed");

      Deeper.delete (the_Deeper);

      check (was_Refused,                                           "and of a class which has such a base by a base which is shown");
      check (Destructed = Before + 1 and Freed = At_first,          "with nothing destructed or freed");

      Below_counted.delete (the_Counted);

      check (not swig.Exceptions.is_Pending,                        "'delete' of a class whose base declares the form which 'delete' calls leaves nothing pending");
      check (counted (by_hidden) = 1 and Destructed = Before + 2,   "and deletes the object by that form");
      check (Freed = At_first,                                      "and not by the global operator");

      Below_plain.delete (the_Plain);

      check (not swig.Exceptions.is_Pending,                        "'delete' of a class whose base declares no operator leaves nothing pending");
      check (Freed = At_first + 1 and Destructed = Before + 3,      "and deletes the object by the global operator");

      free_make_below_plain (the_Other);

      check (Freed = At_first + 2 and Destructed = Before + 4,      "as what frees a new object of it does");
      check (not swig.Exceptions.is_Pending and counted (by_hidden) = 1,
                                                                    "with nothing pending");
   end By_a_Base_which_is_not_shown;


   Beside_a_Base_which_is_shown :
   declare
      Before      : constant int                    := Destructed;
      At_first    : constant int                    := Freed;
      Hidden_then : constant int                    := counted (by_hidden);
      the_Plain   : constant Beside_plain  .Pointer := make_beside_plain;
      the_Counted : constant Beside_counted.Pointer := make_beside_counted;
      the_Hider   : constant Hider         .Pointer := make_hider;
   begin
      check (         Beside_plain  .value (the_Plain)  .all = 16
             and then Beside_counted.value (the_Counted).all = 17
             and then Hider         .value (the_Hider)  .all = 18,
                                                                    "classes with an operator of their own, or of a base which is shown, and a base which is not shown are read");

      Beside_plain.delete (the_Plain);

      check (not swig.Exceptions.is_Pending,                        "'delete' of a class whose base which is not shown declares no operator leaves nothing pending");
      check (counted (by_shown) = 1 and Destructed = Before + 1,    "and deletes the object by the operator of the base which is shown");

      Beside_counted.delete (the_Counted);

      check (was_Refused,                                           "where both bases declare the operator C++ takes neither, and 'delete' leaves the exception pending");
      check (         Destructed          = Before + 1
             and then Freed               = At_first
             and then counted (by_shown)  = 1
             and then counted (by_hidden) = Hidden_then,
                                                                    "with nothing destructed or freed");

      release_beside (the_Counted);

      check (Destructed = Before + 2 and Freed = At_first + 1,      "(the header frees that one, by the global operator)");

      Hider.delete (the_Hider);

      check (not swig.Exceptions.is_Pending,                        "'delete' of a class which declares the operator itself, below a base which deletes it, leaves nothing pending");
      check (counted (by_its_own) = 1 and Destructed = Before + 3,  "and deletes the object by its own");
      check (Freed = At_first + 1 and counted (by_hidden) = Hidden_then,
                                                                    "and by no other");
   end Beside_a_Base_which_is_shown;

   finish;
end Tester;
