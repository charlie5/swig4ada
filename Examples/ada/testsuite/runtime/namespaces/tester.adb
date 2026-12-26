with
     namespaces.Binding,
     namespaces.Size,
     namespaces.Hair,
     namespaces.Oak,
     namespaces.Elm,
     namespaces.Dial,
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
     namespaces.mpeg_Stream,
     namespaces.ogg_Stream,
     namespaces.mpeg_Header,
     namespaces.flac_Header,
     namespaces.Tag,
     namespaces.Label,
     namespaces.Bay,
     namespaces.outer_size_t,
     namespaces.Xl_point,
     namespaces.Xl_dial,
     namespaces.fr_shade,
     namespaces.fr_style,
     namespaces.Backend_2,
     namespaces.Service,
     namespaces.Local_service,
     namespaces.Tracked,
     namespaces.Tracked_below,
     namespaces.Own_kept,
     namespaces.Left_part,
     namespaces.Right_part,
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

   typedefs_of_one_Name :
   declare
      the_Mpeg     : aliased  mpeg_Track.Item     := mpeg_Track.construct;
      the_Flac     : aliased  flac_Track.Item     := flac_Track.construct;
      mpeg_Frames  : constant mpeg_Stream.Pointer := the_Mpeg'unchecked_Access;
      ogg_Frames   : constant ogg_Stream .Pointer := the_Flac'unchecked_Access;
      the_Bay      : aliased  Bay.Item            := Bay.construct;
      mpeg_Samples : aliased  mpeg_Window         := [3, 4];
      flac_Samples : aliased  flac_Window         := [5, 6, 7];
   begin
      --  Three typedefs are named 'Bitrate'. The one which is declared outside the others, 'media::Bitrate', is
      --  'Bitrate', and each of the others is named after its namespace, as a class is. Neither 'Decoder', 'Filter'
      --  nor 'Window' is declared outside the other of its name, so each is named after its namespace. (Until
      --  2026-12-11 the later of two typedefs of a name was numbered, in the order of the headers: 'Bitrate_2' and
      --  'Bitrate_3'. Found by the maps of fields of TagLib, 'Ogg::FieldListMap' and 'RIFF::Info::FieldListMap'.)
      --
      check (         Bitrate'Size      = short'Size and then plain_rate = 128
             and then mpeg_Bitrate'Size = int'Size   and then mpeg_rate  = 320
             and then flac_Bitrate'Size = long'Size  and then flac_rate  = 1411,
                                                                  "each typedef of one name is named after its namespace, but for the one outside the others");

      --  (Until 2026-12-11 two typedefs of a function, of one name, ended the run: the pointer to each was to be the
      --  one type of the top package.)
      --
      check (         decoded_mpeg (mpeg_decoder, 8) = 4
             and then decoded_flac (flac_decoder, 8) = 16,        "two typedefs of a function, of one name, are each a pointer which is named after its namespace");

      check (         filtered_mpeg (halving_filter,  10) = 5
             and then filtered_flac (doubling_filter, 10) = 20,   "and so are two of a pointer to a function");

      check (         mpeg_width (mpeg_Samples'unchecked_Access) = 7
             and then flac_width (flac_Samples'unchecked_Access) = 18,
                                                                  "and two of an array, each of its own length");

      --  'media::mpeg::Stream' and 'media::ogg::Stream' are typedefs of two classes: each is a package which is
      --  named after its namespace, whose types are those of its class.
      --
      check (         frames_of_stream (mpeg_Frames) = 20
             and then kind_of_stream   (ogg_Frames)  = 5,         "two typedefs of classes, of one name, are each a package which is named after its namespace");

      --  'media::ogg::mpeg::Track' is a typedef of 'media::mpeg::Track'. It is named after its namespace, as that
      --  class is, and so has the name which the class is bound by, 'mpeg_Track': it declares nothing, and the class
      --  is known by it. (Until 2026-12-11 it was the package 'Track_2'. Found by 'Ogg::Vorbis::File' of TagLib, a
      --  typedef of 'Vorbis::File'.)
      --
      check (frames_in (the_Mpeg'unchecked_Access) = 20,          "a typedef of a class which is named after its namespace, as the class is, declares nothing");

      --  'media::Bay' is a typedef of 'depot::Bay', which no other class has the name of: it declares nothing, and the
      --  class is 'Bay' still.
      --
      check (held_in (the_Bay'unchecked_Access) = 6,              "nor does one of a class by its name, in another namespace, and the class keeps the name");

      Bay       .destruct   (the_Bay);
      flac_Track.destruct_0 (the_Flac);
      mpeg_Track.destruct_0 (the_Mpeg);
   end typedefs_of_one_Name;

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

   named_from_the_outermost_Scope :     -- '::geometry::Size', as the headers of some libraries write every name.
   declare
      the_Size   : aliased  outer_size_t.Item := (width => 3, height => 4);
      the_Grown  : aliased  outer_size_t.Item := outer_grown (the_Size, by => 2);
      the_Square : constant Size.Item         := outer_square (5);
   begin
      check (outer_area (the_Size) = 12,                          "a function takes by value a typedef of a structure which is named from the outermost scope");
      check (the_Grown.width = 5 and the_Grown.height = 6,        "and returns one, which is the structure itself");
      check (outer_extent (the_Grown'unchecked_Access) = 11,      "a typedef of that typedef is taken by reference");
      check (outer_turned (Horizontal) = Vertical and outer_turned (Vertical) = Horizontal,
                                                             "a typedef of an enumeration which is named so is the enumeration");
      check (the_Square.width = 5 and the_Square.height = 5,      "a structure which is named so is returned by value");
      check (outer_width (the_Size'unchecked_Access) = 3,         "and a pointer to one is taken");
   end named_from_the_outermost_Scope;

   --  A typedef of a class of a namespace, and the typedefs which name it, are the enumeration which it names. (Until
   --  2026-12-18 each of the latter was a structure which is declared and not defined: an address.)
   --
   Typedefs_of_a_typedef_of_a_Class_of_a_Namespace :
   declare
      use type Hair.colour;

      the_Hair : aliased Hair.Item := (tint => Hair.ginger, length => 30);
   begin
      check (hair_sum (the_Hair'unchecked_Access) = 35,           "a member of a typedef of a typedef of its class, in a namespace, is where C++ has it");
      check (near_of (Hair.ginger) = 15 and far_of (Hair.ginger) = 25,
                                                                  "a typedef of it, within the namespace and outside it, is the number which C++ is passed");
      check (next_tint (Hair.blonde) = Hair.ginger and next_tint (Hair.ginger) = Hair.blonde,
                                                                  "and which it returns");
   end Typedefs_of_a_typedef_of_a_Class_of_a_Namespace;

   --  Two classes which each have typedefs of one name: those of the second are declared in the package of its class.
   --  (Until 2026-12-24 they were passed over: 'Elm.cut_t' and 'Elm.rings_t' were no names of the binding.)
   --
   Typedefs_of_one_Name_in_two_Classes :
   declare
      use type Elm.fibre;

      the_Oak : aliased  Oak.Item     := (cut => Oak.fine,     rings => 40);
      the_Elm : aliased  Elm.Item     := (cut => Elm.straight, rings => 2 ** 40);
      Cut     : constant Elm.cut_t    := Elm.knotty;
      Ringed  : constant Elm.ringed_t := 2 ** 41;
   begin
      check (oak_sum (the_Oak'unchecked_Access) = 43,             "a typedef of the first class is where C++ has its member");
      check (elm_sum (the_Elm'unchecked_Access) = 8 + 2 ** 40,    "and so is one of the second, of the name of the first's");
      check (elm_rings (Cut, Ringed) = 7_000 + 2 ** 41,           "the second's typedefs are of the types which C++ passes and returns");
      check (elm_cut (0) = Elm.knotty and elm_cut (1) = Elm.straight,
                                                                  "and its typedef of its enumeration is that enumeration");
      check (rings_t'Size = 32 and Elm.rings_t'Size = 64 and Elm.ringed_t'Size = 64,
                                                                  "a typedef of a number is declared for each, of the size of its own");
   end Typedefs_of_one_Name_in_two_Classes;


   --  A variable which '__asm__' gives a label is imported by that label, whatever its scope. (Until 2026-12-18 each
   --  was imported by the symbol which C++ makes of its name, which no object has, and this tester did not link.)
   --
   variables_with_a_Label :
   begin
      check (depth = 12 and plain_depth = 13,                     "a variable of a namespace with a label is read, and one with none beside it");
      depth := 120;
      check (depth_as_compiled = 133,                             "and a change which Ada makes to it is seen by C++");
      check (Dial.marks = 21 and Dial.plain_marks = 22,           "a static member with a label, and one with none");
      check (a_dial.level = 5,                                    "an object of a class with a label");
      Dial.marks   := 210;
      a_dial.level := 50;
      check (marks_as_compiled = 210 + 22 + 50,                   "C++ reads each as Ada has left it");
      check (linked_ratio = 4.5 and linked_ratio_as_compiled = 4.5,
                                                                  "a variable of an 'extern ""C""' block with a label");
   end variables_with_a_Label;


   --  A variable which is 'extern "C"' is imported by its name alone, whatever its namespace. (Until 2026-12-19 each was
   --  imported by the symbol which C++ would make of its name, which no object has, and this tester did not link.)
   --
   variables_which_are_extern_C :
   declare
      function Sum (the_Point : in Xl_point.Item) return int is (100 * the_Point.x + the_Point.y);
   begin
      check (xl_count = 1 and Sum (xl_both) = 203,                "a variable of an 'extern ""C""' within a namespace is read");
      check (    Sum (xl_far)  = 910 and Sum (xl_far)  = xl_item (2)
             and Sum (xl_near) = 405 and Sum (xl_near) = xl_item (3),
                                                                  "and so is a constant, which is declared there or is 'inline'");
      check (xl_renamed = 8,                                      "and one which is 'extern ""C""' with no braces, by another name");
      check (xl_inner = 11 and xl_deep = 12,                      "and one of a namespace within the braces, or of one within that");
      check (xl_back = 6 and xl_mangled = 7 and Xl_dial.xl_marks = 13,
                                                                  "what C++ gives a symbol of its own there, or beside it, is read by that");
      xl_count         := 21;
      xl_both.y        := 22;
      xl_back          := 23;
      xl_renamed       := 24;
      xl_mangled       := 25;
      xl_inner         := 26;
      xl_deep          := 27;
      Xl_dial.xl_marks := 28;
      check (    xl_item (0) = 21 and xl_item (1) = 222 and xl_item (4) = 23 and xl_item (5) = 24
             and xl_item (6) = 25 and xl_item (7) = 26  and xl_item (8) = 27 and xl_item (9) = 28,
                                                                  "and C++ reads each as Ada has left it");
   end variables_which_are_extern_C;

   Friends_which_are_declared_again :
   declare
      the_Style : aliased fr_style.Item := fr_of ((value => 21));
   begin
      check (the_Style.level = 42,                                "a friend which its namespace declares again, with a parameter written otherwise");
      check (fr_hidden (the_Style'unchecked_Access) = 43,         "and one which the class alone declares");
   end Friends_which_are_declared_again;

   Classes_whose_Names_another_Type_has :
   declare
      the_Backend : constant Backend_2    .Pointer := Backend_2.new_Item;
      the_Service : aliased  Local_service.Item    := Local_service.construct;
      the_Base    : constant Service      .Pointer := the_Service'Unchecked_Access;
      the_Tracked : constant Tracked_below.Pointer := Tracked_below.new_Item;
   begin
      check (Backend_2.id (the_Backend.all) = 42,                 "a class whose name an enumeration of a namespace within its own has is bound");
      check (the_Base.level = 8,                                  "and so are a class with a virtual function which points to it, and one derived from that");
      the_Service.backend := the_Backend;
      check (Service.backend_id (the_Base) = 42,                  "through whose pointer C++ reads the class");
      check (Tracked.weight (Tracked.Pointer (the_Tracked)) = 4,  "a class which is used by its name ahead of its declaration is bound, and one derived from it");

      Backend_2    .delete (the_Backend);
      Tracked_below.delete (the_Tracked);
   end Classes_whose_Names_another_Type_has;

   --  'own' uses itself, by its name and by its whole name, and 'left' and 'right' use each other. (Until 2026-12-26
   --  the first ended the run, at an assertion of the core.)
   --
   Namespaces_which_use_themselves :
   declare
      the_Kept  : aliased Own_kept  .Item := (kept => 4);
      the_Left  : aliased Left_part .Item := (l    => 9);
      the_Right : aliased Right_part.Item := (r    => 2);
   begin
      check (own_held = 71,                                                              "a function of a namespace which uses itself is bound");
      check (own_more (the_Kept'unchecked_Access) = 5,                                   "and one which takes a class of it, where it uses itself by its whole name");
      check (right_sum (the_Left'unchecked_Access, the_Right'unchecked_Access) = 11,     "a function of a namespace takes a class of one which uses it in turn");
      check (left_sum  (the_Left'unchecked_Access, the_Right'unchecked_Access) = 7,      "and so does one of that namespace");
   end Namespaces_which_use_themselves;

   finish;
end Tester;
