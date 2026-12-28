with
     held_in_place.Binding,
     held_in_place.No_delete,
     held_in_place.Below,
     held_in_place.No_new,
     held_in_place.Placed,
     held_in_place.Stack_only,
     held_in_place.Wide,
     held_in_place.Mover,
     held_in_place.Boxed_int,
     held_in_place.Plain_no_delete,
     held_in_place.Plain_no_new,
     held_in_place.Plain_placed,
     held_in_place.Plain_stack_only,
     held_in_place.Plain_usual,
     held_in_place.Own,
     held_in_place.Usual,
     held_in_place.Under_no_delete,
     held_in_place.Under_no_new,
     held_in_place.Under_stack_only,
     held_in_place.Under_own,
     held_in_place.Under_plain,
     held_in_place.Desk,

     interfaces.C,

     Checks;


procedure Tester
--
--  Classes whose own 'operator new' or 'operator delete' a wrapper may not use, each taken and returned by value. The
--  wrapper holds an argument or a result of such a class in a holder which makes its object in its own storage, so
--  that nothing is allocated, by the global operator or by one of the class, and each object which it makes is gone
--  when its function returns. (Until 2026-12-28 the core's value wrapper held each, by 'new' and 'delete', and the
--  wrapper of this case did not compile; with the operators of 'Stack_only' it would not link.)
--
--  A class of which the tool sees that it may use both operators, or that there is neither, is held as it was, by
--  the operator which 'new' of it calls.
--
is
   use held_in_place,
       held_in_place.Binding,
       interfaces.C,
       Checks;

   type a_Count is
      record
         Alive     : int;     -- The objects which are made and not gone.
         Allocated : int;     -- What the global 'operator new' has been asked for.
         by_Own    : int;     -- What an operator of a class which is shown has.
         by_Hidden : int;     -- What one of a base class which is not shown has.
         Misplaced : int;     -- The objects which were made where their class is not aligned.
      end record;

   function Counts return a_Count
   is (Alive     => alive,
       Allocated => counted (by_the_global_operator),
       by_Own    => counted (by_an_own_operator),
       by_Hidden => counted (by_a_hidden_operator),
       Misplaced => counted (misplaced));

