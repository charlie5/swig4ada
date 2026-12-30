with
     ada.unchecked_Deallocation,
     layouts.Binding,
     layouts.Aligned_member,
     layouts.Aligned_derived,
     layouts.Aligned_made,
     layouts.Aligned_slot_double,
     layouts.Aligned_either,
     layouts.Aligned_virtual,
     layouts.Aligned_extended,
     layouts.Aligned_page,
     layouts.Value,
     layouts.On_left_both,
     layouts.On_left_copy,
     layouts.On_left_explicit,
     layouts.On_left_template,
     layouts.Uncopied_whole,
     layouts.Uncopied_row,
     layouts.Uncopied_after,
     layouts.Uncopied_both,
     layouts.Uncopied_table,
     layouts.Uncopied_owner,
     layouts.Flags,
     layouts.Cross,
     layouts.Inner,
     layouts.Labelled,
     layouts.Device,
     layouts.Outer,
     layouts.Mixed,
     layouts.Variant,
     layouts.Register,
     layouts.Sensor,
     layouts.Packed,
     layouts.Lined,
     layouts.Ordered,
     layouts.Paired,
     layouts.Chain,
     layouts.Hook,
     layouts.Tail,
     layouts.Shelf,
     layouts.Page,
     layouts.Pointing,
     layouts.Referring,
     layouts.Reel,
     layouts.Spool,
     layouts.Marked,
     layouts.Locked,
     layouts.Walk_cursor,
     layouts.Walked,
     layouts.Be_many,
     layouts.Be_mixed,
     layouts.Be_deep,
     layouts.Be_deep_in,
     layouts.Br_reached,
     layouts.Br_spot,
     layouts.In_parts,
     layouts.In_two_parts,
     layouts.Keeping,
     layouts.Refs,
     layouts.Nm_taken,
     layouts.Nm_derived,
     layouts.Dial,
     layouts.Fitted,
     layouts.casing,
     layouts.Reach,
     layouts.Spanning,
     layouts.Trailing,
     layouts.Squeezed,
     layouts.On_plain,
     layouts.On_tail,
     layouts.Onward,
     layouts.Roomy,
     layouts.Ending,
     layouts.Slot_int,
     layouts.Slot_double,
     layouts.Loose_int,
     layouts.Nesting,
     layouts.Worded,
     layouts.Tabled,
     layouts.Has_tabled,
     layouts.Tabled_8,
     layouts.Under_8,
     layouts.At_packed,
     layouts.Std_packed,
     layouts.Pk_holder,
     layouts.Ta_scoped,
     layouts.Eu_holds,
     layouts.Eu_keeps,
     layouts.Eu_shape,
     layouts.Eu_knows,
     layouts.Ua_holds,
     layouts.Ua_scoped,
     layouts.Ua_derived,
     layouts.Ua_unknown,
     layouts.Ua_numbers,
     layouts.Ta_made,
     layouts.Ta_either,
     layouts.Ta_packed,
     layouts.Tu_unwound,
     layouts.Tu_whole,
     layouts.Tu_small,
     layouts.Tu_wide,
     layouts.Pk_switch,
     layouts.Std_both,
     layouts.Std_using,
     layouts.Std_aligned,
     layouts.Std_second,
     layouts.Std_plain,
     layouts.Std_class,
     layouts.Std_unplaced,
     layouts.Std_member,
     layouts.At_leading,
     layouts.At_class,
     layouts.At_aligned,
     layouts.At_aligned_8,
     layouts.At_both,
     layouts.At_derived,
     layouts.At_made,
     layouts.At_on_plain,
     layouts.At_on,
     layouts.At_holds,
     layouts.At_text,
     layouts.At_holder,
     layouts.At_slot_double,
     layouts.At_tabled,
     layouts.At_refers,
     layouts.Cased_leaf,
     layouts.Cased_made,
     layouts.Cased_tabled,
     layouts.Cased_derived,
     layouts.At_member,
     layouts.Every,
     layouts.Lettered,
     layouts.Renamed,
     layouts.Units,
     layouts.Prefixed,
     layouts.Sealed,
     layouts.Gridded,
     layouts.By_typedef,
     layouts.By_array_typedef,
     layouts.Toned,
     layouts.Titled,
     layouts.Braced,
     layouts.Scoped,
     layouts.Aimed,
     layouts.Needing,
     layouts.Holding,
     layouts.Holding_two,
     layouts.Holding_refused,
     layouts.Holding_sealed,
     layouts.Below_sealed,
     layouts.Below_deep,
     layouts.Holding_instance,
     layouts.Holding_array,
     layouts.Valued,
     layouts.Its_own,
     layouts.Below_its_own,
     layouts.Holding_its_own,
     layouts.Below_guarded,
     layouts.Pointing_to,
     layouts.Holding_defaulted,
     layouts.Left_plain,
     layouts.Holding_kept,
     layouts.Holding_anonymous,
     layouts.Holding_unnamed,
     layouts.Holding_any,
     layouts.Holding_plain,
     layouts.Starting,
     layouts.Either_start,
     layouts.Either_preset,
     layouts.Either_two,
     layouts.Either_lower,
     layouts.Either_having,
     layouts.Either_unnamed,
     layouts.Tinted_by,
     layouts.Held_union,
     layouts.Holding_either,
     layouts.Either_bare,
     layouts.Either_valued,
     layouts.Either_declared,
     layouts.Either_pointer,
     layouts.Either_plain,
     layouts.Tinted_plain,
     layouts.Closing,
     layouts.Told,
     layouts.Texted,
     layouts.Kinded,
     layouts.Holding_told,
     layouts.Untold,
     layouts.Told_default,
     layouts.Closing_within,
     layouts.Wrapping,
     layouts.Paired_plain,
     layouts.Pointing_wrapping,
     layouts.Shaped,
     layouts.Veiled,
     layouts.Vault,
     layouts.Befriended,
     layouts.Key_holder,
     layouts.Key_alone,
     layouts.Friendly,
     layouts.Plainly,
     layouts.Encloser,
     layouts.Inside,
     layouts.Racked,
     layouts.Holding_friendly,
     layouts.Descended,
     layouts.Scion,
     layouts.Further,
     layouts.Holding_descended,
     layouts.Mp_target,
     layouts.Mp_holder,
     layouts.Ow_crew,
     layouts.Ow_shift,
     layouts.Ow_link,
     layouts.Pn_strip,
     layouts.Pn_box_short,
     layouts.Fw_report,
     layouts.nil,
     layouts.Zs_flex,
     layouts.Zs_bits,
     layouts.Zs_rows,
     layouts.Pointers,

     System,

     swig.Pointers,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Unions, bit-fields and structures within structures. Each structure is filled by C++
--  and read by Ada, then changed by Ada and read by C++, and its size is compared.
--
is
   use layouts,
       layouts.Binding,
       interfaces.C,
       Checks;

   use type swig.bool,
            swig.long_long,
            swig.void_ptr;

   function bytes (Bits : in Natural) return int
   is (int (Bits / 8));

