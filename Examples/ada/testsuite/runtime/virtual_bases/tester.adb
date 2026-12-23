with
     virtual_bases.Binding,
     virtual_bases.W,
     virtual_bases.X,
     virtual_bases.Y,
     virtual_bases.Z,
     virtual_bases.U,
     virtual_bases.M,
     virtual_bases.Square,
     virtual_bases.Label,
     virtual_bases.Shape,
     virtual_bases.Cable,
     virtual_bases.Seek,
     virtual_bases.Seek_aliased,
     virtual_bases.Seek_device,
     virtual_bases.Seek_reader,
     virtual_bases.Port,
     virtual_bases.Reel,
     virtual_bases.Drum,
     virtual_bases.Tile,
     virtual_bases.Window,
     virtual_bases.Frame,
     virtual_bases.Badge,
     virtual_bases.Stamp,
     virtual_bases.Inked,
     virtual_bases.Spool,
     virtual_bases.Sign,
     virtual_bases.Board,
     virtual_bases.Titled,
     virtual_bases.Book,
     virtual_bases.Sheet,
     virtual_bases.Wire,
     virtual_bases.Fence,
     virtual_bases.Plug,
     virtual_bases.Named,

     interfaces.C,

     Checks;


procedure Tester
--
--  Classes with no virtual function which inherit a base class virtually. C++ lays each virtual base out after all
--  of the rest of the object, once, so the Ada record has it last, and has the place of the pointer to the table
--  through which C++ finds it. Each object is declared in Ada, and C++ constructs it.
--
is
   use virtual_bases,
       virtual_bases.Binding,
       interfaces.C,
       Checks;

