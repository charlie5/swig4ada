with
     aliases.Binding,
     aliases.Allocator_int,
     aliases.Array_2,
     aliases.Array_6,
     aliases.Box_box,
     aliases.Box_int,
     aliases.Box_short,
     aliases.Chest_int,
     aliases.Depot,
     aliases.Follows_1,
     aliases.Held_crate,
     aliases.Is_crate,
     aliases.Is_int,
     aliases.Kinds_3,
     aliases.Kinds_at,
     aliases.Letter,
     aliases.Number_2,
     aliases.Number_3,
     aliases.Number_7,
     aliases.Owner_int,
     aliases.Pair_char_int,
     aliases.Pair_inner,
     aliases.Pair_int_at,
     aliases.Pair_marked,
     aliases.Parcel,
     aliases.Pointers,
     aliases.Shape_int,
     aliases.Square,
     aliases.Stack_2,
     aliases.Steps_1_2,
     aliases.Store,
     aliases.Sum_2_3,
     aliases.Sum_none,
     aliases.Tree,
     alias_Functions,
     interfaces.C,
     Checks;


procedure Tester
--
--  The aliases of a template ('template <class T> using Crate = Box<T>;'). An instance of one is the type which it stands for, so
--  no package is named after an alias: that each call compiles says that the two are one type here, as they are to C++.
--
is
   use aliases,
       aliases.Binding,
       Checks;

   package C renames interfaces.C;

   use type C.int,
            C.short,
            C.char,
            C.unsigned;


