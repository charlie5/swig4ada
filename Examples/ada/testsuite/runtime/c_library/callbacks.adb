package body Callbacks
is

   function add_to (Value : in int;   Context : in swig.void_ptr) return int
   is
      Offset : int with Import, Address => Context;
   begin
      return Value + Offset;
   end add_to;



   function open_it (the_Ledger : access c_library.ledger.Item;
                     Into       : in     c_library.reader.Pointer_Pointer) return int
   is
   begin
      the_Reader.book  := the_Ledger.all'unchecked_Access;
      the_Reader.place := 42;
      Into.all         := the_Reader'Access;

      return 0;
   end open_it;



   function copy_it (Into : in System.Address) return int
   is
      the_Pointer : c_library.craft.Pointer with Import, Address => Into;
   begin
      the_Pointer := a_Craft'Access;
      return 1;
   end copy_it;



   function rate_it (the_Guild : access c_library.guild_rec.Item;   By : in int) return int
   is
   begin
      return the_Guild.rank - By;
   end rate_it;



   function weigh_it (Each : in c_library.Pointers.Fmt_Pointer) return int
   is
   begin
      return 2 * int (c_library.Fmt'Enum_Rep (Each.all));
   end weigh_it;



   function thrice (Value : in int) return int
   is
   begin
      return 3 * Value;
   end thrice;



   function ring_thrice (the_Ring : access c_library.ring_rec.Item) return int
   is
   begin
      return 3 * the_Ring.tag;
   end ring_thrice;



   function ring_sum (List : in System.Address;   More : in System.Address;   Count : in int) return int
   is
      pragma Unreferenced (More);

      the_List : c_library.Ring_ref.Item_Array (0 .. size_t (Count) - 1)
        with Import, Address => List;

      Sum : int := 100;
   begin
      for Each of the_List
      loop
         Sum := Sum + Each.tag;
      end loop;

      return Sum;
   end ring_sum;



   function parse_it (the_Scope  : access c_library.scope_t .Item;
                      the_Option : access c_library.option_t.Item;
                      Value      : in     int) return int
   is
   begin
      return   100 * c_library.scope_t .depth  (c_library.scope_t .Pointer (the_Scope)) .all
             +  10 * c_library.option_t.weight (c_library.option_t.Pointer (the_Option)).all
             + Value;
   end parse_it;



   function plot_it (the_Plot : access c_library.plot_t.Item;   By : in int) return int
   is
   begin
      return By * c_library.plot_t.points (c_library.plot_t.Pointer (the_Plot)).all;
   end plot_it;



   function weigh_Nums (Nums : in swig.Pointers.int_Pointer;   Count : in int) return int
   is
      the_Nums : swig.int_Array (1 .. size_t (Count)) with Import, Address => Nums.all'Address;
      Total    : int := 0;
   begin
      for Each of the_Nums
      loop
         Total := 2 * Total + Each;
      end loop;

      return Total;
   end weigh_Nums;



   function mix_Modes (Bits : in c_library.tg_mode_2;   Mode : in c_library.tg_mode) return c_library.tg_mode_2
   is
      use type c_library.tg_mode,
               c_library.tg_mode_2;
   begin
      return (if Mode = c_library.TG_FAST then Bits + 1
                                          else Bits);
   end mix_Modes;



   function turn_Tone (Tone : in c_library.fw_tone;   By : in c_library.Pointers.fw_tone_Pointer) return c_library.fw_tone
   is
      use type c_library.fw_tone;
   begin
      return (if Tone = c_library.FW_LOW then By.all
                                         else Tone);
   end turn_Tone;



   function triple (X : in int) return int
   is
   begin
      return 3 * X;
   end triple;



   function told (fd : in int;   Length : in c_library.reach_length_t) return int
   is
   begin
      return fd + int (Length);
   end told;

end Callbacks;
