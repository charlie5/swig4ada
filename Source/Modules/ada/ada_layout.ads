with
     ada_Type.composite.a_record,
     ada_Type.composite.an_array;


package ada_Layout
--
-- The layout of a record which GNAT would not lay out as C++ does.
--
-- GNAT does not lay out bit-fields as C does, nor place a member in the unused tail of a base class, so the
-- place of every component of such a record is worked out here, by the rules of the System V ABI (which the
-- Itanium C++ ABI follows), to be written as a record representation clause. The sizes of the C types are
-- those of the machine which generates the binding.
--
-- A class which is packed ('#pragma pack (push, 1)', 'Packing' of its record) is laid out as GCC packs it: no
-- member, base class or pointer to a table is aligned to more than the packing, the class is aligned as the most
-- aligned of those is, and a bit-field is at the next bit, across the units of its type (under any packing, of 8
-- and of 16 too). A bit-field of no width still ends the unit of its own type. A class which an attribute packs
-- ('__attribute__ ((packed))', 'is_Packed' of its record) has its members at a packing of one byte, but not its
-- base classes, nor a member which is a class that is neither a plain structure nor packed by an attribute itself,
-- as G++ packs none of those; the classes within it are not packed by it. One whose alignment an attribute states
-- ('__attribute__ ((aligned (8)))', 'stated_Alignment' of its record) is aligned to that at least, whatever its
-- packing, and is of a multiple of it. A class in which an attribute places a member ('layout_is_not_Followed')
-- is not laid out.
--
is
   type component_Place is
      record
         First : Natural := 0;     -- In bits, from the start of the record.
         Size  : Natural := 0;
      end record;

   type component_Places is array (Positive range <>) of component_Place;


   function laid_Out (the_Record : in     ada_Type.composite.a_record.view;
                      Places     :    out component_Places;
                      Size       :    out Natural;
                      Alignment  :    out Natural;
                      data_Size  :    out Natural) return Boolean;
   --
   -- Gives the place of each component, and the size and alignment of the record, in bits. Returns False when
   -- the size of a component is not known.
   --
   -- 'data_Size' is the size without the unused tail of the record. A base class which is not a plain structure
   -- takes only that much of a class derived from it, and one with no members takes none: the size of the place
   -- of such a component is then less than the size of its type. A virtual base which a base of the class shares
   -- its pointer with has no place of its own, and its component is of no size.
   --
   -- Of a type extension it is the layout of the class, which is not that of the record: what the class adds begins
   -- in the tail of its parent, and its virtual bases, all of which follow, are given no places among the components.


   function is_lowered_by_a_Typedef (the_Record : in ada_Type.composite.a_record.view;
                                     Index      : in Positive) return Boolean;
   --
   -- True for a component whose type, or whose element, a typedef aligns to less than the type of Ada is aligned
   -- ('typedef long loose __attribute__ ((aligned (1)));'): it is displaced, as one which a packing places is.


   function raised_Alignment (the_Array : in ada_Type.composite.an_array.view) return Natural;
   --
   -- The alignment, in bytes, which a typedef of an array states, where it is more than that of an element of it
   -- ('typedef float vec4 [4] __attribute__ ((aligned (16)));'), or nought: the array type of Ada is then aligned so
   -- too, as what C is handed of the type may be read as so aligned.


   function is_of_no_Length (the_Record : in ada_Type.composite.a_record.view;
                             Index      : in Positive) return Boolean;
   --
   -- True for a member which is an array that is written with no length ('double data [];' and 'double data [0];',
   -- which a structure may end in, and a member of a typedef of such an array): it takes no room, and is placed as
   -- its element is aligned. Where its record is given its places, it is given its own too, as GNAT does not place
   -- a member of no size where C has it; and a record in which it would be displaced is none which is of the size of
   -- its class ('unsized_Kind'), as GNAT takes no clause of one which is out of the alignment of its elements.


   function takes_no_Room (the_Record : in ada_Type.composite.a_record.view;
                           Index      : in Positive) return Boolean;
   --
   -- True for a member which is declared and takes no room: an array of no length ('is_of_no_Length'), and a
   -- structure of no size, which is one of C with no members, which GNU C gives none, or one of either language
   -- with no members but such ('struct { int data [0]; }'). Where its record is given its places, it is given its
   -- own, as GNAT places a member of no size which has no clause where C has it not (after the last member of a
   -- packed structure, where C has it after the first).


   function holds_Elements_of_no_Size (the_Record : in ada_Type.composite.a_record.view;
                                       Index      : in Positive) return Boolean;
   --
   -- True for a member which is an array, of a length, of structures of no size. C gives such an array no room, and
   -- GNAT gives each element of an array of the tool's room, as it is aliased: a byte ('component of "Item_Array"
   -- padded by 8 bits'), or as much as its type is aligned to. No record of Ada has the member as its class has it,
   -- so the record is one which is left to GNAT ('unsized_Kind'), and C alone makes an object of its class.


   function needs_Layout (the_Record : in ada_Type.composite.a_record.view) return Boolean;
   --
   -- True where GNAT would not lay the record out as C++ does: it has a bit-field, a base class which takes
   -- less than its size, or a component which a packing of its class displaces. A type extension is left to GNAT,
   -- and its members are reached by functions.


   type a_Displacement is (in_Place,       -- It is aligned as its type is.
                           Displaced,      -- A packing of its class places it where its type is not aligned.
                           as_Storage);    -- Likewise, and it is of a type which GNAT places only where it is aligned.

   function Displacement (the_Record : in ada_Type.composite.a_record.view;
                          Index      : in Positive) return a_Displacement;
   --
   -- What the packing of its class does to a component. GNAT takes a component which is aliased, or has an aliased
   -- part, only where its type is aligned, and gives the record no less than the alignment of such a one:
   --
   --   - one which is displaced, a number, a pointer or an array of those, is written with nothing aliased;
   --   - one which is a record, or an array of records, whose own components are aliased, is storage alone: bytes,
   --     by the name which 'placed_Name' gives.
   --
   -- A record which is itself packed to no more than the packing is aligned so, and is in its place. So is a
   -- bit-field, which is placed by its bits and is never aliased.


   function fits_its_Class (the_Record : in     ada_Type.composite.a_record.view;
                            own_Bytes  :    out Natural;
                            Alignment  :    out Natural) return Boolean;
   --
   -- True for a type extension whose record is written to be of the size of its class: one whose class is laid out
   -- (a class with a virtual base in it among them, since 2026-11-28), and whose parent is of the size of its class
   -- in turn.
   --
   -- GNAT begins a type extension after the whole of its parent, where C++ begins what the class adds in the unused
   -- tail of the base, so a record with a component for each member may be larger than the class: an array of them
   -- then has another stride than C++ gives it. What a class adds is reached by functions of the wrapper, and not
   -- by its components, so the record need only reserve the bytes which the class has beyond its parent: 'own_Bytes'
   -- of them, which may be none. 'Alignment' is that of the class, in bytes, where it is more than that of its
   -- parent, and 0 otherwise.


   type an_unsized_Kind is (Sized,
                            lacks_a_Member,            -- A member or a base class of its class was left out, as its type is not known.
                            is_left_to_GNAT,           -- It needs its places worked out, and its class cannot be followed.
                            is_a_constructed_Union,    -- It is a union which C++ constructs: an unchecked union has a discriminant, which a type of convention CPP may not have.
                            has_an_ineligible_Copy,    -- It can be neither copied nor moved, and is passed in registers ('has_an_ineligible_Copy' of 'c_Type').
                            holds_an_Unsized);         -- It holds an object of a record which is one of those, or is derived from one.

   function unsized_Kind (the_Record : in ada_Type.composite.a_record.view) return an_unsized_Kind;
   function is_Unsized   (the_Record : in ada_Type.composite.a_record.view) return Boolean;
   --
   -- True for a record which has not, or may not have, the layout of its class: a member or a base class of the
   -- class was left out, as its type is not known; or the record needs its places worked out and the class cannot be
   -- followed, so that it is left to GNAT; or the record holds an object of a record which is so, or is derived
   -- from one. Such a record may not be of the size of its class, and a member of it may be out of its place: C++
   -- alone can make an object of the class.


   function is_plain_Structure (the_Record : in ada_Type.composite.a_record.view) return Boolean;
   --
   -- True for a plain structure, as C++ lays one out: one whose unused tail a derived class leaves alone.


   function is_reduced_Base (the_Record : in ada_Type.composite.a_record.view;
                             Index      : in Positive;
                             Places     : in component_Places) return Boolean;
   --
   -- True for a component which is a base class, and which takes less than the size of its type.


   function placed_Name (the_Record : in ada_Type.composite.a_record.view;
                         Index      : in Positive;
                         Places     : in component_Places) return String;
   --
   -- The name of a component of a record which is laid out. A base class which takes less than its size is storage
   -- alone, as a component of its type would lie over the members which follow, and is reached by 'as_<base>'.

end ada_Layout;
