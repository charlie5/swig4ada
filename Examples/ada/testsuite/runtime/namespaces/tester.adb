with
     namespaces.Binding,
     namespaces.Size,
     namespaces.Counter,
     namespaces.Figure,
     namespaces.Box,
     namespaces.Box.Guards,
     namespaces.shown_Part,
     namespaces.Track,
     namespaces.mpeg_Track,
     namespaces.ogg_Track,
     namespaces.flac_Track,
     namespaces.ogg_flac_Track,
     namespaces.mpeg_Header,
     namespaces.flac_Header,
     namespaces.Tag,
     namespaces.Label,
     namespaces.Bay,
     namespaces.Pointers,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Declarations in namespaces, one of them nested: a constant, an enumeration, a structure,
--  functions, and classes with and without virtual functions.
--
is
   use namespaces,
       namespaces.Binding,
       interfaces.C,
       Checks;

begin
   check (Dimensions = 2,                        "a constant of a namespace has its value");
   check (Axis'Pos (Vertical) = 1,               "an enumeration of a namespace");

   declare
      the_Size : constant Size.Item := (width => 3, height => 4);
   begin
      check (area (the_Size) = 12,               "a function of a namespace takes a structure of it");
   end;

   check (twice (21) = 42,                       "a function of a nested namespace");

   a_class_which_is_not_virtual :
   declare
      the_Counter : aliased Counter.Item;
   begin
      Counter.add (the_Counter, 5);
      Counter.add (the_Counter, 6);
      check (Counter.get (the_Counter) = 11,     "a class of a namespace is constructed and used");

      Counter.destruct (the_Counter);            -- Its destructor is reached through the wrapper.
   end a_class_which_is_not_virtual;

   check (figures_alive = 0,                     "there are no figures at the start");

   a_virtual_class :
   declare
      the_Box   : aliased Box.Item := Box.construct (3);
      the_Guard : Box.Guards.Guard (the_Box'Access) with Unreferenced;
   begin
      check (figures_alive = 1,                           "a class of a nested namespace is constructed");
      check (Box.volume (the_Box'Access) = 27,            "its member function is called");
      check (Box.corners (the_Box'Access) = 8,            "its virtual function is called");
      check (corners_of (the_Box'unchecked_Access) = 8,   "C++ dispatches to it through a pointer to its base class");
   end a_virtual_class;

   check (figures_alive = 0,                     "the guard has called the virtual destructor, by its C++ symbol");

   two_types_of_one_Name :
   declare
      use interfaces.C.Strings;
      use type shown_Part.Pointer;

      First   : aliased shown_Part.Item          := (n => 3, w => 0.5);
      Second  : aliased shown_Part.Item          := (n => 9, w => 1.5);
      Parts   : aliased shown_Part.Pointer_Array := [First'unchecked_Access, Second'unchecked_Access];
      Numbers : aliased Label_2_array        := [4, 5, 6];
      Labels  : aliased Label.Item_Array     := [new_String ("one"), new_String ("two"), null_Ptr];
      the_Tag : aliased Tag.Item;
   begin
      --  'hidden::Part' is declared and never shown, and 'shown::Part' is defined: each is named after its namespace,
      --  and the second is 'shown_Part' (which was 'Part_2' until 2026-12-06, the second of the name). 'Tag::Label'
      --  is an 'int', where '::Label' is a string: the second is 'Label_2'. (Until 2026-11-28 the array and the pointers
      --  of the second of two such types were sought by the name which they share with those of the first, and were
      --  given no Ada type: 'second_of', 'next_part' and 'number_at' were each left out, with a warning of a type which
      --  is not known. And the spec of 'Tag' did not compile, as nothing asked for the package of '::Label', which its
      --  member is of.)
      --
      check (is_given (null) = 0,                            "a pointer to a class which is declared and never shown");
      check (second_of (Parts (0)'unchecked_Access) = 9,     "a pointer to a pointer of a class which has the name of that one");

      next_part (Parts (0)'unchecked_Access, Second'unchecked_Access);
      check (Parts (0) = Second'unchecked_Access,            "which a function sets");

      --  The function which frees an object of the second takes a pointer of that class. (Until 2026-12-05 the pointer
      --  of a class was sought by its name where its 'delete' was made, which is that of the first of two classes of
      --  one name: 'shown_Part.delete' took a pointer to 'hidden::Part', which no program has.)
      --
      declare
         the_Part : constant shown_Part.Pointer := new_part (12);
      begin
         check (the_Part.n = 12,                             "an object of the second of two classes of one name, which C++ allocates");
         shown_Part.delete (the_Part);     -- Which the sanitizer checks.
      end;

      check (number_at (Numbers (0)'unchecked_Access, 2) = 6,     "a pointer to a typedef of a class which has the name of one outside it");
      check (label_count (Labels (0)'unchecked_Access) = 2,       "and a pointer to that one, which is a string");

      fill_tag (the_Tag'unchecked_Access);
      check (the_Tag.number = 7,                             "a member of the typedef of the class");
      check (String'(Value (the_Tag.text)) = "seven",        "and one of the typedef outside it, of the package of that typedef");

      Free (Labels (0));
      Free (Labels (1));
   end two_types_of_one_Name;

   classes_of_one_Name :
   declare
      the_Track  : aliased  Track     .Item       := Track     .construct;
      the_Mpeg   : aliased  mpeg_Track.Item       := mpeg_Track.construct;
      the_Ogg    : aliased  ogg_Track .Item       := ogg_Track .construct;
      the_Flac   : aliased  flac_Track.Item       := flac_Track.construct;
      the_Nested : constant ogg_flac_Track.Pointer := new_ogg_flac;
      the_Layers : constant mpeg_Header.Item      := (layer  => 3);
      the_Blocks : constant flac_Header.Item      := (blocks => 4);
   begin
      --  Five classes are named 'Track', each in a namespace of its own. The one which is declared outside the others,
      --  'media::Track', is 'Track', and each of the others is named after its namespace: 'mpeg_Track', 'ogg_Track'
      --  and 'flac_Track', and 'ogg_flac_Track' for the one of 'media::ogg::flac', as 'flac_Track' is that of
      --  'media::flac'. Neither 'Header' is declared outside the other, so each is named after its namespace. (Until
      --  2026-12-06 the core's error ended the run on the second class of a name, and the packages were numbered in
      --  the order of their declaration: 'Track_2' to 'Track_5'. Found by the files, the tags and the properties of
      --  TagLib, which has a class of each for every format.)
      --
      check (         kind_of (the_Track'unchecked_Access) = 1
             and then kind_of (the_Mpeg 'unchecked_Access) = 2
             and then kind_of (the_Ogg  'unchecked_Access) = 3
             and then kind_of (the_Flac 'unchecked_Access) = 5,   "each class of one name is a package which is named after its namespace, and C++ dispatches to its function");

      check (kind_of (Track.Pointer (the_Nested)) = 4,            "one of a namespace within another is named after the two, where the inner one alone names another class");

      check (frames_of (the_Mpeg'unchecked_Access) = 30,          "a class which is declared ahead of its definition is the one package, which a function takes");
      check (mpeg_Track.frames (the_Mpeg'Access) = 20,            "and its own function is called");

      check (the_Layers.layer = 3 and the_Blocks.blocks = 4,      "two structures of one name, neither of which is declared outside the other, are each named after their namespace");

      ogg_flac_Track.delete (the_Nested);
      flac_Track.destruct_0 (the_Flac);
      ogg_Track .destruct_0 (the_Ogg);
      mpeg_Track.destruct_0 (the_Mpeg);
      Track     .destruct_0 (the_Track);
   end classes_of_one_Name;

   a_member_named_as_its_Namespace :
   declare
      the_Bay : aliased Bay.Item := Bay.construct;
   begin
      --  'Bay' is declared in the namespace 'depot', and has a function 'depot'. (Until 2026-12-06 the wrapper called
      --  each function of the class as '->depot::Bay::twice ()', where C++ takes 'depot' for the function, and did
      --  not compile. Found by the handles of qpdf.)
      --
      check (Bay.depot (the_Bay) = 6 and Bay.twice (the_Bay) = 12,
                                                             "a class which has a member of the name of its namespace has each of its functions called");
      Bay.destruct (the_Bay);
   end a_member_named_as_its_Namespace;

   finish;
end Tester;