begin
   a_virtual_Base :
   declare
      the_W : aliased W.Item;
   begin
      check (W.Item'Size / 8 = size_of_w,                    "the record of a class with a virtual base has the size of its class");
      check (the_W.w = 20,                                   "its own member is where C++ has it, after the pointer to the table");
      check (the_W.V.v = 10,                                 "and the virtual base, which is in its tail");

      the_W.w   := 21;
      the_W.V.v := 11;
      check (w_of (the_W'unchecked_Access) = 21,             "C++ reads the member which Ada writes");
      check (v_of (the_W'unchecked_Access) = 11,             "and the virtual base, which it finds through the table");
      check (W.as_V (the_W).v = 11,                          "which is reached through 'as_V' too");
   end a_virtual_Base;

   a_Diamond :
   declare
      the_Y : aliased Y.Item;
   begin
      check (Y.Item'Size / 8 = size_of_y,                    "a diamond, whose two bases share their virtual base");
      check (the_Y.y = 40,                                   "its own member is after the two bases");
      check (the_Y.V.v = 10,                                 "and the virtual base is last, once");

      set_v (W.as_V (Y.as_W (the_Y).all), 77);
      check (v_through_x (the_Y'unchecked_Access) = 77,      "the virtual base which is set through one base is that of the other");
      check (v_through_w (the_Y'unchecked_Access) = 77,      "and of the first");
      check (the_Y.V.v = 77,                                 "and the one which the record has");
      check (X.as_V (Y.as_X (the_Y).all).v = 77,             "and the one which the other base reaches");
   end a_Diamond;

   a_Base_with_a_virtual_Base :
   declare
      the_Z : aliased Z.Item;
   begin
      check (Z.Item'Size / 8 = size_of_z,                    "a class derived from one with a virtual base, which has the base's own part first");
      check (the_Z.z = 5,                                    "its own member is in what is left of that part");
      check (z_of (the_Z'unchecked_Access) = 5,              "as C++ has it");
      check (the_Z.V.v = 10,                                 "and the virtual base after it");
      check (W.as_V (Z.as_W (the_Z).all).v = 10,             "which the base reaches");
   end a_Base_with_a_virtual_Base;

   a_virtual_Base_with_a_virtual_Base :
   declare
      the_U : aliased U.Item;
   begin
      check (U.Item'Size / 8 = size_of_u,                    "a class whose virtual base has a virtual base");
      check (the_U.u = 6,                                    "its own member");
      check (w_of_u (the_U'unchecked_Access) = 20,           "its virtual base, which comes first of the two");
      check (U.as_W (the_U).w = 20,                          "which is reached through 'as_W'");
      check (v_of_u (the_U'unchecked_Access) = 10,           "and the virtual base of that one, which comes last");
      check (the_U.V.v = 10,                                 "and which the record has");
   end a_virtual_Base_with_a_virtual_Base;

   a_nearly_empty_virtual_Base :
   declare
      the_M : aliased M.Item;
   begin
      check (M.Item'Size / 8 = size_of_m,                    "a class whose virtual base has nothing but its pointer, which the two share");
      check (the_M.m = 7,                                    "its own member is after that pointer");
      check (m_of (the_M'unchecked_Access) = 7,              "as C++ has it");
      check (the_M.V.v = 10,                                 "and the virtual base of its virtual base is last");
      check (v_of_m (the_M'unchecked_Access) = 10,           "where C++ finds it");
   end a_nearly_empty_virtual_Base;

   a_virtual_Base_of_a_tagged_Type :
   declare
      the_Square : aliased Square.Item;
   begin
      check (the_Square.side = 4,                            "a class with virtual functions and a virtual base, whose tagged type has no parent: its own member is after its tag");
      check (sides_of (the_Square'unchecked_Access) = 4,     "C++ finds the virtual base through the table of an object which Ada declared");
      check (area_of (the_Square'unchecked_Access) = 16,     "a virtual function of the class, which overrides that of the virtual base");
      check (corners_of (the_Square'unchecked_Access) = 4,   "and one of its own");
      check (Square.area (the_Square'unchecked_Access) = 16,      "which Ada calls through the table");
      check (Square.corners (the_Square'unchecked_Access) = 4,    "and the other");
      check (area_of_shape (Square.as_Shape (the_Square'unchecked_Access)) = 16,   "and C++ through the virtual base, which 'as_Shape' reaches");
      check (Shape.area (Square.as_Shape (the_Square'unchecked_Access)) = 16,      "and Ada likewise");
      Square.destruct_0 (the_Square);
   end a_virtual_Base_of_a_tagged_Type;

   a_nearly_empty_virtual_Parent :
   declare
      the_Label : aliased Label.Item;
   begin
      check (Label.label (the_Label'unchecked_Access) = 8,   "a class whose virtual base has nothing but its pointer, which is its parent: its own member");
      check (name_of (the_Label'unchecked_Access) = 7,       "a virtual function of the parent");
      check (text_of (the_Label'unchecked_Access) = 9,       "and one of its own");
      check (Label.text (the_Label'unchecked_Access) = 9,    "which Ada calls through the table");
      Label.destruct_0 (the_Label);
   end a_nearly_empty_virtual_Parent;

   a_Parent_and_a_virtual_Base :
   declare
      the_Cable : aliased Cable.Item;     -- C++ constructs it in the record, which is of the size of the class.
   begin
      check (Cable.length (the_Cable'unchecked_Access) = 30,     "a class with a parent and a virtual base: its own member, through its function");
      check (length_of (the_Cable'unchecked_Access) = 30,        "as C++ has it");
      check (port_of (the_Cable'unchecked_Access) = 10,          "C++ finds the virtual base of an object which Ada declared");
      check (Cable.fit (the_Cable'unchecked_Access) = 22,        "Ada calls an override of a function of the parent through the table");
      check (Cable.open (the_Cable'unchecked_Access) = 11,       "and the override of one of the virtual base, which has a place of its own");
      check (Cable.signal (the_Cable'unchecked_Access) = 33,     "and a function of its own");
      check (open_of (the_Cable'unchecked_Access) = 11,          "and C++ likewise");
      check (open_port (Cable.as_Port (the_Cable'unchecked_Access)) = 11,   "and through the virtual base, which 'as_Port' reaches");
      check (Port.open (Cable.as_Port (the_Cable'unchecked_Access)) = 11,   "and Ada so");
      Cable.destruct_0 (the_Cable);
   end a_Parent_and_a_virtual_Base;

   type_extensions_with_a_virtual_Base :
   declare
      the_Reel   : aliased Reel.Item;
      the_Drum   : aliased Drum.Item;
      the_Tile   : aliased Tile.Item;
      the_Window : aliased Window.Item;
      the_Badge  : aliased Badge.Item;
      the_Stamp  : aliased Stamp.Item;
      the_Spool  : aliased Spool.Item := Spool.construct;

      the_Reels  : Reel.Item_Array (0 .. 2);     -- Those which C++ has, one after another.
      pragma Import (Ada, the_Reels);
      for the_Reels'Address use three_reels.all'Address;
   begin
      --  The record of a class which is derived from one with a virtual base in it reserves the bytes which the class
      --  has beyond its parent, and no more, as that of any type extension does. (Until 2026-11-28 it was left to
      --  GNAT, with a component for each member and for each virtual base, after the whole of its parent: 'Cable' was
      --  of 48 bytes where its class has 32, and the second of several was read sixteen bytes beyond its place.)
      --
      check (int (Cable .Item'Object_Size / 8) = size_of_cable,          "the record of a class with a parent and a virtual base has the size of its class");
      check (int (Reel  .Item'Object_Size / 8) = size_of_reel,           "as has that of a class which is derived from it");
      check (int (Drum  .Item'Object_Size / 8) = size_of_drum,           "and of one further, whose member lies in the tail of that one");
      check (int (Tile  .Item'Object_Size / 8) = size_of_tile,           "that of a class whose parent has a virtual base, and no parent");
      check (int (Window.Item'Object_Size / 8) = size_of_window,         "of one with two bases which share a virtual base");
      check (int (Badge .Item'Object_Size / 8) = size_of_badge,          "of one whose parent shares the pointer of a virtual base");
      check (int (Stamp .Item'Object_Size / 8) = size_of_stamp,          "and of one whose parent is a virtual base, with a base of which C++ uses the tail");

      check (int (Reel.Item_Array'Component_Size / 8) = size_of_reel,    "an array of them has the stride of C++");
      check (the_Reels (0).turns = 50,                                   "the first of several which C++ has is read");
      check (the_Reels (1).turns = 51 and the_Reels (2).turns = 52,      "and so are those after it, each in its place");
      check (the_Reels (2).signal = 44,                                  "each of which dispatches");
      check (Cable.as_Port (the_Reels (1)'unchecked_Access).port = 61,   "and has its virtual base, which 'as_Port' reaches");

      check (the_Reel.turns = 40 and turns_of (the_Reel'unchecked_Access) = 40,   "C++ constructs one which Ada declares, whose member its function reads");

      Reel.set_turns (the_Reel, 41);
      check (turns_of (the_Reel'unchecked_Access) = 41,                  "C++ reads what Ada writes to it");
      check (port_of (the_Reel'unchecked_Access) = 10,                   "and finds its virtual base");
      check (length_of (the_Reel'unchecked_Access) = 30,                 "and the member of its parent");
      check (the_Reel.signal = 44 and the_Reel.fit = 22,                 "its own virtual function is called through the table, and that of its parent");
      check (open_port (Cable.as_Port (the_Reel'unchecked_Access)) = 11,   "and that of the virtual base, through it");

      check (the_Drum.mark = 'd' and mark_of (the_Drum'unchecked_Access) = Character'Pos ('d'),   "a member which lies in the tail of the parent is read by Ada and by C++");
      check (the_Drum.turns = 40 and port_of (the_Drum'unchecked_Access) = 10,                    "and neither the member before it nor the virtual base is disturbed");

      check (the_Tile.grout = 2 and grout_of (the_Tile'unchecked_Access) = 2,   "a class whose parent has a virtual base, and no parent: its member");
      check (sides_of (the_Tile'unchecked_Access) = 4,                   "C++ finds its virtual base");
      check (the_Tile.corners = 5 and the_Tile.area = 16,                "and its virtual functions are where the table has them");

      check (the_Window.panes = 6 and panes_of (the_Window'unchecked_Access) = 6,   "a class with two bases which share a virtual base: its member");
      check (Window.as_Frame (the_Window'unchecked_Access).width = 3,    "its second base, which 'as_Frame' reaches");
      check (width_of (Window.as_Frame (the_Window'unchecked_Access)) = 3,   "as C++ has it");
      check (    sides_of (the_Window'unchecked_Access) = 4
             and sides_through_frame (the_Window'unchecked_Access) = 4,  "and the one virtual base, through either");

      check (the_Badge.pin = 'p' and pin_of (the_Badge'unchecked_Access) = Character'Pos ('p'),   "a class whose parent shares the pointer of a virtual base: its member");
      check (the_Badge.label = 8 and name_of (the_Badge'unchecked_Access) = 7,                    "that of its parent, and a virtual function of the virtual base");

      check (the_Stamp.seal = 's' and seal_of (the_Stamp'unchecked_Access) = Character'Pos ('s'),   "a class whose parent is a virtual base: its member, in the tail of its other base");
      check (    ink_of (the_Stamp'unchecked_Access) = 5
             and Stamp.as_Inked (the_Stamp'unchecked_Access).ink = 5,    "that base, which 'as_Inked' reaches");
      check (the_Stamp.name = 7,                                         "and a virtual function of its parent");

      check (int (Spool.Item'Object_Size / 8) = size_of_spool,           "a class with a member of such a class has the size of C++");
      check (the_Spool.after = 9,                                        "and the member after it is where C++ has it");

      the_Spool.after := 90;
      check (spool_after (the_Spool'unchecked_Access) = 90,              "where C++ reads what Ada wrote");
      check (spool_turns (the_Spool'unchecked_Access) = 40,              "and the member itself is as C++ made it");

      Reel  .destruct_0 (the_Reel);
      Drum  .destruct_0 (the_Drum);
      Tile  .destruct_0 (the_Tile);
      Window.destruct_0 (the_Window);
      Badge .destruct_0 (the_Badge);
      Stamp .destruct_0 (the_Stamp);
      Spool .destruct   (the_Spool);
   end type_extensions_with_a_virtual_Base;

   the_primary_Base_of_Cpp :
   declare
      the_Sign  : aliased Sign .Item;
      the_Board : aliased Board.Item;
      the_Book  : aliased Book .Item;
      the_Sheet : aliased Sheet.Item;
      the_Fence : aliased Fence.Item;

      --  Each is called through a class-wide view, so that Ada dispatches, by the place of the function in the table.
      --
      a_Sign    : constant access Sign .Item'Class := the_Sign 'unchecked_Access;
      a_Board   : constant access Board.Item'Class := the_Board'unchecked_Access;
      as_a_Sign : constant access Sign .Item'Class := the_Board'unchecked_Access;
      a_Book    : constant access Book .Item'Class := the_Book 'unchecked_Access;
      a_Sheet   : constant access Sheet.Item'Class := the_Sheet'unchecked_Access;
      a_Fence   : constant access Fence.Item'Class := the_Fence'unchecked_Access;
   begin
      --  The table of a class begins with the table of its primary base, which is the parent of its type. (Until
      --  2026-11-28 the parent was sought among the bases which the class names alone: 'Sign' had none, its
      --  primitives were its own functions and then its destructors, where its table has the destructors and
      --  'name' first, and 'Sign.second' reached the destructor which frees the object.)
      --
      check (Sign.first (a_Sign) = 13 and Sign.second (a_Sign) = 15,     "Ada dispatches to the functions of a class whose primary base is a base of its base");
      check (Sign.text (a_Sign) = 14,                                    "to its override of a function of the base which is not primary, in a place of its own");
      check (Sign.name (a_Sign) = 7,                                     "and to a function of the primary base, which is its parent");
      check (first_of (the_Sign'unchecked_Access) = 13
             and second_of (the_Sign'unchecked_Access) = 15,             "as C++ does");
      check (text_of (Sign.as_Label (the_Sign'unchecked_Access)) = 14,   "C++ calls the override through the base, which 'as_Label' reaches");
      check (Label.text (Sign.as_Label (the_Sign'unchecked_Access)) = 14,   "and so does Ada, by the table of that base");
      check (Sign.as_Label (the_Sign'unchecked_Access).label = 8,        "whose member is read");
      check (the_Sign.post = 12,                                         "the member of the class is read by its function");
      check (int (Sign.Item'Object_Size / 8) = size_of_sign,             "and its record has the size of the class");

      check (Sign.first (as_a_Sign) = 13 and Sign.text (as_a_Sign) = 14, "an object of a class which is derived from it dispatches to what it inherits");
      check (Sign.name (as_a_Sign) = 18,                                 "to its override of a function of the primary base");
      check (Board.third (a_Board) = 17,                                 "and to a function of its own");
      check (third_of (the_Board'unchecked_Access) = 17
             and name_of (Sign.as_Label (the_Board'unchecked_Access)) = 18,   "as C++ does");
      check (the_Board.nails = 16 and the_Board.post = 12,               "its members are read");
      check (int (Board.Item'Object_Size / 8) = size_of_board,           "and its record has the size of the class");

      check (Book.cover (a_Book) = 21 and Book.title (a_Book) = 22,      "a class whose primary base has a base: Ada dispatches to its own function, and its override");
      check (Book.name (a_Book) = 7,                                     "and to the function of the base of that base");
      check (cover_of (the_Book'unchecked_Access) = 21,                  "as C++ does");
      check (the_Book.pages = 20,                                        "its member is read");
      check (int (Book.Item'Object_Size / 8) = size_of_book,             "and its record has the size of the class");

      check (Sheet.fold (a_Sheet) = 24,                                  "a class whose primary base has no virtual function: Ada dispatches to its function");
      check (fold_of (the_Sheet'unchecked_Access) = 24,                  "as C++ does");
      check (the_Sheet.lines = 23,                                       "its member is after its tag, which is the pointer of that base");
      check (v_of_sheet (the_Sheet'unchecked_Access) = 10,               "C++ finds its virtual base");
      check (int (Sheet.Item'Object_Size / 8) = size_of_sheet,           "and its record has the size of the class");

      check (Fence.climb (a_Fence) = 27 and Fence.fit (a_Fence) = 28,    "a class whose primary base is not virtual and has no virtual function: Ada dispatches to its functions");
      check (climb_of (the_Fence'unchecked_Access) = 27,                 "as C++ does");
      check (fit_of (Fence.as_Plug (the_Fence'unchecked_Access)) = 28,   "C++ calls its override through the base with virtual functions, which 'as_Plug' reaches");
      check (Plug.fit (Fence.as_Plug (the_Fence'unchecked_Access)) = 28, "and so does Ada");
      check (the_Fence.posts = 26,                                       "its member is where C++ has it");
      check (Fence.as_Wire (the_Fence'unchecked_Access).gauge = 25,      "and so is that of its primary base, which 'as_Wire' reaches");
      check (v_of_fence (the_Fence'unchecked_Access) = 10,               "C++ finds its virtual base");
      check (int (Fence.Item'Object_Size / 8) = size_of_fence,           "and its record has the size of the class");

      Sign .destruct_0 (the_Sign);
      Board.destruct_0 (the_Board);
      Book .destruct_0 (the_Book);
      Sheet.destruct_0 (the_Sheet);
      Fence.destruct_0 (the_Fence);
   end the_primary_Base_of_Cpp;


   virtual_Bases_named_with_a_part_of_their_Scope :
   begin
      --  'virtual detail::Random', within the namespace which holds 'detail', was taken for a base which is not
      --  inherited virtually until 2026-12-23, and 'Seek' and 'Seek_device' were eight bytes larger than C++ has them.
      --
      check (Seek_reader .Item'Size / 8 = size_of_seek_reader,           "a virtual base which is named with a part of its scope, which is not the primary base");
      check (Seek        .Item'Size / 8 = size_of_seek,                  "a class which inherits it twice, by two virtual bases, has the size of its class");
      check (Seek_device .Item'Size / 8 = size_of_seek_device,           "as has one below that");
      check (Seek_aliased.Item'Size / 8 = size_of_seek_aliased,          "and one which names the base by a typedef");
   end virtual_Bases_named_with_a_part_of_their_Scope;

   finish;
end Tester;
