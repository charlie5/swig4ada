with
     callbacks.Binding,
     callbacks.Sample,
     callbacks.Listener,
     callbacks.Handlers,
     callbacks.Button,
     callbacks.Measure,
     callbacks.Namer,
     callbacks.Pair,
     callbacks.Pair_view,
     callbacks.Reader,
     callbacks.Chain,
     callbacks.Link,
     callbacks.Spender_pointer,
     callbacks.Grid,
     swig.Pointers,
     callbacks.Hop,
     callbacks.Operation,
     callbacks.Tristate,
     callbacks.tristate_keyword_t,
     callbacks.tristate_maker_t,
     callbacks.Teller,
     callbacks.Adder,
     callbacks.Trigger,
     callbacks.Stepper,
     callbacks.Stepper_below,
     callbacks.Counted_below,
     callbacks.Stepped,
     callbacks.Stepper_within,
     callbacks.Step_cache,

     ada_Functions,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Functions of Ada which C++ calls: given as parameters, kept in a
--  structure and kept by a class. And a C++ function which Ada is given.
--
is
   use callbacks,
       callbacks.Binding,
       interfaces.C,
       Checks;

   use type Measure.Item,
            Namer.Item,
            Spender_pointer.Item;

begin
   parameters :
   declare
      the_Samples  : aliased Sample.Item_Array := [(id => 1, value => 1.0),
                                                   (id => 2, value => 2.5)];
      the_Total    : aliased int := 0;
      the_Listener : aliased Listener.Item;
   begin
      check (measure_all (ada_Functions.weigh'Access, the_Samples (0)'unchecked_Access, 2) = 35.0,
             "a function which takes a pointer to a structure");

      visit_range (ada_Functions.collect'Access, 1, 4, the_Total'Address);
      check (the_Total = 10,                                        "a procedure which is given a context");

      check (name_it (ada_Functions.length_of'Access) = 8,          "a function which takes a string");
      check (made_value (ada_Functions.make'Access, 3) = 3.5,       "a function which returns a structure by value");

      notify (ada_Functions.tell'Access, the_Listener'unchecked_Access, 6);
      check (the_Listener.heard = 6,                                "a procedure which takes a pointer to a class");

      update (ada_Functions.reset'Access, the_Samples (1)'unchecked_Access);
      check (the_Samples (1).id = 0,                                "a procedure which takes a reference");

      Listener.destruct_0 (the_Listener);
   end parameters;

   members :
   declare
      the_Handlers : aliased Handlers.Item := (measure => ada_Functions.weigh'Access,
                                               namer   => ada_Functions.length_of'Access);
      the_Sample   : aliased Sample.Item   := (id => 1, value => 2.0);
   begin
      check (use_handlers (the_Handlers'unchecked_Access, the_Sample'unchecked_Access) = 24.0,
             "functions which are members of a structure");
   end members;

   results :
   declare
      the_Sample  : aliased  Sample.Item  := (id => 1, value => 4.0);
      the_Doubler : constant Measure.Item := doubler;
   begin
      check (the_Doubler /= null,                                   "C++ returns a pointer to one of its functions");
      check (the_Doubler (the_Sample'unchecked_Access) = 8.0,       "which Ada calls");
      check (measure_all (the_Doubler, the_Sample'unchecked_Access, 1) = 8.0,   "and gives back to C++");
   end results;

   kept_by_a_class :
   declare
      the_Button : aliased Button.Item := Button.construct;
      the_Total  : aliased int         := 0;
   begin
      Button.press (the_Button);
      check (the_Total = 0,                                         "a class with no function connected calls none");

      Button.connect (the_Button, ada_Functions.collect'Access, the_Total'Address);
      Button.press (the_Button);
      Button.press (the_Button);
      check (the_Total = 5,                                         "a class calls the function which it has kept");
      check (the_Button.presses = 3,                                "and its own member is kept up");
   end kept_by_a_class;

   pointers_to_Members :
   declare
      the_Pair : aliased Pair.Item := (first => 3, second => 4);
   begin
      check (read (the_Pair'unchecked_Access, pick (True)) = 4,    "a pointer to a member variable, from C++ and given back");
      check (read (the_Pair'unchecked_Access, pick (False)) = 3,   "and another");
      check (call_on (the_Pair'unchecked_Access, summer) = 7,      "a pointer to a constant member function");

      declare
         the_Reader : aliased Reader.Item;
      begin
         check (Reader.apply (the_Reader'unchecked_Access, the_Pair'unchecked_Access, pick (True)) = 40,   "given to a virtual function, which is called through the wrapper");
         Reader.destruct_0 (the_Reader);
      end;

      declare
         the_View : constant Pair_view.Item := Pair_view.construct (pick (True), summer);
         the_Next : constant Pair_view.Item := Pair_view.construct (pick (False), summer, pick (True));
      begin
         check (    Pair_view.picked (the_View, the_Pair'unchecked_Access) = 4
                and Pair_view.picked (the_Next, the_Pair'unchecked_Access) = 3,   "given to a constructor, which keeps it");
         check (Pair_view.worked (the_View, the_Pair'unchecked_Access) = 7,       "and one to a member function");
      end;
   end pointers_to_Members;

   null_Pointers :
   begin
      check (no_namer = null,                                     "a constant pointer to a function which is null");
      check (is_no_namer (no_namer) = 1,                          "and is null to C++");
   end null_Pointers;

   functions_which_constants_name :
   declare
      Four : interfaces.C.Strings.chars_ptr := interfaces.C.Strings.new_String ("four");
   begin
      --  'by_length' and 'by_initial' are functions of C++ which the interface declares by constants alone. The first
      --  is a constant of its own name, and so a function of the binding; the second is named by another, which is a
      --  constant of its access. (Until 2026-11-28 each was left out, as its value named no function of the package.)
      --
      check (name_it (by_length'Access) = 8,                 "a function of C++ which a constant declares is given as a callback");
      check (by_length (name => Four) = 4,                   "and is a function of the binding, which Ada calls too, with its parameter by the name which the constant gives it");
      check (name_it (Namer.Item (the_BY_INITIAL)) = Character'Pos ('c'),  "a constant of another name is the access of its function");
      check (name_some (3, by_length'Access) = 24,           "a parameter of the module's name hides the package from the type of the next, which is named from 'Standard'");

      interfaces.C.Strings.free (Four);
   end functions_which_constants_name;

   a_callback_which_points_to_a_ring :
   declare
      the_Chain : aliased Chain.Item;
      the_Links : aliased Link.Item_Array (0 .. 1);
   begin
      --  'Chain' and 'Link' each point to the other, and the callback 'Weigher' only points to a 'Link'. Its package
      --  has the whole of that of 'Link', so its parameter is of the pointer type of the structure, as the function of
      --  Ada is written. (Until 2026-11-29 a package whose types formed a ring was said to depend on every other, so
      --  the callback had a limited view of it and an anonymous access type, which that function does not match.)
      --
      the_Links (0) := (owner => the_Chain'unchecked_Access,   next => the_Links (1)'unchecked_Access,   weight => 3);
      the_Links (1) := (owner => the_Chain'unchecked_Access,   next => null,                             weight => 4);
      the_Chain     := (first => the_Links (0)'unchecked_Access,   length => 2);

      check (weigh_all (the_Chain'unchecked_Access, ada_Functions.weight_of'Access) = 7,
                                                                    "a callback which points to a structure of a ring takes its pointer type");
   end a_callback_which_points_to_a_ring;

   a_callback_of_an_alias_of_a_function_type :
   begin
      --  'Spender' is an alias of a function type ('using Spender = void (const Budget&);'), and 'set_spender' takes
      --  a pointer to it. (Until 2026-11-29 the parser of the core took the parameters off such an alias, in every
      --  language, so that it was an alias of 'void' and its pointer one to nothing: no procedure of Ada could be
      --  given. Found by the hooks of RE2.)
      --
      set_spender (ada_Functions.note_what'Access);
      check (get_spender = ada_Functions.note_what'Access,        "a procedure of Ada is given as a callback whose type is an alias of a function type");

      spend (40, 2);
      check (ada_Functions.Spent = 42,                            "and C++ calls it, with a structure by reference");

      set_spender (null);
   end a_callback_of_an_alias_of_a_function_type;

   a_constructor_which_takes_a_Function :
   declare
      the_Grid : aliased Grid.Item := Grid.construct (ada_Functions.twice'Access, 1);

      type Cells is array (interfaces.C.size_t range 0 .. 2, interfaces.C.size_t range 0 .. 2) of aliased interfaces.C.c_float
        with Convention => C;

      the_Cells  : aliased  Cells                       := [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0], [7.0, 8.0, 9.0]];
      the_First  : constant swig.Pointers.float_Pointer := the_Cells (0, 0)'unchecked_Access;
      from_Cells : aliased  Grid.Item                   := Grid.construct (the_First);
   begin
      --  The parameter is a pointer to a function with no typedef, whose type is written around its name. (Until
      --  2026-11-29 the function of the wrapper for such a constructor had the name after the type, 'int (*)(int)
      --  chooser', and the wrapper did not compile; nor did it for a pointer to an array, 'Matrix33 (const T a [3][3])'
      --  of Imath.)
      --
      check (Grid.corner (the_Grid) = 10.0,                       "a constructor is given a function of Ada, by a parameter which has no typedef");

      --  (Until 2026-12-18 the constructor which takes an array of arrays was left out, with a warning.)
      --
      check (         Grid.corner (from_Cells) = 9.0
             and then from_Cells.cells (1, 2)  = 6.0,             "and one is given an array of arrays, by a pointer to the first of its elements");
   end a_constructor_which_takes_a_Function;

   a_function_of_the_standard_Library :
   declare
      the_Teller : aliased Teller.Item := Teller.construct (ada_Functions.count_up'Access);
      the_Adder  : aliased Adder .Item := Adder .construct (ada_Functions.add'Access);
   begin
      --  A 'std::function' is constructed from a function of Ada, and given where C++ takes one. (Until 2026-12-06
      --  the library file declared no such constructor, so that Ada could call one which C++ made and make none.
      --  Found by qpdf, which is told of its progress through one.)
      --
      check (told (the_Teller, 4) = 4 and ada_Functions.Counted = 10,   "a 'std::function' is made of a procedure of Ada, which C++ calls through it");
      check (summed (the_Adder'unchecked_Access, 5, 6) = 11,            "and one of a function, which is taken by reference");
      check (Adder.call (the_Adder, 20, 3) = 23,                        "and which Ada calls through it too");

      Adder .destruct (the_Adder);
      Teller.destruct (the_Teller);
   end a_function_of_the_standard_Library;

   a_structure_which_holds_a_Function :
   declare
      Unit        : constant := interfaces.C.char'Size;
      the_Trigger : aliased Trigger.Item := Trigger.construct;
      Made        : aliased Trigger.Item := Trigger.construct;
   begin
      --  'Trigger' holds a 'std::function<int (int)>', of which the interface names no instance. (Until 2026-12-06
      --  the member was left out and the structure taken for a plain record, as nothing else of it says that C++
      --  constructs it: a function which takes one by value was given it as C gives a structure. Found by
      --  './check_calls', of two structures of PoDoFo.)
      --
      check (Trigger.Item'Size / Unit = Integer (size_of_trigger) and the_Trigger.level = 2,
                                                                        "a structure which holds a 'std::function' is of the size which C++ gives it");
      armed (5, Made'unchecked_Access);
      check (Made.level = 5 and fired (Made'unchecked_Access, 4) = 8,   "one is returned into an object of Ada, with its function");
      check (trigger_level (Made) = 105 and trigger_level (the_Trigger) = 2,
                                                                        "and is copied where a function takes it by value");
      Trigger.destruct (Made);
      Trigger.destruct (the_Trigger);
   end a_structure_which_holds_a_Function;

   --  A pointer to a function which returns a pointer to the class that holds it, within a member. The package of the
   --  pointer to a function has a limited view of the class, and its result names the pointer type which is declared
   --  beside the class. (Until 2026-12-18 the package of that pointer type was not withed for it, and the spec did not
   --  compile.)
   --
   a_Function_which_returns_a_Pointer_to_its_Class :
   declare
      use type Hop.Pointer;

      the_Hop  : aliased Hop.Item := Hop.construct;
      the_Next : aliased Hop.Item := Hop.construct;
   begin
      hop_arm (the_Hop'unchecked_Access);
      check (    the_Hop.part.step (the_Hop'Access, 4) = the_Hop'unchecked_Access
             and the_Hop.tag = 5,                                       "a function of C++ which returns a pointer to its class is called through a member");

      the_Hop.next := the_Next'unchecked_Access;
      check (the_Hop.part.step (the_Hop'Access, 1) = the_Next'unchecked_Access,
                                                                        "and gives the pointer which C++ returned");
      check (the_Hop.part.same (the_Hop'Access) = the_Hop'unchecked_Access,
                                                                        "so does one which returns a reference");

      the_Hop.part.step := ada_Functions.hop_back'Access;
      check (hop_run (the_Hop'unchecked_Access, 2) = 4,                 "a function of Ada which returns such a pointer is called by C++");

      Hop.destruct (the_Next);
      Hop.destruct (the_Hop);
   end a_Function_which_returns_a_Pointer_to_its_Class;


   Functions_which_name_the_Enumerations_of_their_Class :
   declare
      use Operation;

      the_Operation : aliased Operation.Item := Operation.construct;
   begin
      operation_arm (the_Operation'unchecked_Access);
      check (the_Operation.perform (the_Operation'Access, fast, 2) = done and the_Operation.times = 4,
                                                                        "a member which is a pointer to a function is called with an enumeration of its class, and returns another");
      check (run (the_Operation, slow, 2) = exhausted and the_Operation.times = 6,
                                                                        "and C++ calls it");
      check (    the_Operation.choose (big, exhausted) = fast
             and the_Operation.choose (low, exhausted) = slow
             and the_Operation.choose (big, done)      = slow,          "so is one which takes an enumeration of eight bytes and returns one of a byte");
      check (the_Operation.widen (fast) = big and the_Operation.widen (slow) = low,
                                                                        "and one which returns an enumeration of eight bytes");

      the_Operation.perform := ada_Functions.perform'Access;
      the_Operation.choose  := ada_Functions.choose 'Access;
      the_Operation.widen   := ada_Functions.widen  'Access;

      check (run (the_Operation, fast, 7) = not_done and the_Operation.times = 207,
                                                                        "a function of Ada of the profile is called by C++");
      check (        Boolean (is_hurried (the_Operation, low, done))
             and not Boolean (is_hurried (the_Operation, big, done)),   "as is one which takes an enumeration of eight bytes and returns one of a byte");
      check (Boolean (widens (the_Operation, slow)) and not Boolean (widens (the_Operation, fast)),
                                                                        "and one which returns an enumeration of eight bytes");
   end Functions_which_name_the_Enumerations_of_their_Class;


   --  Neither a limited view of the class nor the whole of its package serves the profile of such a pointer, so it is an
   --  address. (Until 2026-12-20 each package had the whole of the other, and neither compiled.)
   --
   Pointers_to_Functions_whose_Class_is_made_of_them :
   declare
      use callbacks.Tristate;

      the_Keyword : constant tristate_keyword_t.Item := tristate_keyword;
      the_State   : aliased  callbacks.Tristate.Item := construct (the_Keyword);
      the_Made    : constant callbacks.Tristate.Item := construct (maker (the_State), 4);
   begin
      check (the_State.state = 2,                                       "a class is made of a pointer to a function which takes the class by value");
      check (Boolean (the_is (the_State, the_Keyword, 2)) and not Boolean (the_is (the_State, the_Keyword, 3)),
                                                                        "which C++ calls where Ada hands it back");
      check (the_Made.state = 5,                                        "so it is with one which returns the class by value");
      check (tristate_of (maker (the_State)) = 7 and tristate_of = -1,  "and the default of a parameter of one is the null address");
   end Pointers_to_Functions_whose_Class_is_made_of_them;

   References_to_Functions :
   declare
      the_Stepper : aliased Stepper      .Item       := Stepper.construct (ada_Functions.twice'Access, step_of (0));
      the_Below   : aliased Stepper_below.Item       := Stepper_below.construct (ada_Functions.twice'Access);
      the_Stepped : aliased Stepped      .Item       := Stepped.construct (ada_Functions.twice'Access);
      the_Cache   :         Step_cache   .Item;
   begin
      check (stepped_by (ada_Functions.twice'Access, 6) = 12 and stepped_by (step_of (0), 6) = 7,
                                                                        "a typedef of a reference to a function is the pointer to it");
      check (step_of (1).all (4) = 8,                                   "which a function of C++ returns, and Ada calls");
      check (    the_Stepper.before   = 1  and the_Stepper.after    = 2
             and the_Stepper.step (5) = 10 and the_Stepper.also (5) = 6,
                                                                        "a member which is a reference to a function has its place in the record, and is called through it");
      check (stepper_sum (the_Stepper'unchecked_Access) = 2_221,        "as C++ has it, where Ada gave one of the two");
      check (Stepper.go (the_Stepper, 5) = 11,                          "and a function for an lvalue alone is a function still");
      check (the_Below.last = 3 and below_last (the_Below'unchecked_Access) = 22_213,
                                                                        "a class which is derived from such a class has its member in the tail of it");
      check (Binding.counted_below.last = 7,                                    "and so has one whose base has a reference to a number");
      check (    Stepped.before (the_Stepped'Access) = 4
             and Stepped.step   (the_Stepped'Access).all (9) = 18,      "a function reads such a member of a class with virtual functions");
      check (Binding.stepper_within.the_in.step (7) = 14 and Binding.stepper_within.the_in.after = 8,
                                                                        "and such a member of a class with no name has its place");
      check (stepped_by_alias (ada_Functions.twice'Access, 6) = 12 and step_alias_of (0).all (6) = 7,
                                                                        "an alias of 'using' for a reference to a function is the pointer to it");
      check (Step_cache.by_alias (the_Cache, ada_Functions.twice'Access, 3) = 106,
                                                                        "and so is one in a class");
      Stepped.destruct_0 (the_Stepped);
   end References_to_Functions;

   finish;
end Tester;
