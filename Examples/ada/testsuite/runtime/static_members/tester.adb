with
     static_members.Counter,
     static_members.Point,
     static_members.Widget,
     static_members.Dial,
     static_members.Shelf,
     static_members.int_Pool,
     static_members.int_Ledger,
     static_members.Stamp,
     static_members.Token,
     static_members.Parser,
     static_members.Quota,
     static_members.Counted_3,
     static_members.Tables,
     static_members.short_Rows,
     static_members.Stock,
     static_members.long_Bins,
     static_members.on_Switch,
     static_members.off_Switch,
     static_members.Slots_4,
     static_members.kept_Block,
     static_members.loose_Block,
     static_members.deep_Swatch,
     static_members.blue_Vat,
     static_members.Shifted_back,
     static_members.Fixed_7,
     static_members.Mix_of_2,
     static_members.Mix_of_none,
     static_members.count_Cell,
     static_members.place_Cell,
     static_members.block_Cell,
     static_members.Depot,
     static_members.Meter,
     static_members.long_Linked,
     static_members.Joined_2,
     static_members.Th_spot,
     static_members.Threaded,
     static_members.int_Th_holder,
     static_members.Torch,
     static_members.Beacon,
     static_members.Flare,
     static_members.Binding,

     interfaces.C.Strings,
     swig,

     Checks;


procedure Tester
--
--  Static member variables: of each kind of type, constants,
--  and in classes of several kinds. And static member functions
--  which are protected.
--
is
   use static_members,
       interfaces.C,
       Checks;

   use type Counter.Mode,
            Counter.Pointer,
            Point.Pointer;

