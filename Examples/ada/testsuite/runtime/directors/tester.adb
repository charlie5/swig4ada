with
     directors.Binding,
     directors.Speaker.Director,
     directors.Voice,
     directors.Joiner.Director,
     directors.Hider.Director,
     directors.Bell.Director,
     directors.Lodger.Director,
     directors.Tenant.Director,

     Speakers,

     swig.std_Strings,
     interfaces.C,

     Checks;


procedure Tester
--
--  Directors: virtual functions which Ada cannot call through the vtable of their class (they return, by value, a
--  class which C++ constructs, or take a plain structure by value), overridden in Ada through the director of the
--  class, and called by C++.
--
is
   use directors,
       directors.Binding,
       swig.std_Strings,
       interfaces.C,
       Checks;

   Word   : aliased std_String := to_std_String (to_C ("hi"));
   Result : aliased std_String;

begin
   the_Director :
   declare
      the_Plain : aliased Speaker.Director.Item;     -- Which does what the class does.
   begin
      say (the_Plain'unchecked_Access, Word'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "hi!",                                       "a director which is not overridden does what its class does");

      say_n (the_Plain'unchecked_Access, 2, Result'unchecked_Access);
      check (to_Ada (Result) = "aa",                                        "an overload too");

      label_of (the_Plain'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "speaker",                                   "and one which returns a class which C++ constructs");

      check (sum_of (the_Plain'unchecked_Access, 3, 4) = 7,                 "and one which takes a plain structure by value");
      check (level_of (the_Plain'unchecked_Access) = 1,                     "an object of the director is constructed by the constructor which takes nothing");

      Speaker.reveal (the_Plain, Result'unchecked_Access);
      check (to_Ada (Result) = "hidden",                                    "a protected function");

      Speaker.destruct_0 (Speaker.Item (the_Plain));
   end the_Director;

   another_Constructor :
   declare
      the_Loud : aliased Speaker.Director.Item := Speaker.Director.construct (5);
   begin
      check (level_of (the_Loud'unchecked_Access) = 5,                      "and by another constructor of its class");
      Speaker.destruct_0 (Speaker.Item (the_Loud));
   end another_Constructor;

   overridden_in_Ada :
   declare
      the_Parrot : aliased Speakers.Parrot;
   begin
      say (the_Parrot'unchecked_Access, Word'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "polly says hi",                             "C++ calls the function of Ada which overrides one that returns a string");
      check (the_Parrot.Calls = 1,                                          "with the object of Ada");

      say_n (the_Parrot'unchecked_Access, 3, Result'unchecked_Access);
      check (to_Ada (Result) = "squawk 3",                                  "and an overload of it");

      label_of (the_Parrot'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "speaker and parrot",                        "one which returns a class, and calls what the class does");

      check (sum_of (the_Parrot'unchecked_Access, 3, 4) = 12,               "one which takes a plain structure by value");
      check (level_of (the_Parrot'unchecked_Access) = 9,                    "a function which Ada calls through the vtable is overridden as before");

      Speaker.reveal (the_Parrot, Result'unchecked_Access);
      check (to_Ada (Result) = "parrot secret",                             "a protected function");

      check (fixed_of (the_Parrot'unchecked_Access) = 7,                    "one whose result has no constructor which takes nothing is not overridden");

      Speaker.speak (the_Parrot, Word'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "polly says hi" and the_Parrot.Calls = 2,    "Ada calls it through the class-wide function, which makes the virtual call");

      Speaker.destruct_0 (Speaker.Item (the_Parrot));
   end overridden_in_Ada;

   of_an_abstract_Class :
   declare
      the_Choir : aliased Speakers.Choir;
   begin
      introduce (the_Choir'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "I am choir",                                "the director of an abstract class, whose pure function Ada defines");
      check (pitch_of (the_Choir'unchecked_Access) = 440,                   "beside one which Ada calls through the vtable");

      directors.Voice.destruct_0 (directors.Voice.Item (the_Choir));
   end of_an_abstract_Class;

   of_a_derived_Class :
   declare
      the_Chatter : aliased Speakers.Chatter;
   begin
      say (the_Chatter'unchecked_Access, Word'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "chatter says hi",                           "the director of a derived class lets Ada override a function which it inherits");

      accent_of (the_Chatter'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "broad",                                     "and one of its own");

      label_of (the_Chatter'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "speaker",                                   "and one which is not overridden does what the base does");

      check (level_of (the_Chatter'unchecked_Access) = 3,                   "which the constructor of the class set up");
      Speaker.destruct_0 (Speaker.Item (the_Chatter));
   end of_a_derived_Class;

   what_a_Director_met_later :
   declare
      the_Plain  : aliased Joiner.Director.Item;                                     -- Which does what the class does.
      the_Fifth  : aliased Joiner.Director.Item := Joiner.Director.construct (5);
      the_Zipper : aliased Speakers.Zipper;
      the_Hider  : aliased Hider.Director.Item;
      the_Shy    : aliased Speakers.Shy;

      Left       : aliased std_String := to_std_String (to_C ("left"));
      Right      : aliased std_String := to_std_String (to_C ("right"));
   begin
      check (the_Fifth.count = 5,                                           "a director is constructed by a constructor which the interface file adds");
      check (the_Plain.count = 0,                                           "and by that of the class");

      declare
         the_Seventh : aliased Joiner.Director.Item := Joiner.Director.construct (Joiner.Item (the_Fifth), 2);
      begin
         check (the_Seventh.count = 7,                                      "and by one which takes an object of the class, by a name which ends as 'Self' does");
         Joiner.destruct_0 (Joiner.Item (the_Seventh));
      end;

      join_by (the_Plain'unchecked_Access, Left, Right, Result'unchecked_Access);
      check (to_Ada (Result) = "leftright",                                 "a director gives a parameter which is an rvalue reference on to its class");
      check (the_Plain.count = 1,                                           "whose function is called once");

      join_by (the_Zipper'unchecked_Access, Left, Right, Result'unchecked_Access);
      check (to_Ada (Result) = "left+right",                                "and Ada overrides such a function, and reads what it refers to");

      weigh_by (the_Plain'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "5",                                         "a parameter which can only be moved is moved to the function of the class");

      weigh_by (the_Zipper'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "a parcel of 5",                             "and Ada overrides such a function, and reads the object");

      times_by (the_Plain'unchecked_Access, 3, Result'unchecked_Access);
      check (to_Ada (Result) = "***",                                       "an operator has its director");

      times_by (the_Zipper'unchecked_Access, 3, Result'unchecked_Access);
      check (to_Ada (Result) = "***!",                                      "which Ada overrides, and which calls what the operator of the class does");

      hidden_of (the_Hider'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "joiner",                                    "a function which its class hides by another of its name is that of the base");

      hidden_of (the_Shy'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "shy",                                       "and Ada overrides it");

      Joiner.destruct_0 (Joiner.Item (the_Plain));
      Joiner.destruct_0 (Joiner.Item (the_Fifth));
      Joiner.destruct_0 (Joiner.Item (the_Zipper));
      Joiner.destruct_0 (Joiner.Item (the_Hider));
      Joiner.destruct_0 (Joiner.Item (the_Shy));
      destruct (Left);
      destruct (Right);
   end what_a_Director_met_later;

   Two_Functions_which_differ_by_their_Constancy :
   declare
      the_Bell : aliased Bell.Director.Item;
      the_Gong : aliased Speakers.Gong;
   begin
      low_of  (the_Bell'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "low",                                       "a director has the function which its class inherits");
      high_of (the_Bell'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "high",                                      "beside one of its class which differs by its constancy alone");

      low_of  (the_Gong'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "low gong",                                  "and Ada overrides the first");
      high_of (the_Gong'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "gong",                                      "and the second");

      Bell.destruct_0 (Bell.Item (the_Bell));
      Bell.destruct_0 (Bell.Item (the_Gong));
   end Two_Functions_which_differ_by_their_Constancy;

   Functions_which_take_what_is_not_shown :
   declare
      the_Lodger : aliased Lodger.Director.Item;
      the_Tenant : aliased Tenant.Director.Item;
   begin
      name_of (the_Lodger'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "lodger",                                    "a class has its director where a function of it takes what is not shown");
      room_of (the_Tenant'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "room of lodger",                            "and one which inherits such a function");

      Lodger.destruct_0 (Lodger.Item (the_Lodger));
      Tenant.destruct_0 (Tenant.Item (the_Tenant));
   end Functions_which_take_what_is_not_shown;

   destruct (Result);
   destruct (Word);
   finish;
end Tester;
