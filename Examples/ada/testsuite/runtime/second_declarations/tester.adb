with
     second_declarations.Binding,
     second_declarations.Plain,
     second_declarations.Status,
     second_declarations.Token,
     second_declarations.Left,
     second_declarations.Right,
     second_declarations.Cord,
     second_declarations.Sealed,
     second_declarations.Inner,

     swig,
     interfaces.C,

     Checks;


procedure Tester
--
--  A function which is declared a second time, with a type of it written otherwise than the first time: C++ has one
--  function, which is bound once. That nothing is said of the second declaration, and that the later of two functions
--  which are two is said to be left out still, the warnings which the case expects hold.
--
is
   use second_declarations,
       second_declarations.Binding,
       interfaces.C,
       Checks;

   use type swig.bool;

   the_Plain : aliased Plain.item := (v => 7);
begin
   A_friend_which_is_defined_after_its_Class :
   declare
      the_First  : aliased Status.item := (rep => 1);
      the_Second : aliased Status.item := (rep => 2);
   begin
      swap (the_First'unchecked_Access, the_Second'unchecked_Access);

      check (the_First.rep = 2 and the_Second.rep = 1,    "a friend which is declared in its class and defined after it is bound, once");
   end A_friend_which_is_defined_after_its_Class;


   Functions_which_are_declared_twice :
   begin
      check (value_of (the_Plain'unchecked_Access) = 7,   "a function which is defined with its type written from the namespace is bound");
      check (twice    (the_Plain'unchecked_Access) = 14,  "and one which is written alike both times, as it was");
      check (bump  (4) = 5,                               "one which is declared by a typedef and defined by what that names is bound");
      check (halve (8) = 4,                               "and one whose parameter is a constant itself the second time");
      check (weigh (the_Plain) = 8,                       "and one which is given such an object by value");
   end Functions_which_are_declared_twice;


   A_friend_which_is_declared_ahead_of_its_Class :
   declare
      the_Token  : aliased Token.item := Token.construct (3);
      its_Like   : aliased Token.item := Token.construct (3);
      Another    : aliased Token.item := Token.construct (4);
   begin
      check (same (the_Token'unchecked_Access, its_Like'unchecked_Access) /= swig.bool'Val (0),
                                                          "a function which is declared, and defined as a friend within its class, is bound");
      check (same (the_Token'unchecked_Access, Another'unchecked_Access)   = swig.bool'Val (0),
                                                          "and tells two objects apart");
   end A_friend_which_is_declared_ahead_of_its_Class;


   Default_arguments :
   begin
      check (scaled (the_Plain'unchecked_Access, 2) = 14, "a function whose second declaration gives the default argument is bound with both arguments");
      check (scaled (the_Plain'unchecked_Access)    = 21, "and with one, by the default of the second declaration");
      check (raised (the_Plain'unchecked_Access, 5) = 12, "one whose first declaration gives it is bound with both");
      check (raised (the_Plain'unchecked_Access)    = 9,  "and with one");
   end Default_arguments;


   A_friend_of_two_Classes :
   declare
      the_Left  : aliased Left .item := Left .construct;
      the_Right : aliased Right.item := Right.construct;
   begin
      check (sum (the_Left'unchecked_Access, the_Right'unchecked_Access) = 3,
                                                          "a friend which two classes declare, and which is defined after them, is bound");
   end A_friend_of_two_Classes;


   Beside_another_Function :
   begin
      check (grown (the_Plain'unchecked_Access)                         = 9,     "a function which is declared twice beside another of its name is bound");
      check (grown (the_Plain'unchecked_Access, int' (3))               = 10,    "with each of its arguments");
      check (grown (the_Plain'unchecked_Access, interfaces.C.long' (3)) = 110,   "and the other is bound too");
   end Beside_another_Function;


   Friends_as_their_Classes_have_them :
   declare
      the_Sealed : aliased Sealed.item      := Sealed.construct;
      the_Inner  : aliased Inner .item      := (i => 6);
   begin
      check (peek (the_Sealed'unchecked_Access) = 4,      "a friend which is declared in the private part of its class is bound");
      check (inner_value (the_Inner'unchecked_Access) = 6,
                                                          "and one which names a type of its class as the class has it");
      check (shelved (the_Plain'unchecked_Access) = 27,   "a friend of a class template with no instance is bound by its other declaration");
      check (hidden_value (the_Plain'unchecked_Access) = 37,
                                                          "and so is one of a class which is private to another");
   end Friends_as_their_Classes_have_them;


   Two_which_are_two :
   begin
      check (pick (the_Plain'unchecked_Access) = 1,       "of two functions which C++ tells apart and Ada does not, the first is bound");
      check (turn (1.0) = 1,                              "so it is with two which differ by types that are one type of Ada");
   end Two_which_are_two;


   A_class_of_an_inline_Namespace :
   declare
      the_First  : aliased Cord.item := (rep => 5);
      the_Second : aliased Cord.item := (rep => 6);
   begin
      swap (the_First'unchecked_Access, the_Second'unchecked_Access);

      check (the_First.rep = 6 and the_Second.rep = 5,    "a friend of a class of an inline namespace, which is defined with that class named otherwise, is bound");
   end A_class_of_an_inline_Namespace;

   finish;
end Tester;