begin
   kinds_of_type :
   declare
      the_Counter : aliased Counter.Item := Counter.construct;
   begin
      check (Counter.total = 1,                                     "C++ changes a static member, which Ada reads");
      Counter.total := 10;
      check (Counter.read_total = 10,                               "and C++ sees what Ada writes to it");

      check (Counter.rate = 1.5,                                    "a real number");

      check (Counter.history (1) = 8,                               "an array");
      Counter.history (2) := 90;
      check (Counter.read_history (2) = 90,                         "which Ada changes");

      check (String'(Strings.Value (Counter.label)) = "counter",    "a string");
      check (Counter.origin.x = 3 and Counter.origin.y = 4,         "a structure");
      check (Counter.target /= null and then Counter.target.y = 4,  "a pointer to a structure");

      check (Counter.the_mode = Counter.Down,                       "an enumeration of the class");
      Counter.the_mode := Counter.Up;
      check (Counter.mode_number = 0,                               "which Ada changes");

      check (Counter.first = null,                                  "a pointer to the class itself, which is null at first");
      Counter.adopt (the_Counter'unchecked_Access);
      check (Counter.first = the_Counter'unchecked_Access,          "and which C++ sets");
      check (Counter.first.id = 1,                                  "and Ada reads through");
   end kinds_of_type;

   constants :
   begin
      check (Counter.limit = 16,                                    "a constant with a value, which has no symbol");
      check (Counter.big_limit = 1_048_576,                         "one whose value is an expression");
      check (Counter.start = Counter.Down,                    "a constant of an enumeration has its value");
      check (Counter.enabled /= swig.bool'Val (0),            "and one which is a truth value");
      check (Counter.mark = 'M',                              "and one which is a character");
      check (Counter.unset = 99,                                    "a constant whose value is given elsewhere");
   end constants;

   kinds_of_class :
   declare
      the_Dial : aliased Dial.Item;
   begin
      check (Widget.made = 1 and Dial.dials = 1,                    "in a class with virtual functions, and one derived from it");

      Shelf.capacity := Shelf.capacity + 2;
      check (Shelf.read_capacity = 42,                              "in a class of a namespace");

      int_Pool.size := 12;
      check (int_Pool.read_size = 12,                               "in a template instance");

      --  The wrapper refers to each static member of an instance, so that C++ makes it. 'Ledger<int>::entries' is
      --  declared and never defined: the reference is a weak one, or this program would not be linked. (Until
      --  2026-11-28 none which was linked with such a wrapper could be.)
      --
      check (int_Ledger.pages = 3,                                  "an instance with a static member which is never defined is bound, and its program linked");

      Dial.destruct_0 (the_Dial);
   end kinds_of_class;

   members_of_their_own_Class :
   begin
      --  'Stamp' has virtual functions and two static members which are of 'Stamp', and 'Token' has constructors and
      --  two which are of 'Token'. (Until 2026-12-06 each object was declared ahead of the subprograms of its package:
      --  the spec of 'Stamp' did not compile, as its primitive operations came too late, and that of 'Token' was
      --  refused where a program used it. Found by the names of PoDoFo.)
      --
      check (Stamp.first.mark = 4 and Stamp.doubled (Stamp.first'Access) = 8,
                                                                    "a class with virtual functions has a static member of its own class");
      Stamp.spare.mark := 9;
      check (Stamp.doubled (Stamp.spare'Access) = 18,               "and one which is not constant is set");

      check (Token.none.value = 6 and Token.tripled (Token.none) = 18,
                                                                    "a class with constructors has a static member of its own class");
      check (Token.pair (0).value = 7 and Token.pair (1).value = 8, "and an array of them");
   end members_of_their_own_Class;

   protected_static_functions :
   begin
      --  'Parser' has static functions which are protected: one with two default arguments, and one which is overloaded.
      --  Each form has its own function of the wrapper. (Until 2026-12-06 the core gave a protected static function no
      --  symbol, so the forms of one had the one name: the spec declared each form, and each imported the function of
      --  the wrapper for the first, which read arguments that the caller had not given. A private one was declared
      --  too, and imported whichever function of the wrapper was made before it: 'folded' called the function which
      --  frees a 'Parser'. Found by the factory of items of TagLib.)
      --
      check (         Parser.parse (5, 2, True) = 107
             and then Parser.parse (5, 2)    = 7
             and then Parser.parse (5)       = 4,                   "each form of a protected static function with default arguments calls it with the arguments which it has");

      check (Parser.scaled (5) = 10 and Parser.scaled (5, 6) = 22,  "as does each of two protected static functions of one name");
      check (Parser.open_parse (5) = 4 and Parser.open_parse (5, 3) = 8,
                                                                    "and each form of one which is public, as before");
   end protected_static_functions;

   --  A constant member whose value is not worked out has it from the wrapper. (Until 2026-12-18 it was imported by
   --  its own symbol, which C++ gives it only where something uses it: this tester did not link.)
   --
   constant_Members_whose_Value_is_not_worked_out :
   declare
      use type interfaces.C.double,
               interfaces.C.char,
               swig.bool,
               Grade;
   begin
      check (Quota.most = 2_147_483_647,                           "a constant member whose value is a member of a template of the library has it from the wrapper");
      check (Quota.doubled = 42 and Quota.ratio = 1.5,             "and so has one whose value is a call of a function, of an 'int' and of a 'double'");
      check (         Quota.ready  = swig.bool'Val (1)
             and then Quota.letter = 'B'
             and then Quota.grade  = fine,                         "one which is a truth value, a character and a literal of an enumeration");
      check (Counted_3.parts = 3,                                  "and one of an instance of a template, which is the number of its arguments");
   end constant_Members_whose_Value_is_not_worked_out;

   --  A constant member which is an array has its value in the spec. (Until 2026-12-18 it was imported by its own
   --  symbol, which C++ gives it only where something uses it: this tester did not link.)
   --
   constant_Members_which_are_Arrays :
   declare
      use type interfaces.C.double,
               interfaces.C.char,
               interfaces.C.short,
               interfaces.C.unsigned_char,
               Grade;
   begin
      check (         Tables.steps'Length = 3
             and then Tables.steps (0) = 1 and then Tables.steps (2) = 3,
                                                                   "a constant member which is an array has the value which its class gives it");
      check (         Tables.scales'Length = 2
             and then Tables.scales (1) = 1.5,                     "one of no given length has as many elements as its value");
      check (         Tables.name'Length = 4
             and then Tables.name (0) = 'a' and then Tables.name (3) = interfaces.C.nul,
                                                                   "one of characters has its string and its nul");
      check (         Tables.grid (0, 1) = 2
             and then Tables.grid (1, 0) = 3,                      "one of two dimensions has its rows");
      check (         Tables.grades (0) = fine
             and then Tables.grades (1) = coarse,                  "one of an enumeration has its literals");
      check (         Tables.three (2) = 6
             and then Tables.pair  (1) = 9,                        "one which a typedef of an array declares, and a 'std::array'");
      check (         Tables.kept (0) = 7
             and then Tables.bytes (0) = 2 and then Tables.bytes (1) = 16 and then Tables.bytes (3) = 0,
                                                                   "one which 'const' declares, and one with expressions and fewer elements than it holds");
      check (short_Rows.row (0) = 11 and then short_Rows.row (1) = 12,
                                                                   "and one of an instance of a template");
   end constant_Members_which_are_Arrays;


   --  Variables which are 'inline', of C++17: the compiler gives an object the definition of one only where the
   --  object uses it, and nothing of the header uses any but 'shared_tally' and 'Stock::kept', so each is there for
   --  the wrapper's reference to it alone. (Until 2026-12-18 the wrapper made none, and this did not link.)
   --
   inline_Variables :
   declare
      use type interfaces.C.double,
               interfaces.C.long;
   begin
      check (tally = 40,                                           "a variable which is 'inline' has the value which C++ gives it");
      tally := 41;
      check (tally = 41,                                           "and is written");
      check (Binding.marker.x = 8 and then Binding.marker.y = 9,   "one of a structure");
      check (ratio = 1.5,                                          "one of a namespace");

      check (shared_tally = 7,                                     "one which a function of the header uses");
      Binding.bump_shared;
      check (shared_tally = 8,                                     "is the object which C++ writes");
      shared_tally := 20;
      check (Binding.read_shared = 20,                             "and reads");

      check (Stock.count = 2,                                      "a static member which is 'inline'");
      Stock.count := 3;
      check (Stock.count = 3,                                      "is written");
      check (Stock.corner.x = 3 and then Stock.corner.y = 4,       "one of a structure");
      check (Stock.fixed.x  = 5 and then Stock.fixed.y  = 6,       "one which is constant");
      check (         String'(Strings.Value (Stock.words (0))) = "first"
             and then String'(Strings.Value (Stock.words (1))) = "second",
                                                                   "a constant member which is an array of strings");
      check (         Stock.corners (0).y = 2
             and then Stock.corners (1).x = 3,                     "and one which is an array of structures");

      check (Stock.kept = 9,                                       "a member which a function of its class uses");
      Stock.bump_kept;
      check (Stock.kept = 10 and then Stock.read_kept = 10,        "is the object which C++ writes and reads");
      check (long_Bins.level = 21,                                 "and one of an instance of a template");
   end inline_Variables;


   --  Each template defines its member with a value which its arguments make, and reads it by a function of C++. (Until
   --  2026-12-19 none of these but 'Shifted' of a number which is not negative had the symbol of its member.)
   --
   members_of_templates_whose_arguments_are_values :
   begin
      check (on_Switch.level = 111 and then off_Switch.level = 110,
                                                                   "a static member of a template of a truth value is that of its own instance");
      on_Switch.level := 5;
      check (on_Switch.read = 5 and then off_Switch.read = 110,    "and is the object which C++ reads");
      check (Slots_4.level = 124,                                  "one of an 'unsigned int'");
      check (kept_Block.level = 136,                               "one of a 'size_t', with an argument which is not given");
      check (loose_Block.level = 135,                              "and with that argument");
      check (deep_Swatch.level = 145,                              "one of an enumeration and a character");
      check (blue_Vat.level = 101,                                 "one of a scoped enumeration, in a namespace");
      check (Shifted_back.level = 157,                             "one of a number below zero");
      check (Fixed_7.level = 177,                                  "one whose type is an argument itself");
      check (Mix_of_2.level = 182 and then Mix_of_none.level = 180,
                                                                   "one of a pack of types, and of one with none");
      check (count_Cell.level = 194 and then place_Cell.level = 198,
                                                                   "one of a type which a typedef names, and of a pointer to one");
      check (block_Cell.level = 200,                               "one of an instance of another such template");
      check (lamp_on = 201,                                        "and an instance of a variable template");
   end members_of_templates_whose_arguments_are_values;


   --  Each is made by the compiler only where it is used, and nothing but the wrapper uses it. (Until 2026-12-19 the
   --  wrapper did not, or used what the reference names, and this did not link.)
   --
   references_and_members_which_are_defined_inline :
   declare
      use type interfaces.C.long;
   begin
      check (top_limit.all = 60,                                   "a reference which is 'inline' names its object");
      limit := 61;
      check (top_limit.all = 61,                                   "and reads what is written to that");
      top_limit.all := 62;
      check (limit = 62,                                           "and writes it");
      check (Binding.home.x = 8 and then Binding.home.y = 9,       "one of a structure");
      check (Binding.named_limit.all = 62,                         "one whose type is a typedef of a reference");
      check (int_held_limit.all = 62,                              "one which is an instance of a variable template");

      check (Depot.count = 31,                                     "a static member whose definition outside its class is 'inline'");
      Depot.count := 30;
      check (Depot.count = 30,                                     "is written");
      check (Depot.first = 36 and then Depot.second = 37,          "two which one declaration defines");
      check (Depot.rows (0) = 32 and then Depot.rows (1) = 33,     "one which is an array of constants");
      check (Depot.corner.x = 38 and then Depot.corner.y = 39,     "one of a structure");
      check (Depot.lowest.all = 62 and then Depot.highest.all = 62,
                                                                   "one which is a reference, defined in its class or not");
      check (Depot.empty = 0,                                      "one which its class says is 'inline', and gives no value");
      check (Meter.reading = 34,                                   "one of a class in a namespace");
      check (long_Linked.nearest.all = 35,                         "a member of an instance of a template, which is a reference");
      long_Linked.level := 5;
      check (long_Linked.nearest.all = 5,                          "names the member of its own instance");
      check (Joined_2.nearest.all = 62,                            "and one of a template with a pack");
   end references_and_members_which_are_defined_inline;


   --  Each is reached by a function of its name, which returns a pointer to that of the thread which calls it. A task of
   --  Ada is a thread. (Until 2026-12-20 each was left out, with warning 861.)
   --
   variables_of_which_each_thread_has_its_own :
   declare
      function marks_of_the_Caller return interfaces.C.int
      is
         the_Marks : array (0 .. 2) of aliased interfaces.C.int
           with Import, Address => Binding.th_marks.all'Address;
      begin
         return the_Marks (0) + 10 * the_Marks (1) + 100 * the_Marks (2);
      end marks_of_the_Caller;

      protected Seen
      is
         procedure is_now (depth, sum, marks : in interfaces.C.int);
         entry     get    (depth, sum, marks : out interfaces.C.int);
      private
         is_Known  : Boolean := False;
         the_Depth,
         the_Sum,
         the_Marks : interfaces.C.int := 0;
      end Seen;

      protected body Seen
      is
         procedure is_now (depth, sum, marks : in interfaces.C.int)
         is
         begin
            the_Depth := depth;
            the_Sum   := sum;
            the_Marks := marks;
            is_Known  := True;
         end is_now;

         entry get (depth, sum, marks : out interfaces.C.int) when is_Known
         is
         begin
            depth := the_Depth;
            sum   := the_Sum;
            marks := the_Marks;
         end get;
      end Seen;

      the_Depth,
      the_Sum,
      the_Marks : interfaces.C.int;
   begin
      check (Binding.th_depth.all = 7 and Binding.th_shared.all = 6,
                                                                   "a variable of which each thread has its own is reached by a function");
      check (Binding.spot.x = 3 and Binding.spot.y = 4,            "one of a structure, in a namespace");
      check (String' (interfaces.C.Strings.value (Binding.title.all)) = "abc",
                                                                   "one which is a string");
      check (marks_of_the_Caller = 321,                            "one which is an array, by its first element");
      check (Threaded.tally.all = 8 and Threaded.rate.all = 1.5,   "and static members which are such");
      check (Threaded.fixed = 12,                                  "one which is constant has its value");
      check (int_Th_holder.value.all = 9,                          "one of an instance of a template");
      check (Binding.th_sum = 98_427,                              "C++ has the same values");

      Binding.th_depth.all    := 1;
      Binding.th_marks.all    := 5;
      Binding.spot.y          := 2;
      Threaded.tally.all      := 3;
      int_Th_holder.value.all := 4;
      Binding.named.all       := 11;
      check (Binding.th_sum = 43_221,                              "and finds what Ada writes");
      check (Binding.th_shared.all = 11,                           "one which is a reference names its object");

      declare
         task the_Other;
         task body the_Other
         is
         begin
            Seen.is_now (depth => Binding.th_depth.all,
                         sum   => Binding.th_sum,
                         marks => marks_of_the_Caller);
         end the_Other;
      begin
         Seen.get (the_Depth, the_Sum, the_Marks);
      end;

      check (the_Depth = 7 and the_Sum = 98_427 and the_Marks = 321,
                                                                   "a task has its own, which are as they began");
      check (Binding.th_depth.all = 1 and marks_of_the_Caller = 325,
                                                                   "and those of the first are as it left them");
   end variables_of_which_each_thread_has_its_own;

   objects_of_a_derived_Class_within_it :
   declare
      the_Beacon : aliased Beacon.Item := Beacon.construct (5);
      the_Flare  : aliased Flare .Item := Flare .construct;
   begin
      check (         Beacon.ray (Beacon.chief'Access)            = 9
             and then Beacon.chief.sparks                         = 9
             and then Torch.Item'Class (Beacon.chief).ray         = 9,
                                                                   "a static member of its own class, which is derived from another, is an object of it");
      check (         Beacon.ray (the_Beacon'Access)              = 5
             and then Beacon.Item'Class (the_Beacon).mast         = 20
             and then Beacon.mast (the_Beacon'Access, 4)          = 4,
                                                                   "as is one which Ada declares");
      check (         Flare.ray (Flare.last'Access)               = 8
             and then Flare.ray (the_Flare 'Access)               = 8
             and then Flare.Item'Class (the_Flare).fuse           = 30,
                                                                   "and a function which the class overrides and does not show is called for each");
   end objects_of_a_derived_Class_within_it;

   finish;
end Tester;
