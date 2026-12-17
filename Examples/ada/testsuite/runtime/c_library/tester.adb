with
     c_library.Binding,
     c_library.the_Record,
     c_library.Number,
     c_library.Node,
     c_library.Shape,
     c_library.Info,
     c_library.Outer,
     c_library.placed,
     c_library.methods,
     c_library.ledger,
     c_library.reader,
     c_library.keeper,
     c_library.craft,
     c_library.fleet,
     c_library.guild_rec,
     c_library.counted,
     c_library.either,
     c_library.padded,
     c_library.split,
     c_library.wrapped,
     c_library.shaded,
     c_library.ordered,
     c_library.several,
     c_library.fmt_set,
     c_library.reel,
     c_library.reel_s,
     c_library.vault,
     c_library.holder,
     c_library.probe,
     c_library.reel_t,
     c_library.Tally,
     c_library.lettered,
     c_library.Pointers,

     Callbacks,

     swig,
     interfaces.C.Strings,
     System,

     Checks;


procedure Tester
--
--  A binding to a C library: constants, variables, structures, a union,
--  an enumeration, arrays, strings, a linked list and a callback.
--
is
   use c_library,
       c_library.Binding,
       interfaces.C,
       Checks;

begin
   constants_and_variables :
   begin
      check (MAX_NAME = 16 and VERSION = 3,     "constants made by '#define'");
      check (MASK = 252,                        "a constant which is an expression");

      check (counter = 5,                       "a variable of the library is read");
      bump;
      check (counter = 6,                       "a change which C makes to it is seen");
      counter := 100;
      bump;
      check (counter = 101,                     "a change which Ada makes to it is seen by C");

      check (ratio = 2.5,                       "a variable of type double");
      check (samples (2) = 30,                  "an array variable is read");
      samples (2) := 33;
      check (sum_array (samples (0)'unchecked_Access, 4) = 103,   "C reads an array variable which Ada has changed");
   end constants_and_variables;

   functions_and_strings :
   declare
      Text : Strings.chars_ptr := Strings.new_String ("sixteen");
   begin
      check (square (12) = 144,                              "a function is called");
      check (name_length (Text) = 7,                         "a string is passed to C");
      check (String'(Strings.Value (greeting)) = "hello from C",      "a string is returned by C");
      check (advance (STOPPED) = RUNNING,                    "an enumeration is passed and returned");
      check (advance (RUNNING) = FINISHED,                   "a literal with a value of its own");

      Strings.free (Text);
   end functions_and_strings;

   structures :
   declare
      R    : aliased c_library.the_Record.Item := make_record (7, 1.5);
      Name : Strings.chars_ptr       := Strings.new_String ("renamed");
   begin
      check (R.id = 7 and R.weight = 1.5,       "a structure is returned by value");
      check (R.state = RUNNING,                 "its enumeration member");
      check (to_Ada (R.name) = "made",          "its character array member");
      check (weight_of (R) = 1.5,               "a structure is passed by value");

      rename_record (R'unchecked_Access, Name);
      check (to_Ada (R.name) = "renamed",       "a structure is changed through a pointer");

      Binding.the_record.id := 99;
      check (Binding.the_record.id = 99,        "a structure variable of the library");

      Strings.free (Name);
   end structures;

   a_union :
   declare
      N : Number.Item (Number.as_int_variant);
   begin
      N.as_int := 1234;
      check (as_int (N) = 1234,                 "a union is passed by value");
   end a_union;

   arrays :
   declare
      Values : aliased swig.int_Array := [1 .. 5 => 0];
   begin
      fill_array (Values (1)'unchecked_Access, 5, 10);
      check (Values (1) = 10 and Values (5) = 14,                 "C fills an array made by Ada");
      check (sum_array (Values (1)'unchecked_Access, 5) = 60,     "C reads the array");
   end arrays;

   a_linked_list_and_a_callback :
   declare
      Third  : aliased Node.Item := (value => 3, next => null);
      Second : aliased Node.Item := (value => 2, next => Third 'unchecked_Access);
      First  : aliased Node.Item := (value => 1, next => Second'unchecked_Access);
      Offset : aliased int       := 10;
   begin
      check (list_length (First'unchecked_Access) = 3,   "C follows a list made by Ada");
      check (visit (First'unchecked_Access, Callbacks.add_to'Access, Offset'Address) = 36,
             "C calls an Ada function for each node, with a context");
   end a_linked_list_and_a_callback;

   structures_with_no_name :
   declare
      the_Shape : aliased Shape.Item;
   begin
      fill_shape (the_Shape'unchecked_Access);

      check (the_Shape.kind = 1,                           "a member ahead of a structure with no name");
      check (the_Shape.origin.x = 2 and the_Shape.origin.y = 3,   "a member which is declared with such a structure");
      check (the_Shape.corner.x = 4 and the_Shape.corner.y = 5,   "and a second");
      check (the_Shape.link.y = 5,                         "and a pointer to one");
      check (the_Shape.size.width = 6 and the_Shape.size.height = 7,   "a member of a structure with a name, which follows them");
      check (the_Shape.tag = 8,                            "and the last member");

      the_Shape.origin.y := 30;
      the_Shape.tag      := 80;
      check (shape_sum (the_Shape'unchecked_Access) = 1 + 2 + 30 + 4 + 5 + 6 + 7 + 80,   "C reads what Ada wrote to them");

      the_Shape.link := the_Shape.origin'unchecked_Access;
      check (linked_y (the_Shape'unchecked_Access) = 30,   "and follows a pointer which Ada set");
   end structures_with_no_name;

   default_Arguments :
   begin
      check (state_number = 4,                             "a default argument which is a literal of an enumeration, and a number");
      check (state_number (FINISHED) = 5,                  "with the first given");
      check (state_number (STOPPED, 2) = 2,                "and both");
   end default_Arguments;

   literals_whose_values_the_compiler_alone_knows :
   begin
      check (int (BLOCK) = size_of_sealed and reach_number (BLOCK) = size_of_sealed,   "a literal which is the size of a structure that is not shown has the value of C");
      check (reach_number (AFTER_BLOCK) = size_of_sealed + 1,   "as has the one after it");
      check (reach_after (BLOCK) = AFTER_BLOCK,                 "which C returns");
      check (int (LIMIT) = int'Last,                             "one which is a name of a header that is not read");
      check (FIXED = 3 and reach_number (FIXED) = 3,            "and one whose value is known is given it");
   end literals_whose_values_the_compiler_alone_knows;

   a_structure_whose_Layout_is_not_known :
   declare
      the_Info  : constant Info .Pointer := Info .new_Item;
      the_Outer : constant Outer.Pointer := Outer.new_Item;
   begin
      --  'Info' has a member of a structure which the tool is not shown, and 'Outer' holds an 'Info': neither can be
      --  an object of Ada's, as its record lacks the member. The wrapper makes the storage of each, and frees it.
      --  (Until 2026-11-29 Ada declared one, of 8 bytes where C has 56, and C wrote beyond it.)
      --
      check (size_of_info > 8,                             "a structure with a member whose type is not shown is larger than what Ada knows of it");

      info_fill (the_Info, 3);
      check (info_count (the_Info) = 3 + 3,                "its storage is made by the wrapper, and C fills and reads all of it");

      outer_fill (the_Outer);
      check (outer_sum (the_Outer) = 4 + 3 + 6,            "so is that of a structure which holds one");
      check (Info.count (the_Info).all = 3,                "a member of it is read where C has it, through a function of the wrapper");
      Outer.after (the_Outer).all := 16;
      check (outer_sum (the_Outer) = 4 + 3 + 16,           "and one of a structure which holds it is written");

      Outer.delete (the_Outer);
      Info .delete (the_Info);
   end a_structure_whose_Layout_is_not_known;

   the_integer_types_of_POSIX :
   declare
      use type c_library.off_t,
               c_library.ssize_t,
               c_library.mode_t,
               c_library.pid_t,
               c_library.time_t;

      the_Places : aliased off_t_array := [1, 2, 3_000_000_000];
      the_Placed : aliased placed.Item;
   begin
      --  The interface includes <sys_types.i>, which declares each as the standard type that the C library has it as,
      --  and the wrapper asks the compiler whether it is. (Until 2026-12-05 the tool had no such file, and a function
      --  which took or returned an 'off_t' was left out, unless the interface declared the type itself.)
      --
      check (place_after (5_000_000_000) = 5_000_000_001,          "an 'off_t' is an integer of the size which C has it");
      check (count_less (0) = -1,                                  "an 'ssize_t' has a sign");
      check (mode_with (8#640#, 8#004#) = 8#644#,                  "a 'mode_t' has none");
      check (pid_after (41) = 42,                                  "a 'pid_t'");
      check (places_sum (the_Places (0)'unchecked_Access, 3) = 3_000_000_003,
                                                                   "a pointer to an array of 'off_t'");

      placed_fill (the_Placed'unchecked_Access);
      check (placed.Item'Object_Size / 8 = Integer (size_of_placed),   "a structure with members of them has the size of C");
      check (the_Placed.place = 5_000_000_000 and the_Placed.mode = 8#644#,
                                                                   "whose members are where C has them");
      check (the_Placed.ends (1) = -2 and the_Placed.next.all = -2,
                                                                   "an array of them, and a pointer to one");
      check (the_Placed.stamp = 86_400,                            "and a 'time_t' after them");
   end the_integer_types_of_POSIX;

   the_integers_of_the_Size_of_an_Address :
   declare
      use type swig.intptr_t,
               swig.uintptr_t;

      the_Pair  : aliased swig.int_Array := [42, 77];
      the_First : constant swig.intptr_t := address_of (the_Pair (0)'unchecked_Access);
   begin
      --  Each had no typemaps of its own, and was taken for a structure which is passed by value: the function of the
      --  wrapper took a pointer to it, and read through the number as an address. (Until 2026-12-11.)
      --
      check (read_at (the_First) = 42,                             "an 'intptr_t' is taken and returned by value, and holds an address whole");
      check (read_at (moved_by (the_First, by => int'Size / 8)) = 77,
                                                                   "two of them");
      check (masked (16#FFFF_0000_FFFF_0000#, by => 16#0000_FFFF_FFFF_0000#) = 16#0000_0000_FFFF_0000#,
                                                                   "and two of 'uintptr_t'");
   end the_integers_of_the_Size_of_an_Address;

   a_table_of_Functions :
   declare
      use type reader.Pointer;

      the_Ledger  : aliased ledger.Item;
      the_Reader  : aliased reader.Pointer;
      Offset      : aliased int := 5;
      own_Methods : aliased methods.Item := (open  => Callbacks.open_it'Access,
                                             close => null,
                                             each  => null,
                                             hook  => null);
   begin
      --  'methods' is a structure of pointers to functions, which take pointers to 'ledger' and 'reader'; 'ledger'
      --  points to its 'methods', and 'reader' to its 'ledger'. (Until 2026-12-05 the spec of the type of 'open',
      --  which is given a 'reader **', had a limited view of the package of 'reader' and named its pointer type
      --  through it: it did not compile. And the type of 'hook', which returns a pointer to a function whose type
      --  'run_task' is the first to name, further on, could not be bound: the member was left out, and 'methods' was
      --  a structure whose layout is not known. Found by SQLite, whose tables of functions are so.)
      --
      ledger_fill (the_Ledger'unchecked_Access);

      check (the_Ledger.by.open (the_Ledger'unchecked_Access, the_Reader'unchecked_Access) = 0 and the_Ledger.opened = 1,
                                                                   "a function of C is called through a member of a structure, with a pointer to a pointer to another");
      check (the_Reader /= null and then the_Reader.place = 7,     "which it sets");
      check (the_Ledger.by.close (the_Reader) = 0 and the_Ledger.opened = 0,
                                                                   "the member after it is another function");
      check (the_Ledger.by.each (the_Ledger'unchecked_Access, Callbacks.add_to'Access, Offset'Address) = 1 + 20 + 300 + 3 * 5,
                                                                   "a function which is given a function calls that of Ada");
      check (the_Ledger.by.hook (the_Ledger'unchecked_Access, 0) = null,
                                                                   "a function which returns a function, of a type which is first named further on");

      run_task (the_Ledger.by.hook (the_Ledger'unchecked_Access, 1));
      check (hooks_run = 1,                                        "gives one which C then runs");

      the_Ledger.by := own_Methods'unchecked_Access;
      check (ledger_place (the_Ledger'unchecked_Access) = 42,      "C calls a function of Ada through a table which Ada made, and is given a structure through a pointer to a pointer");
   end a_table_of_Functions;

   pointers_which_are_Addresses :
   declare
      use type craft.Pointer,
               fleet.Pointer,
               System.Address;

      the_Craft : aliased craft.Item;
      the_Copy  : aliased craft.Pointer;
      the_Fleet : aliased fleet.Item;
   begin
      --  The member 'copy' of 'craft' is a pointer to a function which is given a 'craft **', and 'berth' one which
      --  returns it; 'pennant', which 'fleet' holds by value, has a member which is a 'fleet **'. The package of each
      --  has only a limited view of that of the structure, which needs the whole of it, and Ada has no name there for
      --  the pointer which is pointed to: each is an address. (Until 2026-12-05 each was written through the limited
      --  view, 'access craft.Pointer', and the three specs did not compile. Found beside the tables of SQLite.)
      --
      craft_fill (the_Craft'unchecked_Access);

      check (the_Craft.copy (the_Copy'Address) = 1,                "a function of C is called through a member, with the address of a pointer to its own structure");
      check (the_Copy /= null and then the_Copy.tag = 77,          "which it sets");

      declare
         the_Berth : craft.Pointer with Import, Address => the_Craft.berth (the_Craft'unchecked_Access);
      begin
         check (the_Berth = the_Copy,                              "one which returns such an address gives that of the pointer");
      end;

      Callbacks.a_Craft.tag := 123;
      the_Craft.copy        := Callbacks.copy_it'Access;
      check (copied_tag (the_Craft'unchecked_Access) = 123,        "C calls a function of Ada of that type, which sets the pointer at the address");

      fleet_fill (the_Fleet'unchecked_Access);
      check (fleet.Item'Object_Size / 8 = Integer (size_of_fleet), "a structure which holds one with such a member has the size of C");
      check (the_Fleet.mark.rank = 2 and the_Fleet.ships = 3,      "the members beside it are where C has them");
      check (the_Fleet.mark.owners /= System.null_Address and owners_ships (the_Fleet'unchecked_Access) = 5,
                                                                   "and the member is the address which C set");
      declare
         the_Owner : fleet.Pointer with Import, Address => the_Fleet.mark.owners;
      begin
         check (the_Owner /= null and then the_Owner.ships = 5,    "at which Ada reads the pointer");
      end;
   end pointers_which_are_Addresses;

   a_Typedef_of_a_Pointer_to_the_Structure_which_holds_what_names_it :
   declare
      use type guild_rec.Pointer,
               System.Address;

      the_Guild : aliased guild_rec.Item;
   begin
      --  'Guild' is a typedef of a pointer to 'guild_rec', which holds a 'guild_part', whose members 'rate' and 'next'
      --  are pointers to functions that take and return a 'Guild'. The package of the typedef needs the whole of that
      --  of the structure, which needs the whole of those of the two pointers to functions: their profiles name the
      --  structure, through a limited view. (Until 2026-12-17 they named the typedef, and no spec of the ring compiled.
      --  Found by the class records of Xt.) The members 'peers' and 'members' point to such a typedef, and are addresses.
      --
      guild_fill (the_Guild'unchecked_Access);

      check (guild_rec.Item'Object_Size / 8 = Integer (size_of_guild),    "a structure of such a ring has the size of C");
      check (the_Guild.rank = 6 and the_Guild.part.dues = 4,              "and its members are where C has them");
      check (the_Guild.part.rate (the_Guild'Access, 7) = 42,              "a function of C is called through a member, with a pointer to the structure for the typedef");
      check (the_Guild.part.next (the_Guild'Access).rank = 60,            "and one which returns the typedef gives a pointer to the structure");
      check (the_Guild.part.above.rank = 60,                              "which a member of the typedef is too");

      the_Guild.part.rate := Callbacks.rate_it'Access;
      check (guild_rated (the_Guild'unchecked_Access, 2) = 4,             "C calls a function of Ada of that type, with the structure");
      check (guild_next_rank (the_Guild'unchecked_Access) = 60,           "and the function which C gave beside it");

      check (    the_Guild.part.peers   /= System.null_Address
             and the_Guild.part.members  = the_Guild.part.peers,          "a member which points to the typedef is the address which C set");
      declare
         type Peers is array (0 .. 1) of guild_rec.Pointer with Convention => C;

         the_Peers : Peers with Import, Address => the_Guild.part.members;
      begin
         check (         the_Peers (0) /= null
                and then the_Peers (0).rank = 60
                and then the_Peers (1)      = the_Guild'unchecked_Access,  "at which Ada reads the pointers");
      end;
   end a_Typedef_of_a_Pointer_to_the_Structure_which_holds_what_names_it;

   structures_and_unions_with_no_Name_which_no_Member_declares :
   declare
      use type c_library.shaded_shade,
               System.Address;

      the_Counted : aliased counted.Item;
      the_Either  : aliased either .Item;
      the_Padded  : aliased padded .Item;
      the_Split   : aliased split  .Item;
      the_Wrapped : aliased wrapped.Item;
      the_Shaded  : aliased shaded .Item;
      the_Ordered : aliased ordered.Item;
      the_Several : aliased several.Item;
   begin
      --  The members of such a structure or union are those of the structure which holds it, in C. The binding has a
      --  record for each, as in C++, which the outer record holds as 'anonymous_<n>'. (Until 2026-12-17 its members were
      --  given to the outer record one after another: the wrapper of a structure with an anonymous union did not
      --  compile, and the 'high' of 'either' lay upon its 'low', with nothing said. Found by 'PyObject' of Python 3.14.)
      --
      check (    counted.Item'Object_Size / 8 = Integer (size_of_nameless (1))
             and either .Item'Object_Size / 8 = Integer (size_of_nameless (2))
             and padded .Item'Object_Size / 8 = Integer (size_of_nameless (3))
             and split  .Item'Object_Size / 8 = Integer (size_of_nameless (4)),   "a structure which holds a structure or a union with no name has the size of C");
      check (    wrapped.Item'Object_Size / 8 = Integer (size_of_nameless (5))
             and shaded .Item'Object_Size / 8 = Integer (size_of_nameless (6))
             and ordered.Item'Object_Size / 8 = Integer (size_of_nameless (7))
             and several.Item'Object_Size / 8 = Integer (size_of_nameless (8)),   "as do those which hold one within another");

      counted_fill (the_Counted'unchecked_Access);
      check (    the_Counted.anonymous_1.halves (0) = 7
             and the_Counted.anonymous_1.halves (1) = 9,                          "the members of an anonymous union lie upon each other");
      check (the_Counted.kind = the_Counted'Address,                              "and the member after it is where C has it");
      the_Counted.anonymous_1.count := 5;
      check (counted_count (the_Counted'unchecked_Access) = 5,                    "where C reads what Ada wrote to one of them");

      either_fill (the_Either'unchecked_Access);
      check (the_Either.anonymous_1.low = 3 and the_Either.anonymous_1.high = 4,  "the members of an anonymous structure within a union follow each other");
      the_Either.anonymous_1.high := 40;
      check (either_high (the_Either'unchecked_Access) = 40,                      "and C reads what Ada wrote to the second");

      padded_fill (the_Padded'unchecked_Access);
      check (the_Padded.first = 'f' and the_Padded.last = 'l',                    "an anonymous structure has padding of its own, and the members about it are in their places");
      check (the_Padded.anonymous_1.wide = 70000 and the_Padded.anonymous_1.narrow = 'n',   "as are its own");
      the_Padded.anonymous_1.narrow := 'm';
      the_Padded.last               := 'z';
      check (padded_sum (the_Padded'unchecked_Access) = 71100,                    "and C reads what Ada wrote within it and after it");

      split_fill (the_Split'unchecked_Access);
      check (    the_Split.anonymous_1.parts.lo = 11
             and the_Split.anonymous_1.parts.hi = 12
             and the_Split.mark                 = 'm',                            "a structure which a member declares, within an anonymous union");
      the_Split.anonymous_1.whole := 99;
      check (split_whole (the_Split'unchecked_Access) = 99,                       "and the member of the union beside it");

      wrapped_fill (the_Wrapped'unchecked_Access);
      check (    the_Wrapped.s.anonymous_1.i = 21
             and the_Wrapped.s.k             = 22
             and the_Wrapped.mark            = 'w',                               "an anonymous union within a structure which a member declares");
      the_Wrapped.s.k := 220;
      check (wrapped_sum (the_Wrapped'unchecked_Access) = 241,                    "and C reads what Ada wrote after it");

      shaded_fill (the_Shaded'unchecked_Access);
      check (the_Shaded.n = 5 and the_Shaded.anonymous_1.shade_of = BRIGHT,       "an enumeration which is declared within an anonymous union is bound, and types its member");
      the_Shaded.anonymous_1.shade_of := DIM;
      check (shaded_raw (the_Shaded'unchecked_Access) = 0,                        "and C reads the literal which Ada wrote");

      ordered_fill (the_Ordered'unchecked_Access);
      check (    the_Ordered.anonymous_1.inner.u.i = 31
             and the_Ordered.anonymous_1.inner.s   = 32
             and the_Ordered.after                 = 33,                          "a union with no name ahead of a member, within a structure with none, is ahead of it");
      the_Ordered.anonymous_1.inner.s := 320;
      check (ordered_sum (the_Ordered'unchecked_Access) = 31 + 320 + 33,          "and C reads what Ada wrote after it");

      several_fill (the_Several'unchecked_Access);
      check (    the_Several.n             = 1
             and the_Several.anonymous_1.d = 2.5
             and the_Several.named.e       = 'e'
             and the_Several.anonymous_3.l = 4,                                   "each is numbered among the nested types of its structure which have no name, as in C++");
      the_Several.anonymous_3.l := 44;
      check (several_last (the_Several'unchecked_Access) = 44,                    "and C reads what Ada wrote to the last");
   end structures_and_unions_with_no_Name_which_no_Member_declares;

   names_which_would_hide_a_Package :
   declare
      use type c_library.standing,
               c_library.off_t;

      the_Keeper : aliased keeper.Item;
      a_Node     : aliased Node.Item;
   begin
      --  'C_LIBRARY' is a type of the name of the module, 'interfaces' a function, 'System' a variable, and 'Ada' and
      --  'Standard' literals; 'keeper' has members 'interfaces', 'system' and 'c_library', and 'keeper_take' a parameter
      --  'c_library' ahead of one whose type is a typedef of the module. (Until 2026-12-05 each of the first five hid
      --  the package of its name from what follows it: of the module, from every spec of the binding. The types of
      --  the members were not named from 'Standard', and that of the parameter was only where it was no typedef.
      --  Found by libcurl, whose handle is 'typedef void CURL;', in a module 'curl'.)
      --
      check (handle_value (library_handle) = 5,                    "a type which has the name of the module is given a suffix, and a pointer to one is given and taken");
      check (the_interfaces (41) = 42,                             "a function which has the name of a package of Ada is prefixed");
      check (the_System = 3,                                       "and so is a variable");
      check (standing_after (the_Ada) = the_Standard,              "and so are the literals of an enumeration");

      keeper_fill (the_Keeper'unchecked_Access, a_Node'unchecked_Access);
      check (the_Keeper.interfaces = 1 and the_Keeper.c_library = 2,
                                                                   "a member which has such a name keeps it");
      check (the_Keeper.standing = the_Standard and the_Keeper.place = 4,
                                                                   "and the members which follow it are of their types, which are named from 'Standard'");
      check (keeper_take (10, the_Keeper'unchecked_Access, 30) = 42,
                                                                   "a parameter of the name of the module, ahead of one of a typedef of the module");
   end names_which_would_hide_a_Package;

   --  'STATE_AT_START' is '#define STATE_AT_START STOPPED'. (Until 2026-12-05 the core dropped a macro which names a
   --  literal, with no warning.)
   --
   --  'MARK_LAST' is '#define MARK_LAST ((mark_t) -1)'. (Until 2026-12-05 a macro which casts a number to a typedef
   --  was no constant. Found by 'XML_TRUE' of expat.)
   --
   check (MARK_LAST = 65_535 and mark_before (MARK_LAST) = 65_534,
                                                                   "a macro which casts a number to a typedef is a constant of that typedef, which a function takes");

   check (STATE_AT_START = STOPPED and advance (STATE_AT_START) = STATE_WHEN_BUSY,
                                                                   "a macro which names a literal of an enumeration is a constant of it, which a function takes");

   handles :
   declare
      use type c_library.reel_s.Pointer,
               c_library.Pointers.vault_s_Pointer,
               c_library.tint;

      the_Reel   : constant reel .Item := reel_at;
      the_Vault  : constant vault.Item := vault_at;
      the_Holder : aliased  holder.Item;
   begin
      --  'reel' is 'typedef struct reel_s *reel;', ahead of the structure. (Until 2026-12-05 it was an address, and so
      --  was every pointer to the structure: no member was read through one. Found by 'gzFile' of zlib.)
      --
      check (the_Reel /= null and then the_Reel.have = 3,          "a handle which is named ahead of its structure is a pointer to it, through which Ada reads a member");
      check (reel_have (the_Reel) = 3 and reel_place (the_Reel) = 4,
                                                                   "and a function which names the structure takes the pointer which one that names the handle gave");

      --  'vault' is a handle of a structure which the tool is never shown, and 'crate_s' is named by its keyword alone.
      --  (Until 2026-12-05 the first was an address, and a function which named the second was left out.)
      --
      check (the_Vault /= null and then vault_value (the_Vault) = 6,
                                                                   "a handle of a structure which is defined nowhere is a pointer, which a function that names the structure takes");
      check (crate_count (crate_at) = 5,                           "a structure which is named by its keyword alone is declared by that: one function returns a pointer to it, and another takes it");

      --  'holder' has a member of each. (Until 2026-12-05 a member of such a handle was of a class whose size is not
      --  known, and its class lost its layout: C alone made an object of it. Found by 'png_image' of libpng, which a
      --  program declares. And in C a member which points to a type that is not shown was left out, where C++ kept
      --  its storage.)
      --
      holder_fill (the_Holder'unchecked_Access);
      check (holder.Item'Object_Size / 8 = Integer (size_of_holder),
                                                                   "a structure whose members are such handles is one which Ada declares, of the size of C");
      check (the_Holder.width = 7 and the_Holder.text (0) = 'h',   "the members beside them are where C has them");
      check (the_Holder.first /= null and then the_Holder.first.place = 4,
                                                                   "a member which is a handle is the pointer which C set, through which Ada reads");
      check (vault_value (c_library.Pointers.vault_s_Pointer (the_Holder.kept)) = 6 and holder_sum (the_Holder'unchecked_Access) = 21,
                                                                   "and one of a structure which is not defined is given to a function");

      --  'tint_t' is 'typedef enum tint tint_t;', and 'hue_t' a typedef of it. (Until 2026-12-05 the second was a
      --  structure which is declared and not defined, and so was the first: 'darker' took an address.)
      --
      check (darker (PALE) = MIDDLING and palest = PALE and tint_number (darker (MIDDLING)) = 2,
                                                                   "a typedef of an enumeration which is named by its keyword, and a typedef of that, are the enumeration");

      --  'probe' is 'typedef struct probe_s *probe;' after 'struct probe_s;', 'reel_t' is 'typedef struct reel_s
      --  reel_t;' after the structure, and 'steady_t' is 'typedef const int steady_t;'. (Until 2026-12-05 none of
      --  the three was a type of the binding: what named each was written with the type which it stands for. Found
      --  by 'XML_Parser' of expat, the name by which a program knows its parser.)
      --
      declare
         use type c_library.Pointers.probe_s_Pointer;

         the_Probe : constant probe .Item := probe_at;
         a_Reel    : aliased  reel_t.Item := reel_t_made (8, 9);
         Steady    : constant steady_t    := steadied (41);
      begin
         check (the_Probe /= null and then probe_depth (the_Probe) = 12,
                                                                   "a typedef of a pointer to a structure which is declared ahead is a type of the binding, which functions give and take");
         check (a_Reel.have = 8 and reel_t_place (a_Reel'unchecked_Access) = 9 and reel_have (a_Reel'unchecked_Access) = 8,
                                                                   "a typedef of a structure by its keyword is the structure, which a function returns whole, and a pointer to either is one to the other");
         check (Steady = 42,                                       "and a typedef of a number which is constant is that number");
      end;
   end handles;

   --  'sum_list' takes a 'va_list', which Ada has no type for. (Until 2026-12-05 its function in the wrapper assigned
   --  the list, which C does not allow, and the wrapper did not compile. Found by 'sqlite3_vmprintf' of SQLite.)
   --
   check (sum_of (0) = 0,                                          "a function of any number of arguments is bound with those which it names, where one which takes a list of them is left out");

   --  The interface makes the function 'Tally_add' of the library a member 'add' of the structure 'Tally', which the
   --  core names 'Tally_add' too. (Until 2026-12-06 the function of the library was then left out, as one whose name
   --  is taken. Found by hunspell, whose interface of C is named so beside its class.)
   --
   declare
      use type c_library.Tally.Pointer;
      the_Tally : constant Tally.Pointer := new_Tally;
   begin
      check (the_Tally /= null and then the_Tally.count = 3,       "a structure is made by a function of the library, which the interface declares to be its constructor");
      check (Tally.add (the_Tally.all, 2) = 5,                     "a function of the library is a member of the structure");
      check (Tally_add (the_Tally, 4) = 9,                         "and is bound by its own name beside it");
      delete_Tally (the_Tally);
   end;

   bit_fields_of_a_Character :
   declare
      the_Lettered : aliased c_library.lettered.Item;
   begin
      --  A character has no number in Ada: a bit-field of one holds the characters of the positions which its bits
      --  allow. (Until 2026-12-11 it was written with no range, and its record did not compile.)
      --
      lettered_fill (the_Lettered'unchecked_Access, kind => 5);

      check (int (c_library.lettered.Item'Size / 8) = size_of_lettered,
                                                                   "a structure with bit-fields of 'char' has the size of C");
      check (         the_Lettered.flag = char'Val (1)
             and then the_Lettered.kind = char'Val (5),            "Ada reads them, each the character of the position which its bits are");
      check (         the_Lettered.level = 9
             and then the_Lettered.after = 4,                      "and the members after them are in their places");

      the_Lettered.kind := char'Val (6);
      check (lettered_sum (the_Lettered'unchecked_Access) = 1 + 6 + 9 + 4,
                                                                   "C reads what Ada wrote into one");
   end bit_fields_of_a_Character;

   constants_of_a_typedef_of_a_Character :
   begin
      --  (Until 2026-12-11 the name of a constant's type was asked, and a typedef of 'char' was none.)
      --
      check (a_sign = 's' and char'Pos (a_sign) = position_of_a_sign,        "a 'static' constant of a typedef of 'char' has its value");
      check (A_CAST_SIGN = 't' and char'Pos (A_CAST_SIGN) = position_of_a_cast_sign,
                                                                   "a '#define' of a character which is cast to the typedef is a constant of it");
      check (A_CONSTANT_SIGN = 'u',                                "and a '%constant' of the typedef is the character");
   end constants_of_a_typedef_of_a_Character;

   characters_and_strings_which_were_left_out :
   begin
      --  (Until 2026-12-11 each of these was left out: see the case 'typed_constants'.)
      --
      check (A_SIGNED_SIGN = 121 and int (A_SIGNED_SIGN) = number_of_a_signed_sign,
                                                                   "'%constant signed char = 'y'' is the number of the character");
      check (wchar_t'Pos (A_CAST_WIDE_SIGN) = position_of_a_cast_wide_sign,
                                                                   "'#define ((wchar_t) L'v')' is a constant of 'wchar_t'");
      check (         (for all Each in sign_marks'Range => wchar_t'Pos (sign_marks (Each)) = sign_mark_at (int (Each)))
             and then sign_marks (2) = wchar_t'Val (0),            "a 'static' array of 'wchar_t' with a value has its elements, and zero for the rest");
      check (String'(interfaces.C.Strings.Value (a_label)) = "label" and String'(interfaces.C.Strings.Value (a_label)) = interfaces.C.Strings.Value (the_label),
                                                                   "and a 'static' constant string of a typedef of a pointer to 'char' is its text");
   end characters_and_strings_which_were_left_out;

   numbers_below_Zero_of_a_fixed_Width :     -- Each is written by its position, as the spec does not see the operators of its type.
   declare
      use type swig.long_Long;
      subtype Whole is swig.long_Long;
   begin
      check (Whole (CAST_BELOW)      = value_of_cast_below,        "a '#define' which a cast makes an 'int32_t' below zero has its value");
      check (Whole (WIDE_CAST_BELOW) = value_of_wide_cast_below,   "one of an 'int64_t', which is beyond an 'int'");
      check (Whole (ADDRESS_BEFORE)  = value_of_address_before,    "one of an 'intptr_t', which is a type of 'swig'");
      check (Whole (BYTE_BELOW)      = value_of_byte_below,        "and one of an 'int8_t', which is written in hexadecimal");
      check (Whole (BYTE_BELOW)      = -16,                        "which is -16");

      check (Whole (SHORT_BELOW)     = -7,                         "a constant of the interface file which is an 'int16_t'");
      check (Whole (FAR_BELOW)       = -5_000_000_000,             "one which is an 'int64_t'");
      check (Whole (DROP_BELOW)      = -2,                         "and one of a typedef of an 'int32_t'");

      check (sunk_by                 = -5_000_000_006,             "the defaults of a function, of an 'int16_t', an 'int64_t', an 'intptr_t' and the typedef");
      check (sunk_by (far => 6)      = 0,                          "of which one may be given");
   end numbers_below_Zero_of_a_fixed_Width;

   literals_of_the_type_which_C_gives_them :     -- Each is checked against the value which the compiler gives it.
   declare
      use type swig.long_Long;
      subtype Whole is swig.long_Long;
   begin
      --  Within the braces of its enumeration.
      --
      check (Whole (start_of_none'Enum_Rep (all_yet)) = literal_of_all_yet and start_of_none'Enum_Rep (all_yet) = -1,
                                                                   "'all = ~none' where 'none = 0u' is -1 in C, as 'none' is an 'int' there");
      check (Whole (span'Enum_Rep (span_big))         = literal_of_span_big,       "a literal beyond an 'int' has its value");
      check (Whole (wide_span'Enum_Rep (wide_big))    = literal_of_wide_big,       "beside one below zero too");
      check (Whole (growth'Enum_Rep (growth_twice)) = literal_of_growth_twice and growth'Enum_Rep (growth_twice) = 3705032704,
                                                                   "twice a literal with no sign wraps");
      check (Whole (growth'Enum_Rep (growth_more)) = literal_of_growth_more and growth'Enum_Rep (growth_more) = 8000000000,
                                                                   "and twice one which is a 'long' does not");
      check (Whole (past_int'Enum_Rep (next_int))     = literal_of_next_int,       "a literal with no value follows the greatest 'int'");
      check (        Whole (past_int'Enum_Rep (next_has_a_sign)) = literal_of_next_has_a_sign
             and then Whole (past_int'Enum_Rep (next_int_size))   = literal_of_next_int_size
             and then past_int'Enum_Rep (next_int_size)           = 8,             "and is a 'long' within the braces, as C keeps the sign of the one before it");
      check (Whole (past_unsigned'Enum_Rep (next_unsigned)) = literal_of_next_unsigned,
                                                                   "one follows the greatest 'unsigned'");
      check (        Whole (past_unsigned'Enum_Rep (next_has_no_sign))   = literal_of_next_has_no_sign
             and then Whole (past_unsigned'Enum_Rep (next_unsigned_size)) = literal_of_next_unsigned_size,
                                                                   "and has no sign either");
      check (Whole (anonymous_enum_1'Enum_Rep (loose_big)) = literal_of_loose_big, "one of an enumeration with no name has its value");

      --  After the braces.
      --
      check (none_sum    = literal_of_none_sum    and none_sum    = 0,             "'all + 1LL' is 0 where 'all' is -1");
      check (span_below  = literal_of_span_below  and span_below  = 4294967295,    "'none - 1' wraps where another literal is beyond an 'int', and is not -1");
      check (wide_twice  = literal_of_wide_twice  and wide_twice  = 8000000000,    "twice a literal does not, where one is below zero");
      check (wide_below  = literal_of_wide_below  and wide_below  = -2,            "of which one less is below it");
      check (wide_size   = literal_of_wide_size   and wide_size   = 8,             "a literal of such an enumeration is of eight bytes");
      check (span_size   = literal_of_span_size   and span_size   = 4,             "and of four where an 'unsigned' holds them all");
      check (loose_below = literal_of_loose_below and loose_below = 4294967295,    "so it is of an enumeration with no name");
   end literals_of_the_type_which_C_gives_them;

   pointers_to_an_Enumeration_with_no_Tag :
   declare
      use c_library.Pointers;

      the_Formats : aliased Fmt_array         := [FMT_BOLD, FMT_WIDE, FMT_PLAIN];
      the_Others  : aliased Fmt_array         := [FMT_WIDE, FMT_BOLD];
      the_Lists   : aliased Fmt_Pointer_Array := [the_Formats (0)'unchecked_Access, the_Others (0)'unchecked_Access];
      the_Choice  : aliased Fmt               := FMT_PLAIN;
      the_Set     : aliased fmt_set.Item      := (formats => the_Formats (0)'unchecked_Access,   count => 3,   chosen => FMT_BOLD);
   begin
      --  'Fmt' is a typedef of an enumeration which has no tag. (Until 2026-12-17 the wrapper cast each pointer to a
      --  constant one to '(enum Fmt const *)', an enumeration which C does not know, and did not compile.)
      --
      check (         fmt_contains (the_Formats (0)'unchecked_Access, 2, FMT_WIDE)  = 1
             and then fmt_contains (the_Formats (0)'unchecked_Access, 2, FMT_PLAIN) = 0,
                                                                   "C reads a list of an enumeration with no tag, by a pointer to a constant one");
      check (fmt_sum (3, the_Formats (0)'unchecked_Access) = 4 + 16 + 1,
                                                                   "and by a parameter which is declared as an array");

      fmt_choose (the_Choice'unchecked_Access, FMT_WIDE);
      check (the_Choice = FMT_WIDE,                                "C writes one through a pointer");
      check (C_Fmt_Pointers.Value (fmt_all, 3) = [FMT_PLAIN, FMT_BOLD, FMT_WIDE],
                                                                   "a function returns a pointer to a constant list of them");
      check (fmt_aliased (the_Choice'unchecked_Access, the_Formats (0)'unchecked_Access) = 16 + 1,
                                                                   "one is taken through a typedef of it, and a list through a typedef of a pointer to it");
      check (fmt_second (the_Lists (0)'unchecked_Access) = 16,     "a pointer to pointers to them is followed");
      check (fmt_of_set (the_Set'unchecked_Access) = 21 + 4,       "a structure holds a pointer to them");
      check (fmt_visit (Callbacks.weigh_it'Access, the_Formats (0)'unchecked_Access, 3) = 2 * 21,
                                                                   "and C gives a function of Ada a pointer to each");
   end pointers_to_an_Enumeration_with_no_Tag;

   finish;
end Tester;
