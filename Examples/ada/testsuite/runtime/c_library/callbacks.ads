with
     c_library.ledger,
     c_library.reader,
     c_library.craft,
     c_library.guild_rec,
     c_library.scope_t,
     c_library.option_t,
     c_library.plot_t,
     c_library.ring_rec,
     c_library.Ring_ref,
     c_library.Pointers,

     swig.Pointers,
     interfaces.C,
     System;

package Callbacks
--
-- An Ada function which C calls. It is at library level, as its address is given to C.
--
is
   use interfaces.C;

   function add_to (Value : in int;   Context : in swig.void_ptr) return int
     with Convention => C;
   --
   -- Returns the value plus the 'int' which the context points to.


   the_Reader : aliased c_library.reader.Item;     -- Which 'open_it' gives.

   function open_it (the_Ledger : access c_library.ledger.Item;
                     Into       : in     c_library.reader.Pointer_Pointer) return int
     with Convention => C;
   --
   -- A function of a table of functions which Ada makes: it gives 'the_Reader', at the place 42, through the
   -- pointer to a pointer which C hands it.


   a_Craft : aliased c_library.craft.Item;     -- Which 'copy_it' gives.

   function copy_it (Into : in System.Address) return int
     with Convention => C;
   --
   -- A function of the type of the member 'copy' of 'craft', whose parameter is a pointer to a pointer to a 'craft'
   -- and so an address: it sets the pointer at that address to 'a_Craft'.


   function rate_it (the_Guild : access c_library.guild_rec.Item;   By : in int) return int
     with Convention => C;
   --
   -- A function of the type of the member 'rate' of 'guild_part', whose first parameter is a typedef of a pointer to
   -- the structure which holds that member, and so an access to the structure: it gives the rank less 'By'.


   function weigh_it (Each : in c_library.Pointers.Fmt_Pointer) return int
     with Convention => C;
   --
   -- A function which C calls with a pointer to each of a list of an enumeration which has no tag: it gives twice
   -- the value of the one which it is given.


   function thrice (Value : in int) return int
     with Convention => C;
   --
   -- A function of the type 'kw_call_t', which an attribute follows: it gives three times its value.


   function ring_thrice (the_Ring : access c_library.ring_rec.Item) return int
     with Convention => C;
   --
   -- A function of the type 'Ring_inner', whose parameter is the structure that holds a pointer to a function which
   -- takes one: it gives three times the tag of the structure.


   function ring_sum (List : in System.Address;   More : in System.Address;   Count : in int) return int
     with Convention => C;
   --
   -- A function of the type 'Ring_count', whose first parameters point to a typedef of a pointer to that structure,
   -- and are addresses: it gives a hundred more than the sum of the tags of the structures which the first lists.


   function parse_it (the_Scope  : access c_library.scope_t .Item;
                      the_Option : access c_library.option_t.Item;
                      Value      : in     int) return int
     with Convention => C;
   --
   -- A function of the type 'option_parse', whose profile points to two structures of a ring of packages, each
   -- through a limited view: it gives a hundred times the depth of the scope, ten times the weight of the option,
   -- and the value.


   function plot_it (the_Plot : access c_library.plot_t.Item;   By : in int) return int
     with Convention => C;
   --
   -- A function of the type 'plot_hook', whose profile points to a structure of a longer ring of packages: it gives
   -- the points of the plot, 'By' times.


   function weigh_Nums (Nums : in swig.Pointers.int_Pointer;   Count : in int) return int
     with Convention => C;
   --
   -- A function of the type 'pn_adder_t', whose first parameter is a pointer to a typedef of an array of no length, and
   -- so to the first element of the array: it gives the sum of the elements, each weighing twice what the next does.


   function mix_Modes (Bits : in c_library.tg_mode_2;   Mode : in c_library.tg_mode) return c_library.tg_mode_2
     with Convention => C;
   --
   -- A function of the type 'tg_hook_t', whose parameters are a typedef of a number and the enumeration whose tag has its
   -- name: it gives the number, and one more where the enumeration is 'TG_FAST'.


   function turn_Tone (Tone : in c_library.fw_tone;   By : in c_library.Pointers.fw_tone_Pointer) return c_library.fw_tone
     with Convention => C;
   --
   -- A function of the type 'fw_turn_t', whose enumeration is defined after the type: it gives what 'By' points to, where
   -- 'Tone' is the lowest, and 'Tone' otherwise.


   function triple (X : in int) return int
     with Convention => C;
   --
   -- A function which Ada puts into an array of pointers to functions, which C calls: three times 'X'.


   function told (fd : in int;   Length : in c_library.reach_length_t) return int
     with Convention => C;
   --
   -- A function of the type 'reach_teller', which takes a typedef of a 'socklen_t' by value: the two, added.

end Callbacks;
