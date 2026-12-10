with
     hidden_names.Binding,
     hidden_names.status,
     hidden_names.shape,
     hidden_names.square,
     hidden_names.reader,
     hidden_names.Content,
     hidden_names.Data,
     hidden_names.clock,
     hidden_names.point,
     hidden_names.Points,
     hidden_names.Pointers,

     Counters,

     interfaces.C,

     Checks;


procedure Tester
--
--  Classes and an enumeration whose name another declaration of their scope hides: a function, a variable or a member
--  of that name. C++ takes the name alone for that declaration, so each is named with its keyword in the wrapper.
--  (Until 2026-12-11 it was named alone, and the wrapper of a module which has one did not compile. Found by 'struct
--  Data Data;' of the 'PdfContent' of PoDoFo 1.1.3.) The checks of the suite ask the compiler of each class by that name.
--
is
   use hidden_names,
       hidden_names.Binding,
       interfaces.C,
       Checks;

   use type hidden_names.colour,
            hidden_names.Pointers.gauge_Pointer,
            hidden_names.Pointers.handle_Pointer;

begin
   a_Structure_and_a_Function :
   declare
      the_Status : aliased status.Item := made_status (5);
   begin
      --  'struct status' and the function 'status', as C has 'struct stat' and 'stat'.
      --
      check (the_Status.mode = 5 and the_Status.links = 1,          "a structure whose name a function hides is returned by value");
      check (mode_of (the_Status'unchecked_Access) = 5,             "and is given by a reference");

      relink (the_Status'unchecked_Access, 3);
      check (the_Status.links = 3,                                  "and by a pointer, through which C++ changes it");
   end a_Structure_and_a_Function;

   a_Class_with_virtual_Functions :
   declare
      the_Shape  : aliased shape .Item := shape .construct (3);
      the_Square : aliased square.Item := square.construct;
   begin
      check (         shape.area (the_Shape'Access) = 3
             and then area_of (the_Shape'unchecked_Access) = 3
             and then shape.kinds = 3,                              "a class whose name a function hides is constructed, and its functions are called");
      check (         square.area (the_Square'Access) = 16
             and then area_of (the_Square'unchecked_Access) = 16
             and then the_Square.sides = 4,                         "and a class which is derived from it overrides its virtual function, for Ada and for C++");

      shape .destruct_0 (the_Shape);
      square.destruct_0 (the_Square);
   end a_Class_with_virtual_Functions;

   an_abstract_Class :
   declare
      the_Counter : aliased Counters.Item := (reader.construct (10) with null record);
   begin
      check (drained (the_Counter'unchecked_Access, 3) = 11 + 12 + 13,
                                                                    "an abstract class whose name a function hides is the parent of a type of Ada, which C++ dispatches to");
      check (the_Counter.place = 13,                                "and its constructor was given its argument");
   end an_abstract_Class;

   a_nested_Structure_and_a_Member :
   declare
      the_Content : aliased Content.Item := Content.construct;
      Taken       : aliased Data.Item;
   begin
      --  'struct Data Data;', a member of 'Content', which declares the structure 'Data'. 'shown' and 'held' are
      --  declared ahead of the member, and name the structure with no keyword.
      --
      check (         Content.shown (the_Content).size = 10
             and then Content.held  (the_Content).kind = 20,        "a nested structure which a member of its name hides is returned by a reference and by a pointer");

      Content.held (the_Content).size := 30;
      Taken := Content.taken (the_Content);
      check (Taken.size = 30 and Taken.kind = 20,                   "and by value");

      Taken.kind := 40;
      Content.give (the_Content, Taken'unchecked_Access);
      check (Content.shown (the_Content).kind = 40,                 "and is given to a function of its class");
   end a_nested_Structure_and_a_Member;

   in_a_Namespace :
   declare
      the_Clock : constant clock.Item := (ticks => 100);
   begin
      check (later (the_Clock, 5).ticks = 105,                      "a structure of a namespace, whose name a function of the namespace hides, is taken and returned by value");
   end in_a_Namespace;

   an_Enumeration :
   begin
      --  'rank_of' names the enumeration with no keyword, ahead of the variable 'colour'.
      --
      check (rank_of (green) = 1 and following (blue) = red,        "an enumeration whose name a variable hides is taken and returned");
   end an_Enumeration;

   an_Instance_of_a_Template :
   declare
      the_Points : aliased Points.Item := Points.construct;
      One        : aliased point.Item := (x => 1, y => 2);
      Two        : aliased point.Item := (x => 3, y => 4);
   begin
      Points.add (the_Points, One'unchecked_Access);
      Points.add (the_Points, Two'unchecked_Access);

      check (         Points.size (the_Points) = 2
             and then Points.get  (the_Points, 1).y = 4
             and then total (the_Points'unchecked_Access) = 10,     "a vector of a structure whose name a function hides is filled by Ada and read by C++");

      Points.destruct (the_Points);
   end an_Instance_of_a_Template;

   a_Function_ahead_of_its_Structure :
   begin
      --  The function is declared first, so the core gives the structure no symbol: it is a structure which is
      --  declared and not defined, and the function of its name is bound.
      --
      --  Ada too has the two of one name, the function and the type, each in its package.
      --
      check (raised (6) /= null and then Binding.gauge (raised (6)) = 6,
                                                                    "a function which is declared ahead of the structure of its name is bound, and takes a pointer to it");
   end a_Function_ahead_of_its_Structure;

   a_Structure_which_a_Keyword_alone_declares :
   begin
      check (opened (9) /= null and then Binding.handle (opened (9)) = 9,
                                                                    "a function of the name of a structure which a keyword alone declares takes a pointer to it");
   end a_Structure_which_a_Keyword_alone_declares;

   finish;
end Tester;
