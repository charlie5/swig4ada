with
     named_constants.Binding,
     named_constants.Second,
     named_constants.User,
     named_constants.Hides,
     named_constants.Counts,
     named_constants.Shape,
     named_constants.Reader,
     named_constants.Later,
     named_constants.Keeps,
     named_constants.Keeps_too,
     named_constants.Box_3,
     named_constants.Box_4,
     named_constants.Pointers,

     interfaces.C,

     Checks;


procedure Tester
--
--  Constants, lengths, widths and casts which name what several scopes declare by one name: each has the value of the
--  declaration which C++ takes the name for, and not that of the first which has it.
--
is
   use named_constants,
       named_constants.Binding,
       interfaces.C,
       Checks;

begin
   names_of_Members :
   begin
      check (by_base = seen (0)     and by_base = 20,            "a member which a class has from its base class is that of the base");
      check (by_typedef = seen (1)  and by_alias = seen (2),     "and so is one of a class which is named by a typedef, or by an alias");
      check (by_itself = seen (3)   and by_itself = 10,          "one of the class which declares it is its own");
      check (by_namespace = seen (4) and by_namespace = 30,      "and so is one of a class of a namespace, which has the name of another");
      check (by_ns_alias = seen (5) and by_ns_alias = 33,        "an alias of a namespace is that namespace");
      check (by_sum = seen (6)      and by_sum = 50,             "each name of an expression is sought for itself");
      check (by_literal = seen (7)  and by_literal = 21,         "a literal of an enumeration with no name is sought likewise");
      check (by_scoped = seen (8)   and by_scoped = 22,          "and one of an enumeration with a scope");
      check (by_enum = seen (9)     and by_enum = 24,            "and one which is named through an enumeration that is no scope");
      check (by_extern_c = seen (10) and by_extern_c = 20,       "and one which is named within the braces of an 'extern ""C""'");
   end names_of_Members;

   names_within_a_Scope :
   begin
      check (    User.mine = seen (11)  and User.mine = 20
             and User.its  = seen (12)  and User.its  = 21,      "a class names what it has from its base class with no scope");
      check (User.far = seen (13)       and User.far  = 10,      "and what another has with one");
      check (    Hides.up  = seen (14)  and Hides.up  = 20
             and Hides.own = seen (15)  and Hides.own = 40,      "a member hides that of its name of a base class, which is still named with its scope");
      check (    Counts.more'Enum_Rep = seen (16) and Counts.more'Enum_Rep = 21
             and Counts.less'Enum_Rep = seen (17) and Counts.less'Enum_Rep = 11,
                                                                 "the value of a literal is worked out likewise");
      check (inner_top = seen (18)      and inner_top = 33,      "a namespace names its own");
      check (outer_top = seen (19)      and outer_top = 3,       "and with '::' that which is outside it");
      check (by_using = seen (22)       and by_using = 30,       "a using declaration brings the class which it names");
      check (by_directive = seen (23)   and by_directive = 33,   "and so does a using directive");
   end names_within_a_Scope;

   names_of_Types :
   begin
      check (inner_cut = seen (20)      and inner_cut = 4_464,   "a cast within a namespace is to the type of that namespace");
      check (outer_cut = seen (21)      and outer_cut = 70_000,  "and one outside it is to that which is outside it");
      check (    Second.cut   = seen (24) and Second.cut   = -56
             and Second.bytes = seen (25) and Second.bytes = 1,  "a cast to a type of a class, and its size, are of the type of that class");
   end names_of_Types;

   names_of_Instances :
   begin
      check (the_box_3 = seen (26)      and the_box_3 = 3,       "a member of an instance of a template is that of the instance");
      check (the_box_4 = seen (27)      and the_box_4 = 4,       "of each");
      check (box_4_more = seen (28)     and box_4_more = 5,      "and so is a literal, whose instance is written otherwise");
      check (box_5 = seen (29)          and box_5 = 5,           "and one of an instance which no directive names");
      check (Box_3.held = 3             and Box_4.held = 4,      "those which a directive names have their own");
   end names_of_Instances;

   names_of_a_Macro :
   begin
      check (NAMED_WIDE = seen (30)     and NAMED_WIDE = 20,     "a macro which names a member through a class that has it from its base");
      check (    NAMED_LIT'Enum_Rep = seen (31)
             and NAMED_LIT'Enum_Rep = 21,                        "and one which names a literal so");
      check (NAMED_SUM = seen (32)      and NAMED_SUM = 31,      "and one of both");
      check (NAMED_ONLY = seen (33)     and NAMED_ONLY = 155,    "one which is to be used within a class has the names of the one class which has them");
   end names_of_a_Macro;

   constants_of_an_Enumeration :
   begin
      check (    Keeps    .slow = quick
             and Keeps_too.slow = idle,                          "a constant of an enumeration may have the name of one of its literals");
      check (    mode_number (mode_kept) = 1 and mode_kept = quick
             and mode_number (mode_on)   = 2 and mode_on   = idle,
                                                                 "and is not that literal where another constant names it");
      check (mode_number (mode_slow) = 0 and mode_slow = slow,   "as the name alone is");
   end constants_of_an_Enumeration;

   lengths_and_Widths :
   declare
      the_Shape : aliased Shape.Item;
      as_Shape  : constant Shape.Pointer := the_Shape'unchecked_Access;
   begin
      the_Shape.narrow := 21;
      the_Shape.sized  := 99;
      the_Shape.rest   := 1_000_000;
      the_Shape.last   := 77;

      check (the_Shape.row'Length = 20 and length_of (as_Shape) = 20,
                                                                 "the length of a member is that which its class has from its base class");
      check (narrow_of (as_Shape) = 21,                          "and so is the width of a bit-field");
      check (sized_of  (as_Shape) = 99,                          "and one which is the size of a type which the class has from it");
      check (rest_of   (as_Shape) = 1_000_000,                   "so that the field which follows it is in its place");
      check (last_of   (as_Shape) = 77,                          "and so is the member which follows them");
   end lengths_and_Widths;

   default_Arguments :
   declare
      the_Reader : constant Reader.Item := Reader.construct;
      the_Later  : constant Later .Item := Later .construct;
   begin
      check (twice_of = 40,                                      "a default argument which names a member is that of C++");
      check (    Reader.given (the_Reader) = 9
             and Later .given (the_Later)  = 5,                  "and so is one which names a member that is declared after it");
      check (Reader.later = 9 and Later.later = 5,               "which has its own value");
   end default_Arguments;


   Constants_of_two_Namespaces :
   begin
      check (near_one_LIMIT_OF = 1 and far_one_LIMIT_OF = 2,   "two constants of one name are told apart by their namespaces");
      check (SAME_IN_BOTH = 7,                                 "and two which have one value are one");
   end Constants_of_two_Namespaces;



   --  A literal whose value is that of another is a constant of its enumeration: no literal, which overloads what has its name.
   --  (Until 2026-12-20 the second of two such had the name of the first, and the spec did not compile.)
   --
   Literals_of_one_Name_which_are_Constants :
   begin
      check (LARGEST_ENUMERATOR     = wide  and Marks'Enum_Rep (LARGEST_ENUMERATOR) = seen (34),
                                                                 "a literal which has the value of another of its enumeration");
      check (the_LARGEST_ENUMERATOR = sharp and Tones'Enum_Rep (the_LARGEST_ENUMERATOR) = seen (35),
                                                                 "one of its name of another enumeration");
      check (Tints'Enum_Rep (the_LARGEST_ENUMERATOR_2) = seen (36) and seen (36) = 5,
                                                                 "and one of that name with a value of its own");
   end Literals_of_one_Name_which_are_Constants;

   finish;
end Tester;