begin
   unions :
   declare
      the_Value : aliased Value.Item := make_value (1_078_530_011);     -- The bits of 3.14159274.
   begin
      check (Value.Item'Object_Size / 8 = 4 and size_of_value = 4,  "a union is the size of its largest member");
      check (the_Value.as_int = 1_078_530_011,                      "a union is returned by value");
      check (value_int (the_Value) = 1_078_530_011,                 "and passed by value");
      check (the_Value.as_float > 3.14 and the_Value.as_float < 3.15,   "its members share their storage");

      set_float (the_Value'unchecked_Access, 1.0);
      check (the_Value.as_int = 16#3F80_0000#,                      "C++ changes it through another member");
   end unions;

   simple_bit_fields :
   declare
      the_Flags : aliased Flags.Item;
   begin
      check (bytes (Flags.Item'Object_Size) = size_of_flags,        "a structure of bit-fields has the size which C++ gives it");

      fill_flags (the_Flags'unchecked_Access);
      check (the_Flags.ready = 1 and the_Flags.mode = 5 and the_Flags.level = 9,   "bit-fields which follow one another");
      check (the_Flags.offset = -7,                                 "a signed bit-field");
      check (the_Flags.wide = 40_000,                               "the bit-field after one with no name");
      check (the_Flags.after = 123,                                 "the member after the bit-fields");

      the_Flags.mode  := 2;
      the_Flags.level := 15;
      check (flags_sum (the_Flags'unchecked_Access) = 1 + 2 + 15 - 7 + 40_000 + 123,   "C++ reads the bit-fields which Ada wrote");
   end simple_bit_fields;

   crossing_bit_fields :
   declare
      use type Shade;
      the_Cross : aliased Cross.Item;
   begin
      check (bytes (Cross.Item'Object_Size) = size_of_cross,        "a structure whose bit-fields do not fit their units has the size of C++");

      fill_cross (the_Cross'unchecked_Access);
      check (the_Cross.x = 'x' and the_Cross.c = 'c',               "the members which are not bit-fields");
      check (the_Cross.a = 16#ABC_DEF1#,                            "a bit-field which begins a new unit");
      check (the_Cross.b = 1000,                                    "and the one after it, which begins another");
      check (the_Cross.d = 5,                                       "a bit-field after a member which is not one");
      check (the_Cross.e = 21,                                      "a bit-field after one of no width");
      check (the_Cross.on = swig.bool'Val (1),                      "a bit-field of type bool");
      check (the_Cross.shade = Light,                               "a bit-field of an enumeration type");
      check (the_Cross.s = -12,                                     "the last member");

      the_Cross.b := 7;
      the_Cross.e := 1;
      check (cross_sum (the_Cross'unchecked_Access) = 16#ABC_DEF1# + 7 + 5 + 1 + 1 + 2 - 12,   "C++ reads what Ada wrote");
   end crossing_bit_fields;

   bit_fields_after_a_structure :
   declare
      the_Labelled : aliased Labelled.Item;
   begin
      check (bytes (Labelled.Item'Object_Size) = size_of_labelled,      "bit-fields which follow a structure: the size");

      fill_labelled (the_Labelled'unchecked_Access);
      check (the_Labelled.low = 9 and the_Labelled.high = 6,            "and the bit-fields");
      check (the_Labelled.end_mark = 'e',                             "and the member after them");

      the_Labelled.high := 1;
      check (labelled_sum (the_Labelled'unchecked_Access) = 4 + 9 + 1,  "which C++ reads");
   end bit_fields_after_a_structure;

   bit_fields_in_a_virtual_class :
   declare
      the_Device : aliased Device.Item;
   begin
      check (bytes (Device.Item'Object_Size) = size_of_device,      "a class with virtual functions and bit-fields: the size");
      check (the_Device.enabled = 1 and the_Device.channel = 100,   "its bit-fields, set by its constructor");
      check (the_Device.rate = 9600,                                "and the member after them");

      the_Device.channel := 5;
      check (describe (the_Device'unchecked_Access) = 1005 + 9600,  "C++ reads what Ada wrote");

      Device.destruct_0 (the_Device);
   end bit_fields_in_a_virtual_class;

   structures_within_structures :
   declare
      the_Outer : aliased Outer.Item;
   begin
      check (bytes (Outer.Item'Object_Size) = size_of_outer,        "a structure which holds others has the size of C++");

      fill_outer (the_Outer'unchecked_Access);
      check (the_Outer.first = 'a' and the_Outer.last = 'z',        "its first and last members");
      check (the_Outer.inner.tag = 'b' and the_Outer.inner.amount = 1.5,   "a member which is a structure");
      check (the_Outer.middle = 7,                                  "the member after it");
      check (the_Outer.value.as_int = 9,                            "a member which is a union");
      check (the_Outer.pair (1).tag = 'p' and the_Outer.pair (1).amount = 3.5,   "a member which is an array of structures");
      check (the_Outer.link /= null and then the_Outer.link.amount = 1.5,   "a member which points to another");

      the_Outer.pair (0).amount := 10.0;
      the_Outer.last            := 'y';
      check (outer_sum (the_Outer'unchecked_Access) = 1.5 + 7.0 + 9.0 + 10.0 + 3.5 + 100.0,   "C++ reads what Ada wrote");
   end structures_within_structures;

   nested_types_with_no_name :
   declare
      the_Variant : aliased Variant.Item;
   begin
      check (bytes (Variant.Item'Object_Size) = size_of_variant,    "a structure with members of nested types which have no name has the size of C++");

      fill_variant (the_Variant'unchecked_Access);
      check (the_Variant.kind = 1 and the_Variant.last = 9,         "its first and last members");
      check (the_Variant.val.d = 2.5,                               "a member which is a union with no name");
      check (the_Variant.pair.a = 3 and the_Variant.pair.b = 4,     "a member which is a structure with no name");
      check (the_Variant.pairs (1).b = 5,                           "an array of that structure, declared with it");
      check (the_Variant.link /= null and then the_Variant.link.b = 4,   "and a pointer to it");
      check (the_Variant.anonymous_3.i = 6,                         "a member of an anonymous union");
      check (the_Variant.deep.depth = 7 and the_Variant.deep.inner.code = 8,   "a union with no name within a structure with none");

      the_Variant.val.d       := 10.0;
      the_Variant.anonymous_3.i := 20;
      the_Variant.deep.inner.code := 30;
      check (variant_sum (the_Variant'unchecked_Access) = 1.0 + 10.0 + 3.0 + 4.0 + 5.0 + 20.0 + 7.0 + 30.0 + 9.0,   "C++ reads what Ada wrote to each");
   end nested_types_with_no_name;

   mixed_types :
   declare
      the_Mixed : aliased Mixed.Item;
   begin
      check (bytes (Mixed.Item'Object_Size) = size_of_mixed,        "a structure of the standard types has the size of C++");

      fill_mixed (the_Mixed'unchecked_Access);
      check (the_Mixed.c = 'm' and the_Mixed.big = 5_000_000_000,   "char and long long");
      check (the_Mixed.flag = swig.bool'Val (1) and the_Mixed.f = 0.5 and the_Mixed.s = -3,   "bool, float and short");
      check (the_Mixed.wide = 2.25,                                 "long double");
      check (the_Mixed.any = the_Mixed'Address,                     "a pointer to anything");
      check (the_Mixed.size = 77,                                   "size_t");

      the_Mixed.wide := 0.75;
      the_Mixed.size := 1;
      check (mixed_sum (the_Mixed'unchecked_Access) = 5_000_000_000.0 + 0.5 - 3.0 + 0.75 + 1.0 + 1.0,   "C++ reads what Ada wrote");
   end mixed_types;

   members_which_are_declared_on_one_Line :     -- Each is where C++ has it, though its line does not tell its place.
   declare
      the_Register : aliased Register.Item;
      the_Sensor   : aliased Sensor.Item;
      the_Packed   : aliased Packed.Item;
      the_Lined    : aliased Lined.Item;
      the_Paired   : aliased Paired.Item;
   begin
      check (bytes (Register.Item'Object_Size) = size_of_register,   "a structure of bit-fields which is written on one line has the size of C++");
      fill_register (the_Register'unchecked_Access);
      check (the_Register.low = 5,                                   "its first bit-field is at the start");
      check (the_Register.high = 16#A7#,                             "and the one after a bit-field with no name is beyond that one");
      the_Register.high := 16#5C#;
      check (register_high (the_Register'unchecked_Access) = 16#5C#, "where C++ reads what Ada wrote");

      check (bytes (Sensor.Item'Object_Size) = size_of_sensor,       "a structure with ignored members which a macro declares has the size of C++");
      fill_sensor (the_Sensor'unchecked_Access);
      check (the_Sensor.keep = 1 and the_Sensor.tail = 9,            "and the members about them are in their places");
      check (the_Sensor.apart_1_storage = 'x' and the_Sensor.apart_2_storage = 2.5 and the_Sensor.apart_3_storage = 'y',
                                                                     "as is the storage of each, in the order of the macro");
      the_Sensor.tail := 90;
      check (sensor_tail (the_Sensor'unchecked_Access) = 90,         "and C++ reads what Ada wrote after them");

      check (bytes (Packed.Item'Object_Size) = size_of_packed,       "bit-fields with no name about an ignored member, on one line, have the size of C++");
      fill_packed (the_Packed'unchecked_Access);
      check (the_Packed.first = 1 and the_Packed.last = 3,           "and the members about them are in their places");
      check (the_Packed.unseen_storage = 'u',                        "as is the storage of the member between them");
      the_Packed.last := 30;
      check (packed_last (the_Packed'unchecked_Access) = 30,         "and C++ reads what Ada wrote after them");

      check (bytes (Lined.Item'Object_Size) = size_of_lined,         "a structure with nested types with no name, on one line, has the size of C++");
      fill_lined (the_Lined'unchecked_Access);
      check (the_Lined.a = 'a' and the_Lined.c = 'c' and the_Lined.z = 'z',   "and each member between them is in its place");
      check (the_Lined.anonymous_1.i = 2 and the_Lined.inner.s = 4,           "as is each of the nested types");
      check (the_Lined.w = 21,                                                "and a bit-field after one with no name");
      the_Lined.w := 9;
      check (lined_sum (the_Lined'unchecked_Access) = 2 + 4 + 9,     "and C++ reads what Ada wrote");

      check (bytes (Paired.Item'Object_Size) = size_of_paired,       "ignored declarators of one declaration leave a structure of the size of C++");
      fill_paired (the_Paired'unchecked_Access);
      check (the_Paired.one_storage = '1' and the_Paired.two = '2',           "the storage of one is ahead of the declarator after it");
      check (the_Paired.three_storage = '3' and the_Paired.four_storage = '4', "and two of one declaration are in its order");
      check (the_Paired.d = 0.5 and the_Paired.last = 6,                       "with the members about them in their places");
      the_Paired.last := 60;
      check (paired_last (the_Paired'unchecked_Access) = 60,         "and C++ reads what Ada wrote");
   end members_which_are_declared_on_one_Line;

   a_class_with_no_Name_which_holds_another_ahead_of_a_Member :
   declare
      the_Ordered : aliased Ordered.Item;
   begin
      --  The members of a class with no name are in the order of their declaration, those which are nested classes
      --  with no name among the others. (Until 2026-12-17 the nested ones came after the member variables: the 'k' of
      --  's' was ahead of its anonymous union, which the check of the wrapper refused, and the 's' of 'inner' ahead of
      --  its 'u', which no check of the wrapper names.)
      --
      check (bytes (Ordered.Item'Object_Size) = size_of_ordered,     "a structure whose nested types with no name hold others ahead of a member has the size of C++");
      fill_ordered (the_Ordered'unchecked_Access);
      check (the_Ordered.s.anonymous_1.i = 1 and the_Ordered.s.k = 2,   "an anonymous union ahead of a member of a structure with no name is ahead of it");
      check (    the_Ordered.anonymous_2.inner.u.i = 3
             and the_Ordered.anonymous_2.inner.s   = 4
             and the_Ordered.mark                  = 'm',            "as is a union with no name, in a structure which an anonymous union holds");
      the_Ordered.s.k                 := 20;
      the_Ordered.anonymous_2.inner.s := 40;
      check (ordered_sum (the_Ordered'unchecked_Access) = 1 + 20 + 3 + 40,   "and C++ reads what Ada wrote after each");
   end a_class_with_no_Name_which_holds_another_ahead_of_a_Member;

   arrays_of_pointers_to_the_structure_itself :     -- Whose array type has a name which the structure does not have already.
   declare
      use type system.Address;

      the_Chain : aliased Chain.Item;
      the_Next  : aliased Chain.Item;
      the_Hook  : aliased Hook.Item;
   begin
      check (bytes (Chain.Item'Object_Size) = size_of_chain,        "a structure with a member named 'item' has the size of C++");
      check (bytes (Hook .Item'Object_Size) = size_of_hook,         "as has one with a member named 'pointer'");
      check (bytes (Tail .Item'Object_Size) = size_of_tail,         "and one which ends with an array of no length, of pointers to itself");

      the_Next.links := 7;
      join_chain (the_Chain'unchecked_Access, the_Next'unchecked_Access);

      check (the_Chain.item (0) = the_Next'Address,                 "the first of the member named 'item' is the pointer which C++ set");
      check (the_Chain.item (1) = the_Chain'Address,                "and the second");
      check (the_Chain.links = 2,                                   "and the member after it is in its place");
      check (chain_next_links (the_Chain'unchecked_Access) = 7,     "where C++ follows the pointer");

      the_Hook.pointer := [the_Hook'Address, system.null_Address, the_Hook'Address];
      the_Hook.hooks   := 4;
      check (hook_count (the_Hook'unchecked_Access) = 7,            "C++ reads the member named 'pointer' as Ada wrote it, and the member after it");
   end arrays_of_pointers_to_the_structure_itself;

   members_of_a_known_Size_and_a_Type_which_is_not_shown :
   declare
      the_Shelf    : aliased Shelf   .Item := Shelf.construct;
      the_Page     : aliased Page    .Item := Page .construct;
      the_Pointing : aliased Pointing.Item;

      a_Referring  : constant Referring.Pointer := layouts.Binding.the_referring;
   begin
      --  A 'Shelf' holds eleven containers of the standard library, none of which the interface names. Each takes
      --  the room which GNU libstdc++ gives it, whatever it holds, and keeps it in the record. (Until 2026-11-29 each
      --  was left out with a warning, so that the record was 16 bytes of the 520 of its class, and the constructor of
      --  C++ wrote beyond the object which Ada declared. Found by the set of RE2.)
      --
      check (bytes (Shelf.Item'Size) = size_of_shelf,                  "a class with containers which the tool is not shown has the size of its class");
      check (the_Shelf.first = 'f' and the_Shelf.between = 11,         "C++ constructs it in an object which Ada declares, whose members are in their places");
      check (the_Shelf.last = 99,                                      "as is the last, after them all");
      check (fill_shelf (the_Shelf'unchecked_Access) = 10 + 11 + 99,   "and C++ fills each of its containers");

      check (bytes (Page.Item'Size) = size_of_page,                    "so has a class with a container which is named through a typedef");
      check (the_Page.number = 3,                                      "whose member after it is in its place");
      check (lines_and_number (the_Page'unchecked_Access) = 1 + 3,     "and which C++ fills");

      --  A pointer to a type which is not shown is one address, as is a reference. One to a class which is declared
      --  and not defined was a pointer before, and is one still.
      --
      the_Pointing.last := 6;
      check (bytes (Pointing.Item'Size) = size_of_pointing,            "a class with a pointer to a type which is not shown has the size of its class");
      check (last_of_pointing (the_Pointing'unchecked_Access) = 6,     "and C++ reads the member after it as Ada wrote it");
      check (the_Pointing.unshown = null,                              "a pointer to a class which is declared is the pointer which it was");

      check (bytes (Referring.Item'Size) = size_of_referring,          "so has a class with a reference to a type which is not shown");
      check (a_Referring.last = 55,                                    "whose member after it is where C++ has it");

      Page .destruct (the_Page);
      Shelf.destruct (the_Shelf);
   end members_of_a_known_Size_and_a_Type_which_is_not_shown;

   a_class_whose_Layout_is_not_known :
   declare
      the_Locked  : constant Locked .Pointer := Locked .new_Item (5);
      a_Locked    : constant Locked .Pointer := Locked .new_Item;
      the_Keeping : constant Keeping.Pointer := Keeping.new_Item;
   begin
      --  'Locked' holds a mutex, whose size the tool does not know, so its record cannot be of the size of its class:
      --  its type has unknown discriminants, and C++ makes each object of it. (Until 2026-11-29 it was a record of 8
      --  bytes for a class of 48, which Ada could declare and construct: the constructor of C++ wrote beyond the
      --  object, and the member after the mutex was read from another place. The compiler refuses both now.)
      --
      check (size_of_locked > 8,                                   "a class with a member whose size is not known is larger than what Ada knows of it");
      check (level_of (the_Locked) = 5,                            "C++ makes an object of it, by a constructor which is given its argument");
      check (level_of (a_Locked)   = 1,                            "and by the one which takes none");
      check (Locked.doubled (the_Locked.all) = 10,                 "a function of the class is called on the object which C++ made");
      check (after_of (the_Keeping) = 9 + 1,                       "so is an object of a class which holds one made by C++");

      make_locked (7, Result => a_Locked);
      check (level_of (a_Locked) = 7,                              "a function which returns one by value builds it in an object which C++ made");

      --  A member is where C++ has it, which the tool does not know: a function of the wrapper returns a pointer to
      --  it, through which it is read and written. (For a day the class had none of its members.)
      --
      check (Locked.level (the_Locked).all = 5,                    "a member of such a class is read through the pointer which the wrapper returns");
      Locked.level (the_Locked).all := 8;
      check (level_of (the_Locked) = 8,                            "and written, where C++ reads it");
      check (level_of (Keeping.held (the_Keeping)) = 1,            "a member which is an object of such a class is reached likewise");
      check (Keeping.after (the_Keeping).all = 9,                  "as is the member after it");

      Keeping.delete (the_Keeping);
      Locked .delete (a_Locked);
      Locked .delete (the_Locked);
   end a_class_whose_Layout_is_not_known;

   --  The function of a member is prefixed where it would take a name which the package of its class has: that of a
   --  type which the class declares, but for its case, of a type which the package of every class declares, or of
   --  the module, which it would hide. (Until 2026-12-18 it was not, and the spec of the class did not compile.)
   --
   Members_whose_Function_would_take_a_Name_of_the_Package :
   declare
      use type Nm_taken.Nm_mode,
               interfaces.C.long;

      the_Taken : constant Nm_taken.Pointer := Nm_taken.new_Item;
   begin
      check (Nm_taken.the_nm_mode (the_Taken).all = Nm_taken.Nm_fast,
                                                                   "a member which has the name of a type of its class, but for its case, is reached by a function with a prefix");
      check (    Nm_taken.the_Item    (the_Taken).all = 11
             and Nm_taken.the_pointer (the_Taken).all = 12,        "so is one which has the name of a type which the package of every class declares");
      check (Nm_taken.the_layouts (the_Taken).all = 13,            "and one which has the name of the module");
      check (Nm_taken.plain (the_Taken).all = 14,                  "a member which takes no such name has no prefix");

      Nm_taken.the_nm_mode (the_Taken).all := Nm_taken.Nm_slow;
      Nm_taken.the_layouts (the_Taken).all := 30;
      check (nm_sum (the_Taken) = 3 + 11 + 12 + 30 + 14,           "what is written through them is what C++ reads");

      Nm_taken.delete (the_Taken);
   end Members_whose_Function_would_take_a_Name_of_the_Package;

   --  A derived class which C++ alone makes: each member which it adds has the functions which the core gives a member
   --  of a type extension, and no other. (Until 2026-12-18 it had a second, which returned a pointer to the member and
   --  was named after its component, 'level_storage (Object)'.)
   --
   the_Members_of_a_derived_Class_which_Cpp_alone_makes :
   declare
      use type interfaces.C.long,
               interfaces.C.char;

      the_Derived : constant Nm_derived.Pointer := Nm_derived.new_Item;
   begin
      check (    Nm_derived.mark  (the_Derived) = 'm'
             and Nm_derived.level (the_Derived) = 21
             and Nm_derived.wide  (the_Derived) = 22,              "a member of a derived class which C++ alone makes is read by its function");
      Nm_derived.set_level (the_Derived.all, 40);
      Nm_derived.set_wide  (the_Derived.all, 50);
      check (nm_derived_sum (the_Derived) = 2 + 40 + 50,           "and set by the other, where C++ reads it");

      Nm_derived.delete (the_Derived);
   end the_Members_of_a_derived_Class_which_Cpp_alone_makes;

   bit_fields_of_fixed_Widths :
   declare
      use type interfaces.Unsigned_32,
               interfaces.Unsigned_16,
               interfaces.Integer_64;

      the_Marked : aliased Marked.Item;
   begin
      --  The range of a bit-field is written as the numbers which bound it, which are of any integer type. (Until
      --  2026-11-29 it was a power of two less one, an expression of the type of the member, and a spec sees the
      --  operators of the types of 'Interfaces.C' alone: a 'uint32_t' of one bit did not compile.)
      --
      mark (the_Marked'unchecked_Access);

      check (bytes (Marked.Item'Size) = size_of_marked,            "a structure with bit-fields of fixed widths has the size of C");
      check (the_Marked.kind = 1 and the_Marked.emphasis = 0,      "Ada reads two of 'uint32_t', of a bit each");
      check (the_Marked.level = 21 and the_Marked.grade = 6,       "one of 'uint16_t' and one of 'unsigned short'");
      check (the_Marked.wide = -5,                                 "and one of 'int64_t', which is wider than an 'int' and holds a negative number");
      check (the_Marked.after = 9,                                 "and the member after them is in its place");

      the_Marked.level := 30;
      the_Marked.wide  := -1_000;
      check (marked_sum (the_Marked'unchecked_Access) = 1 + 30 + 6 - 1_000 + 9,
                                                                   "C reads what Ada wrote into them");
   end bit_fields_of_fixed_Widths;

   members_of_nameless_types_whose_types_two_classes_name :
   declare
      use type Spool.Wind,
               layouts.Reel_Wind;

      the_Reel : aliased Reel.Item;
   begin
      --  'Spool' and 'Reel' each declare a 'Length' and a 'Wind', and 'Reel' has members of nested types with no name
      --  which are of its own. (Until 2026-12-05 each was given the type of 'Spool', which the module knew by the name
      --  alone: an 'int' where C++ has a 'double'. The layout check of the wrapper refused the structures, whose sizes
      --  differ, and the union was bound wrongly with no warning.)
      --
      check (bytes (Reel.Item'Object_Size) = size_of_reel,         "a class with such members has the size of C++");

      fill_reel (the_Reel'unchecked_Access);
      check (the_Reel.either.span = 1.5,                           "a member of a union with no name, of a typedef of its class which another class has by that name, is a 'double'");
      check (the_Reel.both.low = 2.5 and the_Reel.both.high = 3.5, "the members of a structure with no name likewise");
      check (the_Reel.more.wind = Anticlockwise,                   "one of an enumeration of its class, which another class has by that name");
      check (the_Reel.more.at_high.all = 3.5,                      "a pointer to the typedef");
      check (the_Reel.more.pair (0) = 4.5 and the_Reel.more.pair (1) = 5.5,
                                                                   "and an array of it");
      check (the_Reel.rest.whole = 6 and the_Reel.rest.first = Spool.Clockwise,
                                                                   "and those which name the types of the other class are of them");

      the_Reel.both.low     := 10.0;
      the_Reel.more.pair (1) := 20.0;
      check (reel_sum (the_Reel'unchecked_Access) = 1.5 + 10.0 + 3.5 + 4.5 + 20.0 + 6.0,
                                                                   "C++ reads what Ada wrote to them");
   end members_of_nameless_types_whose_types_two_classes_name;

   members_of_typedefs_of_an_Enumeration :
   declare
      use type Standard.layouts.Dial.Turn;

      the_Dial : aliased Standard.layouts.Dial.Item;
   begin
      --  'Dial' has a member of each of three typedefs of its enumeration: 'typedef Turn way;', 'typedef enum Turn
      --  sense;' and 'typedef sense bearing;'. (Until 2026-12-05 the second was made nowhere, and the third was a
      --  structure which is declared and not defined, and so was the second from then on: 'turned' took an address.
      --  And of two typedefs which the members of a record are of, one was declared after the record.)
      --
      fill_dial (the_Dial'unchecked_Access);
      check (Standard.layouts.Dial.Item'Object_Size / 8 = Integer (size_of_dial),
                                                                   "a class with members of typedefs of its own enumeration has the size of C++");
      check (the_Dial.a = Standard.layouts.Dial.Rightward and the_Dial.b = Standard.layouts.Dial.Leftward and the_Dial.c = Standard.layouts.Dial.Rightward and the_Dial.after = 9,
                                                                   "each such member is of the enumeration, by its name, by its keyword, and through a typedef of that");
      check (turned (the_Dial.c) = Standard.layouts.Dial.Leftward, "and a function takes one typedef and returns another");
   end members_of_typedefs_of_an_Enumeration;

   members_which_are_Handles :
   declare
      use type Standard.layouts.Pointers.casing_s_Pointer,
               Standard.layouts.Pointers.lining_s_Pointer;

      the_Fitted : aliased Standard.layouts.Fitted.Item;
   begin
      --  'casing' is 'typedef struct casing_s *casing;', of a structure which the tool is never shown, and 'lining_s'
      --  is named by its keyword in the member alone. (Until 2026-12-05 the first was an address, of a class whose
      --  size is not known, so that 'Fitted' lost its layout; the second was a type which is not known, so that
      --  'lining_soft' was left out. Found by 'png_image' of libpng.)
      --
      fill_fitted (the_Fitted'unchecked_Access);
      check (Standard.layouts.Fitted.Item'Object_Size / 8 = Integer (size_of_fitted),
                                                                   "a class whose members are handles of structures which are not defined is one which Ada declares, of the size of C++");
      check (the_Fitted.width = 5 and the_Fitted.tag = 't',        "the members beside them are where C++ has them");
      check (the_Fitted.shell /= null and then casing_thick (Standard.layouts.casing.Item (the_Fitted.shell)) = 2,
                                                                   "a member which is a handle is the pointer which C++ set, and a function takes it");
      check (lining_soft (Standard.layouts.Pointers.lining_s_Pointer (the_Fitted.inner)) = 8 and lining_soft (the_lining) = 8,
                                                                   "and so is one of a structure which is named by its keyword alone");
   end members_which_are_Handles;

   integers_of_the_Size_of_an_Address :
   declare
      use type swig.intptr_t,
               swig.uintptr_t,
               interfaces.C.long;

      the_Reach    : aliased Reach.Item;
      the_Spanning : aliased Spanning.Item := Spanning.construct;
      the_Trailing : aliased Trailing.Item := Trailing.construct;
   begin
      --  The layout of each of these is worked out by the tool, which must then know the size of each member. (Until
      --  2026-12-11 it did not know that of an 'intptr_t' or a 'uintptr_t', and each was a class which C++ alone
      --  makes: Ada could declare no object of it, and read no member.)
      --
      fill_reach (the_Reach'unchecked_Access);

      check (bytes (Reach.Item'Size) = size_of_reach,              "a structure with bit-fields of 'uintptr_t' and 'intptr_t' has the size of C");
      check (the_Reach.low = 15 and the_Reach.mid = -16,           "Ada reads one of 'uintptr_t' which is all ones, with no sign, and one of 'intptr_t' which is its least");
      check (the_Reach.high = 16#FF_FFFF_FFFF#,                    "one of forty bits holds what an 'int' does not");
      check (the_Reach.after = 9,                                  "and the member after them is in its place");

      the_Reach.mid  := 7;
      the_Reach.high := 16#30_0000_0000#;
      check (reach_sum (the_Reach'unchecked_Access) = 15 + 7 + 3 + 9,
                                                                   "C reads what Ada wrote into them");

      check (Spanning.Item'Object_Size / 8 = Integer (size_of_spanning),
                                                                   "a class which is derived from one with virtual functions, with members of both, is one which Ada declares, of the size of C++");
      check (Spanning.back (the_Spanning'Access) = -3 and Spanning.forth (the_Spanning'Access) = 4,
                                                                   "whose members are what its constructor set");
      Spanning.set_back (the_Spanning, -40);
      check (spanning_sum (the_Spanning'unchecked_Access) = -40 + 4 + Character'Pos ('c') + Character'Pos ('d'),
                                                                   "and C++ reads what Ada wrote");

      check (Trailing.Item'Object_Size / 8 = Integer (size_of_trailing),
                                                                   "a class whose base ends in a 'uintptr_t' and a tail which it uses has the size of C++");
      check (the_Trailing.d = 'd' and the_Trailing.behind = -9,    "its members are where C++ has them: one in the tail, and an 'intptr_t' after it");
      the_Trailing.behind := -90;
      check (trailing_sum (the_Trailing'unchecked_Access) = 7 - 90 + Character'Pos ('a') + Character'Pos ('d'),
                                                                   "and C++ reads what Ada wrote, with the base as its constructor made it");

      Spanning.destruct_0 (the_Spanning);
   end integers_of_the_Size_of_an_Address;

   a_member_of_each_Number :
   declare
      use type interfaces.C.long,
               interfaces.C.double,
               interfaces.C.long_double,
               interfaces.Integer_64,
               swig.intptr_t,
               swig.uintptr_t,
               swig.int128,
               swig.unsigned_int128;

      the_Every : aliased Every.Item := Every.construct;
   begin
      --  The class is laid out by the tool, from the size which it has for each number, and the wrapper holds each
      --  place against the compiler: it does not compile where one differs.
      --
      check (Every.Item'Object_Size / 8 = Integer (size_of_every), "a class with a member of each number of C and of its library has the size of C++");
      check (         the_Every.c    = 'c'
             and then the_Every.d    = 2.5
             and then the_Every.ld   = 3.5
             and then the_Every.i64  = -64
             and then the_Every.ip   = -28
             and then the_Every.up   = 30
             and then the_Every.i128 = -1280
             and then the_Every.u128 = 1281
             and then the_Every.last = 'z',                        "its members are where C++ has them, from the first to the last");

      the_Every.ip   := -128;
      the_Every.up   := 130;
      the_Every.i128 := -12800;
      check (every_sum (the_Every'unchecked_Access) = 2 + 4 + 5 + 6 + 7 + 8 + 12 + 13 + 14 + 15 - 8 + 20 - 16 - 22 - 32 - 64 + 8 + 64 + 16 - 128 + 32 + 130
                                                      - 12800 + 1281,
                                                                   "and C++ reads what Ada wrote into three of them, among the others");
   end a_member_of_each_Number;

   bit_fields_of_Characters :
   declare
      use type interfaces.C.long;

      the_Lettered : aliased Lettered.Item;
   begin
      --  A character has no number in Ada: a bit-field of one holds the characters of the positions which its bits
      --  allow, from the first. (Until 2026-12-11 it was written with no range, and its record did not compile.)
      --
      fill_lettered (the_Lettered'unchecked_Access, kind => 5, mark => 2);

      check (bytes (Lettered.Item'Size) = size_of_lettered,        "a structure with bit-fields of the character types has the size of C");
      check (         the_Lettered.flag = char'Val (1)
             and then the_Lettered.kind = char'Val (5),            "Ada reads two of 'char', each the character of the position which its bits are");
      check (         the_Lettered.wide = wchar_t'Val (9)
             and then the_Lettered.unit = char16_t'Val (12),       "one of 'wchar_t' and one of 'char16_t'");
      check (the_Lettered.point = char32_t'Val (16#10_FFFF#),      "one of 'char32_t', of twenty-one bits, which holds the last character of Unicode");
      check (         the_Lettered.mark  = char'Val (2)
             and then the_Lettered.after = 9,                      "one of a typedef of 'char', and the member after them is in its place");

      the_Lettered.kind  := char'Val (6);
      the_Lettered.point := char32_t'Val (16#1_F600#);
      check (lettered_sum (the_Lettered'unchecked_Access) = 1 + 6 + 9 + 12 + 16#1_F600# + 2 + 9,
                                                                   "C reads what Ada wrote into them");
   end bit_fields_of_Characters;

   members_of_typedefs_of_Numbers :
   declare
      use type interfaces.C.long;

      the_Renamed : aliased Renamed.Item := Renamed.construct;
      the_Units   : aliased Units.Item;
   begin
      --  The tool has the type of a typedef of a number as a subtype of the type of that number, and that as a subtype
      --  of another where Ada derives it: the size is that of the first which it knows. (Until 2026-12-11 it asked the
      --  typedef and the last alone, and took a typedef of 'char16_t' for 32 bits and one of 'long double' for 64.)
      --
      check (Renamed.Item'Object_Size / 8 = Integer (size_of_renamed),
                                                                   "a class with members of typedefs of 'char16_t', 'long double' and the wide characters, whose layout is worked out, has the size of C++");
      check (         the_Renamed.u     = char16_t'Val (Character'Pos ('u'))
             and then the_Renamed.v (1) = char16_t'Val (Character'Pos ('w'))
             and then the_Renamed.k     = 'k',                     "a member of a typedef of 'char16_t' is of sixteen bits, as is each element of an array of a typedef of that");
      check (         the_Renamed.big = 2.5
             and then the_Renamed.d   = 'd',                       "one of a typedef of 'long double' is of its size, and the member after it is in its place");
      check (         the_Renamed.w = wchar_t'Val (Character'Pos ('w'))
             and then the_Renamed.p = char32_t'Val (Character'Pos ('p'))
             and then the_Renamed.l = 'l',                         "as are those of typedefs of 'wchar_t', 'char32_t' and 'char'");

      the_Renamed.u   := char16_t'Val (16#20AC#);
      the_Renamed.big := 10.0;
      check (renamed_sum (the_Renamed'unchecked_Access) =   16#20AC# + Character'Pos ('v') + Character'Pos ('w') + 20
                                                          + Character'Pos ('w') + Character'Pos ('p') + Character'Pos ('l'),
                                                                   "and C++ reads what Ada wrote into two of them, among the others");

      fill_units (the_Units'unchecked_Access);

      check (bytes (Units.Item'Size) = size_of_units,              "a structure with bit-fields of a typedef of 'char16_t' has the size of C++");
      check (         the_Units.a = char16_t'Val (9)
             and then the_Units.b = char16_t'Val (600)
             and then the_Units.c = char16_t'Val (21)
             and then the_Units.after = 5,                         "Ada reads each, the last of which begins the next unit of sixteen bits");

      the_Units.c := char16_t'Val (30);
      check (units_sum (the_Units'unchecked_Access) = 9 + 600 + 30 + 5,
                                                                   "and C++ reads what Ada wrote into that one");
   end members_of_typedefs_of_Numbers;

   classes_whose_default_Constructor_a_constant_Member_deletes :
   declare
      use type interfaces.C.short,
               interfaces.C.size_t;

      the_Text     :          interfaces.C.Strings.chars_ptr := interfaces.C.Strings.new_String ("hello");
      the_Prefixed : constant Prefixed.Pointer               := prefixed_made (the_Text);
      the_Sealed   : constant Sealed.Item                    := sealed_made (10);
      my_Sealed    : aliased  Sealed.Item                    := (k => [1, 2, 3],   v => 4);
      the_Gridded  : constant Gridded.Item                   := gridded_made;
      the_Typed    : constant By_typedef.Item                := typedef_made;
      the_Labelled : constant By_array_typedef.Item          := labelled_made;
      the_Toned    : constant Toned.Item                     := toned_made;
      the_Titled   : aliased  Titled.Item                    := titled_made;
      the_Braced   : constant Braced.Item                    := Braced.construct;
      the_Scoped   : constant Scoped.Item                    := Scoped.construct;
      the_Aimed    : constant Aimed.Item                     := Aimed.construct;
   begin
      --  C++ makes no default constructor for a class with a constant member which has no value, so the binding has
      --  none for it: an object comes from C++, or is one which Ada declares and gives its values. (Until 2026-12-18 a
      --  constant was seen only where its member has no declarator and its type says 'const' itself: the wrapper of
      --  each of the first seven called a constructor which C++ has deleted, and did not compile.)
      --
      check (         bytes (Prefixed.Item'Object_Size)         = size_of_constant (1)
             and then bytes (Sealed.Item'Object_Size)           = size_of_constant (2)
             and then bytes (Gridded.Item'Object_Size)          = size_of_constant (3)
             and then bytes (By_typedef.Item'Object_Size)       = size_of_constant (4)
             and then bytes (By_array_typedef.Item'Object_Size) = size_of_constant (5)
             and then bytes (Toned.Item'Object_Size)            = size_of_constant (6)
             and then bytes (Titled.Item'Object_Size)           = size_of_constant (7),
                                                                   "each structure with a constant member which has no value has the size of C++");

      check (         the_Prefixed.size = 5
             and then prefixed_char (the_Prefixed, 1) = Character'Pos ('e'),
                                                                   "C++ makes a structure which ends in an array of constants of no length, and Ada reads it");
      check (int (the_Prefixed.data'Position) = prefixed_place,    "whose array is where C++ has it");

      check (         the_Sealed.k (0) = 10
             and then the_Sealed.k (2) = 12
             and then the_Sealed.v     = 13,                       "one with an array of constants of a length is returned by value");
      check (         sealed_sum   (my_Sealed'unchecked_Access) = 1 + 2 + 3 + 4
             and then sealed_taken (my_Sealed)                  = 1 + 2 + 3 + 4,
                                                                   "and C++ reads one which Ada made, by a pointer and by value");
      check (         the_Gridded.g (1, 0) = 3
             and then the_Gridded.after    = 'g',                  "so it is with an array of two dimensions");
      check (         the_Typed.t       = 11
             and then the_Typed.row (1) = 13
             and then the_Typed.v       = 14,                      "with a member and an array of a typedef of a constant type");
      check (         the_Labelled.label (0) = 'a'
             and then the_Labelled.label (2) = 'c'
             and then the_Labelled.v         = 15,                 "with a member of a typedef of an array of constants");
      check (         the_Toned.tones (0) = dull
             and then the_Toned.tones (1) = vivid
             and then the_Toned.last      = vivid,                 "with constants of an enumeration");
      check (         titled_length (the_Titled'unchecked_Access) = 3 + 3 + 2
             and then String'(interfaces.C.Strings.Value (the_Titled.titles (1))) = "two",
                                                                   "and with constant pointers");

      --  A class of which C++ does make the constructor has it. (Until 2026-12-18 'Braced' and 'Scoped' had none: a
      --  value in braces was taken for no value, and a typedef of a constant type for a member.)
      --
      check (         the_Braced.j     = 5
             and then the_Braced.k (0) = 6
             and then the_Braced.k (1) = 7
             and then the_Braced.v     = 8,                        "a class whose constants each have a value, one of them in braces, has its constructor");
      check (the_Scoped.v = 9,                                     "so has one which declares a typedef of a constant type");
      check (the_Aimed.count = 2,                                  "and one which holds pointers to constants");

      prefixed_freed (the_Prefixed);
      interfaces.C.Strings.free (the_Text);
   end classes_whose_default_Constructor_a_constant_Member_deletes;

   classes_whose_default_Constructor_what_they_hold_deletes :
   declare
      use type Needing.Pointer;

      a_Needing     : constant Needing.Item            := Needing.construct (5);
      the_Holding   : constant Holding.Item            := holding_made (3);
      my_Holding    : aliased  Holding.Item            := (n => a_Needing,   after => 6);
      the_Two       : constant Holding_two.Item        := two_made;
      the_Refused   : constant Holding_refused.Pointer := refused_made;
      the_Sealed    : constant Holding_sealed.Item     := sealed_held;
      the_Below     : constant Below_sealed.Item       := sealed_below;
      the_Deep      : aliased  Below_deep.Item         := deep_made (1);
      the_Instance  : constant Holding_instance.Item   := instance_made;
      the_Array     : constant Holding_array.Item      := array_made;
      the_Anonymous : constant Holding_anonymous.Item  := anonymous_made;
      the_Unnamed   : constant Holding_unnamed.Item    := unnamed_made;

      the_Valued    : constant Valued.Item             := Valued.construct;
      the_Own       : constant Its_own.Item            := Its_own.construct;
      below_Own     : constant Below_its_own.Item      := Below_its_own.construct;
      holding_Own   : constant Holding_its_own.Item    := Holding_its_own.construct;
      the_Guarded   : constant Below_guarded.Item      := Below_guarded.construct;
      the_Pointing  : constant Pointing_to.Item        := Pointing_to.construct;
      the_Defaulted : constant Holding_defaulted.Item  := Holding_defaulted.construct;
      the_Plain     : constant Left_plain.Item         := Left_plain.construct;
      the_Kept      : constant Holding_kept.Item       := Holding_kept.construct;
      the_Any       : constant Holding_any.Item        := Holding_any.construct;
      the_Plainly   : constant Holding_plain.Item      := Holding_plain.construct;
   begin
      --  C++ makes no default constructor for a class which holds an object of a class that cannot be made with no
      --  argument, or which is derived from one, so the binding has none for it: an object comes from C++, or is one
      --  which Ada declares and gives its members. (Until 2026-12-18 each of these classes was given one, which the
      --  wrapper called, and the wrapper did not compile; nor did that of a function which takes or returns one by
      --  value, as its object was made with no argument.)
      --
      check (         bytes (Holding.Item'Object_Size)          = size_of_holding (1)
             and then bytes (Holding_two.Item'Object_Size)      = size_of_holding (2)
             and then bytes (Holding_refused.Item'Object_Size)  = size_of_holding (3)
             and then bytes (Holding_sealed.Item'Object_Size)   = size_of_holding (4)
             and then bytes (Below_sealed.Item'Object_Size)     = size_of_holding (5)
             and then bytes (Below_deep.Item'Object_Size)       = size_of_holding (6)
             and then bytes (Holding_instance.Item'Object_Size) = size_of_holding (7)
             and then bytes (Holding_array.Item'Object_Size)    = size_of_holding (8),
                                                                   "each class which holds what cannot be made with no argument has the size of C++");

      check (         the_Holding.n.held = 3
             and then the_Holding.after  = 4,                      "a class which holds an object whose constructor takes an argument is returned by value");
      check (         holding_sum   (my_Holding'unchecked_Access) = 56
             and then holding_taken (my_Holding)                  = 56,
                                                                   "and C++ reads one which Ada made, by a pointer and by value");
      check (         the_Two.pair (0).held = 21
             and then the_Two.pair (1).held = 22,                  "so it is with one which holds an array of them");
      check (         the_Refused.r.d = 31
             and then the_Refused.v   = 32,                        "with one which holds an object whose default constructor is deleted");
      check (         the_Sealed.s.k (2) = 43
             and then the_Sealed.s.v     = 44
             and then the_Sealed.n       = 45,                     "with one which holds a class that a constant member leaves with none");
      check (         the_Below.Sealed.k (0) = 51
             and then the_Below.Sealed.v     = 54
             and then the_Below.m            = 55,                 "and with one which is derived from that class");
      check (         the_Deep.Holding_deep.h.n.held = 1
             and then the_Deep.Holding_deep.h.after  = 2
             and then the_Deep.Holding_deep.z        = 3
             and then the_Deep.y                     = 4,          "a class which is derived from one that holds one that holds such an object is returned by value");

      the_Deep.y := 9;

      check (         deep_sum   (the_Deep'unchecked_Access) = 1239
             and then deep_taken (the_Deep)                  = 1239,
                                                                   "and C++ reads what Ada wrote into it, by a pointer and by value");
      check (         the_Instance.k.item.held = 61
             and then the_Instance.k.count     = 62,               "so it is with one which holds an instance of a template that is named after it");
      check (         the_Array.a (0).held = 71
             and then the_Array.a (1).held = 72
             and then array_taken (the_Array) = 7172,              "and with one which holds a 'std::array' of such objects");
      check (         the_Anonymous.anonymous_1.n.held = 81
             and then the_Anonymous.z                  = 82,       "with one which holds such an object in an anonymous union");
      check (         the_Unnamed.s.n.held = 91
             and then the_Unnamed.s.j      = 92
             and then the_Unnamed.z        = 93,                   "and with one which holds it in a structure with no name");

      --  A class of which C++ does make the default constructor has it.
      --
      check (         the_Valued.n.held = 5
             and then the_Valued.m.held = 6
             and then the_Valued.v      = 7,                       "a class which gives each such member a value has its constructor");
      check (the_Own.n.held = 8,                                   "so has one which declares a constructor that makes the member");
      check (         below_Own.Its_own.n.held = 8
             and then below_Own.z              = 9
             and then holding_Own.o.n.held     = 8
             and then holding_Own.w            = 10,               "and a class which is derived from that one, or holds it");
      check (         the_Guarded.Guarded.g = 4
             and then the_Guarded.q         = 11,                  "a class whose base has a protected default constructor has its own");
      check (         the_Pointing.p = null
             and then the_Pointing.v = 12,                         "so has one with a pointer to a class which cannot be made with no argument");
      check (the_Defaulted.d.sum = 14,                             "one which holds a class whose constructor has a default for each argument");
      check (the_Plain.n = 15,                                     "one which leaves its constructor to the compiler, where nothing deletes it");
      check (the_Kept.v = 16,                                      "one which holds an instance of a template of no such member");
      check (         the_Any.t.a = 17
             and then the_Any.v   = 18,                            "one which holds a class whose constructor takes any arguments");
      check (the_Plainly.v = 19,                                   "and one which holds an anonymous union and a structure with no name of numbers");

      refused_freed (the_Refused);
   end classes_whose_default_Constructor_what_they_hold_deletes;

   unions_whose_default_Constructor_a_Member_deletes :
   declare
      the_Start    : constant Either_start.Item    := start_made;
      my_Start     : aliased  Either_start.Item    := (union_Variant => Either_start.s_variant,   s => Starting.construct);
      the_Two      : constant Either_two.Item      := two_started;
      the_Tinted   : aliased  Tinted_by.Item       := tinted_made;
      the_Held     : constant Held_union.Item      := held_made;
      the_Holding  : constant Holding_either.Item  := either_held;

      the_Bare     : aliased  Either_bare.Item     := Either_bare.construct;
      the_Valued   : constant Either_valued.Item   := Either_valued.construct;
      the_Declared : constant Either_declared.Item := Either_declared.construct;
      the_Pointer  : aliased  Either_pointer.Item  := Either_pointer.construct;
      the_Plain    : aliased  Either_plain.Item    := Either_plain.construct;
      the_Tint     : constant Tinted_plain.Item    := Tinted_plain.construct;
   begin
      --  A union is made as none of its members is, so C++ makes no default constructor for one which holds an object
      --  whose own default constructor does something, and the binding has none for it: an object comes from C++, or
      --  is one which Ada declares and gives a member. (Until 2026-12-18 each of these was given one, which the
      --  wrapper called, and the wrapper did not compile.)
      --
      check (         bytes (Either_start.Item'Object_Size)   = size_of_either (1)
             and then bytes (Either_preset.Item'Object_Size)  = size_of_either (2)
             and then bytes (Either_two.Item'Object_Size)     = size_of_either (3)
             and then bytes (Either_lower.Item'Object_Size)   = size_of_either (4)
             and then bytes (Either_having.Item'Object_Size)  = size_of_either (5)
             and then bytes (Either_unnamed.Item'Object_Size) = size_of_either (6)
             and then bytes (Tinted_by.Item'Object_Size)      = size_of_either (7)
             and then bytes (Held_union.Item'Object_Size)     = size_of_either (8)
             and then bytes (Holding_either.Item'Object_Size) = size_of_either (9),
                                                                   "each union which holds an object that its own constructor makes has the size of C++");

      check (the_Start.s.s = 8,                                    "a union which holds an object with a constructor of its own is returned by value");
      check (start_taken (my_Start) = 8,                           "and C++ reads one which Ada made of an object that C++ constructed");

      start_set (my_Start'unchecked_Access, 21);

      check (my_Start.i = 21,                                      "and Ada reads the other member of it, which C++ wrote");
      check (         the_Two.two (0).s = 8
             and then the_Two.two (1).s = 8,                       "so it is with a union which holds an array of such objects");
      check (         the_Tinted.anonymous_1.rgb.s = 8
             and then the_Tinted.z                 = 5
             and then tinted_sum (the_Tinted'unchecked_Access) = 85,
                                                                   "with a class which holds such an object in an anonymous union");
      check (         the_Held.u.s.s = 8
             and then the_Held.z     = 7,                          "with one whose member is a union with no name which holds one");
      check (         the_Holding.e.s.s = 8
             and then the_Holding.z     = 6,                       "and with a class which holds a union that has no default constructor");

      --  A union of which C++ does make the default constructor has it.
      --
      the_Bare.b.b       := 31;
      the_Pointer.l      := 32;
      the_Plain.a        := [33, 34];

      check (         the_Bare.i        = 31
             and then the_Pointer.l     = 32
             and then the_Plain.s.x     = 33
             and then the_Plain.s.y     = 34
             and then the_Plain.two (1).b = 34,                    "a union of a class with nothing to do, of a pointer, or of arrays of numbers has its constructor");
      check (the_Valued.i = 3,                                     "so has one which gives a member its value, whatever its other member is");
      check (the_Declared.i = 2,                                   "and one which declares a constructor");
      check (the_Tint.s.s = 8,                                     "a class with an anonymous union of numbers makes its other member");
   end unions_whose_default_Constructor_a_Member_deletes;

   unions_which_Cpp_constructs :
   declare
      the_Told    : constant Told.Pointer         := Told.new_Item;
      a_Result    : constant Told.Pointer         := Told.new_Item;
      the_Texted  : constant Texted.Pointer       := Texted.new_Item;
      the_Kinded  : constant Kinded.Pointer       := Kinded.new_Item;
      the_Holding : constant Holding_told.Pointer := Holding_told.new_Item;
      the_Untold  : constant Untold.Pointer       := untold_at;

      the_Default : constant Told_default.Item    := Told_default.construct;
      the_Within  : aliased  Closing_within.Item;
      Before      :          interfaces.C.int;
   begin
      --  A union which declares a destructor, or holds an object of a class which does, is one which C++ constructs,
      --  and passes and returns through a hidden pointer. No record of Ada is such a union, so C++ alone makes an
      --  object of it, and of a class which holds one: Ada has a pointer, and reaches a member by a function which
      --  returns a pointer to it. (Until 2026-12-18 a union was never asked: the spec of one which holds such an
      --  object did not compile, and one which declares a destructor was passed and returned as a union of C is.)
      --
      check (         Told.i (the_Told).all    = 7
             and then Told.doubled (the_Told.all) = 14,            "a union which declares its destructor is made by C++, and its member is reached by a function");

      Told.i (the_Told).all := 8;

      check (         told_read  (the_Told)     = 8
             and then told_taken (the_Told.all) = 8,               "and C++ reads what Ada wrote into it, by a pointer and by value");

      Told.destruct (a_Result.all);
      told_made (Result => a_Result);

      check (Told.i (a_Result).all = 7,                            "and returns one by value into an object of the caller");

      Before := closed;
      Told.delete (the_Told);
      Told.delete (a_Result);

      check (closed = Before + 20,                                 "'delete' of such a union runs the destructor which it declares");
      check (Texted.length (the_Texted.all) = 4,                   "so it is with a union which holds a string of the standard library");

      Before := closed;
      Texted.delete (the_Texted);

      check (closed = Before + 1000,                               "whose destructor 'delete' runs");
      check (         Kinded.number (the_Kinded.all) = 1.5
             and then Kinded.kind (the_Kinded).all   = 2,          "and with a class which holds such an object in an anonymous union");

      Before := closed;
      Kinded.delete (the_Kinded);

      check (closed = Before + 100,                                "whose destructor 'delete' runs too");
      check (         Told.i (Holding_told.t (the_Holding)).all = 7
             and then Holding_told.z (the_Holding).all          = 9,
                                                                   "a class which holds such a union is made by C++, and its union is reached by a function");

      Before := closed;
      Holding_told.delete (the_Holding);

      check (closed = Before + 10,                                 "and its destructor runs that of the union");

      --  Where such a union leaves its destructor to the compiler, C++ deletes it, as that of each class which holds
      --  the union: none has 'delete' or 'destruct', and an object comes from C++. (Until 2026-12-18 each was given
      --  both, and the wrapper did not compile.)
      --
      check (         Untold.c (the_Untold).d  = 4
             and then untold_read (the_Untold) = 4,                "a union whose destructor C++ deletes comes from C++, and its member is reached");

      Untold.c (the_Untold).d := 6;

      check (untold_read (the_Untold) = 6,                         "and C++ reads what Ada wrote into it");

      --  A union which C++ does not construct is the unchecked union which it was, and has its destructor.
      --
      the_Within.anonymous_1.a := 3;

      check (         the_Default.i            = 0
             and then the_Within.c.d           = 4
             and then the_Within.anonymous_1.a = 3,                "a union of a pointer and a number, and an anonymous union of numbers beside an object, are records");
   end unions_which_Cpp_constructs;

   classes_which_hold_what_the_standard_Library_does_not_make :
   declare
      the_Wrapping : constant Wrapping.Pointer       := wrapping_at;
      the_Paired   : constant Paired_plain.Pointer   := Paired_plain.new_Item;
      the_Pointing : constant Pointing_wrapping.Item := Pointing_wrapping.construct;
   begin
      --  A class of the standard library is made as the standard has it: a 'std::reference_wrapper' has no default
      --  constructor, and a 'std::pair' or a 'std::tuple' has none where an argument of it has none, so a class which
      --  holds one, or is derived from one, has none either. (Until 2026-12-18 each was given a constructor, which
      --  the wrapper called, and the wrapper did not compile.)
      --
      check (         Wrapping.v (the_Wrapping).all = 3
             and then wrapping_read (the_Wrapping)  = 43,          "a class which holds a 'std::reference_wrapper' comes from C++, and is read");

      Wrapping.v (the_Wrapping).all := 5;

      check (wrapping_read (the_Wrapping) = 45,                    "and C++ reads what Ada wrote into it");
      check (         Paired_plain.v (the_Paired).all = 5
             and then paired_read (the_Paired)        = 5,         "a class which holds a pair of numbers keeps its constructor");
      check (the_Pointing.v = 6,                                   "and so does one with a pointer to a 'std::reference_wrapper'");

      Paired_plain.delete (the_Paired);
   end classes_which_hold_what_the_standard_Library_does_not_make;

   members_which_a_Function_reaches :
   declare
      the_Shaped : constant Shaped.Pointer := Shaped.new_Item;
      the_Kinded : constant Kinded.Pointer := Kinded.new_Item;
      the_Veiled : constant Veiled.Pointer := Veiled.new_Item;
      the_Vault  : constant Vault.Pointer  := Vault.new_Item;

      use type system.Address;
   begin
      --  The members of an anonymous union or structure are those of the class, for C++, so a class which C++ alone
      --  makes has a function for each, which returns a pointer to it, as for any other member. (Until 2026-12-18 it
      --  had none: the union is a class with no name of C++, which had a pointer and nothing else.)
      --
      check (         Shaped.w (the_Shaped).all   = 3
             and then Shaped.h (the_Shaped).all   = 4
             and then Shaped.tag (the_Shaped).all = 6,             "the members of an anonymous structure of a class which C++ alone makes are reached by functions");
      check (         Shaped.a (the_Shaped).all = 1
             and then Shaped.b (the_Shaped).all = 2,               "and those of a structure within an anonymous union");

      Shaped.h (the_Shaped).all := 5;
      Shaped.b (the_Shaped).all := 7;

      check (         Shaped.area   (the_Shaped.all) = 15
             and then Shaped.pair (the_Shaped.all) = 17,           "and C++ reads what Ada wrote through them");

      Shaped.l (the_Shaped).all := 0;

      check (Shaped.pair (the_Shaped.all) = 0,                     "a member of the union is written over the structure which it shares its place with");
      check (         Kinded.d (the_Kinded).all = 1.5
             and then Kinded.c (the_Kinded).all'Address = Kinded.d (the_Kinded).all'Address,
                                                                   "the members of an anonymous union which C++ constructs are reached too, each at the place of the union");

      Kinded.d (the_Kinded).all := 2.5;

      check (Kinded.number (the_Kinded.all) = 2.5,                 "and written");
      check (         Veiled.shown (the_Veiled).all = 4
             and then Veiled.told  (the_Veiled.all) = 8,           "a class with an anonymous union which is not public has the functions of its other members");

      --  A member whose class the binding cannot construct is storage alone, and is reached by a function too.
      --
      check (         Vault.held  (the_Vault).weight = 2.5
             and then Vault.coins (the_Vault).all    = 7,          "a member whose class the binding cannot construct is reached by a function");

      Vault.held (the_Vault).weight := 3.5;

      check (Vault.weight (the_Vault.all) = 3.5,                   "through which Ada writes into it");

      Shaped.delete (the_Shaped);
      Kinded.delete (the_Kinded);
      Veiled.delete (the_Veiled);
      Vault .delete (the_Vault);
   end members_which_a_Function_reaches;

   classes_which_a_Friend_makes :
   declare
      the_Friendly : aliased Friendly.Item         := Friendly.construct;
      the_Plainly  : aliased Plainly.Item          := Plainly.construct;
      the_Encloser : aliased Encloser.Item         := Encloser.construct;
      the_Inside   : aliased Inside.Item           := Inside.construct;
      the_Racked   : aliased Racked.Item           := Racked.construct;
      the_Holding  : aliased Holding_friendly.Item := Holding_friendly.construct;
   begin
      --  A class which is named a friend may make an object of a class whose constructor is not public, so C++ gives
      --  it its default constructor, and so with a class which is nested in the friend. (Until 2026-12-18 the parser
      --  kept no friend, and none of these was given a constructor.) The constructor of C++ made the member: its
      --  value is the one which that gives it.
      --
      check (         the_Friendly.b.v                             = 4
             and then the_Friendly.after                           = 6
             and then friendly_sum (the_Friendly'unchecked_Access) = 46,
                                                                   "a class which is named a friend makes its member, whose constructor is not public");
      check (         the_Plainly.b.v   = 4
             and then the_Plainly.after = 7,                       "and so does one which is named with no key of a class");
      check (         the_Inside.b.v        = 4
             and then the_Inside.after      = 8
             and then the_Encloser.held.b.v = 4
             and then the_Encloser.z        = 9,                   "a class which is nested in a friend, and the friend which holds it");
      check (racked_sum (the_Racked'unchecked_Access) = 18,        "a friend which holds an array of such objects");
      check (         the_Holding.f.b.v = 4
             and then the_Holding.z     = 11,                      "and a class which holds a friend");

      the_Friendly.b.v := 5;

      check (friendly_sum (the_Friendly'unchecked_Access) = 56,    "C++ reads what Ada wrote into such a member");
   end classes_which_a_Friend_makes;

   --  A friend which is a parameter of a template ('friend T;') is the class which the instance gives for it. (Until
   --  2026-12-18 it was taken for the name of a class, and neither of these was given a function which makes one.)
   --
   a_Friend_which_is_a_Parameter_of_a_Template :
   declare
      the_Holder : aliased  Key_holder.Item    := Key_holder.construct;
      the_Alone  : constant Key_alone .Pointer := Key_alone .new_Item;
   begin
      check (         the_Holder.keyed.key                  = 4
             and then key_sum (the_Holder'unchecked_Access) = 46,
                                                                   "a class which an instance of a template names its friend, by a parameter, makes its member");
      check (key_alone_sum (the_Alone) = 47,                       "and so where the instance has no name, and C++ alone makes the class");

      Key_alone.delete (the_Alone);
   end a_Friend_which_is_a_Parameter_of_a_Template;

   classes_below_a_Base_which_names_them_Friends :
   declare
      the_Descended : aliased Descended.Item         := Descended.construct;
      the_Scion     : aliased Scion.Item             := Scion.construct;
      the_Further   : aliased Further.Item           := Further.construct;
      the_Holding   : aliased Holding_descended.Item := Holding_descended.construct;
      Before        :         interfaces.C.int;
   begin
      --  A class which is derived from a class that names it a friend may use the constructor and the destructor of
      --  that base which are private. (Until 2026-12-18 the core, which keeps no friend and says whether a class
      --  below a base has a constructor, gave none of these one.)
      --
      check (         Descended.as_Founding (the_Descended).f        = 3
             and then the_Descended.d                                = 5
             and then descended_sum (the_Descended'unchecked_Access) = 35,
                                                                   "a class below a base which names it a friend, and whose constructor is private, is made");
      check (         the_Scion.s                            = 6
             and then scion_sum (the_Scion'unchecked_Access) = 36, "and so is one which declares its constructor, below a base whose destructor is private too");
      check (         the_Further.further                        = 7
             and then further_sum (the_Further'unchecked_Access) = 357,
                                                                   "a class below such a class is made as that is");
      check (         the_Holding.held.d = 5
             and then the_Holding.z      = 8,                      "and so is a class which holds one");

      Before := closed;
      Scion.destruct (the_Scion);

      check (closed = Before + 100,                                "the destructor of such a class is bound, and runs");
   end classes_below_a_Base_which_names_them_Friends;

   packed_Classes :
   declare
      the_Made     : constant Squeezed.Item := squeezed_made ('k', 5_000_000_000, 70);
      the_Own      : aliased  Squeezed.Item := (kind => 'a',   start => 1000,   id => 3);
      the_On_plain : aliased  On_plain.Item;
      the_On_tail  : aliased  On_tail .Item := On_tail.construct;
      the_Onward   : aliased  Onward  .Item;
      the_Nesting  : aliased  Nesting .Item;
      the_Worded   : aliased  Worded  .Item := Worded.construct;
      the_Tabled   : constant Tabled    .Pointer := Tabled    .new_Item;
      the_Holder   : constant Has_tabled.Pointer := Has_tabled.new_Item;
      the_Tabled_8 : aliased  Tabled_8.Item;     -- Which its constructor of C++ initialises.
   begin
      --  'Squeezed' is packed to one byte ('#pragma pack (push, 1)'): thirteen bytes. (Until 2026-12-18 the core
      --  handed no such pragma on, the record was of 24 bytes, and the check of the wrapper refused it.)
      --
      check (    Squeezed.Item'Object_Size / 8 = 13
             and size_of_squeezed (1)          = 13,               "a class which is packed to one byte is of the size of its members");
      check (the_Made.kind = 'k' and the_Made.start = 5_000_000_000 and the_Made.id = 70,
                                                                   "C++ returns one by value, and Ada reads each member where C++ has it");
      check (squeezed_taken (the_Own) = Character'Pos ('a') + 1003,
                                                                   "Ada makes one, which C++ takes by value");
      check (squeezed_read (the_Own'unchecked_Access) = Character'Pos ('a') + 1003,
                                                                   "and by a reference");
      Squeezed.advance (the_Own, 500);
      check (the_Own.start = 1500 and Squeezed.sum (the_Own) = Character'Pos ('a') + 1503,
                                                                   "its member functions read and write the object of Ada");

      --  A packed class with a base class. A base which is not packed is out of its alignment, and is storage, which
      --  'as_<base>' reaches; one which is packed itself is a component of its type.
      --
      on_plain_fill (the_On_plain'unchecked_Access);
      check (    On_plain.Item'Object_Size / 8 = Integer (size_of_squeezed (2))
             and the_On_plain.c = 'c',                             "a packed class which is derived from a plain structure has the size of C++, and its member after the whole of the base");
      check (On_plain.as_Roomy (the_On_plain).l = 1000 and On_plain.as_Roomy (the_On_plain).t = 't',
                                                                   "its base is reached, where C++ has it");
      the_On_plain.c := 'd';
      On_plain.as_Roomy (the_On_plain).l := 1;
      check (on_plain_sum (the_On_plain'unchecked_Access) = 1 + Character'Pos ('t') + Character'Pos ('d'),
                                                                   "and C++ reads what Ada writes of both");

      on_tail_fill (the_On_tail'unchecked_Access);
      check (    On_tail.Item'Object_Size / 8 = Integer (size_of_squeezed (3))
             and the_On_tail.c = 'c' and the_On_tail.i = 20,       "one whose base has a tail has its members in that tail, with nothing between them");
      the_On_tail.i := 21;
      check (on_tail_sum (the_On_tail'unchecked_Access) = 2000 + Character'Pos ('t') + Character'Pos ('c') + 21,
                                                                   "and C++ reads what Ada writes");

      onward_fill (the_Onward'unchecked_Access);
      check (    Onward.Item'Object_Size / 8 = Integer (size_of_squeezed (4))
             and the_Onward.Squeezed.start = 3000 and the_Onward.Squeezed.id = 30 and the_Onward.after = 'a',
                                                                   "a base which is packed itself is a component of its type");
      the_Onward.Squeezed.start := 3;
      check (onward_sum (the_Onward'unchecked_Access) = Character'Pos ('k') + 3 + 30 + Character'Pos ('a'),
                                                                   "which Ada writes");

      --  A template has the packing which holds where it is declared, wherever an instance of it is named.
      --
      check (    Slot_int   .Item'Object_Size / 8 = Integer (size_of_squeezed (5))
             and Slot_double.Item'Object_Size / 8 = Integer (size_of_squeezed (6))
             and Slot_int   .Item'Object_Size / 8 = 5,             "an instance of a packed template is packed, though it is named where nothing is");
      check (    Loose_int.Item'Object_Size / 8 = Integer (size_of_squeezed (7))
             and Under_8  .Item'Object_Size / 8 = Integer (size_of_squeezed (12)),
                                                                   "and one of a template which is not packed is not, though a packed class holds it");

      nesting_fill (the_Nesting'unchecked_Access);
      check (    Nesting.Item'Object_Size / 8 = Integer (size_of_squeezed (8))
             and the_Nesting.deep.m = 4000 and the_Nesting.nameless.n = 40 and the_Nesting.k = 5000,
                                                                   "the classes within a packed class are packed too, one with a name and one with none");
      the_Nesting.deep.m := 4;
      check (nesting_sum (the_Nesting'unchecked_Access) = Character'Pos ('c') + Character'Pos ('d') + 4 + Character'Pos ('e') + 40 + 5000,
                                                                   "and C++ reads what Ada writes into one");

      --  A member of a class which C++ constructs, out of its alignment, is storage, and the class is constructed in
      --  an object of Ada's all the same.
      --
      the_Worded.c := 'w';
      the_Worded.n := 7;
      check (    Worded.Item'Object_Size / 8 = Integer (size_of_squeezed (9))
             and worded_length (the_Worded'unchecked_Access) = Character'Pos ('w') + 7,
                                                                   "a packed class with a string is constructed by C++ in an object of Ada's, of its size");
      Worded.destruct (the_Worded);

      --  A class with virtual functions which is packed to one byte is of seventeen bytes, and is aligned as a byte
      --  is: no tagged type is, so C++ alone makes it. One which is packed to eight is as it is with no packing.
      --
      check (size_of_squeezed (10) = 17,                           "a class with virtual functions which is packed to one byte is no multiple of a pointer");
      check (    tabled_weighed (the_Tabled) = 3 + 4
             and Tabled.weight (the_Tabled)  = 3 + 4,              "C++ makes one, and Ada calls its virtual function");
      Tabled.l (the_Tabled).all := 40;
      check (tabled_weighed (the_Tabled) = 3 + 40,                 "a member of it is written through a function of the wrapper, where C++ has it");
      check (held_weighed (the_Holder) = Character'Pos ('h') + 3 + 4,
                                                                   "a class which holds one is made by C++ too");
      Tabled.l (Has_tabled.held (the_Holder)).all := 50;
      check (held_weighed (the_Holder) = Character'Pos ('h') + 3 + 50,
                                                                   "and the one which it holds is reached");
      Has_tabled.delete (the_Holder);
      Tabled    .delete (the_Tabled);

      check (    Tabled_8.Item'Object_Size / 8 = Integer (size_of_squeezed (11))
             and the_Tabled_8.c = interfaces.C.char'Val (5) and the_Tabled_8.l = 6,
                                                                   "a class with virtual functions which is packed to eight bytes is a tagged type of its size, which Ada declares");
      the_Tabled_8.l := 60;
      check (    the_Tabled_8.weight = 5 + 60
             and tabled_8_weighed (the_Tabled_8'unchecked_Access) = 5 + 60,
                                                                   "whose virtual function Ada and C++ both call");
   end packed_Classes;

   --  The layout which an attribute states: 'packed', and 'aligned' or 'alignas'. (Until 2026-12-18 neither was read,
   --  and '__attribute__' was a syntax error which ended the run.) 'packed' is of the members of a class alone.
   --
   attributed_Classes :
   declare
      the_Packed   : aliased  At_packed  .Item;
      the_Leading  : aliased  At_leading .Item;
      the_Class    : aliased  At_class   .Item := At_class.construct;
      the_Both     : aliased  At_both    .Item;
      the_Derived  : aliased  At_derived .Item := At_derived.construct;
      the_On_plain : aliased  At_on_plain.Item;
      the_On       : aliased  At_on      .Item;
      the_Holds    : aliased  At_holds   .Item := At_holds.construct;
      the_Text     : aliased  At_text    .Item := At_text.construct;
      the_Holder   : aliased  At_holder  .Item;
      the_Number   : aliased  interfaces.C.int := 41;
      the_Tabled   : constant At_tabled  .Pointer := At_tabled.new_Item;
      the_Refers   : constant At_refers  .Pointer := At_refers.new_Item (the_Number'unchecked_Access);
      the_Member   : aliased  At_member  .Item;
   begin
      at_packed_fill (the_Packed'unchecked_Access);
      check (    At_packed.Item'Object_Size / 8 = Integer (at_size_of (1))
             and At_packed.Item'Alignment       = Integer (at_alignment_of (1))
             and at_size_of (1)                 = 13
             and the_Packed.c = 'c' and the_Packed.l = 5_000_000_000 and the_Packed.i = 55,
                                                                   "a class which an attribute packs is of the size of its members, and is read");
      the_Packed.l := 5;
      check (at_packed_sum (the_Packed'unchecked_Access) = Character'Pos ('c') + 5 + 55,
                                                                   "and C++ reads what Ada writes");

      the_Leading.c := 'a';
      the_Leading.d := 2.5;
      check (    At_leading.Item'Object_Size / 8 = Integer (at_size_of (2))
             and At_leading.sum (the_Leading)    = Character'Pos ('a') + 2,
                                                                   "one whose attribute follows its keyword, whose member function reads the object of Ada");
      check (    At_class.Item'Object_Size / 8 = Integer (at_size_of (3))
             and the_Class.c = 'c' and the_Class.l = 9,            "and one which C++ constructs in an object of Ada's");

      --  An alignment, which 'alignas' or an attribute states, and both with a packing.
      --
      check (    At_aligned  .Item'Object_Size / 8 = Integer (at_size_of (4))
             and At_aligned  .Item'Alignment       = Integer (at_alignment_of (4))
             and At_aligned_8.Item'Object_Size / 8 = Integer (at_size_of (5))
             and At_aligned_8.Item'Alignment       = Integer (at_alignment_of (5))
             and at_alignment_of (4)               = 16,           "a class which 'alignas' or an attribute aligns is aligned so, and is of a multiple of it");

      at_both_fill (the_Both'unchecked_Access);
      check (    At_both.Item'Object_Size / 8 = Integer (at_size_of (6))
             and At_both.Item'Alignment       = Integer (at_alignment_of (6))
             and the_Both.l = 7_000_000_000 and the_Both.i = 77,   "one which is packed and aligned has its members packed");

      --  G++ does not pack a base class, which a class that an attribute packs has where its type is aligned.
      --
      at_derived_fill (the_Derived'unchecked_Access);
      check (    At_derived.Item'Object_Size / 8 = Integer (at_size_of (7))
             and At_derived.Item'Alignment       = Integer (at_alignment_of (7))
             and the_Derived.d = 'd' and the_Derived.i = 10
             and At_derived.as_At_made (the_Derived).l = 1000,     "the base of a class which an attribute packs is not packed, and its members are in the tail of that base");
      the_Derived.i := 11;
      check (at_derived_sum (the_Derived'unchecked_Access) = 1000 + Character'Pos ('t') + Character'Pos ('d') + 11,
                                                                   "and C++ reads what Ada writes");

      at_on_plain_fill (the_On_plain'unchecked_Access);
      check (    At_on_plain.Item'Object_Size / 8 = Integer (at_size_of (8))
             and the_On_plain.At_plain.l = 2000 and the_On_plain.d = 'd' and the_On_plain.i = 20,
                                                                   "one whose base is a plain structure has its members after the whole of it");

      at_on_fill (the_On'unchecked_Access);
      check (    At_on.Item'Object_Size / 8 = Integer (at_size_of (9))
             and the_On.At_packed.l = 5_000_000_000 and the_On.after = 'a',
                                                                   "and a class which is not packed is derived from one which is");

      --  Nor does it pack a member which is a class that is no plain structure: one which C++ constructs, and a
      --  string. The members after it are packed all the same.
      --
      at_holds_fill (the_Holds'unchecked_Access);
      check (    At_holds.Item'Object_Size / 8 = Integer (at_size_of (10))
             and At_holds.Item'Alignment       = Integer (at_alignment_of (10))
             and the_Holds.m.l = 4000 and the_Holds.e = 'e' and the_Holds.after = 5000,
                                                                   "a member which is a class that C++ constructs is not packed by the attribute of its class, and those after it are");
      the_Holds.m.l   := 4;
      the_Holds.after := 5;
      check (at_holds_sum (the_Holds'unchecked_Access) = Character'Pos ('c') + 3000 + Character'Pos ('p') + 4 + Character'Pos ('m') + Character'Pos ('e') + 5,
                                                                   "and C++ reads what Ada writes of both");

      at_text_fill (the_Text'unchecked_Access);
      check (    At_text.Item'Object_Size / 8 = Integer (at_size_of (11))
             and the_Text.e = 'e' and the_Text.after = 6000,       "nor is a member which is a string");
      the_Text.after := 6;
      check (at_text_sum (the_Text'unchecked_Access) = Character'Pos ('c') + 4 + Character'Pos ('e') + 6,
                                                                   "after which Ada writes a member");
      At_text.destruct (the_Text);

      at_holder_fill (the_Holder'unchecked_Access);
      check (    At_holder.Item'Object_Size / 8 = Integer (at_size_of (12))
             and At_holder.Item'Alignment       = Integer (at_alignment_of (12))
             and the_Holder.p.l = 5_000_000_000 and the_Holder.a.i = 16 and the_Holder.d = 'd',
                                                                   "a class holds a packed one and an aligned one, each where C++ has it");

      check (At_slot_double.Item'Object_Size / 8 = Integer (at_size_of (13)),
                                                                   "an instance of a template which an attribute packs is packed");

      --  What is not followed, C++ makes: a class with virtual functions which an attribute packs (its pointer to
      --  the table is packed too), one with a reference, which G++ does not pack, and one with a member which
      --  'alignas' aligns.
      --
      check (at_size_of (14) = 17,                                 "a class with virtual functions which an attribute packs is no multiple of a pointer");
      check (    at_tabled_weight (the_Tabled) = 3 + 4
             and At_tabled.weight (the_Tabled) = 3 + 4,            "C++ makes one, and Ada calls its virtual function");
      At_tabled.l (the_Tabled).all := 40;
      check (at_tabled_weight (the_Tabled) = 3 + 40,               "and writes a member of it through a function of the wrapper");
      At_tabled.delete (the_Tabled);

      check (at_refers_sum (the_Refers) = Character'Pos ('c') + 41 + Character'Pos ('e'),
                                                                   "a packed class with a reference is made by C++, with the reference which Ada gives");
      At_refers.delete (the_Refers);

      --  An alignment of a member is followed (until 2026-12-22 C++ made the class).
      --
      at_member_fill (the_Member'unchecked_Access);
      check (    At_member.Item'Object_Size = 128 and At_member.Item'Alignment = 8
             and the_Member.d'Position = 8 and the_Member.e'Position = 9
             and the_Member.d = 'd' and the_Member.e = 'e',
                                                                   "a class with a member which 'alignas' aligns is laid out as C++ has it");
   end attributed_Classes;

   --  The same attributes in the form of the standard, '[[gnu::packed]]'. (Until 2026-12-18 the scanner passed over
   --  what double square brackets hold: each class was laid out as one with no attribute, and the wrapper, which
   --  checks the layout of each, did not compile.)
   --
   Classes_with_Attributes_in_the_Form_of_the_Standard :
   declare
      use type interfaces.C.double;

      the_Packed   : aliased  Std_packed  .Item;
      the_Both     : aliased  Std_both    .Item;
      the_Using    : aliased  Std_using   .Item;
      the_Second   : aliased  Std_second  .Item;
      the_Class    : aliased  Std_class   .Item    := Std_class.construct;
      the_Unplaced : constant Std_unplaced.Pointer := Std_unplaced.new_Item;
      the_Member   : aliased  Std_member  .Item := Std_member.construct;
   begin
      std_packed_fill (the_Packed'unchecked_Access);
      check (    Std_packed.Item'Object_Size / 8 = Integer (std_size_of (1))
             and Std_packed.Item'Alignment       = Integer (std_alignment_of (1))
             and std_size_of (1)                 = 13
             and the_Packed.c = 'c' and the_Packed.l = 5_000_000_000 and the_Packed.i = 55,
                                                                   "a class which an attribute in the form of the standard packs is of the size of its members, and is read");
      the_Packed.l := 5;
      check (std_packed_sum (the_Packed'unchecked_Access) = Character'Pos ('c') + 5 + 55,
                                                                   "and C++ reads what Ada wrote into it");

      the_Both.c := 'b';
      the_Both.l := 7;
      check (    Std_both.Item'Object_Size / 8 = Integer (std_size_of (2))
             and Std_both.Item'Alignment       = Integer (std_alignment_of (2))
             and std_size_of (2)               = 12
             and std_both_sum (the_Both'unchecked_Access) = Character'Pos ('b') + 7,
                                                                   "two attributes in one pair of brackets pack and align a class");

      the_Using.c := 'u';
      the_Using.l := 9;
      check (    Std_using.Item'Object_Size / 8 = Integer (std_size_of (3))
             and Std_using.Item'Alignment       = Integer (std_alignment_of (3))
             and std_size_of (3)                = 10
             and std_using_sum (the_Using'unchecked_Access) = Character'Pos ('u') + 9,
                                                                   "and so do two which follow 'using gnu:'");
      check (    Std_aligned.Item'Object_Size / 8 = Integer (std_size_of (4))
             and Std_aligned.Item'Alignment       = Integer (std_alignment_of (4))
             and std_size_of (4)                  = 16,            "one aligns a class");

      the_Second.c := 's';
      the_Second.d := 2.5;
      check (    Std_second.Item'Object_Size / 8 = Integer (std_size_of (5))
             and std_size_of (5)                 = 9
             and std_second_sum (the_Second'unchecked_Access) = interfaces.C.double (Character'Pos ('s')) + 2.5,
                                                                   "one of a second pair of brackets is read");
      check (    Std_plain.Item'Object_Size / 8 = Integer (std_size_of (6))
             and std_size_of (6)                = 16,              "an attribute of another kind says nothing of the layout");
      check (    Std_class.Item'Object_Size / 8 = Integer (std_size_of (7))
             and std_size_of (7)                = 9
             and Std_class.sum (the_Class)      = Character'Pos ('s') + 7,
                                                                   "a class which C++ constructs is packed so too");

      --  A member which may have no place of its own ('[[no_unique_address]]'), and one which an attribute aligns:
      --  C++ alone makes the class, and its members are reached by functions.
      --
      check (         std_size_of (8)                   = 4
             and then Std_unplaced.i (the_Unplaced).all = 6,       "a class with a member which has no place of its own is made by C++, and its members are reached");
      Std_unplaced.i (the_Unplaced).all := 8;
      check (std_unplaced_read (the_Unplaced) = 8,                 "and written");
      Std_unplaced.delete (the_Unplaced);

      check (    Std_member.Item'Object_Size / 8 = Integer (std_size_of (9)) and the_Member.d'Position = 8
             and std_member_read (the_Member'unchecked_Access) = Character'Pos ('c') + Character'Pos ('d'),
                                                                   "one with a member which such an attribute aligns is laid out, as it is in the form of GNU C");
   end Classes_with_Attributes_in_the_Form_of_the_Standard;

   --  An enumeration which an attribute packs is of the smallest integer type which holds its literals; one with a
   --  scope, or whose underlying type is stated, is of that type. (Until 2026-12-18 the attribute was not read of an
   --  enumeration, which was of the size of an 'int', and a class within which the attribute stood was left to C++,
   --  as 'Pk_holder' and 'Pk_switch' were.)
   --
   packed_Enumerations :
   declare
      use type interfaces.C.long;
      use type Pk_holder.Kind;

      the_Holder : aliased Pk_holder.Item;
      the_Switch : aliased Pk_switch.Item := (state => Pk_switch.PK_ON,   after => interfaces.C.char'Val (7));
   begin
      check (    Pk_small   'Object_Size / 8 = Integer (pk_size_of (1)) and pk_size_of (1) = 1
             and Pk_standard'Object_Size / 8 = Integer (pk_size_of (2)) and pk_size_of (2) = 1
             and Pk_spaced  'Object_Size / 8 = Integer (pk_size_of (5)) and pk_size_of (5) = 2
             and Pk_holder.Kind'Object_Size / 8 = Integer (pk_size_of (6)) and pk_size_of (6) = 1,
                                                                   "an enumeration which an attribute packs is of the size which C++ gives it, in a namespace and in a class too");
      check (    Pk_scoped'Object_Size / 8 = Integer (pk_size_of (3)) and pk_size_of (3) = 4
             and Pk_based 'Object_Size / 8 = Integer (pk_size_of (4)) and pk_size_of (4) = 2,
                                                                   "one with a scope, and one whose underlying type is stated, are of that type");
      check (    pk_kind_next (Pk_holder.PK_PLAIN) = Pk_holder.PK_FANCY and pk_kind_next (Pk_holder.PK_FANCY) = Pk_holder.PK_PLAIN
             and pk_standard_next (PK_FIRST) = PK_SECOND                and pk_standard_next (PK_SECOND) = PK_FIRST,
                                                                   "one is passed and returned, with a literal below nought");

      pk_holder_fill (the_Holder'unchecked_Access);
      check (    Pk_holder.Item'Object_Size / 8 = Integer (pk_size_of (7))
             and the_Holder.s = PK_HIGH      and the_Holder.t = PK_FIRST     and the_Holder.scoped = pk_bright
             and the_Holder.based = PK_SHORT_B and the_Holder.spaced = PK_FAR and the_Holder.kind = Pk_holder.PK_FANCY
             and the_Holder.last = interfaces.C.char'Val (Character'Pos ('l')),
                                                                   "a class holds each where C++ has it");
      the_Holder.s    := PK_LOW;
      the_Holder.t    := PK_SECOND;
      the_Holder.kind := Pk_holder.PK_PLAIN;
      check (pk_holder_sum (the_Holder'unchecked_Access) = Character'Pos ('c') + 0 + 90 + 7 + 5 + 300 + 0 + Character'Pos ('l'),
                                                                   "and C++ reads what Ada wrote into it");
      check (    Pk_switch.Item'Object_Size / 8 = Integer (pk_size_of (8)) and pk_size_of (8) = 2
             and pk_switch_sum (the_Switch'unchecked_Access) = 100 + 7,
                                                                   "one which a member of a class declares is packed, and the class is a record");
   end packed_Enumerations;

   --  A typedef which states an alignment makes a type of that alignment, and a member of it is placed so. (Until
   --  2026-12-18 nothing was read of the attribute of a typedef: the wrapper of a class with such a member did not
   --  compile, and a class within which the typedef stood was left to C++.)
   --
   Typedefs_which_state_an_Alignment :
   declare
      use type interfaces.C.long,
               interfaces.C.double,
               interfaces.C.c_float;

      the_Scoped : aliased Ta_scoped.Item;
      the_Made   : aliased Ta_made  .Item := Ta_made.construct;
      the_Either : aliased Ta_either.Item := (union_Variant => Ta_either.v_variant,   v => [1.0, 2.0, 3.0, 4.5]);
      the_Packed : aliased Ta_packed.Item;
   begin
      ta_scoped_fill (the_Scoped'unchecked_Access);
      check (    Ta_scoped.Item'Object_Size / 8 = Integer (ta_size_of (1)) and ta_size_of (1) = 10
             and the_Scoped.l = 5_000_000_000,
                                                                   "a member of a typedef of its class which is aligned as a byte is, is where C++ has it");
      the_Scoped.l := 6;
      check (ta_scoped_sum (the_Scoped'unchecked_Access) = Character'Pos ('c') + 6 + Character'Pos ('d'),
                                                                   "and C++ reads what Ada wrote into it");
      check (    Ta_made.Item'Object_Size / 8 = Integer (ta_size_of (2)) and ta_size_of (2) = 10
             and the_Made.l = 5
             and Ta_made.sum (the_Made) = Character'Pos ('m') + 5 + Character'Pos ('e'),
                                                                   "a class with such a member which C++ constructs is a record of its size");
      check (    Ta_either.Item'Object_Size / 8 = Integer (ta_size_of (3)) and ta_size_of (3) = 16
             and Ta_either.Item'Alignment       = 16
             and ta_either_sum (the_Either'unchecked_Access) = 10.5,
                                                                   "a union with an array which a typedef aligns to sixteen is aligned so");

      ta_packed_fill (the_Packed'unchecked_Access);
      check (    Ta_packed.Item'Object_Size / 8 = Integer (ta_size_of (4)) and ta_size_of (4) = 26
             and the_Packed.v (3) = 3.5 and the_Packed.l = 77,
                                                                   "a packing places a member of such a type as it places any other");
      the_Packed.l     := 78;
      the_Packed.v (0) := 1.5;
      check (ta_packed_sum (the_Packed'unchecked_Access) = interfaces.C.double (Character'Pos ('c') + Character'Pos ('d')) + 1.5 + 1.5 + 2.5 + 3.5 + 78.0,
                                                                   "and C++ reads what Ada wrote into it");
   end Typedefs_which_state_an_Alignment;

   --  The structure of a typedef which states an alignment after its name is of a size which need be no multiple of
   --  that alignment, and C++ alone makes it: the wrapper asks its storage itself where 'new' does not make it. (Until
   --  2026-12-30 the wrapper wrote 'new T ()' of each, which G++ 16 does not compile from C++20.)
   --
   Structures_whose_Size_is_no_Multiple_of_their_Alignment :
   declare
      use type interfaces.C.long;

      the_Unwound : constant Tu_unwound.Pointer := Tu_unwound.new_Item;
      the_Whole   : constant Tu_whole  .Pointer := Tu_whole  .new_Item;
      the_Small   : constant Tu_small  .Pointer := Tu_small  .new_Item;
      the_Wide    : constant Tu_wide   .Pointer := Tu_wide   .new_Item;
   begin
      check (    tu_size_of (1) = 104 and tu_alignment_of (1) = 16
             and tu_size_of (2) = 112 and tu_alignment_of (2) = 16
             and tu_size_of (3) =   8 and tu_alignment_of (3) = 16
             and tu_size_of (4) =   8 and tu_alignment_of (4) = 64,
                                                                   "a structure whose typedef states an alignment after its name is of a size which is no multiple of it");
      check (    tu_unwound_aside (the_Unwound) = 0 and tu_whole_aside (the_Whole) = 0
             and tu_small_aside   (the_Small)   = 0 and tu_wide_aside  (the_Wide)  = 0,
                                                                   "an object of one which C++ makes for Ada is at a place of its alignment");
      check (    tu_unwound_sum (the_Unwound) = 0 and tu_whole_sum (the_Whole) = 0
             and tu_small_sum   (the_Small)   = 0 and tu_wide_sum  (the_Wide)  = 0,
                                                                   "and is made as 'new T ()' makes it, with nothing in it");

      Tu_unwound.kept (the_Unwound).all := 7;
      Tu_whole  .kept (the_Whole)  .all := 8;
      Tu_small  .i    (the_Small)  .all := 9;
      Tu_wide   .i    (the_Wide)   .all := 10;

      check (    tu_unwound_sum (the_Unwound) = 7 and tu_whole_sum (the_Whole) = 8
             and tu_small_sum   (the_Small)   = 9 and tu_wide_sum  (the_Wide)  = 10,
                                                                   "and C++ reads what Ada wrote into a member of each");

      Tu_wide   .delete (the_Wide);         --  Each is given back to the operator which its storage was asked of, which
      Tu_small  .delete (the_Small);        --  AddressSanitizer holds.
      Tu_whole  .delete (the_Whole);
      Tu_unwound.delete (the_Unwound);
   end Structures_whose_Size_is_no_Multiple_of_their_Alignment;

   --  Members whose names differ by their case alone are one name of Ada: the later of two is prefixed, as is a
   --  member of the name of a base class of its record, which is a component too. (Until 2026-12-18 each was
   --  declared by its name, and the spec did not compile.)
   --
   cased_Members :
   declare
      the_Leaf    : aliased  Cased_leaf   .Item;
      the_Made    : aliased  Cased_made   .Item    := Cased_made.construct;
      the_Tabled  : constant Cased_tabled .Pointer := Cased_tabled.new_Item;
      the_Derived : aliased  Cased_derived.Item    := Cased_derived.construct;
   begin
      cased_leaf_fill (the_Leaf'unchecked_Access);
      check (    the_Leaf.Cased_root.r = 1 and the_Leaf.the_cased_root = 2 and the_Leaf.the_Cased_Root_2 = 3
             and the_Leaf.leaf         = 4 and the_Leaf.the_Leaf       = 5,
                                                                   "members of the name of a base class, and two whose names differ by case alone, are told apart");
      the_Leaf.the_Cased_Root_2 := 30;
      the_Leaf.the_Leaf         := 6;
      check (cased_leaf_sum (the_Leaf'unchecked_Access) = 10_000 + 2_000 + 3_000 + 40 + 6,
                                                                   "and C++ reads what Ada writes to the later of each");

      check (the_Made.x = 1 and the_Made.the_X = 2 and cased_made_sum (the_Made'unchecked_Access) = 12,
                                                                   "so are those of a class which C++ constructs");

      check (Cased_tabled.reach (the_Tabled).all = 3 and Cased_tabled.the_Reach (the_Tabled).all = 4,
                                                                   "and of one which C++ alone makes, by the functions which reach them");
      Cased_tabled.the_Reach (the_Tabled).all := 40;
      check (cased_tabled_sum (the_Tabled) = 30 + 40,              "the later of which Ada writes through");
      Cased_tabled.delete (the_Tabled);

      check (    Cased_derived.Val (the_Derived'Access) = 2 and Cased_derived.other (the_Derived'Access) = 3
             and Cased_derived.the_Other (the_Derived'Access) = 4,
                                                                   "the members of a type extension are functions, which are told apart as they were");
      Cased_derived.the_set_Other (the_Derived, 40);
      check (cased_derived_sum (the_Derived'unchecked_Access) = 1_000 + 200 + 30 + 40,
                                                                   "and are set apart");
   end cased_Members;

   constant_Pointers_to_Members :
   declare
      the_Linked : aliased interfaces.C.int := 5;
      the_Target : aliased Mp_target.Item   := (first => 3,   second => 4,   link => the_Linked'unchecked_Access);
      the_Holder : aliased Mp_holder.Item   := Mp_holder.construct;
   begin
      --  A pointer to a member which is constant ('int Mp_target::* const fixed_one;'), with a name. (Until 2026-12-18
      --  it was a syntax error, which ended the run.)
      --
      check (Mp_holder.Item'Object_Size / 8 = Integer (mp_size_of_holder),
                                                                   "a class with members which are constant pointers to members has the size of C++");
      check (the_Holder.lead = interfaces.C.char'('m') and the_Holder.after = 9,
                                                                   "and the members about them are where C++ has them");
      check (mp_read (the_Target'unchecked_Access, the_Holder'unchecked_Access) = 3 + 40 + 600 + 9_000 + 50_000,
                                                                   "C++ reads through each of them");
      check (    mp_read_by (the_Target'unchecked_Access, the_Holder.fixed_one) = 4
             and mp_read_by (the_Target'unchecked_Access, the_Holder.free_one)  = 3,
                                                                   "a parameter which is a constant pointer to a member is the pointer");
      check (mp_read_by (the_Target'unchecked_Access, mp_which) = 4,
                                                                   "and so is a result");
   end constant_Pointers_to_Members;

   --  An alias states an alignment as a typedef does, after its type or after its name, and one which is no number
   --  is worked out. (Until 2026-12-18 nothing was read of the attribute of an alias: each class here failed its
   --  check of layout, so the wrapper did not compile, and a class within which the alias stood was left to C++.)
   --
   Aliases_which_state_an_Alignment :
   declare
      use type interfaces.C.long,
               interfaces.C.short,
               interfaces.C.double;

      the_Holds   : aliased  Ua_holds  .Item;
      the_Scoped  : aliased  Ua_scoped .Item := (c => interfaces.C.char'Val (1),   i => 5_000_000_000,   p => 7);
      the_Derived : aliased  Ua_derived.Item;
      the_Numbers : aliased  Ua_numbers.Item := (c => interfaces.C.char'Val (2),   v => 5_000_000_000);
      the_Unknown : constant Ua_unknown.Pointer := Ua_unknown.new_Item;
   begin
      ua_holds_fill (the_Holds'unchecked_Access);
      check (    Ua_holds.Item'Object_Size / 8 = Integer (ua_size_of (1)) and ua_size_of (1) = 48
             and the_Holds.l = 5_000_000_000 and the_Holds.e = 6 and the_Holds.w = 2.5 and the_Holds.p = 7 and the_Holds.a = 8,
                                                                   "a member of an alias which states an alignment is where C++ has it, as is one of an alias which states none");
      the_Holds.l := 9;
      the_Holds.e := 10;
      the_Holds.w := 1.5;
      check (ua_holds_sum (the_Holds'unchecked_Access) = interfaces.C.double (Character'Pos ('c') + Character'Pos ('d')) + 9.0 + 10.0 + 1.5 + 7.0 + 8.0,
                                                                   "and C++ reads what Ada wrote into it");
      check (    Ua_scoped.Item'Object_Size / 8 = Integer (ua_size_of (2)) and ua_size_of (2) = 24
             and ua_scoped_sum (the_Scoped'unchecked_Access) = 1 + 5_000_000_000 + 7,
                                                                   "an alias of its class is aligned as it states, and the class is a record");

      the_Derived.Ua_base.n := 20;
      the_Derived.c := interfaces.C.char'Val (3);
      the_Derived.w := 400;
      check (    Ua_derived.Item'Object_Size / 8 = Integer (ua_size_of (3)) and ua_size_of (3) = 16
             and ua_derived_sum (the_Derived'unchecked_Access) = 20 + 3 + 400,
                                                                   "a using declaration ahead of an alias is no alias, and takes no alignment");

      --  'alignof (Ua_short)', of a class, is not worked out, so where the member is placed is not known: C++ makes the class.
      --
      ua_unknown_fill (the_Unknown);
      check (    ua_size_of (4) = 10
             and Ua_unknown.v (the_Unknown).all = 41
             and ua_unknown_sum (the_Unknown) = Character'Pos ('c') + 41,
                                                                   "a class with a member whose alignment is not worked out is made by C++, and its members are reached");
      Ua_unknown.delete (the_Unknown);

      check (    Ua_numbers.Item'Object_Size / 8 = Integer (ua_size_of (5)) and ua_size_of (5) = 10
             and ua_numbers_sum (the_Numbers'unchecked_Access) = 5_000_000_002,
                                                                   "that of a number is worked out, and the member is where C++ has it");
   end Aliases_which_state_an_Alignment;

   --  An enumeration whose underlying type is not known is of a size which is not known, so where a member of it is,
   --  and what follows it, is not known either: C++ makes a class which holds one. (Until 2026-12-18 it was laid out
   --  as an 'int' is: the class failed its check of layout, so the wrapper did not compile.)
   --
   Classes_which_hold_an_Enumeration_of_no_known_Size :
   declare
      use type interfaces.C.long,
               interfaces.C.short,
               interfaces.C.int;

      the_Holds : constant Eu_holds.Pointer := Eu_holds.new_Item;
      the_Knows : aliased  Eu_knows.Item    := (c => interfaces.C.char'Val (1),   e => Eu_shown'Val (1),   s => 20,   n => 300);
   begin
      eu_holds_fill (the_Holds);
      check (    eu_size_of (1) = 8
             and Eu_holds.s (the_Holds).all = 300
             and Eu_holds.n (the_Holds).all = 70_000
             and Boolean (eu_is_second (the_Holds)),
                                                                   "a class with a member of an enumeration whose underlying type is not known is made by C++, and its other members are reached");
      Eu_holds.n (the_Holds).all := 5;
      check (eu_holds_sum (the_Holds) = Character'Pos ('c') + 1 + 300 + 5,
                                                                   "and C++ reads what Ada wrote into a member of it");
      check (    Eu_knows.Item'Object_Size / 8 = Integer (eu_size_of (2)) and eu_size_of (2) = 8
             and eu_knows_sum (the_Knows'unchecked_Access) = 1 + 1 + 20 + 300,
                                                                   "one with a member of an enumeration whose underlying type is known is a record still");
      Eu_holds.delete (the_Holds);
   end Classes_which_hold_an_Enumeration_of_no_known_Size;

   --  An object of an enumeration whose size is not known is one which Ada does not reach: the type of Ada is of the
   --  size of an 'int', and the enumeration of the size which the compiler gives it (a byte, here). A variable of it,
   --  and what takes or returns a pointer or a reference to one, are left out, each with a warning which the case
   --  expects, and a member which is a pointer to one only reserves its storage. A virtual function which returns or
   --  takes one by value is called through its function of the wrapper, which converts the value. (Until 2026-12-18
   --  each was bound, and a dispatching call passed the value as Ada has it.)
   --
   Objects_of_an_Enumeration_of_no_known_Size :
   declare
      use type interfaces.C.int;

      the_Keeps : aliased  Eu_keeps.Item    := Eu_keeps.construct;
      the_Shape : aliased  Eu_shape.Item;
      the_Round : constant Eu_shape.Pointer := eu_new_round;
   begin
      check (    Eu_keeps.Item'Object_Size / 8 = Integer (eu_keeps_size) and eu_keeps_size = 24
             and the_Keeps.n = 40,                                 "a class with a pointer to an enumeration whose size is not known is a record of the size which C++ gives it");
      the_Keeps.n := 7;
      check (    Eu_keeps.held (the_Keeps) = second
             and Eu_keeps.number (the_Keeps, second) = 8,          "its functions which return and take the enumeration by value are called through the wrapper");

      check (    Eu_shape.kind  (the_Shape'unchecked_Access) = first
             and Eu_shape.weigh (the_Shape'unchecked_Access, second) = 11,
                                                                   "a virtual function which returns or takes one by value is called through its function of the wrapper");
      check (    Eu_shape.kind  (the_Round) = second
             and Eu_shape.weigh (the_Round, second) = 21
             and eu_kind_of (the_Round) = 1,                       "which makes the virtual call, so that an object of a derived class answers as its class has it");
      check (    Eu_shape.sides (the_Shape'unchecked_Access) = 0
             and Eu_shape.sides (the_Round) = 1,                   "and a virtual function which follows them is in its place of the vtable still");

      Eu_shape.destruct_0 (the_Shape);
      Eu_shape.delete     (the_Round);
   end Objects_of_an_Enumeration_of_no_known_Size;


   --  An array of pointers to the class which holds it, of a typedef of that class.
   --
   Arrays_of_Pointers_to_their_own_Class :
   declare
      use type interfaces.C.int;

      the_Crew : constant Ow_crew.Pointer := ow_crew_at (0);
      my_Crew  : aliased  Ow_crew.Item;

      the_Mate : Ow_crew.Item with Import, Address => the_Crew.mates (1);
      the_Row  : Ow_crew.Item with Import, Address => the_Crew.rows  (0, 1);
   begin
      check (    Ow_crew.Item'Object_Size / 8 = Integer (ow_crew_size)
             and the_Crew.shift'Position      = Integer (ow_crew_shift),
                                                                   "a class with arrays of pointers to itself is of the size which C++ gives it");
      check (    the_Mate.number = 2
             and the_Row .number = 3,                              "what it points to is read at its address, from one of its typedef and from one of two dimensions");
      check (    the_Crew.shift.on     (0)   .number = 2
             and the_Crew.shift.by_day (1, 0).number = 3,          "and from a structure which is nested in the class by an access to the class");

      my_Crew.shift.on (1) := ow_crew_at (2);
      my_Crew.mates    (0) := ow_crew_at (1).all'Address;
      check (ow_on_shift (my_Crew'unchecked_Access) = 23,                           "what Ada writes to each, C++ follows");
   end Arrays_of_Pointers_to_their_own_Class;


   Arrays_of_Pointers_to_their_own_virtual_Class :
   declare
      use type interfaces.C.int;

      the_First  : constant Ow_link.Pointer := ow_new_link (3);
      the_Second : constant Ow_link.Pointer := ow_new_link (4);
   begin
      check (ow_links_weigh ((0 => the_First, 1 => the_Second)) = 43,
                                                                   "an array of a typedef of pointers to a class with virtual functions is given to C++");
      the_First.links (1) := the_Second.all'Address;
      check (ow_next_weight (the_First) = 4,                       "and a member which is one is set by Ada, and followed by C++");

      Ow_link.delete (the_First);
      Ow_link.delete (the_Second);
   end Arrays_of_Pointers_to_their_own_virtual_Class;


   --  A pointer and a reference to a typedef of an array of no length are pointers to the first element of the array.
   --
   Pointers_to_Arrays_of_no_Length :
   declare
      use type interfaces.C.int,
               interfaces.C.short;

      the_Strip : aliased Pn_strip.Item     := Pn_strip.construct (5);
      the_Box   : aliased Pn_box_short.Item;
      my_Cells  : aliased swig.int_Array    := (0 => 8, 1 => 9, 2 => 12);
      my_Items  : aliased swig.short_Array  := (0 => 3, 1 => 4, 2 => 6);
   begin
      check (    Pn_strip.Item'Object_Size     / 8 = Integer (pn_strip_size)
             and the_Strip.after'Position          = Integer (pn_strip_after)
             and Pn_box_short.Item'Object_Size / 8 = Integer (pn_box_size)
             and the_Box.after'Position            = Integer (pn_box_after),
                                                                   "a class with a pointer to a typedef of an array of no length, and an instance of a template, are laid out as C++ has them");
      check (    the_Strip.cells.all = 5
             and the_Strip.after     = 10
             and Pn_strip.given (the_Strip'Access).all = 5,        "such a member points to the first element, and so does what a virtual function returns");
      check (    Pn_strip.second (the_Strip'Access, my_Cells (0)'unchecked_Access) = 9
             and Pn_strip.same   (the_Strip'Access, my_Cells (1)'unchecked_Access).all = 9,
                                                                   "a reference to one is taken and returned as that pointer is");

      the_Strip.cells := my_Cells (0)'unchecked_Access;
      the_Strip.after := 7;
      the_Box.items   := my_Items (0)'unchecked_Access;
      check (    pn_strip_cell     (the_Strip'unchecked_Access) = 712
             and Pn_box_short.last (the_Box, 3) = 6,               "and what Ada sets, C++ follows");
   end Pointers_to_Arrays_of_no_Length;


   --  A typedef of an enumeration which is declared with its underlying type, ahead of its definition.
   --
   Enumerations_which_are_named_ahead :
   declare
      use type interfaces.C.int,
               interfaces.C.short,
               layouts.Fw_grade,
               layouts.Fw_reach,
               layouts.Fw_report.Kind;

      the_Report : aliased Fw_report.Item := Fw_report.construct;
      my_Reach   : aliased layouts.Fw_reach := layouts.fw_far;
   begin
      check (    Fw_report.Item'Object_Size / 8 = Integer (fw_report_size)
             and the_Report.grade'Position      = Integer (fw_report_place (1))
             and the_Report.kind 'Position      = Integer (fw_report_place (2))
             and the_Report.reach'Position      = Integer (fw_report_place (3))
             and the_Report.after'Position      = Integer (fw_report_place (4)),
                                                                   "a class with members of enumerations which typedefs name ahead is laid out as C++ has it");
      check (    the_Report.grade = layouts.fw_good
             and the_Report.kind  = Fw_report.fw_final
             and the_Report.reach = layouts.fw_far
             and the_Report.after = 6,                             "and each is read");
      check (    Fw_report.graded  (the_Report'Access, layouts.fw_poor)            = layouts.fw_good
             and the_Report.grade                                                  = layouts.fw_poor
             and Fw_report.reached (the_Report'Access, my_Reach'unchecked_Access) = layouts.fw_near
             and Fw_report.other   (the_Report'Access, Fw_report.fw_draft)         = Fw_report.fw_final,
                                                                   "its functions take and return them, of two bytes, of eight and of one");
      the_Report.kind  := Fw_report.fw_draft;
      the_Report.reach := layouts.fw_near;
      check (fw_report_sum (the_Report'unchecked_Access) = -2 + 1_000 + 1_000_000 + 6,
                                                                   "and what Ada sets, C++ follows");
   end Enumerations_which_are_named_ahead;

   Empty_classes_which_are_kept_apart :
   declare
      the_Whole : aliased  Uncopied_whole.Item := Uncopied_whole.construct;
      the_Row   : aliased  Uncopied_row  .Item := Uncopied_row  .construct;
      the_After : constant Uncopied_after.Item := Uncopied_after.construct;
      the_Both  : constant Uncopied_both .Item := Uncopied_both .construct;
      the_Owner :          Uncopied_owner.Item := Uncopied_owner.construct;
   begin
      check (    the_Whole.part 'Position = Integer (uncopied_place (1))
             and the_Whole.m    'Position = Integer (uncopied_place (2))
             and the_Row  .parts'Position = Integer (uncopied_place (3))
             and the_Row  .s    'Position = Integer (uncopied_place (4))
             and the_After.own  'Position = Integer (uncopied_place (5))
             and the_After.c    'Position = Integer (uncopied_place (6))
             and the_Both .c    'Position = Integer (uncopied_place (7))
             and the_Owner.table'Position = Integer (uncopied_place (8))
             and the_Owner.m    'Position = Integer (uncopied_place (9)),
                                                                   "members of classes which hold one empty class twice are where C++ has them");
      check (    Uncopied_whole.Item'Object_Size / 8 = Integer (uncopied_size (1))
             and Uncopied_row  .Item'Object_Size / 8 = Integer (uncopied_size (2))
             and Uncopied_after.Item'Object_Size / 8 = Integer (uncopied_size (3))
             and Uncopied_both .Item'Object_Size / 8 = Integer (uncopied_size (4))
             and Uncopied_owner.Item'Object_Size / 8 = Integer (uncopied_size (5)),
                                                                   "and each class is of its size");
      check (the_After.c = 'c' and the_Both.c = 'b' and the_Owner.m = 6 and the_Owner.table.n = 5,
                                                                   "their members are read");
      the_Whole.part.n      := 1;
      the_Whole.m           := 2;
      the_Row.parts (1).n   := 3;
      the_Row.s             := 4;
      check (uncopied_sum (the_Whole'unchecked_Access, the_Row'unchecked_Access) = 4_321,
                                                                   "and C++ finds what Ada sets");
      Uncopied_owner.destruct (the_Owner);
   end Empty_classes_which_are_kept_apart;

   Constructors_left_to_the_compiler :
   declare
      the_Both     : constant On_left_both    .Item := On_left_both    .construct;
      the_Template : constant On_left_template.Item := On_left_template.construct;
   begin
      check (    On_left_both    .Item'Object_Size / 8 = Integer (on_left_size (1))
             and On_left_copy    .Item'Object_Size / 8 = Integer (on_left_size (2))
             and On_left_explicit.Item'Object_Size / 8 = Integer (on_left_size (3))
             and On_left_template.Item'Object_Size / 8 = Integer (on_left_size (4)),
                                                                   "classes derived from ones whose constructors are left to the compiler are of their size");
      check (the_Both.d = 'd' and the_Template.d = 'd',            "and their members are where C++ has them");
   end Constructors_left_to_the_compiler;


   Enumerations_which_are_defined_with_Bit_fields :
   declare
      the_Many  : aliased Be_many .Item;
      the_Mixed : aliased Be_mixed.Item;
      the_Deep  : aliased Be_deep .Item;
   begin
      check (    Be_many .Item'Object_Size / 8 = Integer (be_size (1))
             and Be_mixed.Item'Object_Size / 8 = Integer (be_size (2))
             and Be_deep .Item'Object_Size / 8 = Integer (be_size (3)),
                                                                   "structures with bit-fields of an enumeration which is defined with them are of their size");
      the_Many.first   := Be_many.be_blue;
      the_Many.second  := Be_many.be_grey;
      the_Many.third   := Be_many.be_green;
      the_Many.after   := 4;
      check (be_many_sum (the_Many'unchecked_Access) = 4_132,      "and each is where C++ has it, with the bits which have no name between them");

      the_Mixed.s      := Be_mixed.be_large;
      the_Mixed.t      := Be_mixed.be_large;
      the_Mixed.u      := 7;
      the_Mixed.a_end := 2;
      check (be_mixed_sum (the_Mixed'unchecked_Access) = 20_711,   "so is one which no width follows");

      the_Deep.the_in.l := be_mid;
      the_Deep.the_in.m := be_high;
      the_Deep.the_in.n := 33;
      the_Deep.a_end   := 5;
      check (be_deep_sum (the_Deep'unchecked_Access) = 53_321,     "and those of a structure with no name");
   end Enumerations_which_are_defined_with_Bit_fields;


   Members_which_are_Arrays_and_Bit_fields :
   --
   --  Of a class which C++ alone makes. (Until 2026-12-20 neither was reached from Ada.)
   --
   declare
      use Br_reached;
      use type Br_reached.Shade,
               swig.bool,
               interfaces.C.unsigned_long,
               interfaces.C.Strings.chars_ptr,
               swig.Pointers.chars_ptr_Pointer,
               swig.Pointers.int_pointer_Pointer,
               swig.Pointers.int_Pointer;

      the_Object : Br_reached.Pointer := Br_reached.new_Item;
   begin
      check (counts (the_Object).all = 1,                          "a member which is an array is reached by a pointer to its first element");

      declare
         the_Counts : array (0 .. 3) of aliased interfaces.C.int
           with Import, Address => counts (the_Object).all'Address;
         the_Grid   : array (0 .. 1, 0 .. 2) of aliased interfaces.C.double
           with Import, Address => grid (the_Object).all'Address;
         the_Spots  : array (0 .. 1) of aliased Br_spot.Item
           with Import, Address => spots (the_Object).all'Address;
      begin
         check (the_Counts (3) = 4,                                "and the others follow that");
         the_Counts := [4, 3, 2, 1];
         check (br_value (the_Object, 1) = 1_234,              "C++ finds what Ada writes");
         check (the_Grid (1, 2) = 6.0,                             "one of two dimensions");
         the_Grid (1, 2) := 60.0;
         check (br_value (the_Object, 2) = 60,                 "is written");
         check (the_Spots (1).x = 9,                               "one of structures");
         the_Spots (1).y := 11;
         check (br_value (the_Object, 3) = 911,                "is written too");
      end;

      check (String' (interfaces.C.Strings.value (name (the_Object))) = "held",
                                                                   "one of characters is a string");
      check (String' (interfaces.C.Strings.value (words (the_Object).all)) = "one",
                                                                   "and one of strings points to the first of them");

      check (low (the_Object) = 5 and high (the_Object) = -6,      "a bit-field is read by a function of its name");
      set_low (the_Object, 2);
      check (low (the_Object) = 2 and br_value (the_Object, 4) = 2,
                                                                   "and set by another");
      the_set_high (the_Object, 7);
      check (br_value (the_Object, 5) = 7,                     "one whose class has a function of that name is set by its own");
      Br_reached.set_high (the_Object.all, 7);
      check (high (the_Object) = 8,                                "and the function of the class is as it was");

      check (on (the_Object) /= swig.bool'Val (0),                            "one which is a truth value");
      set_on (the_Object, swig.bool'Val (0));
      check (br_value (the_Object, 6) = 0,                     "is set");
      check (firm (the_Object) = 9,                                "one which is constant is read");
      check (the_Shade (the_Object) = br_light and other (the_Object) = br_dark,
                                                                   "those of an enumeration");
      set_shade (the_Object, br_dark);
      set_other (the_Object, br_light);
      check (br_value (the_Object, 7) = 3,                     "are set");
      check (big (the_Object) = 16#FF_FFFF_FFFF#,                  "one which is wider than an 'int'");
      set_big (the_Object, 16#12_3456_789A#);
      check (br_value (the_Object, 8) = 16#12_3456_789A#,      "is set");
      check (part (the_Object) = 2 and rest (the_Object) = 1,      "one of a structure with no name, within a union with none");
      set_part (the_Object, 255);
      check (br_value (the_Object, 9) = 16#1FF#,               "is set");

      check (String' (interfaces.C.Strings.value (flag (the_Object), 1)) = "f",
                                                                   "one of a typedef of 'char' is reached as a 'char' is");
      check (texts (the_Object).all = words (the_Object).all,            "one which is a pointer to a pointer is given by its value");
      set_texts (the_Object, null);
      check (texts (the_Object) = null,                            "and set");
      check (kept (the_Object) = null,                             "one which is constant is read");

      declare
         the_Spot  : aliased Br_spot.Item    := (x => 1,   y => 2);
         the_Place : aliased Br_spot.Pointer := the_Spot'unchecked_Access;
      begin
         set_places (the_Object, the_Place'unchecked_Access);
         check (places (the_Object).all.y = 2,                     "one of a pointer to a structure");
      end;

      Br_reached.delete (the_Object);
   end Members_which_are_Arrays_and_Bit_fields;

   Members_which_an_included_file_gives :
   declare
      use layouts.In_parts;
      the_Object : aliased In_parts.Item := (quiet => 1,   depth => 4_000,   width => 1_000_000,   level => 7,   others => <>);
   begin
      the_Object.anonymous_1.in_quiet := 12;     -- Which lies over 'in_width'.

      check (         in_parts_value (the_Object'unchecked_Access, 1) = 1
             and then in_parts_value (the_Object'unchecked_Access, 2) = 4_000
             and then in_parts_value (the_Object'unchecked_Access, 3) = 1_000_000,
                                                                   "the bit-fields of a file which is included within a class are its members");
      check (in_parts_value (the_Object'unchecked_Access, 4) = 7,  "and the member which follows them is at its place");
      check (in_parts_value (the_Object'unchecked_Access, 5) = 12, "so are those of a union within it");
      check (Which'Pos (which_none) = in_parts_value (the_Object'unchecked_Access, 6),
                                                                   "and the literals of an enumeration");

      check (by_value (by_last) = 20,                              "an enumeration is bound where such a file uses a macro that is not known");
      declare
         the_Parts : aliased In_two_parts.Item := (others => <>);
      begin
         the_Parts.first := 2;
         check (In_two_parts.sum (the_Parts) = 35, "and so is a class");
      end;
   end Members_which_an_included_file_gives;


   a_Result_by_Value_of_a_plain_Class_whose_Layout_is_not_known :
   declare
      the_Cursor : constant Walk_cursor.Pointer := Walk_cursor.new_Item;
      the_Walked : constant Walked.Item         := (start => 40);
   begin
      --  'Walk_cursor' holds a member of a type which the tool is not shown, and is taken for a plain structure, as it
      --  is to C++: C++ alone makes an object of it, and a function which returns one by value builds it in that object,
      --  through a function of the wrapper which calls the one that returns it.
      --
      check (position_of (the_Cursor.all) = -100,                  "C++ makes an object of a plain class whose layout is not known");

      cursor_at (3, Result => the_Cursor);
      check (position_of (the_Cursor.all) = 306,                   "a function which returns one by value builds it in that object");

      Walked.first (the_Walked, Result => the_Cursor);
      check (Walk_cursor.position (the_Cursor.all) = 4080,         "and so does a function of a class");

      Walked.offset_by (the_Walked, 2, Result => the_Cursor);
      check (Walk_cursor.position (the_Cursor.all) = 4284,         "with an argument");

      Walked.origin (Result => the_Cursor);
      check (Walk_cursor.position (the_Cursor.all) = 0,            "and a static one");

      Walk_cursor.delete (the_Cursor);
   end a_Result_by_Value_of_a_plain_Class_whose_Layout_is_not_known;


   --  A member whose alignment an attribute states, or 'alignas', is aligned so at least, and its class with it. A class
   --  with a pointer to a table which has one is made by C++ alone. (Until 2026-12-22 C++ alone made each of these.)
   --
   Members_which_an_Attribute_aligns :
   declare
      type Page_Pointer is access layouts.Aligned_page.Item;
      procedure free is new ada.unchecked_Deallocation (layouts.Aligned_page.Item, Page_Pointer);

      the_Member   : aliased  Aligned_member .Item := (c => char'Val (1),   x => 20,   d => char'Val (2));
      the_Derived  : aliased  Aligned_derived.Item := (Aligned_member => (c => char'Val (1),   x => 30,   d => char'Val (2)),
                                                       e              => char'Val (3));
      the_Made     : aliased  Aligned_made   .Item := Aligned_made.construct;
      the_Slot     :          Aligned_slot_double.Item;
      the_Either   : aliased  Aligned_either .Item := Aligned_either.construct;
      the_Page     : aliased  Aligned_page   .Item;
      a_Page       :          Page_Pointer         := new Aligned_page.Item;
      the_Virtual  : constant Aligned_virtual .Pointer := Aligned_virtual .new_Item;
      the_Extended : constant Aligned_extended.Pointer := Aligned_extended.new_Item;
   begin
      check (    Aligned_member.Item'Object_Size / 8 = Integer (aligned_size_of (1))
             and Aligned_member.Item'Alignment       = Integer (aligned_alignment_of (1))
             and aligned_alignment_of (1) = 16
             and the_Member.x'Position = Integer (aligned_offset_of (1))   and the_Member.d'Position = Integer (aligned_offset_of (2))
             and aligned_member_sum (the_Member'unchecked_Access) = 23,
                                                                     "a member which 'alignas' aligns is where C++ has it, and its class is of C++'s size and alignment");
      check (    Aligned_derived.Item'Object_Size / 8 = Integer (aligned_size_of (2))
             and Aligned_derived.Item'Alignment       = Integer (aligned_alignment_of (2))
             and the_Derived.e'Position = Integer (aligned_offset_of (3))
             and aligned_derived_sum (the_Derived'unchecked_Access) = 36,
                                                                     "so is a class derived from it");
      check (    Aligned_made.Item'Object_Size / 8 = Integer (aligned_size_of (3))
             and Aligned_made.Item'Alignment       = Integer (aligned_alignment_of (3))
             and the_Made.x = 2 and aligned_made_x (the_Made'unchecked_Access) = 2,
                                                                     "and one which C++ constructs, whose member an attribute aligns to 32");
      check (    Aligned_slot_double.Item'Object_Size / 8 = Integer (aligned_size_of (4))
             and Aligned_slot_double.Item'Alignment       = Integer (aligned_alignment_of (4))
             and the_Slot.value'Position = Integer (aligned_offset_of (4)),
                                                                     "and an instance of a template whose member an attribute aligns");
      the_Either.c := char'Val (1);   the_Either.anonymous_1.k := char'Val (5);   the_Either.last := char'Val (2);
      check (    Aligned_either.Item'Object_Size / 8 = Integer (aligned_size_of (5))
             and Aligned_either.Item'Alignment       = Integer (aligned_alignment_of (5))
             and the_Either.anonymous_1'Position = Integer (aligned_offset_of (5))
             and the_Either.last'Position        = Integer (aligned_offset_of (6))
             and aligned_either_sum (the_Either'unchecked_Access) = 8,
                                                                     "and a class with an anonymous union, a member of which 'alignas' aligns");
      check (    Aligned_page.Item'Object_Size / 8 = Integer (aligned_size_of (8))
             and Aligned_page.Item'Alignment       = Integer (aligned_alignment_of (8))
             and aligned_alignment_of (8) = 4096
             and Boolean (aligned_page_placed (the_Page'unchecked_Access)) and Boolean (aligned_page_placed (a_Page.all'unchecked_Access)),
                                                                     "a member which is aligned to a page is so in an object which Ada declares, or allocates");
      check (aligned_size_of (6) = 64 and aligned_size_of (7) = 64,
                                                                     "a class with virtual functions and such a member is made by C++, and so is one derived from it");
      free (a_Page);
      Aligned_virtual .delete (the_Virtual);
      Aligned_extended.delete (the_Extended);
   end Members_which_an_Attribute_aligns;

   reference_Members_of_a_Class_whose_Layout_is_not_known :
   declare
      use type swig.pointers.c_int_Pointers.Pointer,
               interfaces.C.ptrdiff_t;

      the_Refs : constant Refs.Pointer := refs_made;
   begin
      check (    Refs.num   (the_Refs).all = 3
             and Refs.fixed (the_Refs).all = 2.5
             and Refs.moved (the_Refs).all = 7,                    "a member which is a reference is reached by the pointer to what it refers to");
      check (    Refs.row (the_Refs).all = 4
             and swig.pointers.c_int_Pointers.Pointer'(Refs.row (the_Refs) + 2).all = 6,
                                                                   "one to an array by the pointer to its first element");
      check (Locked.doubled (Refs.other (the_Refs).all) = 16,      "one to a class by the pointer to the object");
      check (Refs.fun (the_Refs).all (21) = 42,                    "one to a function by the pointer to the function");

      Refs.num (the_Refs).all := 30;
      check (refs_num = 30,                                        "and what it refers to is written through the pointer");
   end reference_Members_of_a_Class_whose_Layout_is_not_known;

   an_Enumeration_with_no_Literal :     -- Ahead of a structure whose package has the name of the literal which the tool gives it.
   declare
      a_Nil : aliased layouts.nil.Item := (x    => 4,
                                           size => the_nil);
   begin
      check (    ln_value (the_nil) = 0
             and Ln_size'Size       = 64,                          "an enumeration which is declared with no literal is given one, of the value 0");
      check (    layouts.nil.Item'Object_Size / 8   = Integer (ln_nil_size)
             and ln_nil_sum (a_Nil'unchecked_Access)   = 40,       "and a structure of the name of that literal keeps it, and is laid out as C++ has it");
   end an_Enumeration_with_no_Literal;

   --  A structure of nothing but an array of no length has no size, in C++ as in C. A member of one is given its
   --  place where its record is given its places (until 2026-12-27 GNAT put it after the others), and a class
   --  which holds an array of them is made by C++ alone, as GNAT gives each element of an array room.
   --
   Structures_of_no_Size :
   declare
      the_Bits : aliased  Zs_bits.Item;
      the_Rows : constant Zs_rows.Pointer := Zs_rows.new_Item;
   begin
      check (    Zs_flex.Item'Object_Size = 0 and zs_size (1) = 0, "a structure of nothing but an array of no length has no size");

      zs_bits_fill (the_Bits'unchecked_Access);

      check (    Integer (zs_place (1)) = the_Bits.f'Position
             and Integer (zs_place (2)) = the_Bits.c'Position
             and Integer (zs_size  (2)) = Zs_bits.Item'Object_Size / 8,
                                                                   "a member of one between bit-fields is where C++ has it");
      check (the_Bits.low = 6 and the_Bits.high = 19 and the_Bits.c = 'q',
                                                                   "and the bit-fields on each side of it are read");

      zs_rows_fill (the_Rows);

      check (Zs_rows.n (the_Rows).all = 2468 and zs_size (3) = 8,  "a member after an array of them is reached where C++ has it, in a class which C++ alone makes");

      Zs_rows.n (the_Rows).all := 99;

      check (zs_rows_n (the_Rows) = 99,                            "and written");

      Zs_rows.delete (the_Rows);
   end Structures_of_no_Size;

   finish;
end Tester;
