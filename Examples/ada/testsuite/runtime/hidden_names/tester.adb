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
     hidden_names.point_Crowd,
     hidden_names.gauge,
     hidden_names.span,
     hidden_names.Holder,
     hidden_names.Tinted,
     hidden_names.scale,
     hidden_names.depth,
     hidden_names.rate,
     hidden_names.Works,
     hidden_names.token,
     hidden_names.curtain_2,
     hidden_names.hull,
     hidden_names.Reed,
     hidden_names.Loom,
     hidden_names.Piece,
     hidden_names.Spots,
     hidden_names.spot_Deque,
     hidden_names.spot_Map,
     hidden_names.spot_Multi,
     hidden_names.spot_Shared,
     hidden_names.Pointers,

     Counters,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Classes and an enumeration whose name another declaration of their scope hides: a function, a variable or a member
--  of that name. C++ takes the name alone for that declaration, so each is named with its keyword in the wrapper.
--  (Until 2026-12-11 it was named alone, and the wrapper of a module which has one did not compile. Found by 'struct
--  Data Data;' of the 'PdfContent' of PoDoFo 1.1.3.) The checks of the suite ask the compiler of each class by that name.
--
--  Both declarations are bound (since 2026-12-18; until then the core gave the later of the two no symbol, and it was
--  left out): the type is a package of its own, or a type of the package of the module, and what hides it is declared
--  in the binding package. Where a program uses both packages, as this one does, neither of the two is visible by its
--  name alone, and each is named from its package.
--
is
   use hidden_names,
       hidden_names.Binding,
       interfaces.C,
       Checks;

   use type hidden_names.colour,
            hidden_names.gauge.Pointer,
            hidden_names.Pointers.handle_Pointer;

begin
   a_Structure_and_a_Function :
   declare
      the_Status : aliased hidden_names.status.Item := made_status (5);
      the_Path   :         Strings.chars_ptr        := Strings.new_String ("a path");
   begin
      --  'struct status' and the function 'status', as C has 'struct stat' and 'stat'.
      --
      check (the_Status.mode = 5 and the_Status.links = 1,          "a structure whose name a function hides is returned by value");
      check (mode_of (the_Status'unchecked_Access) = 5,             "and is given by a reference");

      relink (the_Status'unchecked_Access, 3);
      check (the_Status.links = 3,                                  "and by a pointer, through which C++ changes it");

      check (         Binding.status (the_Path, the_Status'unchecked_Access) = 0
             and then the_Status.mode = 7,                          "the function which hides it is bound, and fills the structure");
      Strings.free (the_Path);
   end a_Structure_and_a_Function;

   a_Class_with_virtual_Functions :
   declare
      the_Shape  : aliased hidden_names.shape.Item := hidden_names.shape.construct (3);
      the_Square : aliased square.Item             := square.construct;
   begin
      check (         hidden_names.shape.area (the_Shape'Access) = 3
             and then area_of (the_Shape'unchecked_Access) = 3
             and then hidden_names.shape.kinds = 3,                 "a class whose name a function hides is constructed, and its functions are called");
      check (         square.area (the_Square'Access) = 16
             and then area_of (the_Square'unchecked_Access) = 16
             and then the_Square.sides = 4,                         "and a class which is derived from it overrides its virtual function, for Ada and for C++");
      check (         Binding.shape (the_Shape 'unchecked_Access) = 3
             and then Binding.shape (the_Square'unchecked_Access) = 16,
                                                                    "the function which hides the class is bound, and calls the virtual function of what it is given");

      hidden_names.shape.destruct_0 (the_Shape);
      square.destruct_0 (the_Square);
   end a_Class_with_virtual_Functions;

   an_abstract_Class :
   declare
      the_Counter : aliased Counters.Item := (hidden_names.reader.construct (10) with null record);
   begin
      check (drained (the_Counter'unchecked_Access, 3) = 11 + 12 + 13,
                                                                    "an abstract class whose name a function hides is the parent of a type of Ada, which C++ dispatches to");
      check (the_Counter.place = 13,                                "and its constructor was given its argument");
      check (Binding.reader (the_Counter'unchecked_Access) = 14,    "and the function which hides it dispatches to Ada too");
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
      the_Clock : constant hidden_names.clock.Item := (ticks => 100);
   begin
      check (later (the_Clock, 5).ticks = 105,                      "a structure of a namespace, whose name a function of the namespace hides, is taken and returned by value");
      check (Binding.clock = 42,                                    "and that function is bound");
   end in_a_Namespace;

   an_Enumeration :
   begin
      --  'rank_of' names the enumeration with no keyword, ahead of the variable 'colour'.
      --
      check (rank_of (green) = 1 and following (blue) = red,        "an enumeration whose name a variable hides is taken and returned");

      --  The enumeration is a type of the package of the module, where the variable is declared too: it is prefixed.
      --
      check (the_colour = 4,                                        "the variable which hides it is bound, by a name of its own");
      the_colour := 6;
      check (colour_now = 6,                                        "and C++ reads what Ada writes to it");
   end an_Enumeration;

   an_Instance_of_a_Template :
   declare
      the_Points : aliased Points.Item := Points.construct;
      One        : aliased hidden_names.point.Item := (x => 1, y => 2);
      Two        : aliased hidden_names.point.Item := (x => 3, y => 4);
   begin
      Points.add (the_Points, One'unchecked_Access);
      Points.add (the_Points, Two'unchecked_Access);

      check (         Points.size (the_Points) = 2
             and then Points.get  (the_Points, 1).y = 4
             and then total (the_Points'unchecked_Access) = 10,     "a vector of a structure whose name a function hides is filled by Ada and read by C++");
      check (Binding.point (Two'unchecked_Access) = 7,              "and that function is bound, and takes the structure by a reference");

      Points.destruct (the_Points);
   end an_Instance_of_a_Template;

   a_Function_ahead_of_its_Structure :
   declare
      the_Gauge : aliased hidden_names.gauge.Item := (level => 8);
   begin
      --  Ada too has the two of one name, the function and the package of the structure.
      --
      check (raised (6) /= null and then Binding.gauge (raised (6)) = 6,
                                                                    "a function which is declared ahead of the structure of its name is bound, and takes a pointer to it");
      check (         raised (6).level = 6
             and then Binding.gauge (the_Gauge'unchecked_Access) = 8,
                                                                    "and the structure is bound with its members, so that Ada reads one of C++ and makes one of its own");
   end a_Function_ahead_of_its_Structure;

   a_Structure_which_a_Keyword_alone_declares :
   begin
      check (opened (9) /= null and then Binding.handle (opened (9)) = 9,
                                                                    "a function of the name of a structure which a keyword alone declares takes a pointer to it");
   end a_Structure_which_a_Keyword_alone_declares;

   two_Functions_of_one_Name :
   declare
      the_Span : aliased hidden_names.span.Item := (from => 3, to => 10);
   begin
      check (         Binding.span (4)     = 5
             and then Binding.span (3, 10) = 7,                     "two functions of one name which hide a structure are both bound, as two which are overloaded");
      check (width_of (the_Span'unchecked_Access) = 7,              "and the structure is");
   end two_Functions_of_one_Name;

   a_public_Member_of_the_Name_of_its_Structure :
   declare
      the_Holder : aliased Holder.Item := Holder.construct;
   begin
      --  'struct Part Part;', a public member of 'Holder', between two others. The wrapper holds the place of each
      --  against the compiler.
      --
      fill (the_Holder'unchecked_Access);
      check (the_Holder.Part.a = 10 and the_Holder.Part.b = 20 and the_Holder.after = 30,
                                                                    "a public member of the name of a structure of its class is a component of the record, at its place");
      the_Holder.Part.b := 5;
      check (sum_of (the_Holder'unchecked_Access) = 45,             "which C++ reads as Ada writes it");

      check (         Holder.Mark   (the_Holder, 4)   = 34
             and then Holder.marked (the_Holder, 5).m = 7,          "and a member function of the name of another structure is bound, as that structure is");
   end a_public_Member_of_the_Name_of_its_Structure;

   a_Member_of_the_Name_of_the_Tag_of_its_Type :
   declare
      use type hidden_names.Tinted.shade;

      the_Tinted : aliased Tinted.Item;
   begin
      --  'enum shade { dark, light } shade;' and 'struct inner { ... } inner;', members of 'Tinted'.
      --
      tint (the_Tinted'unchecked_Access);
      check (         the_Tinted.shade   = Tinted.light
             and then the_Tinted.letter  = 't'
             and then the_Tinted.inner.a = 4 and then the_Tinted.inner.b = 3
             and then the_Tinted.last    = 6,                       "a member which has the name of the enumeration or the structure that is declared with it is a component, at its place");
      the_Tinted.inner.b := 7;
      check (tint_of (the_Tinted'unchecked_Access) = 1000 + 400 + 70 + 6,
                                                                    "which C++ reads as Ada writes it");
   end a_Member_of_the_Name_of_the_Tag_of_its_Type;

   Templates_of_Functions_which_hide_a_Type :
   declare
      use type hidden_names.grade;

      the_Scale : aliased hidden_names.scale.Item := scale_made (4);
      the_Depth : aliased hidden_names.depth.Item := (fathoms => 10);
      the_Rate  : aliased hidden_names.rate.Item  := (per_cent => 2.5);
      the_Works : aliased Works.Item              := Works.construct;
   begin
      --  'struct scale' and two templates 'scale': the structure is named with its keyword in the wrapper, and each
      --  instance of either template is a function of the name which the interface file gives it.
      --
      check (         the_Scale.factor = 4
             and then factor_of (the_Scale'unchecked_Access) = 4,   "a structure whose name a template of a function hides is returned by value and given by a reference");
      check (         scale_int (21)           = 42
             and then scale_double (1.5)       = 3.0
             and then scale_int_double (4, 2.5) = 10,               "and the instances of that template, and of one which is overloaded with it, are bound");

      check (         deepen (the_Depth'unchecked_Access, 5) = 15
             and then the_Depth.fathoms                      = 15
             and then depth_long (41)                        = 42,  "so it is where the template is declared ahead of the structure");

      check (         upgraded (hidden_names.low) = hidden_names.high
             and then grade_int (14)              = 42,             "with an enumeration and a template of its name");

      check (         per_cent_of (the_Rate'unchecked_Access) = 2.5
             and then rate_int (40)                           = 44, "with a structure and a template of a namespace");

      check (         Works.made (the_Works, 6).size  = 7
             and then Works.Piece_int (the_Works, 41) = 42,         "and with a structure and a member template of a class");
   end Templates_of_Functions_which_hide_a_Type;

   --  An enumerator hides a structure of its name and its scope as a function does: both are bound, the structure as a
   --  package of its own and the enumerator as a literal of its enumeration, and whichever of the two is declared
   --  later is told apart from the other in Ada ('the_token', and 'curtain_2'). (Until 2026-12-18 the core gave the
   --  later of the two no symbol, with warning 302: the enumeration lacked the literal, so that a value which C++
   --  returned could be none of its type, or the structure was one which is declared and not defined.)
   --
   Enumerators_which_hide_a_Type :
   declare
      use type hidden_names.lexeme,
               hidden_names.stage,
               hidden_names.ember,
               hidden_names.parts,
               hidden_names.Loom.Frame;

      the_Token   : aliased hidden_names.token    .Item := hidden_names.token.construct;
      the_Curtain : aliased hidden_names.curtain_2.Item := (folds  => 0);
      the_Hull    : aliased hidden_names.hull     .Item := (planks => 0);
      the_Reed    : aliased hidden_names.Reed     .Item := (dents  => 0);
      the_Loom    : aliased hidden_names.Loom     .Item := hidden_names.Loom.construct;
   begin
      check (         lexeme_of (the_Token'unchecked_Access) = hidden_names.the_token
             and then as_number (hidden_names.the_token)     = 0
             and then as_number (hidden_names.gap)           = 1,   "an enumerator which a structure of its name is declared ahead of is a literal of its enumeration, told apart from the package of the structure");

      the_Token.length := 0;
      check (         lexeme_of (the_Token'unchecked_Access)   = hidden_names.gap
             and then token_of (hidden_names.the_token).length = 1
             and then token_of (hidden_names.gap).length       = 0, "and the structure is given by a reference and returned by value, named with its keyword in the wrapper");

      check (         stage_of (the_Curtain'unchecked_Access)            = hidden_names.curtain
             and then hidden_names.stage'Enum_Rep (hidden_names.curtain) = 4,
                                                                    "where the enumeration is declared ahead of the structure, the package of the structure is the one which is told apart");
      the_Curtain.folds := 2;
      check (stage_of (the_Curtain'unchecked_Access) = hidden_names.wings,
                                                                    "and it is a structure of its members, which C++ reads");

      check (         cooled (hidden_names.the_ember) = hidden_names.ash
             and then cooled (hidden_names.ash)       = hidden_names.the_ember,
                                                                    "an enumerator of the name of its own enumeration is a literal of it");

      check (         fitted (the_Hull'unchecked_Access)                  = hidden_names.the_hull
             and then hidden_names.parts'Enum_Rep (hidden_names.the_hull) = 2,
                                                                    "so it is with a structure and an enumerator of a namespace");

      check (         hidden_names.Loom.frame_of (the_Loom, the_Reed'unchecked_Access) = hidden_names.Loom.Reed
             and then the_Loom.warps                                                   = 2,
                                                                    "and with a structure and an enumerator of a class");
   end Enumerators_which_hide_a_Type;


   An_Argument_which_takes_its_Keyword :
   declare
      the_Point : aliased  hidden_names.point.Item       := hidden_names.point.construct;
      the_Crowd : aliased  hidden_names.point_Crowd.Item := hidden_names.point_Crowd.construct;
   begin
      the_Point.x     := 4;
      the_Point.y     := 5;
      the_Crowd.one   := the_Point;
      the_Crowd.other := the_Point'unchecked_Access;
      check (hidden_names.Binding.crowd_sum (the_Crowd'unchecked_Access) = 45,
                                                                    "an instance whose argument is a structure which a function hides");
      check (hidden_names.point_Crowd.first (the_Crowd).x = 4,      "and a function of it, which returns one");
   end An_Argument_which_takes_its_Keyword;


   Instances_of_a_Structure_declared_alone :     -- Whose name a function hides: their wrappers did not compile (until 2026-12-24).
   declare
      use hidden_names,
          hidden_names.Binding,
          hidden_names.Pointers;

      use type interfaces.C.int,
               interfaces.C.size_t,
               spot_Pointer;

      One   : aliased spot_Pointer     := spot_at (1);
      Two   : aliased spot_Pointer     := spot_at (2);
      Three : aliased spot_Pointer     := spot_at (3);
      Key   : aliased interfaces.C.int := 2;

      the_Spots  : aliased Spots.Item      := Spots.construct (2);     -- By the constructor of a size, whose code named the structure alone.
      the_Deque  : aliased spot_Deque.Item := spot_Deque.construct (1);
      the_Map    : aliased spot_Map.Item   := spot_Map.construct;
      the_Multi  : aliased spot_Multi.Item := spot_Multi.construct;
      the_Shared : aliased spot_Shared.Item;
   begin
      Spots.set (the_Spots, 0, One'unchecked_Access);
      Spots.set (the_Spots, 1, Two'unchecked_Access);
      check (         Spots.size (the_Spots) = 2
             and then spots_sum (the_Spots'unchecked_Access) = 3,  "a vector of a structure which is declared alone, and whose name a function hides, is made of a size");

      spot_Deque.set       (the_Deque, 0, Two'unchecked_Access);
      spot_Deque.push_back (the_Deque, Three'unchecked_Access);
      check (spot_deque_sum (the_Deque'unchecked_Access) = 5,      "and so is a deque");

      spot_Map.set (the_Map, Key'unchecked_Access, Three'unchecked_Access);
      check (         spot_map_x (the_Map'unchecked_Access, 2) = 3
             and then spot_Map.get (the_Map, Key'unchecked_Access).all = Three,
                                                                    "a map, whose function of the library seeks the key");

      spot_Multi.add (the_Multi, Key'unchecked_Access, One'unchecked_Access);
      spot_Multi.add (the_Multi, Key'unchecked_Access, Two'unchecked_Access);
      check (spot_multi_sum (the_Multi'unchecked_Access) = 6,       "a multimap, whose function of the library adds to it");

      spot_Shared.borrowed (Three, the_Shared'unchecked_Access);
      check (         spot_shared_x (the_Shared'unchecked_Access) = 3
             and then spot_Shared.get (the_Shared) = Three,         "a shared pointer, whose function of the library lends an object");

      spot_Shared.destruct (the_Shared);
      spot_Multi .destruct (the_Multi);
      spot_Map   .destruct (the_Map);
      spot_Deque .destruct (the_Deque);
      Spots      .destruct (the_Spots);
   end Instances_of_a_Structure_declared_alone;

   finish;
end Tester;
