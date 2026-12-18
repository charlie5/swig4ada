with
     mutual_classes.Owner,
     mutual_classes.Pet,
     mutual_classes.Node,
     mutual_classes.Leaf,
     mutual_classes.Posting,
     mutual_classes.Ledger,
     mutual_classes.Frond,
     mutual_classes.Frond_stem,
     mutual_classes.Twig,
     mutual_classes.Twig_tip,
     mutual_classes.Hive,
     mutual_classes.Comb,
     mutual_classes.hive_visit,

     interfaces.C,

     Checks;


procedure Tester
--
--  Two classes, each of which has the other as the type of a member, a parameter and a result.
--
is
   use mutual_classes,
       interfaces.C,
       Checks;

   use type Pet.Pointer,
            Leaf.Pointer;     -- A result through a limited view is of the pointer type of the class (see 'pointer_Package').

   the_Owner : aliased Owner.Item := Owner.construct;
   the_Pet   : aliased Pet  .Item := Pet  .construct;
begin
   check (the_Owner.id = 7 and the_Pet.age = 3,   "both objects are constructed");
   check (Owner.pet_age (the_Owner) = -1,         "the owner has no pet at first");

   Owner.adopt (the_Owner, the_Pet'unchecked_Access);

   check (Owner.get_pet (the_Owner) = the_Pet'unchecked_Access,   "the owner points to the pet");
   check (Owner.pet_age (the_Owner) = 3,                          "the owner reads the pet");
   check (Pet.get_owner (the_Pet).id = 7,                         "the pet points back to the owner");

   the_Pet.age := 4;
   check (Owner.get_pet (the_Owner).age = 4,      "a change to the pet is seen through the owner");
   check (Owner.first_pet (the_Owner).age = 4,    "the other class is returned by value");

   a_base_class_which_knows_its_derived_Class :
   declare
      the_Node : aliased Node.Item := Node.construct;
      the_Leaf : aliased Leaf.Item := Leaf.construct;
   begin
      check (Node.as_leaf (the_Node'Access) = null,          "a base class returns a pointer to its derived class, which is null for a plain object");
      check (Node.as_leaf (the_Leaf'Access) /= null,         "and points to the object where it is of the derived class");
      check (Leaf.Item (Node.as_leaf (the_Leaf'Access).all).value = 9,   "whose members are read through it");
      check (Node.as_leaf (the_Leaf'Access).weight = 5,      "and whose function dispatches");

      check (Node.weight_of (the_Node'Access, the_Node'unchecked_Access, the_Leaf'Access) = 6,   "and takes a pointer to an object of it");

      Leaf.destruct_0 (the_Leaf);
      Node.destruct_0 (the_Node);
   end a_base_class_which_knows_its_derived_Class;

   a_ring_through_a_Variable :
   declare
      the_Ledger : aliased Ledger.Item;
   begin
      --  'Ledger' has a static member which is a 'Posting', so its package needs the whole of that of 'Posting', whose
      --  function takes a 'Ledger' by value. (Until 2026-11-28 the variable was not asked of, each package was given
      --  the whole of the other, and neither spec compiled.)
      --
      the_Ledger.balance    := 30;
      Ledger.opening.amount := 12;

      check (Ledger.opening.amount = 12,                     "a static member which is an object of a class that names its own is read and set");
      check (Posting.total_with (Ledger.opening, the_Ledger) = 42,   "and its function takes an object of the class which has it");
   end a_ring_through_a_Variable;

   a_function_which_is_named_as_a_Class :
   declare
      use type mutual_classes.Frond_stem.Pointer;

      the_Frond : aliased Frond.Item := Frond.construct (7);
   begin
      --  The core names the function 'stem' of 'Frond' by its class too, 'Frond_stem', which is the name of a class.
      --  (Until 2026-12-06 the function was left out, as one whose name is taken. Found by the pages of Poppler.)
      --
      check (         Frond.stem (the_Frond) /= null
             and then Frond.stem (the_Frond).length = 7
             and then Frond.span (the_Frond)        = 14,          "a function whose name, with that of its class, is the name of another class is bound");

      Frond.destruct (the_Frond);
   end a_function_which_is_named_as_a_Class;

   a_function_ahead_of_the_Class_which_it_is_named_as :
   declare
      the_Twig : aliased Twig    .Item := Twig    .construct (4);
      the_Tip  : aliased Twig_tip.Item := Twig_tip.construct (3);
   begin
      --  'Twig::tip ()' is 'Twig_tip' to the core, and the class 'Twig_tip' follows it.
      --
      check (         Twig.tip (the_Twig) = 5
             and then the_Tip.sharpness   = 3
             and then Twig_tip.scaled (the_Tip, the_Twig'unchecked_Access) = 15,
                                                                    "and so are a function and the class which follows it, where the function is the first of the two");
   end a_function_ahead_of_the_Class_which_it_is_named_as;

   --  'Hive::comb' returns a 'Comb*', 'Comb::visitor' a 'hive_visit', and the profile of 'hive_visit' points to a
   --  'Hive': a ring of three packages, which closes through two functions and a pointer to a function. The package
   --  of 'hive_visit' opens it, by a limited view of 'Hive'. (Until 2026-12-18 each had the whole of the next, and
   --  none of the three specs compiled.)
   --
   a_Ring_through_the_Functions_of_two_Classes :
   declare
      use type mutual_classes.hive_visit.Item;

      the_Hive  : aliased  mutual_classes.Hive.Item       := mutual_classes.Hive.construct;
      the_Comb  : constant mutual_classes.Comb.Pointer    := mutual_classes.Hive.comb (the_Hive);
      the_Visit : constant mutual_classes.hive_visit.Item := mutual_classes.Comb.visitor (the_Comb.all);
   begin
      check (the_Comb.cells = 6 and the_Visit /= null,     "a ring of packages which closes through two functions and a pointer to a function is bound");
      check (the_Visit (the_Hive'Access, 2) = 80,          "and the pointer to the function, whose profile points to the first class, is called");
   end a_Ring_through_the_Functions_of_two_Classes;

   finish;
end Tester;
