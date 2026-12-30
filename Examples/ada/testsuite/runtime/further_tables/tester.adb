with
     further_tables.Binding,
     further_tables.Whole,
     further_tables.Triple,
     further_tables.Third,
     further_tables.Deeper,
     further_tables.Rooted,
     further_tables.Below,
     further_tables.Root,
     further_tables.Twice,
     further_tables.Again,
     further_tables.Hiding,
     further_tables.Guided.Director,
     further_tables.Odd,
     further_tables.Shapes,
     further_tables.Sealed,
     further_tables.Apart,
     further_tables.Shadowing,
     further_tables.Fenced,
     further_tables.Pair,

     Overriders,

     interfaces.C.Strings,
     swig,

     Checks;


procedure Tester
--
--  Virtual functions which C++ calls by the table of a further base class: a second base, a third, and the base of a
--  second base. A type of Ada replaces the first table of its object alone, so the wrapper makes, in the place of a
--  class which overrides such a function, a class of its own which hands each call of a further table on to what
--  the first table holds. Each check calls a function of C++ which makes the virtual call by the class that it
--  names, and holds whose function was reached: the override of Ada where a type of Ada has one, and the function
--  of the class otherwise.
--
--  The last block has the shapes which are left as they were, each with what C++ reaches by the second base still.
--
is
   use further_tables,
       further_tables.Binding,
       interfaces.C,
       Checks;

   use type swig.long_long;

   No_Text : constant interfaces.C.Strings.chars_ptr := interfaces.C.Strings.null_Ptr;


   procedure check_the_Class (the_Triple : in Triple.Pointer;   Which : in String)
   --
   --  Holds that C++ reaches, by the table of each further base, what the class itself defines.
   --
   is
      the_Third : constant Third.Pointer := Triple.as_Third (the_Triple);
   begin
      check (other_by_second  (Triple.as_Second (the_Triple))          = 30,         Which & ": by the second base, the function of the class");
      check (third_by_third   (the_Third, 5)                           = 105,        Which & ": by the third, one which takes a number");
      check (scaled_by_third  (the_Third, 2.0)                         = 6.0,        Which & ": one of an object which may be changed");
      check (noted_by_third   (the_Third)                              = 33,         Which & ": one which returns nothing, and is given a reference");
      check (String'(interfaces.C.Strings.Value (named_by_third (the_Third, No_Text))) = "Triple",   Which & ": one which returns a pointer");
      check (paired_by_third  (the_Third)                              = 122,        Which & ": one which takes a pointer and a reference to a structure");
      check (    Boolean (toned_by_third (the_Third, middle))
             and not Boolean (toned_by_third (the_Third, low)),                      Which & ": one which takes an enumeration and returns a truth");
      check (quiet_by_third   (the_Third)                              = 34,         Which & ": one which throws nothing");
      check (over_by_third    (the_Third, int'(5))                     = 305,        Which & ": one of two of a name");
      check (over_by_third    (the_Third, double'(5.0))                = 405,        Which & ": and the other");
      check (padded_by_third  (the_Third)                              = 507,        Which & ": one with a default argument");
      check (wide_by_third    (the_Third, 1, 2, 3.0)                   = 123,        Which & ": one of several numbers of other sizes");
      check (chosen_by_third  (the_Third, 5)                           = -1,         Which & ": one which returns a pointer to a function");
      check (guarded_by_third (the_Third)                              = 35,         Which & ": and a protected one");
   end check_the_Class;


begin
   a_second_Base :
   declare
      the_Entire   : aliased  Overriders.Entire := (Whole.construct with null record);
      the_Whole    : aliased  Whole.Item;                       -- An object of the class, with no type of Ada.
      by_Cpp       : constant Whole.Pointer     := new_whole;   -- What C++ makes is of the class itself.
      the_Extended : aliased  Overriders.Entire := (Whole.construct (from_the_interface => 5) with null record);
   begin
      check (other_by_whole  (the_Entire'unchecked_Access)                         = 1031,   "C++ reaches the override of Ada by the class");
      check (other_by_second (Whole.as_Second (the_Entire'unchecked_Access))       = 1031,   "and by its second base, whose table no type of Ada replaces");
      check (Whole.other (Whole.Item'Class (the_Entire)'Access)                    = 1031,   "as Ada does, and the override calls the function of its parent");
      check (both_by_second  (Whole.as_Second (the_Entire'unchecked_Access))       = 22,     "A function of the second base which the class leaves is that base's");
      check (first_by_first  (the_Entire'unchecked_Access)                         = 10,     "and one of the first base is as it was");

      check (other_by_second (Whole.as_Second (the_Whole'unchecked_Access))        = 31,     "An object of the class has the function of the class by its second base");
      check (other_by_whole  (the_Whole'unchecked_Access)                          = 31,     "and by the class");
      check (Whole.other (the_Whole'Access)                                        = 31,     "and where Ada calls it");

      check (other_by_second (Whole.as_Second (by_Cpp))                            = 31,     "An object which C++ makes has it too");
      check (Whole.other (by_Cpp)                                                  = 31,     "where Ada calls it");

      --  A constructor which the interface file adds makes an object of the class itself, with 'new', which the object
      --  of the caller is made a copy of in its place: it has what that constructor gave it, and the override by each
      --  base, as an object which a constructor of the class makes. (Until 2026-12-30 its function returned the copy,
      --  an object of the class itself, which had the function of the class by the second base.)
      --
      check (Whole.made_by   (the_Extended'Access)                                 = 5,      "An object which a constructor of the interface file makes is a copy of what that made");
      check (Whole.made_by   (the_Whole'Access)                                    = 0,      "which one that a constructor of the class makes is not");
      check (other_by_whole  (the_Extended'unchecked_Access)                       = 1031,   "It has the override by the class");
      check (other_by_second (Whole.as_Second (the_Extended'unchecked_Access))     = 1031,   "and by its second base");

      free_whole (by_Cpp);

      Whole.destruct_0 (Whole.Item (the_Entire));
      Whole.destruct_0 (the_Whole);
      Whole.destruct_0 (Whole.Item (the_Extended));
   end a_second_Base;


   three_Bases :
   declare
      a_Pair        : aliased  Pair.Item            := (first => 3, second => 4);

      the_Threefold : aliased  Overriders.Threefold := (Triple.construct with null record);
      the_Unchanged : aliased  Overriders.Unchanged := (Triple.construct with null record);
      the_Triple    : aliased  Triple.Item;
      by_Cpp        : constant Triple.Pointer       := new_triple;

      the_Seeded    : aliased  Overriders.Threefold := (Triple.construct (seed     => 5,
                                                                          pair     => a_Pair'unchecked_Access,
                                                                          by_value => (first => 1, second => 20)) with null record);
      the_Copy      : aliased  Overriders.Threefold := (Triple.construct (from => the_Seeded'unchecked_Access) with null record);

      the_Third     : constant Third.Pointer        := Triple.as_Third (the_Threefold'unchecked_Access);
   begin
      check (other_by_triple  (the_Threefold'unchecked_Access)                     = 2030,   "Of three bases, C++ reaches the override by the class");
      check (other_by_second  (Triple.as_Second (the_Threefold'unchecked_Access))  = 2030,   "by the second");
      check (third_by_third   (the_Third, 5)                                       = 2005,   "and by the third, of a function which takes a number");
      check (third_by_triple  (the_Threefold'unchecked_Access, 5)                  = 2005,   "which the class reaches too");
      check (scaled_by_third  (the_Third, 2.0)                                     = 20.0,   "Of one of an object which may be changed");
      check (noted_by_third   (the_Third)                                          = 2033,   "of one which returns nothing, and is given a reference");
      check (String'(interfaces.C.Strings.Value (named_by_third (the_Third, No_Text))) = "Threefold",   "of one which returns a pointer");
      check (paired_by_third  (the_Third)                                          = 1025,   "of one which takes a pointer and a reference to a structure");
      check (    Boolean (toned_by_third (the_Third, low))
             and not Boolean (toned_by_third (the_Third, middle)),                           "of one which takes an enumeration and returns a truth");
      check (quiet_by_third   (the_Third)                                          = 2034,   "of one which throws nothing");
      check (over_by_third    (the_Third, int'(5))                                 = 2305,   "of one of two of a name");
      check (over_by_third    (the_Third, double'(5.0))                            = 2405,   "and of the other");
      check (padded_by_third  (the_Third)                                          = 2507,   "of one with a default argument");
      check (wide_by_third    (the_Third, 1, 2, 3.0)                               = 1230,   "of one of several numbers of other sizes");
      check (chosen_by_third  (the_Third, 5)                                       = 2605,   "of one which returns a pointer to a function");
      check (guarded_by_third (the_Third)                                          = 2035,   "and of a protected one");

      check_the_Class (the_Unchanged'unchecked_Access,   "A type which overrides nothing");
      check_the_Class (the_Triple'unchecked_Access,      "An object of the class");
      check_the_Class (by_Cpp,                           "An object which C++ makes");

      check (Triple.third (the_Triple'Access, 5)                                   = 105,    "Ada calls the function of the class, of an object of the class");
      check (Triple.third (Triple.Item'Class (the_Unchanged)'Access, 5)            = 105,    "and of a type which overrides nothing");

      --  A constructor with arguments gives each on to that of the class.
      --
      check (Triple.seed (the_Seeded'Access)                                       = 28,     "A constructor is given its arguments: a number, a reference and a structure by value");
      check (third_by_third (Triple.as_Third (the_Seeded'unchecked_Access), 5)     = 2005,   "and its object has the override by the third base");
      check (Triple.seed (the_Copy'Access)                                         = 1028,   "The copy constructor is given the object");
      check (third_by_third (Triple.as_Third (the_Copy'unchecked_Access), 5)       = 2005,   "and its object has the override too");

      free_triple (by_Cpp);

      Triple.destruct_0 (Triple.Item (the_Threefold));
      Triple.destruct_0 (Triple.Item (the_Unchanged));
      Triple.destruct_0 (the_Triple);
      Triple.destruct_0 (Triple.Item (the_Seeded));
      Triple.destruct_0 (Triple.Item (the_Copy));
   end three_Bases;


   an_inherited_Override :
   declare
      the_Deep    : aliased Overriders.Deep       := (Deeper.construct with null record);
      the_Deepest : aliased Overriders.Deepest    := (Overriders.Deep'(Deeper.construct with null record) with null record);
      the_Still   : aliased Overriders.Deep_still := (Overriders.Deep'(Deeper.construct with null record) with null record);
      the_Deeper  : aliased Deeper.Item;
   begin
      check (other_by_deeper (the_Deep'unchecked_Access)                           = 3000,   "Of a class which inherits the override, C++ reaches that of Ada by the class");
      check (other_by_whole  (the_Deep'unchecked_Access)                           = 3000,   "by its parent");
      check (other_by_second (Whole.as_Second (the_Deep'unchecked_Access))         = 3000,   "and by the second base of its parent");
      check (other_by_second (Whole.as_Second (the_Deepest'unchecked_Access))      = 6500,   "A type of Ada below a type of Ada overrides again, and calls that of its parent");
      check (other_by_second (Whole.as_Second (the_Still'unchecked_Access))        = 3000,   "and one which does not has the override of its parent");
      check (other_by_second (Whole.as_Second (the_Deeper'unchecked_Access))       = 31,     "An object of the class has the function which the class inherits");
      check (Deeper.deep (Deeper.Item'Class (the_Deep)'Access)                     = 40,     "and a function of its own is as it was");

      Deeper.destruct_0 (Deeper.Item (the_Deep));
      Deeper.destruct_0 (Deeper.Item (the_Deepest));
      Deeper.destruct_0 (Deeper.Item (the_Still));
      Deeper.destruct_0 (the_Deeper);
   end an_inherited_Override;


   the_Base_of_a_second_Base :
   declare
      the_Rooter : aliased  Overriders.Rooter := (Rooted.construct with null record);
      the_Rooted : aliased  Rooted.Item;
      as_Below   : constant Below.Pointer     := Rooted.as_Below (the_Rooter'unchecked_Access);
      as_Root    : constant Root.Pointer      := Root.Pointer (as_Below);
   begin
      check (root_by_rooted (the_Rooter'unchecked_Access)                          = 4000,   "Of the base of a second base, C++ reaches the override by the class");
      check (root_by_below  (as_Below)                                             = 4000,   "by the second base");
      check (root_by_root   (as_Root)                                              = 4000,   "and by the base of that one");
      check (root_by_below  (Rooted.as_Below (the_Rooted'unchecked_Access))        = 52,     "An object of the class has the function of the class");

      Rooted.destruct_0 (Rooted.Item (the_Rooter));
      Rooted.destruct_0 (the_Rooted);
   end the_Base_of_a_second_Base;


   one_Function_of_both_Bases :
   declare
      the_Doubled : aliased Overriders.Doubled := (Twice.construct with null record);
   begin
      check (both_by_twice   (the_Doubled'unchecked_Access)                        = 5000,   "Of one function of both bases, C++ reaches the override by the class");
      check (both_by_left    (the_Doubled'unchecked_Access)                        = 5000,   "by the first base");
      check (both_by_second  (Twice.as_Second (the_Doubled'unchecked_Access))      = 5000,   "and by the second");
      check (other_by_second (Twice.as_Second (the_Doubled'unchecked_Access))      = 20,     "A function of the second base alone is that base's");

      Twice.destruct_0 (Twice.Item (the_Doubled));
   end one_Function_of_both_Bases;


   --  An abstract class which declares a pure function of its second base again: a type of Ada defines it, for both
   --  tables, and the class has its construction function.
   --
   pure_Again :
   declare
      the_Sider : aliased Overriders.Sider      := (Again.construct (seed => 9) with null record);
      the_More  : aliased Overriders.Sider_more := (Overriders.Sider'(Again.construct with null record) with null record);
   begin
      check (side_by_again (the_Sider'unchecked_Access)                            = 6000,   "A pure function which the class declares again is defined by Ada for the class");
      check (side_by_side  (Again.as_Side (the_Sider'unchecked_Access))            = 6000,   "and for the second base, which declares it");
      check (more_by_side  (Again.as_Side (the_Sider'unchecked_Access))            = 72,     "A function of that base which the class defines is the class's");
      check (lead_by_lead  (the_Sider'unchecked_Access)                            = 71,     "as one of the first base is");
      check (Again.seed (the_Sider'Access)                                         = 9,      "The constructor of the abstract class is given its argument");
      check (more_by_side  (Again.as_Side (the_More'unchecked_Access))             = 6072,   "A type below overrides the function which is not pure, for the second base");
      check (side_by_side  (Again.as_Side (the_More'unchecked_Access))             = 6000,   "and has the definition of its parent");

      Again.destruct_0 (Again.Item (the_Sider));
      Again.destruct_0 (Again.Item (the_More));
   end pure_Again;


   a_hidden_Name :
   declare
      the_Hider : aliased Overriders.Hider := (Hiding.construct with null record);
   begin
      check (other_by_second (Whole.as_Second (the_Hider'unchecked_Access))        = 7000,   "A function which the class hides by one that takes more is handed on");
      check (other_by_hiding (the_Hider'unchecked_Access, 5)                       = 78,     "and the one which hides it is as it was");

      Hiding.destruct_0 (Hiding.Item (the_Hider));
   end a_hidden_Name;


   a_Director :
   declare
      the_Guide     : aliased Overriders.Guide       := (Guided.Director.construct (seed => 3) with null record);
      the_Still     : aliased Overriders.Guide_still := (Guided.Director.construct with null record);
      the_Guideless : aliased Overriders.Guideless   := (Guided.construct (seed => 4) with null record);
   begin
      check (other_by_guided  (the_Guide'unchecked_Access)                         = 8000,   "Of a director, C++ reaches the override of Ada by the class");
      check (other_by_second  (Guided.as_Second (the_Guide'unchecked_Access))      = 8000,   "and by the second base");
      check (summed_by_guided (the_Guide'unchecked_Access)                         = 8034,   "and the override of what the director defines");
      check (Guided.seed (the_Guide'Access)                                        = 3,      "The constructor of the director is given its argument");

      check (other_by_second  (Guided.as_Second (the_Still'unchecked_Access))      = 80,     "A type which overrides nothing of the director has the function of the class");
      check (summed_by_guided (the_Still'unchecked_Access)                         = 7,      "and what the director defines");

      check (other_by_second  (Guided.as_Second (the_Guideless'unchecked_Access))  = 8500,   "A type which is derived from the class, and not from its director, overrides too");
      check (Guided.seed (the_Guideless'Access)                                    = 4,      "and its constructor is given its argument");

      Guided.destruct_0 (Guided.Item (the_Guide));
      Guided.destruct_0 (Guided.Item (the_Still));
      Guided.destruct_0 (Guided.Item (the_Guideless));
   end a_Director;


   --  What is left as it was: C++ reaches the override by the class and its first base, and the function of the class
   --  by the second base.
   --
   left_as_they_were :
   declare
      the_Odder  : aliased  Overriders.Odder  := (Odd.construct       with null record);
      the_Closed : aliased  Overriders.Closed := (Sealed.construct    with null record);
      the_Parted : aliased  Overriders.Parted := (Apart.construct     with null record);
      the_Shadow : aliased  Overriders.Shadow := (Shadowing.construct with null record);
      the_Fenced : aliased  Fenced.Item;
      as_Shapes  : constant Shapes.Pointer    := Odd.as_Shapes (the_Odder'unchecked_Access);
   begin
      check (plain_by_shapes    (as_Shapes)                                        = 9000,   "A function beside those which are not handed on is handed on");
      check (many_by_shapes     (as_Shapes)                                        = 101,    "One of any number of arguments is the class's by the second base");
      check (on_value_by_shapes (as_Shapes)                                        = 191,    "and so is one of an lvalue alone");
      check (Odd.on_value (Odd.Item'Class (the_Odder)'Access)                      = 9100,   "which Ada overrides for the class");
      check (restless_by_shapes (as_Shapes)                                        = 192,    "one of a volatile object");
      check (number_by_shapes   (as_Shapes)                                        = 193,    "a conversion operator");
      check (sealed_by_shapes   (as_Shapes)                                        = 194,    "and one which the class declares final");

      check (other_by_second (Sealed.as_Second (the_Closed'unchecked_Access))      = 95,     "A final class is the class's by the second base");
      check (Sealed.other (Sealed.Item'Class (the_Closed)'Access)                  = 9500,   "and Ada's by the class");

      check (first_by_first  (the_Parted'unchecked_Access)                         = 9600,   "A class which overrides nothing of its second base has the override of Ada by the first");
      check (other_by_second (Apart.as_Second (the_Parted'unchecked_Access))       = 20,     "and the function of the second base by that");

      check (third_by_third (Triple.as_Third (the_Shadow'unchecked_Access), 5)     = 105,    "A function which the class hides by one that takes as much is the class's by the third base");
      check (quiet_by_third (Triple.as_Third (the_Shadow'unchecked_Access))        = 9734,   "and one beside it is handed on");

      check (other_by_second (Fenced.as_Second (the_Fenced'unchecked_Access))      = 98,     "A class with a virtual base is made as it was");

      Odd      .destruct_0 (Odd      .Item (the_Odder));
      Sealed   .destruct_0 (Sealed   .Item (the_Closed));
      Apart    .destruct_0 (Apart    .Item (the_Parted));
      Shadowing.destruct_0 (Shadowing.Item (the_Shadow));
      Fenced   .destruct_0 (the_Fenced);
   end left_as_they_were;


   finish;
end Tester;
