with
     destructs_in_place.Binding,
     destructs_in_place.Shape,
     destructs_in_place.Solid,
     destructs_in_place.Prism,
     destructs_in_place.Lodged,
     destructs_in_place.Boxed_int,
     destructs_in_place.Round,
     destructs_in_place.Ring,
     destructs_in_place.Above_virtual,
     destructs_in_place.Above_plain,

     interfaces.C,

     Checks;


procedure Tester
--
--  Classes with a table of virtual functions whose destructor is not virtual. 'destruct' of one destructs an object
--  where it is and frees nothing, as 'destruct_0' does and as the manual has it, so it is right of an object which
--  Ada declared; an object which C++ made is freed by 'delete'. (Until 2026-12-27 'destruct' of such a class was a
--  function of the wrapper which destructs and then frees, where the wrapper makes the destructor: of an object
--  which Ada declared it gave a place on the stack to 'operator delete'.) Beside them, classes whose destructor is
--  virtual, of which 'destruct' frees, as it did, and classes with a base class which the interface file does not
--  show, of which the tool does not see whether the destructor is virtual: the compiler says, in the wrapper.
--
--  The case replaces the global 'operator delete', which counts what it is given.
--
is
   use destructs_in_place,
       destructs_in_place.Binding,
       interfaces.C,
       Checks;

   function Destructed   return int is (counted (destructors));
   function Freed        return int is (counted (by_the_global_operator));     -- What the global 'operator delete' was given.
   function Freed_by_its return int is (counted (by_lodged));                  -- And that of the class 'Lodged'.