begin
   what_a_Function_takes :
   declare
      Box      : aliased Box_int      .Item := (held => 5);
      other    : aliased Box_int      .Item := (held => 6);
      Two      : aliased Number_2     .Item;
      Three    : aliased Number_3     .Item;
      Pair     : aliased Pair_char_int.Item := (first => C.char'Val (3),   second => 21);
      Number   : aliased C.int              := 30;
      with_one : aliased Pair_int_at  .Item := (first => 12,   second => Number'unchecked_Access);
      Six      : aliased Array_6      .Item := (item => [1, 2, 3, 4, 5, 6]);
      Couple   : aliased Array_2      .Item := (item => [7, 8]);
      Sum      : aliased Sum_2_3      .Item;
      no_Sum   : aliased Sum_none     .Item;
      at_two   : aliased Kinds_at     .Item;
      of_three : aliased Kinds_3      .Item;
      Inner    : aliased Pair_inner   .Item := (first => (held => 4),   second => (first => 5,   second => 6));
      Nested   : aliased Box_box      .Item := (held => (held => 17));
   begin
      check (look (Box'unchecked_Access) = 5,                                                                  "an instance of an alias is the class which it stands for");
      check (look_in (Box'unchecked_Access) = 6,                                                               "and so is one of an alias of an alias, by a constant reference");
      check (pick (Box'unchecked_Access, other'unchecked_Access, 1).held = 5,                                  "a result");
      check (next (Two'unchecked_Access, Three'unchecked_Access) = 23,                                         "an alias which works its argument out, '(N + 1)'");
      check (swapped (Pair'unchecked_Access) = 321,                                                            "one which has its arguments the other way round");
      check (beside (with_one'unchecked_Access) = 42,                                                          "one whose second has a default, which names the first");
      check (row (Six'unchecked_Access, Couple'unchecked_Access) = 68,                                         "or is a number");
      check (raised (Sum'unchecked_Access) = 23,                                                               "one of a pack, 'Sum<(N + 1)...>'");
      check (raised (no_Sum'unchecked_Access) = -1,                                                            "which may be empty");
      check (places (at_two'unchecked_Access) = 88,                                                            "one of a pack of types, 'Kinds<T *...>'");
      check (rotated (of_three'unchecked_Access) = 124,                                                        "and one whose pack stands ahead of what it is given first");
      check (within (Inner'unchecked_Access) = 456,                                                            "an instance which is an argument of another");
      check (crate_of (Nested'unchecked_Access) = 17,                                                          "or of the same alias");
   end what_a_Function_takes;


   those_of_no_Class :
   declare
      Number : aliased C.int := 12;
      By     : aliased C.int := 30;
      List   : aliased array (1 .. 3) of aliased C.int := [7, 8, 9];
   begin
      check (same (3, 5) = 35   and same (3) = 34,                                                             "an alias which is its argument, with a default");
      check (where (Number'unchecked_Access).all = 12,                                                         "one which is a pointer to it");
      check (through (Number'unchecked_Access) = 12,                                                           "one which is a member of another instance");

      add_to (Number'unchecked_Access, By'unchecked_Access);

      check (Number = 42,                                                                                      "a reference, and a constant one");
      check (last_of (List (1)'unchecked_Access) = 9,                                                          "an array");
      check (ask (alias_Functions.Difference'Access) = 26,                                                     "a pointer to a function, whose parameters are a pack");
      check (ask_too (alias_Functions.Difference'Access) = 44,                                                 "and a function, to which it is a pointer");
      check (by_member (4) = 8   and by_member = 8,                                                            "the members of an instance, as a type and as a default");
   end those_of_no_Class;


   what_is_declared_with_One :
   declare
      Number : aliased C.int := 50;
      Held   : aliased Store.Item := Store.construct;
   begin
      Held.crate.held := 11;
      Held.number     := 12;
      Held.list       := [1, 2, 3];
      Held.pair       := (first => 'x',   second => 13);
      Held.place      := Number'unchecked_Access;
      Held.call       := alias_Functions.Half'Access;
      Held.low        := 6;
      Held.last       := 77;

      check (Store.size = Store.Item'Size / 8,                                                                 "a class whose members are declared by aliases has the size which it has in C++");
      check (Store.shown (Held) = 677,                                                                         "with a bit field whose width an instance gives");
      check (Store.inner (Held).held = 11,                                                                     "and a member which is an instance");
      check (Held.call (50) = 25   and Held.place.all = 50,                                                    "a pointer to a function, and one to a number");
      check (THREE = 3,                                                                                        "a constant whose value is that of an instance");
      check (a_crate.held = 41   and a_number = 42,                                                            "variables");
   end what_is_declared_with_One;


   what_is_derived_from_One :
   declare
      the_Parcel : aliased Parcel.Item       := Parcel.construct;
      the_Letter : aliased Letter.Item       := Letter.construct (9);
      the_Square : aliased Square.Item;
   begin
      check (the_Parcel.Box_int.held = 8   and Parcel.both (the_Parcel) = 82,                                  "a class which is derived from an instance, whose constructor is given by the alias");
      check (Parcel.get (the_Parcel) = 8,                                                                      "a function of it, which 'using Crate<int>::get;' names");
      check (look (Parcel.as_Box_int (the_Parcel)) = 8,                                                        "and it is taken for its base");
      check (the_Letter.Box_short.held = 9   and the_Letter.stamp = 7,                                         "the constructors which 'using Crate<short>::Crate;' inherits");
      check (the_Square.area = 9   and the_Square.side = 3,                                                                     "one whose base class has virtual functions");
      check (area_of (the_Square'unchecked_Access) = 9,                                       "which C++ calls");
   end what_is_derived_from_One;


   those_of_a_Template :
   declare
      Number      : aliased C.int := 34;
      Box         : aliased Box_int    .Item := (held => 4);
      Three       : aliased Number_3   .Item;
      the_Stack   : aliased Stack_2    .Item := Stack_2.construct;
      the_Follows : aliased Follows_1  .Item := (own => 6);
      the_Steps   : aliased Steps_1_2  .Item := (own => 0);
      an_Int      : aliased Is_int     .Item;
      a_Crate     : aliased Is_crate   .Item;
      the_Held    : aliased Held_crate .Item := (it => (held => 15));
   begin
      the_Stack.items := [61, 62];

      check (Stack_2.size = Stack_2.Item'Size / 8,                                                             "the members of an instance, which are aliases of its parameters");
      check (Stack_2.first (the_Stack).all = 61,                                                               "a result which is a pointer to one");
      check (Stack_2.peek (the_Stack, Number'unchecked_Access).held = 34   and the_Stack.top.held = 34,        "and one which is an instance");
      check (Stack_2.take (the_Stack, Box'unchecked_Access, Number'unchecked_Access) = 74,                     "parameters, of an instance and of a reference");
      check (Stack_2.next_one (the_Stack, Three'unchecked_Access) = 3,                                         "and of an alias which works the parameter of the template out");
      check (Stack_2.anonymous_enum_4'enum_Rep (Stack_2.above) = 3,                                            "a literal whose value is that of an instance");
      check (Stack_2.anonymous_enum_4'enum_Rep (Stack_2.spelt) = 13,                                           "which may be written with no alias, 'Number<N + 1>::value'");
      check (Stack_2.beyond = 30   and Stack_2.reach (the_Stack) = 6,                                          "a constant, and the default of a parameter");
      check (Follows_1.both (the_Follows) = 26   and Number_2.get (Follows_1.as_Number_2 (the_Follows).all) = 2,   "a base class by an alias of a parameter");
      check (Sum_2_3.shown (Steps_1_2.as_Sum_2_3 (the_Steps).all) = 23,                                        "or of a pack");
      check (fill (Box'unchecked_Access, Number'unchecked_Access).held = 34   and Box.held = 34,               "a function which is a template");
      check (Is_int.says (an_Int) = 0   and Is_crate.says (a_Crate) = 2,                                       "a specialisation for the instances of an alias");
      check (Held_crate.get (the_Held) = 15   and look (the_Held.it'unchecked_Access) = 15,                    "an alias which is an argument of a template, and a template there");
   end those_of_a_Template;


   those_of_a_Scope :
   declare
      Box        : aliased Box_int      .Item := (held => 5);
      the_Depot  : aliased Depot        .Item := (one => (held => 3));
      the_Owner  : aliased Owner_int    .Item := (of_short => (held => 19));
      the_Other  : constant Allocator_int.Item := (t => 1);
      the_Marked : aliased Pair_marked  .Item := (first => (x => 1,   y => 2),   second => (c => 'c'));
      Seven      : aliased Number_7     .Item;
   begin
      check (Depot.get (the_Depot, Box'unchecked_Access) = 35,                                                 "an alias which a class declares");
      check (Owner_int.get (the_Owner) = 19   and the_Other.t = 1,                                             "or a template, reached through a parameter, 'typename A::template rebind<short>'");
      check (see (the_Marked'unchecked_Access) = 121   and marked (the_Marked'unchecked_Access) = 122,         "a name within an alias is of the scope which declares it, and one in its argument of that which uses it");
      check (shifted (Seven'unchecked_Access) = 7,                                                             "as is a constant, '(N + OFFSET)'");
      check (look_far (Box'unchecked_Access) = 7,                                                              "which a template of the same name does not hide elsewhere");
   end those_of_a_Scope;


   what_a_Directive_names :
   declare
      the_Chest : aliased Chest_int.Item := (first => 4,   last => 5);
      Box       : aliased Box_int  .Item := (held => 5);
   begin
      check (Chest_int.both (the_Chest) = 405   and chest (the_Chest'unchecked_Access) = 405,                  "a '%template' which names an alias makes the instance that it stands for");
      check (Box_int.extra (Box) = 14,                                                                         "and a '%extend' is of it");
   end what_a_Directive_names;


   an_Alias_of_what_is_not_Shown :
   declare
      the_Leaf : constant aliases.Pointers.Leaf_Pointer := a_leaf (4);
   begin
      --  The wrapper named the type as the namespace has it, 'within::Node', and did not compile until 2026-12-20.
      --
      check (see_leaf    (the_Leaf) = 4,                                                                       "an alias in a namespace of a type which is not shown is named by the wrapper");
      check (see_twig    (a_twig) = 8     and see_twig (a_twig, 3) = 12,                                       "as is a typedef of one");
      check (move_leaf   (the_Leaf) = 9,                                                                       "by a reference to what may be moved");
      check (see_there   (the_Leaf) = 10,                                                                      "in a namespace within it");
      check (see_outside (the_Leaf) = 13,                                                                      "and outside it");
      check (aliases.Tree.see (the_Leaf) = 11,                                                                 "in a static function of a class");
   end an_Alias_of_what_is_not_Shown;


   an_Alias_of_a_Reference_to_what_is_not_Shown :
   declare
      use type aliases.Pointers.Leaf_Pointer;
      the_Leaf : constant aliases.Pointers.Leaf_Pointer := a_leaf (1);
   begin
      --  The local and the cast of the call named the type as the namespace has it, 'within::Node', and the wrapper did not
      --  compile until 2026-12-23.
      --
      check (by_ref   (the_Leaf) = 2   and by_ref (the_Leaf) = 3,                                              "an alias in a namespace of a reference to a type which is not shown, the object itself");
      check (by_cref  (the_Leaf) = 13,                                                                         "of a constant reference");
      check (by_moved (the_Leaf) = 23,                                                                         "of a reference to what may be moved");
      check (by_ref2  (the_Leaf) = 33,                                                                         "of an alias of one");
      check (by_const (aliases.Pointers.Leaf_const_Pointer (the_Leaf)) = 43,                                   "a reference to an alias of a constant one");
      check (the_ref  (the_Leaf) = the_Leaf,                                                                   "and a result which is one");
   end an_Alias_of_a_Reference_to_what_is_not_Shown;


   finish;
end Tester;