begin
   A_deleted_Delete :
   declare
      the_Object : aliased No_delete.Item := No_delete.construct (3);
      the_Lower  : aliased Below    .Item := Below    .construct (5);
      Before     : constant a_Count       := Counts;
   begin
      check (take_no_delete (the_Object) = 3,                       "a class which deletes its 'operator delete' is taken by value");
      check (Counts = Before,                                       "by an object which is gone again, with nothing allocated");
      check (the_Object.value = 3,                                  "and the object of the caller is as it was");

      give_no_delete (4, the_Object'unchecked_Access);

      check (the_Object.value = 4 and Counts = Before,              "and is returned by value, in the place of the caller's object");

      check (take_below (the_Lower) = 11 and Counts = Before,       "a class which is derived from it is taken by value so too");

      give_below (7, the_Lower'unchecked_Access);

      check (    take_below (the_Lower) = 15
             and the_Lower.more         = 8
             and Counts                 = Before,                   "and returned");

      No_delete.destruct (the_Object);
      Below    .destruct (the_Lower);

      check (Counts.Alive = Before.Alive - 2,                       "(the two objects are destructed)");
   end A_deleted_Delete;


   A_deleted_New :
   declare
      the_Object : aliased No_new.Item := No_new.construct (13);
      Before     : constant a_Count    := Counts;
   begin
      check (take_no_new (the_Object) = 13 and Counts = Before,     "a class which deletes its 'operator new' is taken by value, with nothing allocated");

      give_no_new (14, the_Object'unchecked_Access);

      check (the_Object.value = 14 and Counts = Before,             "and returned");

      No_new.destruct (the_Object);
   end A_deleted_New;


   Forms_of_its_own_alone :
   declare
      the_Object : aliased Placed.Item := Placed.construct (23);
      Before     : constant a_Count    := Counts;
   begin
      check (take_placed (the_Object) = 23 and Counts = Before,     "a class which declares both operators in forms of its own alone is taken by value, by neither");

      give_placed (24, the_Object'unchecked_Access);

      check (the_Object.value = 24 and Counts = Before,             "and returned");

      Placed.destruct (the_Object);
   end Forms_of_its_own_alone;


   Made_only_on_the_Stack :
   declare
      the_Object : aliased Stack_only.Item := Stack_only.construct (33);
      Before     : constant a_Count        := Counts;
   begin
      check (take_stack_only (the_Object) = 33 and Counts = Before, "a class whose operators are not public, and never defined, is taken by value");

      give_stack_only (34, the_Object'unchecked_Access);

      check (the_Object.value = 34 and Counts = Before,             "and returned");

      Stack_only.destruct (the_Object);
   end Made_only_on_the_Stack;


   Aligned_beyond_what_New_gives :
   declare
      the_Object : aliased Wide.Item := Wide.construct (43);
      Before     : constant a_Count  := Counts;
   begin
      check (Before.Misplaced = 0,                                  "an object of a class which is aligned to 64 bytes is made by Ada where it may be");
      check (take_wide (the_Object) = 43,                           "and is taken by value");
      check (Counts = Before,                                       "by an object which is aligned as its class is, with nothing allocated");

      give_wide (44, the_Object'unchecked_Access);

      check (the_Object.value = 44 and Counts = Before,             "and returned");

      Wide.destruct (the_Object);
   end Aligned_beyond_what_New_gives;


   Moved_and_never_copied :
   declare
      the_Object : aliased Mover.Item := Mover.construct (53);
      Before     : constant a_Count   := Counts;
   begin
      check (take_mover (the_Object) = 53 and Counts = Before,      "a class which is moved alone, and deletes its 'operator delete', is taken by value");
      check (the_Object.value = -1,                                 "by moving the object of the caller");

      give_mover (54, the_Object'unchecked_Access);

      check (the_Object.value = 54 and Counts = Before,             "and returned");

      Mover.destruct (the_Object);
   end Moved_and_never_copied;


   An_Instance_of_a_Template :
   declare
      the_Object : aliased Boxed_int.Item := Boxed_int.construct (63);
      Before     : constant a_Count       := Counts;
   begin
      check (take_boxed (the_Object) = 63 and Counts = Before,      "an instance of a template which deletes its 'operator delete' is taken by value");

      give_boxed (64, the_Object'unchecked_Access);

      check (the_Object.value = 64 and Counts = Before,             "and returned");

      Boxed_int.destruct (the_Object);
   end An_Instance_of_a_Template;


   Returned_as_their_Bytes :
   declare
      Before        : constant a_Count      := Counts;
      the_Undeleted : Plain_no_delete .Item := give_plain_no_delete  (71);
      the_Unmade    : Plain_no_new    .Item := give_plain_no_new     (72);
      the_Placed    : Plain_placed    .Item := give_plain_placed     (73);
      the_Stacked   : Plain_stack_only.Item := give_plain_stack_only (74);
   begin
      check (    the_Undeleted.value = 71
             and the_Unmade   .value = 72
             and the_Placed   .value = 73
             and the_Stacked  .value = 74,                          "classes which the function of the wrapper itself returns by value are returned");
      check (Counts = Before,                                       "each held by the wrapper with nothing allocated");

      the_Undeleted.value := 75;
      the_Unmade   .value := 76;
      the_Placed   .value := 77;
      the_Stacked  .value := 78;

      check (    take_plain_no_delete  (the_Undeleted) = 75
             and take_plain_no_new     (the_Unmade)    = 76
             and take_plain_placed     (the_Placed)    = 77
             and take_plain_stack_only (the_Stacked)   = 78,        "and taken");
      check (Counts = Before,                                       "likewise");
   end Returned_as_their_Bytes;


   Held_as_they_were :
   declare
      the_Own   : aliased Own  .Item := Own  .construct (81);
      the_Usual : aliased Usual.Item := Usual.construct (82);
      the_Plain : Plain_usual.Item;
      Before    : a_Count            := Counts;
   begin
      check (take_own (the_Own) = 81,                               "a class whose operators 'new' and 'delete' call is taken by value");
      check (    Counts.by_Own    = Before.by_Own + 1
             and Counts.Allocated = Before.Allocated
             and Counts.Alive     = Before.Alive,                   "by an object which its own operator allocates, as it was");

      Before := Counts;

      check (take_usual (the_Usual) = 82,                           "a class with no operator of its own is taken by value");
      check (    Counts.Allocated = Before.Allocated + 1
             and Counts.by_Own    = Before.by_Own
             and Counts.Alive     = Before.Alive,                   "by an object which the global operator allocates, as it was");

      Before    := Counts;
      the_Plain := give_plain_usual (83);

      check (the_Plain.value = 83 and take_plain_usual (the_Plain) = 83,
                                                                    "and one which is returned as its bytes is returned and taken");
      check (Counts.Allocated > Before.Allocated,                   "by objects which the global operator allocates");

      Own  .destruct (the_Own);
      Usual.destruct (the_Usual);
   end Held_as_they_were;


   Below_a_Base_which_is_not_shown :
   declare
      the_Undeleted : constant Under_no_delete .Pointer := the_under_no_delete;
      the_Unmade    : constant Under_no_new    .Pointer := the_under_no_new;
      the_Stacked   : constant Under_stack_only.Pointer := the_under_stack_only;
      the_Own       : constant Under_own       .Pointer := the_under_own;
      the_Plain     : constant Under_plain     .Pointer := the_under_plain;
      Before        : constant a_Count                  := Counts;
   begin
      check (take_under_no_delete (the_Undeleted.all) = 21,         "a class whose base, which is not shown, deletes 'operator delete' is taken by value");
      check (Counts = Before,                                       "by an object which is gone again, with nothing allocated");

      give_under_no_delete (26, the_Undeleted);

      check (Under_no_delete.value (the_Undeleted).all = 26 and Counts = Before,
                                                                    "and returned, in the place of the caller's object");

      check (take_under_no_new (the_Unmade.all) = 22 and Counts = Before,
                                                                    "so is one whose base deletes 'operator new'");

      give_under_no_new (27, the_Unmade);

      check (Under_no_new.value (the_Unmade).all = 27 and Counts = Before,
                                                                    "each way");

      check (take_under_stack_only (the_Stacked.all) = 23 and Counts = Before,
                                                                    "and one whose base has operators which are not public and never defined");

      give_under_stack_only (28, the_Stacked);

      check (Under_stack_only.value (the_Stacked).all = 28 and Counts = Before,
                                                                    "each way");

      check (take_under_own (the_Own.all) = 24,                     "one whose base has operators which 'new' and 'delete' call is taken by value");
      check (Counts = Before,                                       "in the holder's own storage, so that the operators of the base are asked for nothing");

      give_under_own (29, the_Own);

      check (Under_own.value (the_Own).all = 29 and Counts = Before,
                                                                    "and returned");

      check (take_under_plain (the_Plain.all) = 25 and Counts = Before,
                                                                    "as is one whose base declares no operator");

      give_under_plain (30, the_Plain);

      check (Under_plain.value (the_Plain).all = 30 and Counts = Before,
                                                                    "each way");
   end Below_a_Base_which_is_not_shown;


   The_Functions_of_a_Class :
   declare
      the_Desk      : aliased  Desk.Item                := Desk.construct;
      the_Undeleted : aliased  No_delete .Item          := No_delete .construct (1);
      the_Unmade    : aliased  No_new    .Item          := No_new    .construct (2);
      the_Placed    : aliased  Placed    .Item          := Placed    .construct (3);
      the_Stacked   : aliased  Stack_only.Item          := Stack_only.construct (4);
      the_Lent      : constant Under_no_delete.Pointer  := the_under_no_delete;
      the_Counted   : constant Under_no_new   .Pointer  := the_under_no_new;
      Before        : constant a_Count                  := Counts;
   begin
      check (Desk.weigh (the_Desk'Access, the_Undeleted) = 101,     "a member function takes such a class by value");

      Desk.issue (the_Desk, 5, the_Unmade'unchecked_Access);

      check (the_Unmade.value = 105,                                "and returns one");

      check (Desk.count (the_Counted.all) = 27,                     "a static function takes one");

      Desk.lend (9, the_Lent);

      check (Under_no_delete.value (the_Lent).all = 9,              "and returns one");

      check (Desk.judge (the_Desk'Access, the_Placed) = 103,        "a virtual function takes one");

      Desk.stamp (the_Desk, 6, the_Stacked'unchecked_Access);

      check (the_Stacked.value = 106,                               "and returns one");

      check (Counts = Before,                                       "each by objects which are gone again, with nothing allocated");

      No_delete .destruct (the_Undeleted);
      No_new    .destruct (the_Unmade);
      Placed    .destruct (the_Placed);
      Stack_only.destruct (the_Stacked);
   end The_Functions_of_a_Class;

   check (Counts.Misplaced = 0,                                     "no object was made where its class is not aligned");

   finish;
end Tester;
