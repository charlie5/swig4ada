with
     before_cpp17.Binding,
     before_cpp17.Sealed,
     before_cpp17.Watched,
     before_cpp17.Keeper,
     before_cpp17.Heir,
     before_cpp17.Old_style,
     before_cpp17.lock_like,
     before_cpp17.Safe,
     before_cpp17.Outer,
     before_cpp17.Inner,
     before_cpp17.int_Box,
     before_cpp17.Named,
     before_cpp17.Moved,
     before_cpp17.Counted,
     before_cpp17.Plain,
     before_cpp17.Maker,

     interfaces.C,

     Checks;


procedure Tester
--
--  Classes which C++ constructs, in a binding whose wrapper is compiled as C++11, which the tool is told ('-std=c++11').
--
--  The function of the wrapper by which Ada constructs an object is given the place of the object, and makes it there, so
--  that a class which can be neither copied nor moved is constructed as any other is. (It returned the object, which no
--  standard before C++17 allows of such a class, and the wrapper did not compile.) A function which returns such a class by
--  value is left out, as nothing can hand its result on before C++17, and a virtual one keeps its place.
--
is
   use before_cpp17,
       Checks;

   package C renames interfaces.C;

   use type C.int;

begin
   What_can_be_neither_copied_nor_moved :
   declare
      the_Sealed  :         Sealed.Item    := Sealed.construct;
      a_Sealed    :         Sealed.Item    := Sealed.construct (41);

      the_Watched : aliased Watched.Item   := Watched.construct;
      a_Watched   : aliased Watched.Item   := Watched.construct (7);

      the_Keeper  :         Keeper.Item    := Keeper.construct;
      a_Keeper    :         Keeper.Item    := Keeper.construct (10);
      one_Keeper  :         Keeper.Item    := Keeper.construct (10, 20);

      the_Heir    :         Heir.Item      := Heir.construct;
      an_Heir     :         Heir.Item      := Heir.construct (3, 4);

      the_Old     :         Old_style.Item := Old_style.construct;
      an_Old      :         Old_style.Item := Old_style.construct (8);

      the_Lock    :         lock_like.Item := lock_like.construct;
      a_Lock      :         lock_like.Item := lock_like.construct (12);

      the_Safe    :         Safe.Item      := Safe.construct (77);
      the_Outer   :         Outer.Item     := Outer.construct;
      the_Inner   :         Inner.Item     := Inner.construct (15);
      the_Box     :         int_Box.Item   := int_Box.construct (31);
      the_Named   :         Named.Item     := Named.construct (19);
   begin
      check (Sealed.get (the_Sealed) = 0,                           "a class which says that it is neither copied nor moved is made by its default constructor");
      check (Sealed.get (a_Sealed) = 41,                            "and by one which takes a number");

      check (Watched.watch (the_Watched'Access) = 1,                "a class with virtual functions which says so is made by its default constructor");
      check (Watched.watch (a_Watched'Access) = 7,                  "and by one which takes a number");
      check (Binding.watch_of (a_Watched'unchecked_Access) = 107,   "and C++ calls its virtual function");

      check (Keeper.held (the_Keeper) = 0,                          "a class which holds one is made by its default constructor");
      check (Keeper.held (a_Keeper) = 13,                           "by one with a default argument");
      check (Keeper.held (one_Keeper) = 30,                         "and by that with each argument given");
      check (Sealed.get (a_Keeper.kept) = 13,                       "and what it holds is made with it");

      check (Sealed.get (Heir.as_Sealed (the_Heir).all) = 5,        "a class which is derived from one is made by its default constructor");
      check (Heir.twice (an_Heir) = 14,                             "and by one which takes two numbers");

      check (Old_style.number (the_Old) = 3,                        "a class whose copy constructor is private and never defined is made by its default constructor");
      check (Old_style.number (an_Old) = 8,                         "and by one which takes a number");

      check (the_Lock.v = 9,                                        "a class whose name a function hides is made by its default constructor");
      check (a_Lock.v = 12,                                         "and by one which takes a number");
      check (Binding.lock_like (4) = 5,                             "and the function which hides it is called");

      check (Safe.code_of (the_Safe) = 77,                          "a class of a namespace is made");
      check (the_Outer.inner.v = 9,                                 "a class which holds a nested one is made");
      check (the_Inner.v = 15,                                      "and the nested class by itself");
      check (the_Box.value = 31,                                    "an instance of a template is made");
      check (the_Named.n = 19,                                      "and a class whose constructor has a parameter named 'self'");
   end What_can_be_neither_copied_nor_moved;


   What_is_moved_or_copied :
   --
   --  Each object is made once, and nothing copies it.
   --
   declare
      the_Moved   : aliased Moved.Item   := Moved.construct;
      a_Moved     : aliased Moved.Item   := Moved.construct (6);
      from_Moved  :         Moved.Item   := Moved.construct (a_Moved'unchecked_Access);     -- Which moves from it.

      the_Counted : aliased Counted.Item := Counted.construct;
      a_Counted   : aliased Counted.Item := Counted.construct (9);
   begin
      check (the_Moved.m = 4,                                       "a class which can only be moved is made by its default constructor");
      check (from_Moved.m = 6 and a_Moved.m = -1,                   "and by its move constructor, which takes from the other");

      check (the_Counted.value = 6 and a_Counted.value = 9,         "a class which is copied is made by its default constructor and by one which takes a number");
      check (Counted.made = 2 and Counted.copied = 0,               "each of them once, with no copy made");

      declare
         a_Copy : Counted.Item := Counted.construct (a_Counted'unchecked_Access);
      begin
         check (a_Copy.value = 9,                                   "and by its copy constructor");
         check (Counted.made = 2 and Counted.copied = 1,            "which is called once");
      end;

      Binding.moved_of (5, the_Moved'unchecked_Access);
      check (the_Moved.m = 10,                                      "a function returns a class which can only be moved, as C++11 moves it");

      Binding.counted_of (20, the_Counted'unchecked_Access);
      check (the_Counted.value = 21,                                "and one which is copied");
   end What_is_moved_or_copied;


   What_C_makes :
   declare
      the_Plain : constant Plain.Item := Plain.construct;
      a_Plain   : constant Plain.Item := Plain.construct (5);
   begin
      check (the_Plain.a = 1 and the_Plain.b = 2,                   "a class which C++ does not construct is returned by its default constructor");
      check (a_Plain.a = 5 and a_Plain.b = 6,                       "and by one which takes a number");
   end What_C_makes;


   What_returns_what_cannot_be_handed_on :
   --
   --  The functions which return a 'Sealed' by value are left out, with a warning. The place of the virtual one is kept, so
   --  that the virtual function after it is the one which is called.
   --
   declare
      the_Maker : aliased Maker.Item := Maker.construct;
   begin
      check (Maker.after (the_Maker'Access) = 23,                   "the virtual function after one which is left out has its own place");
      check (Binding.after_of (the_Maker'unchecked_Access) = 123,   "and C++ calls it");
   end What_returns_what_cannot_be_handed_on;


   finish;
end Tester;