begin
   Declared_by_Ada :
   declare
      Before     : constant int := Destructed;
      At_first   : constant int := Freed;

      the_Shape  : aliased Shape    .Item := Shape    .construct;
      the_Solid  : aliased Solid    .Item := Solid    .construct;
      the_Prism  : aliased Prism    .Item := Prism    .construct;
      the_Lodged : aliased Lodged   .Item := Lodged   .construct;
      the_Boxed  : aliased Boxed_int.Item := Boxed_int.construct;
   begin
      check (        Shape    .area   (the_Shape 'Access) = 16
             and then Solid    .volume (the_Solid 'Access) = 64
             and then Prism    .volume (the_Prism 'Access) = 48
             and then Lodged   .rent   (the_Lodged'Access) = 900
             and then Boxed_int.twice  (the_Boxed 'Access) = 0,     "objects which Ada declares, of classes with virtual functions whose destructor is not virtual, are constructed by C++");

      Shape.destruct (the_Shape);

      check (Destructed = Before + 1,                               "'destruct' of an object which Ada declared runs the destructor which C++ gives its class");
      check (Freed = At_first,                                      "and frees nothing");

      Solid.destruct (the_Solid);

      check (Destructed = Before + 2 and Freed = At_first,          "so with a destructor which the class defines");

      Prism.destruct (the_Prism);

      check (Destructed = Before + 3 and Freed = At_first,          "with that of a class which is derived from such a class");

      Lodged.destruct (the_Lodged);

      check (Destructed = Before + 4 and Freed = At_first,          "with that of a class which has an 'operator delete' of its own");
      check (Freed_by_its = 0,                                      "which is not called");

      Boxed_int.destruct (the_Boxed);

      check (Destructed = Before + 5 and Freed = At_first,          "and with that of a template instance");
   end Declared_by_Ada;


   Made_by_Cpp :
   declare
      Before    : constant int           := Destructed;
      At_first  : constant int           := Freed;

      the_Shape : constant Shape.Pointer := make_shape;
      the_Other : constant Shape.Pointer := make_shape;
      the_Solid : constant Solid.Pointer := make_solid;
      the_Prism : constant Prism.Pointer := make_prism;
   begin
      check (Shape.area (the_Shape) = 16 and Prism.volume (the_Prism) = 48,
                                                                    "objects of such classes which C++ makes are read");

      Shape.destruct (the_Shape.all);

      check (Destructed = Before + 1 and Freed = At_first,          "'destruct' of an object which C++ made destructs it and frees nothing, as 'destruct_0' does");

      give_back (the_Shape);     -- Its storage, with no destructor.

      Shape.delete (the_Other);

      check (Destructed = Before + 2 and Freed = At_first + 1,      "'delete' destructs such an object and frees it");

      Solid.destruct_0 (the_Solid.all);

      check (Destructed = Before + 3 and Freed = At_first + 1,      "'destruct_0' destructs one where it is");

      give_back (the_Solid);

      Prism.delete (the_Prism);

      check (Destructed = Before + 4 and Freed = At_first + 2,      "and 'delete' frees one of a class which is derived from such a class");
   end Made_by_Cpp;


   By_the_Operator_of_its_Class :
   declare
      Before     : constant int            := Destructed;
      At_first   : constant int            := Freed;

      the_Lodged : constant Lodged.Pointer := make_lodged;
      the_Other  : constant Lodged.Pointer := make_lodged;
   begin
      Lodged.destruct (the_Lodged.all);

      check (Destructed = Before + 1 and Freed_by_its = 0,          "'destruct' of a class with an 'operator delete' of its own does not call the operator");

      give_back (the_Lodged);

      Lodged.delete (the_Other);

      check (Destructed = Before + 2 and Freed_by_its = 1,          "'delete' frees an object of it by that operator");
      check (Freed = At_first,                                      "and not by the global one");
   end By_the_Operator_of_its_Class;


   Of_a_template_Instance :
   declare
      Before    : constant int               := Destructed;
      At_first  : constant int               := Freed;

      the_Boxed : constant Boxed_int.Pointer := make_boxed;
      the_Other : constant Boxed_int.Pointer := make_boxed;
   begin
      check (Boxed_int.twice (the_Boxed) = 42,                      "an object of a template instance with virtual functions is read");

      Boxed_int.destruct (the_Boxed.all);

      check (Destructed = Before + 1 and Freed = At_first,          "'destruct' of it destructs the object and frees nothing");

      give_back (the_Boxed);

      Boxed_int.delete (the_Other);

      check (Destructed = Before + 2 and Freed = At_first + 1,      "and 'delete' frees one");
   end Of_a_template_Instance;


   With_a_virtual_Destructor :
   declare
      Before    : constant int           := Destructed;
      At_first  : constant int           := Freed;

      the_Round : constant Round.Pointer := make_round;
      the_Ring  : constant Ring .Pointer := make_ring;
      the_Other : constant Ring .Pointer := make_ring;
      the_Third : constant Round.Pointer := make_round;

      Declared  : aliased  Round.Item    := Round.construct;
   begin
      check (Round.girth (the_Round) = 31 and Ring.girth (the_Ring) = 25,
                                                                    "objects of classes whose destructor is virtual are read");

      Round.destruct (the_Round.all);

      check (Destructed = Before + 1 and Freed = At_first + 1,      "'destruct' of a class whose destructor is virtual destructs the object and frees it, as it did");

      Ring.destruct (the_Ring.all);

      check (Destructed = Before + 2 and Freed = At_first + 2,      "so does that of a class whose destructor is virtual by its base");

      Round.destruct (Round.Item'Class (the_Other.all));

      check (Destructed = Before + 3 and Freed = At_first + 3,      "also where the call dispatches from the base");

      Round.delete (the_Third);

      check (Destructed = Before + 4 and Freed = At_first + 4,      "'delete' frees such an object too");

      Round.destruct_0 (Declared);

      check (Destructed = Before + 5 and Freed = At_first + 4,      "and 'destruct_0' destructs one which Ada declared where it is");
   end With_a_virtual_Destructor;



   With_a_Base_which_is_not_shown :
   declare
      Before      : constant int                   := Destructed;
      At_first    : constant int                   := Freed;

      the_Virtual : constant Above_virtual.Pointer := make_above_virtual;
      the_Plain   : constant Above_plain  .Pointer := make_above_plain;
      the_Other   : constant Above_plain  .Pointer := make_above_plain;
   begin
      check (Above_virtual.level (the_Virtual) = 2 and Above_plain.level (the_Plain) = 3,
                                                                    "objects of classes with a base class which the interface file does not show are read");

      Above_virtual.destruct (the_Virtual.all);

      check (Destructed = Before + 1 and Freed = At_first + 1,      "'destruct' of one whose destructor is virtual by that base frees the object: the compiler says that it is");

      Above_plain.destruct (the_Plain.all);

      check (Destructed = Before + 2 and Freed = At_first + 1,      "and that of one whose destructor is not virtual frees nothing");

      give_back (the_Plain);

      Above_plain.delete (the_Other);

      check (Destructed = Before + 3 and Freed = At_first + 2,      "which 'delete' frees");
   end With_a_Base_which_is_not_shown;

   finish;
end Tester;
