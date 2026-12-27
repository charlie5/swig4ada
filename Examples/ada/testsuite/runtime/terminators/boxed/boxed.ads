with
     interfaces.C.Pointers;


package Boxed
--
--  The pointers of a record with a member, and of one with none, each with the terminator which the tool gave until
--  2026-12-27: an aggregate which gives no component a value. GNAT warns of each, in the words which the step 'that
--  a terminator draws no warning' looks for in the specs of the tool: this spec shows that it words them so still.
--
is
   type Spot is
      record
         x : aliased interfaces.C.int;
         y : aliased interfaces.C.int;
      end record;

   type Spot_Array is array (interfaces.C.size_t range <>) of aliased Spot;

   package C_Spot_Pointers is new interfaces.C.Pointers (Index              => interfaces.C.size_t,
                                                         Element            => Spot,
                                                         element_Array      => Spot_Array,
                                                         default_Terminator => (others => <>));

   type Nothing is
      record
         null;
      end record;

   type Nothing_Array is array (interfaces.C.size_t range <>) of aliased Nothing;

   package C_Nothing_Pointers is new interfaces.C.Pointers (Index              => interfaces.C.size_t,
                                                            Element            => Nothing,
                                                            element_Array      => Nothing_Array,
                                                            default_Terminator => (others => <>));
end Boxed;
