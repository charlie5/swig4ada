with
     deep_chains.Binding,
     deep_chains.tag_0,
     deep_chains.tag_31,
     deep_chains.part_31,
     deep_chains.layer_0,
     deep_chains.layer_10,
     deep_chains.layer_31,

     interfaces.C,

     Checks;


procedure Tester
--
--  Chains of classes, each derived from the one before it, thirty two long: classes with no members, structures which
--  each add a member in the tail of the one before, and classes with virtual functions.
--
--  The run which generates this binding is the first check. Until 2026-12-28 it took twice as long for each class more
--  of a chain, and four times as long where the classes are empty, and did not end for chains of this length: the
--  core sought a name which no class of a chain declares in each class as often as there are ways to it through the
--  others, and the layout engine worked out the layout of a base afresh for each use which a class makes of it. The
--  wrapper then holds the layout of every class against the compiler, and what follows holds that the last of each
--  chain is the class which C++ has.
--
is
   use deep_chains,
       deep_chains.Binding,
       interfaces.C,
       Checks;

begin
   Tags :
   declare
      the_First : constant tag_0 .Item := (null record);
      the_Last  :          tag_31.Item;
   begin
      check (rank_of (the_Last)       = 31,                          "the last of a chain of empty classes is taken by value");
      check (rank_of_base (the_First) = 0,                           "and so is the first");
      check (tag_31.Item'Size / 8     = Integer (size_of_tag),       "the last is of the size which C++ gives it");
      check (size_of_tag              = 1,                           "which is one byte");
   end Tags;

   Parts :
   declare
      the_Part : aliased part_31.Item := make_part (40);
   begin
      check (part_31.Item'Size / 8 = Integer (size_of_part),         "the last of a chain of structures is of the size which C++ gives it");
      check (size_of_part          = 40,                             "which is forty bytes, as each member but the first is in the tail of a base");
      check (char'Pos (the_Part.c_31) = 71,                          "the member which the last adds is where C++ has put it");
      check (last_of  (the_Part'unchecked_Access) = 71,              "and C++ reads it there");
      check (tenth_of (the_Part'unchecked_Access) = 50,              "a member of a class ten before it is in its place");
      check (sum_of   (the_Part'unchecked_Access) = 40 + 32 * 40 + (31 * 32) / 2,
                                                                     "and so is each of the others, by their sum");

      the_Part.c_31 := char'Val (7);

      check (last_of (the_Part'unchecked_Access) = 7,                "what Ada sets of the last member, C++ reads");
      check (sum_of  (the_Part'unchecked_Access) = 40 + 32 * 40 + (31 * 32) / 2 - 71 + 7,
                                                                     "and no other member is changed by it");
   end Parts;

   Layers :
   declare
      the_First : aliased layer_0 .Item := layer_0 .construct;
      the_Tenth : aliased layer_10.Item := layer_10.construct;
      the_Last  : aliased layer_31.Item := layer_31.construct;
   begin
      check (layer_31.Item'Object_Size / 8 = Integer (size_of_layer),
                                                                     "the last of a chain of classes with virtual functions is of the size which C++ gives it");
      check (size_of_layer = 72,                                     "which is seventy two bytes, as each member is in the tail of a base");

      check (the_First.depth = 0,                                    "the first of the chain has its own function");
      check (the_Tenth.depth = 10,                                   "one within the chain has the function which it overrides by");
      check (the_Last .depth = 31,                                   "and so has the last");

      check (depth_of (the_First'unchecked_Access) = 0,              "C++ calls that of the first by its table");
      check (depth_of (the_Tenth'unchecked_Access) = 10,             "and that of one within the chain, taken as the first");
      check (depth_of (the_Last 'unchecked_Access) = 31,             "and that of the last");

      check (layer_0 .wide_0  (the_Last 'Access) = 1000,             "the last has the function of the first, which returns a type of no class");
      check (layer_10.wide_10 (the_Last 'Access) = 1010,             "and that of one within the chain");
      check (layer_31.wide_31 (the_Last 'Access) = 1031,             "and its own");

      check (layer_31.own_31 (the_Last'Access) = 131,                "the member which the last adds has the value which C++ gave it");
      check (layer_10.own_10 (the_Last'Access) = 110,                "and so has that of a class within the chain");
      check (owned_by (the_Last'unchecked_Access) = 32 * 100 + (31 * 32) / 2,
                                                                     "and each of the others, by their sum");

      layer_31.set_own_31 (the_Last, 31);
      layer_10.set_own_10 (the_Last, 10);

      check (owned_by (the_Last'unchecked_Access) = 32 * 100 + (31 * 32) / 2 - 200,
                                                                     "what Ada sets of two of them, C++ reads, with the others as they were");

      layer_31.destruct_0 (the_Last);      -- Each where it is: Ada declared them.
      layer_10.destruct_0 (the_Tenth);
      layer_0 .destruct_0 (the_First);
   end Layers;

   finish;
end Tester;
