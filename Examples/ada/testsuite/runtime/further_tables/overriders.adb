package body Overriders
is
   use type swig.long_long;

   the_Name : aliased char_array := to_C ("Threefold");     -- What 'named' of 'Threefold' returns: it is never freed.


   function chosen_by_Ada (n : in int) return int
   is
   begin
      return n + 2600;
   end chosen_by_Ada;



   --  Entire
   --

   overriding
   function other (Self : access Entire) return int
   is
   begin
      return 1000 + Whole.other (Whole.Item (Self.all)'Access);     -- The function of C++, which is not called by a table.
   end other;



   --  Threefold
   --

   overriding
   function other (Self : access Threefold) return int
   is
      pragma Unreferenced (Self);
   begin
      return 2030;
   end other;


   overriding
   function third (Self : access Threefold;   n : in int) return int
   is
      pragma Unreferenced (Self);
   begin
      return n + 2000;
   end third;


   overriding
   function scaled (Self : access Threefold;   by : in double) return double
   is
      pragma Unreferenced (Self);
   begin
      return by * 10.0;
   end scaled;


   overriding
   procedure noted (Self : in out Threefold;   into : in swig.Pointers.int_Pointer)
   is
      pragma Unreferenced (Self);
   begin
      into.all := 2033;
   end noted;


   overriding
   function named (Self : access Threefold;   arg_1 : in interfaces.C.Strings.chars_ptr) return interfaces.C.Strings.chars_ptr
   is
      pragma Unreferenced (Self, arg_1);
   begin
      return interfaces.C.Strings.to_chars_ptr (the_Name'Access);
   end named;


   overriding
   function paired (Self : access Threefold;   pair     : in further_tables.Pair.Pointer;
                                               the_with : in further_tables.Pair.Pointer) return further_tables.Pair.Pointer
   is
      pragma Unreferenced (Self);
   begin
      pair.first  := the_with.first;
      pair.second := the_with.second + 5;

      return pair;
   end paired;


   overriding
   function toned (Self : access Threefold;   tone : in further_tables.Tone) return swig.bool
   is
      pragma Unreferenced (Self);
   begin
      return swig.bool (tone = low);
   end toned;


   overriding
   function quiet (Self : access Threefold) return int
   is
      pragma Unreferenced (Self);
   begin
      return 2034;
   end quiet;


   overriding
   function over (Self : access Threefold;   n : in int) return int
   is
      pragma Unreferenced (Self);
   begin
      return n + 2300;
   end over;


   overriding
   function over (Self : access Threefold;   x : in double) return int
   is
      pragma Unreferenced (Self);
   begin
      return int (x) + 2400;
   end over;


   overriding
   function padded (Self : access Threefold;   n : in int) return int
   is
      pragma Unreferenced (Self);
   begin
      return n + 2500;
   end padded;


   overriding
   function wide (Self : access Threefold;   a : in swig.long_long;
                                             b : in short;
                                             c : in c_float) return swig.long_long
   is
      pragma Unreferenced (Self);
   begin
      return a * 1000 + swig.long_long (b) * 100 + swig.long_long (c) * 10;
   end wide;


   overriding
   function chosen (Self : access Threefold) return Chooser
   is
      pragma Unreferenced (Self);
   begin
      return chosen_by_Ada'Access;
   end chosen;


   overriding
   function guarded (Self : access Threefold) return int
   is
      pragma Unreferenced (Self);
   begin
      return 2035;
   end guarded;



   --  The others which are given a class of the wrapper's.
   --

   overriding
   function other (Self : access Deep) return int
   is
      pragma Unreferenced (Self);
   begin
      return 3000;
   end other;


   overriding
   function other (Self : access Deepest) return int
   is
   begin
      return 3500 + other (Deep (Self.all)'Access);     -- The override of its parent, a type of Ada.
   end other;


   overriding
   function root (Self : access Rooter) return int
   is
      pragma Unreferenced (Self);
   begin
      return 4000;
   end root;


   overriding
   function both (Self : access Doubled) return int
   is
      pragma Unreferenced (Self);
   begin
      return 5000;
   end both;


   overriding
   function side (Self : access Sider) return int
   is
      pragma Unreferenced (Self);
   begin
      return 6000;
   end side;


   overriding
   function more (Self : access Sider_more) return int
   is
      pragma Unreferenced (Self);
   begin
      return 6072;
   end more;


   overriding
   function other (Self : access Hider) return int
   is
      pragma Unreferenced (Self);
   begin
      return 7000;
   end other;


   overriding
   function other (Self : access Guide) return int
   is
      pragma Unreferenced (Self);
   begin
      return 8000;
   end other;


   overriding
   function summed (Self : access Guide;   pair : in further_tables.Pair.Item) return int
   is
      pragma Unreferenced (Self);
   begin
      return 8000 + 10 * pair.first + pair.second;
   end summed;


   overriding
   function other (Self : access Guideless) return int
   is
      pragma Unreferenced (Self);
   begin
      return 8500;
   end other;



   --  The shapes which are left as they were.
   --

   overriding
   function plain (Self : access Odder) return int
   is
      pragma Unreferenced (Self);
   begin
      return 9000;
   end plain;


   overriding
   function on_value (Self : access Odder) return int
   is
      pragma Unreferenced (Self);
   begin
      return 9100;
   end on_value;


   overriding
   function restless (Self : access Odder) return int
   is
      pragma Unreferenced (Self);
   begin
      return 9200;
   end restless;


   overriding
   function sealed (Self : access Odder) return int
   is
      pragma Unreferenced (Self);
   begin
      return 9400;
   end sealed;


   overriding
   function other (Self : access Closed) return int
   is
      pragma Unreferenced (Self);
   begin
      return 9500;
   end other;


   overriding
   function first (Self : access Parted) return int
   is
      pragma Unreferenced (Self);
   begin
      return 9600;
   end first;


   overriding
   function third (Self : access Shadow;   n : in int) return int
   is
      pragma Unreferenced (Self);
   begin
      return n + 9700;
   end third;


   overriding
   function quiet (Self : access Shadow) return int
   is
      pragma Unreferenced (Self);
   begin
      return 9734;
   end quiet;

end Overriders;
