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
     mutual_classes.Strand,
     mutual_classes.Warp,
     mutual_classes.Weft,
     mutual_classes.Phrase,
     mutual_classes.Verb,
     mutual_classes.Clause,
     mutual_classes.Storage,
     mutual_classes.Memory,
     mutual_classes.Stream,
     mutual_classes.Binding,

     interfaces.C,
     System,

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


   --  The package of a typedef of a pointer needs that of the class, which names a pointer to the typedef: the package of the
   --  class is cut from that of the typedef, and has an address. (Until 2026-12-20 no spec of such a ring compiled.)
   --
   Rings_through_a_Typedef_of_a_Pointer :
   declare
      One   : aliased  Strand.Item := Strand.construct;
      Two   : aliased  Strand.Item := Strand.construct;
      Both  : aliased  array (1 .. 2) of aliased Strand.Pointer := [One'unchecked_Access, Two'unchecked_Access];
      the_Warp : aliased Warp.Item := Warp.construct;
      the_Weft : aliased Weft.Item := Weft.construct;
   begin
      Strand.link (One, Both'Address);
      check (One.n = 3,                                    "a function of a class takes a pointer to a typedef of a pointer to it");
      Strand.one (One, Two'Access);
      check (One.n = 4,                                    "and a pointer to a typedef of the class");
      check (Strand.first (One).n = 4,                     "one returns a typedef of a pointer to it");
      check (Strand.second (One, Both'Address).n = 1,      "and one a pointer to a typedef of it");

      declare
         the_Wefts : Weft.Pointer;
         for the_Wefts'Address use Warp.wefts (the_Warp);
         pragma Import (C, the_Wefts);
      begin
         check (the_Wefts.n = 4 and Boolean (Binding.is_the_warp (Weft.warps (the_Weft))) and Weft.warps (the_Weft).all.n = 3,
                                                           "two classes each of which gives a pointer to a typedef of a pointer to the other");
      end;
   end Rings_through_a_Typedef_of_a_Pointer;


   --  The ring of three is cut where 'Clause' names 'Phrase', by a limited view; an override of 'add' has the profile of that
   --  which it overrides, and whatever has no need to be cut has the whole of what it names.
   --
   a_Ring_of_three_Classes_with_virtual_Functions :
   declare
      the_Verb   : aliased  Verb  .Item    := Verb  .construct;
      the_Phrase : aliased  Phrase.Item    := Phrase.construct (the_Verb'unchecked_Access);
      the_Clause : constant Clause.Pointer := Verb  .clause    (the_Verb'Access);
      own_Clause : aliased  Clause.Item    := Clause.construct;
   begin
      check (the_Phrase.n = 6,                             "a constructor which takes a class that leads back to its own");
      Clause.add (the_Clause.all, the_Phrase'Access);
      check (the_Clause.n = 60,                            "and an override of a class below the third, which Ada calls through the pointer that the second gives");
      Clause.add (own_Clause, the_Phrase'Access);
      check (own_Clause.n = 6,                             "where that of the class itself is called for one of its own");
   end a_Ring_of_three_Classes_with_virtual_Functions;


   --  A typedef of a class of a ring of three, which another class of the ring names, is named by the class which it is a
   --  typedef of, as the context of the spec asks for that.
   --
   a_Typedef_of_a_Class_in_a_Ring :
   declare
      the_Storage : constant Storage.Item    := Storage.construct;
      the_Memory  : aliased  Memory .Item    := Memory .construct;
      the_Stream  : constant Stream .Pointer := Storage.stream (the_Storage);
   begin
      check (Storage.map (the_Storage, the_Stream) = 16,         "a class of a ring which takes a pointer to a typedef of another of it, and returns one");
      check (Stream.pad (the_Stream.all, the_Memory'Access) = 17,
                                                                 "and the class of the typedef, which takes the third");
      check (Memory.get (the_Memory).all.n = 7,                  "which gives the first");
   end a_Typedef_of_a_Class_in_a_Ring;

   finish;
end Tester;
