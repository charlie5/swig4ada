with
     ada_Type.elementary.scalar.discrete.enumeration,
     ada_Type.elementary.an_access,
     ada_Type.a_subType,
     ada_Package,
     ada_Variable,
     Logger,

     pointer_Hash,

     ada.Strings.unbounded,
     ada.Characters.handling,
     ada.Containers.Vectors,
     ada.Containers.indefinite_hashed_Maps,
     ada.Finalization,
     interfaces.C;


package body ada_Layout
is
   use ada_Type,
       ada_Type.composite.a_record,
       Logger,
       ada.Strings.unbounded,
       ada.Characters.handling;


   --  What is worked out of a record is kept while one question is answered.
   --
   --  The layout of a class is asked for more than once while that of a class which is derived from it, or which
   --  holds an object of it, is worked out: for its size, for what it takes as a base, for its place where it is an
   --  empty base, and for what it keeps of an empty base of its own. Each of those worked it out whole, and that of
   --  its own bases with it, so a chain of classes, each derived from the one before, took four times as long for
   --  each class more where the classes are empty, and twice as long where they are not (found on 2026-12-28, until
   --  when nothing was kept: one chain of twelve empty classes did not end in five minutes). So 'laid_Out_in_Parts'
   --  keeps what it gives of a record, and gives that where it is asked of the record again.
   --
   --  It is kept only while the engine answers one question ('a_Question', an object of which is declared by each
   --  function that asks of more than one record, or of one record more than once). The engine changes nothing of the
   --  model, so nothing which is kept is out of date meanwhile; and whoever asks may change the model between two
   --  questions, as the source generator does where it makes a class one which C++ alone makes.
   --
   type a_kept_Layout (Count : Natural) is
      record
         is_laid_Out : Boolean;
         Places      : component_Places (1 .. Count);
         Size        : Natural;
         Alignment   : Natural;
         data_Size   : Natural;
         own_Size    : Natural;
         own_Align   : Natural;
      end record;

   function Hashed is new pointer_Hash (ada_Type.composite.a_record.view);

   package kept_layout_Maps is new ada.Containers.indefinite_hashed_Maps (Key_type        => ada_Type.composite.a_record.view,
                                                                          Element_type    => a_kept_Layout,
                                                                          Hash            => Hashed,
                                                                          equivalent_Keys => "=");

   kept_Layouts  : kept_layout_Maps.Map;     -- Asked by its key alone, and never walked: it is hashed by an address.
   the_Questions : Natural := 0;             -- Those which are being answered, one within another.


   type a_Question is new ada.Finalization.limited_Controlled with null record;
   --
   --  While an object of it is declared, what is worked out of a record is kept: for a scope, which ends however it
   --  is left ('the_Question : a_Question with Unreferenced;').

   overriding
   procedure Initialize (Self : in out a_Question);
   overriding
   procedure Finalize   (Self : in out a_Question);



   overriding
   procedure Initialize (Self : in out a_Question)
   is
      pragma Unreferenced (Self);
   begin
      the_Questions := the_Questions + 1;
   end Initialize;



   overriding
   procedure Finalize (Self : in out a_Question)
   is
      pragma Unreferenced (Self);
   begin
      the_Questions := the_Questions - 1;

      if the_Questions = 0
      then
         kept_Layouts.clear;
      end if;
   end Finalize;



   function rounded_Up (Value : in Natural;   To : in Positive) return Natural
   is
   begin
      return ((Value + To - 1) / To) * To;
   end rounded_Up;



   function capped (Alignment : in Natural;   the_Record : in ada_Type.composite.a_record.view) return Natural
   --
   --  The alignment, in bits, which a member, a base class or the pointer to the table has in the class: no more than
   --  the packing of the class, where it has one ('#pragma pack (push, 1)').
   --
   is (if the_Record.Packing = 0 then Alignment
       else                           Natural'Min (Alignment, the_Record.Packing * 8));



   function held_Type (the_Type : in ada_Type.view) return ada_Type.view
   --
   --  The type of which an object of the type holds one or more: the type itself, through its subtypes, or the
   --  element of an array of them.
   --
   is
      Resolved : ada_Type.view := (if the_Type = null                  then null
                                   elsif the_Type.resolved_Type /= null then the_Type.resolved_Type
                                   else                                      the_Type);
   begin
      for Depth in 1 .. 8     -- An array of arrays.
      loop
         exit when Resolved = null
           or else Resolved.all not in ada_Type.composite.an_array.item'Class;

         Resolved := ada_Type.composite.an_array.view (Resolved).element_Type;

         if         Resolved /= null
           and then Resolved.resolved_Type /= null
         then
            Resolved := Resolved.resolved_Type;
         end if;
      end loop;

      return Resolved;
   end held_Type;



   function held_Record (the_Type : in ada_Type.view) return ada_Type.composite.a_record.view
   --
   --  The record which an object of the type holds, or null for any other type, a pointer among them.
   --
   is
      Held : constant ada_Type.view := held_Type (the_Type);
   begin
      return (if         Held /= null
                and then Held.all in ada_Type.composite.a_record.item'Class
              then ada_Type.composite.a_record.view (Held)
              else null);
   end held_Record;



   the_standard_String : constant String := "swig.std_strings.std_string";


   function is_a_standard_String (the_Type : in ada_Type.view) return Boolean
   --
   --  Whether the type is that of a string of the C++ standard library, by its own name or by another ('typedef
   --  std::string Text;'). It is a class which is no plain structure, of which the model has no more than its name.
   --
   is (         the_Type /= null
       and then (        to_Lower (to_String (the_Type.qualified_Name)) = the_standard_String
                 or else (         the_Type.resolved_Type /= null
                          and then to_Lower (to_String (the_Type.resolved_Type.qualified_Name)) = the_standard_String)));



   function Packing_of (the_Record : in ada_Type.composite.a_record.view;
                        Index      : in Positive) return Natural
   --
   --  The packing, in bytes, by which the component at the index is placed, or 0 where it has none: that of its
   --  class ('#pragma pack'), and one byte where an attribute packs the class ('__attribute__ ((packed))') and the
   --  component is a member which GCC then packs. It packs no base class, and no member which is a class, or an
   --  array of them, that is neither a plain structure nor packed by an attribute itself ('ignoring packed attribute
   --  because of unpacked non-POD field', as G++ warns): such a member is aligned as its type is, and those which
   --  follow it are packed all the same.
   --
   is
      the_Component : constant access ada_Variable.item'Class := the_Record.Components (Index);
      Held          :          ada_Type.composite.a_record.view;
   begin
      if        not the_Record.is_Packed
        or else the_Component.is_base_Class
        or else the_Component.is_virtual_Base
      then
         return the_Record.Packing;
      end if;

      Held := held_Record (the_Component.my_Type);

      if        (         Held /= null
                 and then not Held.is_Packed
                 and then not is_plain_Structure (Held))
        or else is_a_standard_String (the_Component.my_Type)
        or else is_a_standard_String (held_Type (the_Component.my_Type))
      then
         return the_Record.Packing;
      end if;

      return 1;
   end Packing_of;



   function capped (Alignment  : in Natural;
                    the_Record : in ada_Type.composite.a_record.view;
                    Index      : in Positive) return Natural
   --
   --  The alignment, in bits, which the component at the index has in the class, where its type has the alignment
   --  which is given: no more than its packing ('Packing_of'). An attribute may state an alignment of a member ('int x
   --  __attribute__ ((aligned (16)));', 'alignas (16) int x;'), by which GCC aligns it to that at least, whatever an
   --  attribute which packs the class says, and to no more than the packing of a pragma ('#pragma pack (push, 1)'),
   --  as G++ has it (measured on 2026-12-22, in C and in C++ alike: 'struct __attribute__ ((packed)) P { char c; int
   --  x __attribute__ ((aligned (4))); };' has 'x' at 4, and with '#pragma pack (1)' and 'aligned (8)' in its place
   --  at 1). An alignment which is stated to be less than that of the type is no part of it, as no attribute of a
   --  member lowers it but 'packed', which is not followed.
   --
   is
      Packing : constant Natural := Packing_of (the_Record, Index);
      Stated  : constant Natural := the_Record.Components (Index).stated_Alignment * 8;
      Own     : constant Natural := (if Packing = 0 then Alignment
                                     else              Natural'Min (Alignment, Packing * 8));
   begin
      if Stated = 0
      then
         return Own;
      end if;

      return (if the_Record.Packing = 0 then Natural'Max (Own, Stated)
              else                           Natural'Min (Natural'Max (Own, Stated),   the_Record.Packing * 8));
   end capped;



   function is_of_no_Length (the_Record : in ada_Type.composite.a_record.view;
                             Index      : in Positive) return Boolean
   is
      the_Component : constant access ada_Variable.item'Class := the_Record.Components (Index);
      the_Type      : constant ada_Type.view := (if the_Component.my_Type.resolved_Type /= null then the_Component.my_Type.resolved_Type
                                                 else                                                 the_Component.my_Type);
   begin
      if not the_Component.array_Bounds.is_Empty
      then
         return (for some Bound of the_Component.array_Bounds => Bound < 0);
      end if;

      return         the_Type.all in ada_Type.composite.an_array.item'Class     -- One of a typedef of such an array.
            and then (for some Bound of ada_Type.composite.an_array.view (the_Type).array_Dimensions_upper_Bound => Bound < 0);
   end is_of_no_Length;



   function takes_no_Room (the_Record : in ada_Type.composite.a_record.view;
                           Index      : in Positive) return Boolean
   is
      the_Component : constant access ada_Variable.item'Class := the_Record.Components (Index);
      the_Type      : constant ada_Type.view := (if the_Component.my_Type.resolved_Type /= null then the_Component.my_Type.resolved_Type
                                                 else                                                 the_Component.my_Type);
   begin
      if is_of_no_Length (the_Record, Index)
      then
         return True;
      end if;

      if         the_Component.array_Bounds.is_Empty
        and then not the_Component.is_base_Class
        and then not the_Component.is_virtual_Base
        and then the_Type.all in ada_Type.composite.a_record.item'Class
      then
         declare
            its_Record : constant ada_Type.composite.a_record.view := ada_Type.composite.a_record.view (the_Type);
            its_Places :          component_Places (1 .. its_Record.component_Count);
            Size       :          Natural;
            Alignment  :          Natural;
            data_Size  :          Natural;
         begin
            return          laid_Out (its_Record, its_Places, Size, Alignment, data_Size)
                   and then Size = 0;
         end;
      end if;

      return False;
   end takes_no_Room;



   function holds_Elements_of_no_Size (the_Record : in ada_Type.composite.a_record.view;
                                       Index      : in Positive) return Boolean
   is
      the_Component : constant access ada_Variable.item'Class := the_Record.Components (Index);
      the_Type      : constant ada_Type.view := (if the_Component.my_Type.resolved_Type /= null then the_Component.my_Type.resolved_Type
                                                 else                                                 the_Component.my_Type);
      the_Element   : constant ada_Type.composite.a_record.view := held_Record (the_Component.my_Type);
   begin
      if        the_Element = null
        or else the_Element = the_Record
        or else the_Type.all not in ada_Type.composite.an_array.item'Class
        or else is_of_no_Length (the_Record, Index)
      then
         return False;
      end if;

      declare
         its_Places : component_Places (1 .. the_Element.component_Count);
         Size       : Natural;
         Alignment  : Natural;
         data_Size  : Natural;
      begin
         return          laid_Out (the_Element, its_Places, Size, Alignment, data_Size)
                and then Size = 0;
      end;
   end holds_Elements_of_no_Size;



   function unsized_Kind (the_Record : in ada_Type.composite.a_record.view) return an_unsized_Kind
   is
      the_Question : a_Question with Unreferenced;


      function is_left_to_GNAT (the_Record : in ada_Type.composite.a_record.view) return Boolean
      --
      --  True for a record which GNAT would not lay out as C++ does, and which is not laid out here either: one which
      --  needs its places worked out (it has a bit-field, a base which takes less than its size, or members in the
      --  tail of a base) where the class cannot be followed (its bases are not as its record has them), and a type
      --  extension which is not written to be of the size of its class.
      --
      is
         the_Places : component_Places (1 .. the_Record.component_Count);
         the_Size   : Natural;
         Alignment  : Natural;
         data_Size  : Natural;
         own_Bytes  : Natural;
      begin
         return        (         needs_Layout (the_Record)
                        and then not laid_Out (the_Record, the_Places, the_Size, Alignment, data_Size))
               or else (         needs_Layout (the_Record)      -- An array of no length which a packing displaces
                        and then (for some Each in 1 .. the_Record.component_Count                   -- (see 'is_of_no_Length').
                                  =>         is_of_no_Length (the_Record, Each)
                                    and then Displacement (the_Record, Each) /= in_Place))
               or else (for some Each in 1 .. the_Record.component_Count      -- An array of structures of no size, to each
                        => holds_Elements_of_no_Size (the_Record, Each))      -- of which GNAT gives room.
               or else (         not the_Record.base_Classes.is_Empty
                        and then (        the_Record.component_Count > 0
                                  or else the_Record.Packing /= 0      -- Which may make it smaller than its parent, with no member.
                                  or else the_Record.is_Packed
                                  or else the_Record.stated_Alignment /= 0
                                  or else the_Record.layout_is_not_Followed)
                        and then not fits_its_Class (the_Record, own_Bytes, Alignment));
      end is_left_to_GNAT;


      function lacks (the_Record : in ada_Type.composite.a_record.view;   Depth : in Positive) return Boolean;


      function holds_one_which_lacks (the_Record : in ada_Type.composite.a_record.view;   Depth : in Positive) return Boolean
      --
      --  True where a base class of the record, or an object which it holds, is of a record which has not its layout.
      --
      is
      begin
         if Depth > 32
         then
            return False;
         end if;

         for Each of the_Record.base_Classes
         loop
            declare
               the_Base : constant ada_Type.composite.a_record.view := held_Record (Each);
            begin
               if         the_Base /= null
                 and then the_Base /= the_Record
                 and then lacks (the_Base, Depth + 1)
               then
                  return True;
               end if;
            end;
         end loop;

         for Each in 1 .. the_Record.component_Count
         loop
            declare
               the_Held : constant ada_Type.composite.a_record.view := held_Record (the_Record.Components (Each).my_Type);
            begin
               if         the_Held /= null
                 and then the_Held /= the_Record
                 and then lacks (the_Held, Depth + 1)
               then
                  return True;
               end if;
            end;
         end loop;

         return False;
      end holds_one_which_lacks;


      function is_a_constructed_Union (the_Record : in ada_Type.composite.a_record.view) return Boolean
      --
      --  True for a union which C++ constructs: one which declares a destructor or a copy constructor, or holds an
      --  object of a class which C++ constructs. No record of Ada is such a union.
      --
      is (         the_Record.is_Union
          and then the_Record.is_constructed_by_Cpp);


      function lacks (the_Record : in ada_Type.composite.a_record.view;   Depth : in Positive) return Boolean
      is (        the_Record.has_lost_Layout
          or else is_a_constructed_Union (the_Record)
          or else the_Record.has_an_ineligible_Copy
          or else holds_one_which_lacks (the_Record, Depth)
          or else is_left_to_GNAT (the_Record));

   begin
      return (if    the_Record.has_lost_Layout                       then lacks_a_Member
              elsif is_a_constructed_Union (the_Record)              then is_a_constructed_Union
              elsif the_Record.has_an_ineligible_Copy                then has_an_ineligible_Copy
              elsif holds_one_which_lacks (the_Record, Depth => 1)   then holds_an_Unsized
              elsif is_left_to_GNAT (the_Record)                     then is_left_to_GNAT
              else                                                        Sized);
   end unsized_Kind;



   function is_Unsized (the_Record : in ada_Type.composite.a_record.view) return Boolean
   is (unsized_Kind (the_Record) /= Sized);



   function is_plain_Structure (the_Record : in ada_Type.composite.a_record.view) return Boolean
   --
   --  True for a plain structure, as C++ lays one out: one whose unused tail a derived class leaves alone.
   --
   is
   begin
      if        not the_Record.is_layout_Pod
        or else the_Record.is_Virtual
      then
         return False;
      end if;

      for Each in 1 .. the_Record.component_Count
      loop
         declare
            the_Type : ada_Type.view := the_Record.Components (Each).my_Type;
         begin
            if the_Type.resolved_Type /= null
            then
               the_Type := the_Type.resolved_Type;
            end if;

            if the_Type.all in ada_Type.composite.an_array.item'Class
            then
               the_Type := ada_Type.composite.an_array.view (the_Type).element_Type;
            end if;

            if         the_Type.all in ada_Type.composite.a_record.item'Class
              and then not is_plain_Structure (ada_Type.composite.a_record.view (the_Type))
            then
               return False;     -- It has a member, or a base class, which is not one.
            end if;
         end;
      end loop;

      return True;
   end is_plain_Structure;



   function size_by_Name (the_Name : in String) return Natural
   --
   --  The size, in bits, of a standard type by its name in lower case, or 0. A pointer is one more than the size of an
   --  address, and an integer of the size of an address is of that size. (Until 2026-12-11 the two integers of that
   --  size, 'intptr_t' and 'uintptr_t', were not here, and a class with a member of one whose layout is worked out,
   --  as it has bit-fields or is derived from a class with virtual functions, was one whose layout is not known.)
   --
   is
   begin
      return (if    the_Name in "interfaces.c.strings.chars_ptr" | "system.address" | "swig.void_ptr"                     then Standard'Address_Size + 1
              elsif the_Name in "swig.intptr_t" | "swig.uintptr_t"                                                         then Standard'Address_Size

              elsif the_Name in   "interfaces.c.char"     | "interfaces.c.plain_char"  | "interfaces.c.signed_char" | "interfaces.c.unsigned_char"
                                | "swig.bool"             | "interfaces.c.c_bool"      | "interfaces.c.extensions.bool"
                                | "character"             | "short_short_integer"
                                | "interfaces.integer_8"  | "interfaces.unsigned_8"                                        then 8

              elsif the_Name in   "interfaces.c.short"    | "interfaces.c.unsigned_short" | "short_integer"
                                | "interfaces.integer_16" | "interfaces.unsigned_16"      | "interfaces.c.char16_t"        then 16

              elsif the_Name = "interfaces.c.wchar_t"                                                                      then interfaces.C.wchar_t'Size
              elsif the_Name = "interfaces.c.char32_t"                                                                     then 32

              elsif the_Name in "interfaces.c.int" | "interfaces.c.unsigned" | "integer" | "natural"                       then interfaces.C.int'Size

              elsif the_Name in "interfaces.integer_32" | "interfaces.unsigned_32" | "interfaces.c.c_float" | "float"      then 32

              elsif the_Name in   "interfaces.c.long" | "interfaces.c.unsigned_long" | "interfaces.c.size_t" | "interfaces.c.ptrdiff_t"
                                | "long_integer"                                                                           then interfaces.C.long'Size

              elsif the_Name in   "swig.long_long" | "swig.unsigned_long_long" | "interfaces.c.extensions.long_long"
                                | "interfaces.c.extensions.unsigned_long_long" | "long_long_integer"
                                | "interfaces.integer_64" | "interfaces.unsigned_64" | "interfaces.c.double" | "long_float" then 64

              elsif the_Name = "interfaces.c.long_double"                                                                   then interfaces.C.long_double'Size

              elsif the_Name in "swig.int128" | "swig.unsigned_int128" | "interfaces.integer_128" | "interfaces.unsigned_128" then 128
              else  0);
   end size_by_Name;



   function named_Size (the_Type : in ada_Type.view) return Natural
   --
   --  The size which 'size_by_Name' has for a type, by the first of its names which that knows: its own, and that of
   --  each type which it is a subtype of in turn; or 0. A typedef of a number is a subtype of the type of that number,
   --  which may itself be a subtype here of a type of another size: 'interfaces.c.char16_t' of 'Wide_Character',
   --  'interfaces.c.wchar_t' of the same, and 'interfaces.c.long_double' of 'long_Float'. (Until 2026-12-11 the name
   --  of the type and that of what it resolves to were asked, and none between: a member of a typedef of 'char16_t'
   --  was taken to be of 32 bits, and one of 'long double' of 64, in a class whose layout is worked out, which the
   --  check of the wrapper then refused.)
   --
   is
      Each : ada_Type.view := the_Type;
   begin
      while Each /= null
      loop
         declare
            the_Size : constant Natural := size_by_Name (to_Lower (to_String (Each.qualified_Name)));
         begin
            if the_Size /= 0
            then
               return the_Size;
            end if;
         end;

         exit when Each.all not in ada_Type.a_subType.item'Class;

         Each := ada_Type.a_subType.view (Each).base_Type;
      end loop;

      return 0;
   end named_Size;



   function stated_Alignment_of (the_Type : in ada_Type.view) return Natural
   --
   --  The alignment, in bits, which a typedef that names the type states ('typedef long loose __attribute__ ((aligned
   --  (1)));'), or nought: that of the nearest typedef which states one, as 'typedef loose again;' is aligned as 'loose'
   --  is.
   --
   is
      Each : ada_Type.view := the_Type;
   begin
      while      Each /= null
        and then Each.all in ada_Type.a_subType.item'Class
      loop
         if ada_Type.a_subType.view (Each).stated_Alignment /= 0
         then
            return ada_Type.a_subType.view (Each).stated_Alignment * 8;
         end if;

         Each := ada_Type.a_subType.view (Each).base_Type;
      end loop;

      --  A typedef of an array is an array type of its own ('typedef float vec4 [4] __attribute__ ((aligned (16)));').
      --
      if         Each /= null
        and then Each.all in ada_Type.composite.an_array.item'Class
      then
         return ada_Type.composite.an_array.view (Each).stated_Alignment * 8;
      end if;

      return 0;
   end stated_Alignment_of;



   function size_Known_as (the_Type  : in     ada_Type.view;
                           Bounds    : in     ada_Variable.array_bounds_Vectors.Vector;
                           as_Stated : in     Boolean;
                           Size      :    out Natural;
                           Alignment :    out Natural) return Boolean;
   --
   --  Gives the size and alignment, in bits, of a component of the type and array bounds: aligned as a typedef which
   --  names its type states ('as_Stated'), which is how C places it, or as the type of Ada is aligned, which a subtype
   --  does not change.



   function own_size_Known (the_Type  : in     ada_Type.view;
                            Bounds    : in     ada_Variable.array_bounds_Vectors.Vector;
                            as_Stated : in     Boolean;
                            Size      :    out Natural;
                            Alignment :    out Natural) return Boolean
   --
   --  Gives the size and alignment, in bits, of a component of the type and array bounds, by the type which its name
   --  stands for. What a typedef which names the type states is 'size_Known_as's to add.
   --
   is
      address_Size  : constant Natural := Standard'Address_Size;
      the_Resolved  : constant ada_Type.view := (if the_Type.resolved_Type /= null then the_Type.resolved_Type else the_Type);
      the_Name      : constant String  := to_Lower (to_String (the_Resolved.qualified_Name));
      Count         :          Natural := 1;
      element_Type  :          ada_Type.view;
   begin
      Size      := 0;
      Alignment := 8;

      if not Bounds.is_Empty
      then   -- An array, whose type is that of an array with no bounds.
         --
         --  One which is written with no length ('double data [];' and 'double data [0];', which a structure may end
         --  in) takes no room, and is aligned as its element is. (Until 2026-12-18 its size was not known, as the
         --  model did not tell it from an array whose length is not worked out: the record was left to GNAT, and the
         --  wrapper held no check of it. A class with a member of the latter is one whose layout is not followed,
         --  which the engine is not asked of.)
         --
         for Bound of Bounds
         loop
            Count := Count * (if Bound < 0 then 0 else Bound + 1);
         end loop;

         if the_Name in "interfaces.c.char_array" | "string"
         then
            Size := 8 * Count;
            return True;

         elsif the_Resolved.all in ada_Type.composite.an_array.item'Class
         then
            element_Type := ada_Type.composite.an_array.view (the_Resolved).element_Type;

            if not size_Known_as (element_Type, ada_Variable.array_bounds_Vectors.empty_Vector, as_Stated, Size, Alignment)
            then
               return False;
            end if;

            Size := Size * Count;
            return True;
         else
            return False;
         end if;
      end if;

      if is_a_standard_String (the_Type)     -- By its name or by another ('typedef std::string Text;': until 2026-11-28 a class
      then                                   -- with a member of such a type was not laid out, and nothing said so).
         --  A string of the C++ standard library, whose record gives its layout in GNU libstdc++.
         --
         Size      := 4 * address_Size;
         Alignment := address_Size;
         return True;
      end if;

      if        the_Resolved.all in ada_Type.elementary.an_access.item'Class
        or else named_Size (the_Type) = address_Size + 1     -- (See 'size_by_Name'.)
      then
         Size := address_Size;

      elsif named_Size (the_Type) /= 0
      then
         Size := named_Size (the_Type);

      elsif the_Resolved.all in ada_Type.elementary.scalar.discrete.enumeration.item'Class
      then
         Size := ada_Type.elementary.scalar.discrete.enumeration.view (the_Resolved).object_Size;

         if Size = 0
         then
            Size := interfaces.C.int'Size;
         end if;

      elsif the_Resolved.all in ada_Type.composite.a_record.item'Class
      then
         declare
            the_Record : constant ada_Type.composite.a_record.view := ada_Type.composite.a_record.view (the_Resolved);
            the_Places :          component_Places (1 .. the_Record.component_Count);
            data_Size  :          Natural;
         begin
            return laid_Out (the_Record, the_Places, Size, Alignment, data_Size);
         end;

      elsif the_Resolved.all in ada_Type.composite.an_array.item'Class
      then
         --  An array type with bounds of its own, which a typedef of an array makes ('typedef double triple [3];', and
         --  a typedef of a 'std::array'): as many elements as its bounds say, each aligned as an element is. (Until
         --  2026-12-11 its size was not known, and a class which is derived from one with virtual functions and has
         --  a member of such a type was one whose layout is not known.)
         --
         declare
            the_Array : constant ada_Type.composite.an_array.view := ada_Type.composite.an_array.view (the_Resolved);
         begin
            if the_Array.array_dimension_Count = 0
            then
               return False;
            end if;

            for Bound of the_Array.array_Dimensions_upper_Bound
            loop
               Count := Count * (if Bound < 0 then 0 else Bound + 1);     -- One of no given length takes no room.
            end loop;

            if not size_Known_as (the_Array.element_Type, ada_Variable.array_bounds_Vectors.empty_Vector, as_Stated, Size, Alignment)
            then
               return False;
            end if;

            Size := Size * Count;
            return True;
         end;
      else
         return False;
      end if;

      Alignment := Size;
      return True;
   end own_size_Known;



   function size_Known_as (the_Type  : in     ada_Type.view;
                           Bounds    : in     ada_Variable.array_bounds_Vectors.Vector;
                           as_Stated : in     Boolean;
                           Size      :    out Natural;
                           Alignment :    out Natural) return Boolean
   is
   begin
      if not own_size_Known (the_Type, Bounds, as_Stated, Size, Alignment)
      then
         return False;
      end if;

      --  A typedef which states an alignment makes a type of that alignment, which may be less than that of the type
      --  which it names: 'typedef long loose __attribute__ ((aligned (1)));' is of eight bytes and is aligned as a byte
      --  is. An array of them is aligned as its element is, which the type of the element then says.
      --
      if         as_Stated
        and then Bounds.is_Empty
        and then stated_Alignment_of (the_Type) /= 0
      then
         Alignment := stated_Alignment_of (the_Type);
      end if;

      return True;
   end size_Known_as;



   function size_Known (the_Type  : in     ada_Type.view;
                        Bounds    : in     ada_Variable.array_bounds_Vectors.Vector;
                        Size      :    out Natural;
                        Alignment :    out Natural) return Boolean
   --
   --  Gives the size and alignment, in bits, of a component of the type and array bounds, as C places it.
   --
   is (size_Known_as (the_Type, Bounds, True, Size, Alignment));



   function raised_Alignment (the_Array : in ada_Type.composite.an_array.view) return Natural
   is
      own_Size  : Natural;
      own_Align : Natural;
   begin
      if         the_Array.stated_Alignment /= 0
        and then own_size_Known (the_Array.all'Access, ada_Variable.array_bounds_Vectors.empty_Vector, False, own_Size, own_Align)
        and then the_Array.stated_Alignment * 8 > own_Align
      then
         return the_Array.stated_Alignment;
      end if;

      return 0;
   end raised_Alignment;



   function is_aligned_by_a_Typedef (the_Component : access ada_Variable.item'Class;
                                     to_Less       : in     Boolean) return Boolean
   --
   --  True for a component whose type, or whose element, a typedef aligns otherwise than the type of Ada is aligned
   --  ('typedef long loose __attribute__ ((aligned (1)));', and 'typedef int wide __attribute__ ((aligned (16)));'):
   --  to less, where that is asked, and otherwise to less or to more. (Until 2026-12-18 nothing was read of such a
   --  typedef: a structure with a member of one failed its check of layout.)
   --
   is
      of_one_Each   : ada_Variable.array_bounds_Vectors.Vector;
      stated_Size   : Natural;
      stated_Align  : Natural;
      own_Size      : Natural;
      own_Align     : Natural;
   begin
      if        the_Component.bit_Field >= 0     -- Placed by its bits.
        or else the_Component.is_raw_Storage     -- Bytes, which are aligned as a byte is.
      then
         return False;
      end if;

      for Each of the_Component.array_Bounds
      loop
         of_one_Each.append (0);
      end loop;

      return         size_Known_as (the_Component.my_Type, of_one_Each, True,  stated_Size, stated_Align)
            and then size_Known_as (the_Component.my_Type, of_one_Each, False, own_Size,    own_Align)
            and then (if to_Less then stated_Align <  own_Align
                                 else stated_Align /= own_Align);
   end is_aligned_by_a_Typedef;



   function is_Dynamic (the_Record : in ada_Type.composite.a_record.view) return Boolean
   --
   --  Whether the object has a pointer to a table of virtual functions: a class with virtual functions has, and so
   --  has one with a virtual base, as the table holds the place of the base.
   --
   is
   begin
      return the_Record.is_Virtual or else the_Record.has_virtual_Bases;
   end is_Dynamic;



   function laid_Out_in_Parts (the_Record : in     ada_Type.composite.a_record.view;
                               Places     :    out component_Places;
                               Size       :    out Natural;
                               Alignment  :    out Natural;
                               data_Size  :    out Natural;
                               own_Size   :    out Natural;
                               own_Align  :    out Natural) return Boolean;
   --
   --  As 'laid_Out', and with the size and alignment of the part of the object which is not its virtual bases (its
   --  'nvsize' and 'nvalign', as the Itanium C++ ABI names them): what it takes as a base of another class, which has
   --  the virtual bases after all else. Of a class with no virtual base, they are 'data_Size' and 'Alignment'.



   function as_Record (the_Type : in ada_Type.view) return ada_Type.composite.a_record.view
   is (if         the_Type /= null
         and then the_Type.all in ada_Type.composite.a_record.item'Class then ada_Type.composite.a_record.view (the_Type)
                                                                         else null);



   function is_an_empty_Class (the_Record : in ada_Type.composite.a_record.view) return Boolean
   --
   --  True for a class with no pointer to a table, no member and no base but such a class: it takes nothing as a base.
   --  (Until 2026-12-20 one with an empty base of its own was not taken for one: 'class no_copy : no_assign' of oneTBB.)
   --
   is (         not is_Dynamic (the_Record)
       and then (for all Each in 1 .. the_Record.component_Count =>          the_Record.Components (Each).is_base_Class
                                                                    and then as_Record (the_Record.Components (Each).my_Type) /= null
                                                                    and then is_an_empty_Class (as_Record (the_Record.Components (Each).my_Type))));



   --  Two objects of one class never have one address, so C++ never places an empty base class where another object of that
   --  class is: 'struct Part : no_copy { int n; };  struct Whole : no_copy { Part part; };' has 'part' four bytes from the
   --  start, as 'no_copy' of 'Whole' is at the start, and so is that of 'Part' in it. (Until 2026-12-20 each base and member
   --  was placed with no heed of it, and the check of the wrapper failed of such a class.)
   --
   type an_empty_Part is
      record
         the_Class : ada_Type.composite.a_record.view;
         Offset    : Natural;                              -- In bits, from the start of the object which holds it.
      end record;

   package empty_part_Vectors is new ada.Containers.Vectors (Positive, an_empty_Part);
   subtype empty_Parts        is empty_part_Vectors.Vector;


   procedure add_the_empty_Classes (of_the_Class : in     ada_Type.composite.a_record.view;
                                    Seen         : in out ada_Type.composite.a_record.Vector;
                                    To           : in out ada_Type.composite.a_record.Vector)
   --
   --  Adds each empty class of which an object of the class holds one, at any depth and wherever it is, once.
   --
   is
      procedure add (the_Part : in ada_Type.composite.a_record.view)
      is
      begin
         if the_Part /= null
         then
            add_the_empty_Classes (the_Part, Seen, To);
         end if;
      end add;

   begin
      if Seen.contains (of_the_Class)
      then
         return;
      end if;

      Seen.append (of_the_Class);

      if is_an_empty_Class (of_the_Class)
      then
         To.append (of_the_Class);
      end if;

      for Each of of_the_Class.base_Classes
      loop
         add (held_Record (Each));
      end loop;

      for Each in 1 .. of_the_Class.component_Count
      loop
         add (held_Record (of_the_Class.Components (Each).my_Type));
      end loop;

      for Each of of_the_Class.virtual_Bases
      loop
         add (held_Record (Each));
      end loop;
   end add_the_empty_Classes;



   function holds_one_empty_Class_twice (the_Record : in ada_Type.composite.a_record.view) return Boolean
   --
   --  Whether two of the bases and members of the class hold objects of one empty class, which may then be in each other's way.
   --
   is
      so_Far : ada_Type.composite.a_record.Vector;


      function repeats (the_Part : in ada_Type.composite.a_record.view) return Boolean
      is
         Seen : ada_Type.composite.a_record.Vector;
         Own  : ada_Type.composite.a_record.Vector;
      begin
         if the_Part = null
         then
            return False;
         end if;

         add_the_empty_Classes (the_Part, Seen, Own);

         if (for some Each of Own => so_Far.contains (Each))
         then
            return True;
         end if;

         for Each of Own
         loop
            so_Far.append (Each);
         end loop;

         return False;
      end repeats;

   begin
      return         not the_Record.is_Union     -- Whose members have one address, whatever they are.
            and then (        (for some Each of the_Record.base_Classes             => repeats (held_Record (Each)))
                      or else (for some Each in 1 .. the_Record.component_Count     => repeats (held_Record (the_Record.Components (Each).my_Type)))
                      or else (for some Each of the_Record.virtual_Bases            =>          not so_Far.contains (held_Record (Each))
                                                                                       and then repeats (held_Record (Each))));
   end holds_one_empty_Class_twice;



   procedure add_the_empty_Parts (the_Type : in     ada_Type.view;
                                  Bounds   : in     ada_Variable.array_bounds_Vectors.Vector;
                                  Offset   : in     Natural;
                                  To       : in out empty_Parts;
                                  Depth    : in     Positive := 1)
   --
   --  Adds each empty class which an object of the type holds, or is, with the place of it, where the object is at the offset.
   --
   --  Those which are far from the start of the object are passed over: another is placed at the start of its class, or after
   --  all which the class has so far.
   --
   is
      Furthest    : constant := 64 * 8;

      the_Record  : constant ada_Type.composite.a_record.view := held_Record (the_Type);
      whole_Size  :          Natural;
      each_Size   :          Natural;
      Alignment   :          Natural;
      Unused      :          Natural with Unreferenced;
   begin
      if        the_Record = null
        or else Offset > Furthest
        or else Depth  > 16
      then
         return;
      end if;

      declare
         the_Places : component_Places (1 .. the_Record.component_Count);
         each_Place : Natural := Offset;
      begin
         if        not size_Known (the_Type, Bounds, whole_Size, Alignment)
           or else not laid_Out   (the_Record, the_Places, each_Size, Alignment, Unused)
           or else each_Size = 0
         then
            return;
         end if;

         while         each_Place < Offset + whole_Size     -- Each element, of an array.
              and then each_Place <= Furthest
         loop
            if is_an_empty_Class (the_Record)
            then
               To.append (an_empty_Part'(the_Record, each_Place));
            end if;

            for Each of the_Record.base_Classes     -- The parent of a type extension.
            loop
               add_the_empty_Parts (Each, ada_Variable.array_bounds_Vectors.empty_Vector, each_Place, To, Depth + 1);
            end loop;

            for Each in 1 .. the_Record.component_Count
            loop
               declare
                  the_Component : constant access ada_Variable.item'Class := the_Record.Components (Each);
               begin
                  if         the_Component.bit_Field < 0
                    and then not the_Component.is_virtual_Base     -- Which is after all else, or shares a place.
                  then
                     add_the_empty_Parts (the_Component.my_Type, the_Component.array_Bounds,
                                          each_Place + (if         the_Component.is_base_Class
                                                          and then is_Dynamic (the_Record)
                                                          and then is_Dynamic (held_Record (the_Component.my_Type)) then 0     -- The primary base, whose
                                                                                                                    else the_Places (Each).First),     -- place is said less its pointer.
                                          To, Depth + 1);
                  end if;
               end;
            end loop;

            each_Place := each_Place + each_Size;
         end loop;
      end;
   end add_the_empty_Parts;



   function base_Part (the_Base  : in     ada_Type.composite.a_record.view;
                       Size      :    out Natural;
                       Alignment :    out Natural) return Boolean
   --
   --  What a class takes as a base of another, where C++ uses its tail: all of it for a plain structure, all but the
   --  tail for any other, the part of it which is not its virtual bases for one which has them (their places are those
   --  of the class which is derived), and nothing for one with no members.
   --
   is
      the_Places : component_Places (1 .. the_Base.component_Count);
      data_Size  : Natural;
      own_Size   : Natural;
      own_Align  : Natural;
   begin
      if not laid_Out_in_Parts (the_Base, the_Places, Size, Alignment, data_Size, own_Size, own_Align)
      then
         return False;
      end if;

      if is_an_empty_Class (the_Base)
      then
         Size := 0;

      elsif the_Base.has_virtual_Bases
      then
         Size      := own_Size;
         Alignment := own_Align;

      elsif not is_plain_Structure (the_Base)
      then
         Size := data_Size;
      end if;

      return True;
   end base_Part;



   procedure add_the_Bases (of_the_Class : in     ada_Type.composite.a_record.view;
                            To           : in out ada_Type.composite.a_record.Vector)
   --
   --  Adds each class which the class is derived from, however far, once.
   --
   is
      procedure add (the_Base : in ada_Type.composite.a_record.view)
      is
      begin
         if         the_Base /= null
           and then not To.contains (the_Base)
         then
            To.append (the_Base);
            add_the_Bases (the_Base, To);
         end if;
      end add;

   begin
      for Each of of_the_Class.base_Classes
      loop
         add (as_Record (Each));
      end loop;

      for Each in 1 .. of_the_Class.component_Count
      loop
         if of_the_Class.Components (Each).is_base_Class
         then
            add (as_Record (of_the_Class.Components (Each).my_Type));
         end if;
      end loop;

      for Each of of_the_Class.virtual_Bases
      loop
         add (as_Record (Each));
      end loop;
   end add_the_Bases;



   function shared_Base_of (the_Class : in ada_Type.composite.a_record.view) return ada_Type.composite.a_record.view
   --
   --  The base which the class inherits virtually and shares the pointer to its table with, at the start of the object
   --  (its primary base, where that is a virtual one), or null. Which base that is, the record is told: it is decided
   --  where the parent of the type is ('c_Type.shared_Base'), as the two must agree. (For a day, until 2026-11-28, it
   --  was worked out here as well, from the sizes.)
   --
   is (as_Record (the_Class.shared_Base));



   function is_shared_by_a_Base (the_Base     : in ada_Type.composite.a_record.view;
                                 of_the_Class : in ada_Type.composite.a_record.view) return Boolean
   --
   --  Whether a class which the class is derived from shares its pointer with the base, which is virtual: C++ then
   --  gives the base no place of its own among the virtual bases of the class, as it is where that class is (or at
   --  the start of the class itself, which may take it for its own).
   --
   is
      the_Bases : ada_Type.composite.a_record.Vector;
   begin
      add_the_Bases (of_the_Class, the_Bases);

      return (for some Each of the_Bases => shared_Base_of (Each) = the_Base);
   end is_shared_by_a_Base;



   function worked_Out_in_Parts (the_Record : in     ada_Type.composite.a_record.view;
                                 Places     :    out component_Places;
                                 Size       :    out Natural;
                                 Alignment  :    out Natural;
                                 data_Size  :    out Natural;
                                 own_Size   :    out Natural;
                                 own_Align  :    out Natural) return Boolean
   --
   --  What 'laid_Out_in_Parts' gives of a record, worked out afresh: it alone calls this, and whatever else asks for
   --  the layout of a record, here too, asks that one, which keeps it.
   --
   is
      use type ada_Type.composite.a_record.view;

      the_Component   : access ada_Variable.item'Class;
      Position        :        Natural := 0;     -- The next free bit.
      component_Size  :        Natural;
      component_Align :        Natural;
      in_own_Part     :        Boolean := True;  -- No virtual base has been placed yet.
      is_an_Extension : constant Boolean := not the_Record.base_Classes.is_Empty;
      Primary         :        Natural := 0;     -- The component of a class with no parent which is its primary base.
      the_Shared      :        ada_Type.composite.a_record.view;     -- A virtual base which is the primary base, and so is at the start.

      has_a_Part_of_no_Size : Boolean := False;

      is_Crowded  : constant Boolean     :=          not the_Record.is_of_C     -- Two objects of one type may have one address in C,
                                            and then holds_one_empty_Class_twice (the_Record);     -- where one of them has no size.
      placed_Here :          empty_Parts;          -- Each empty class which the class has so far, where that may be in the way of another.
      Extent      :          Natural     := 0;     -- Where what is placed ends, with the empty bases: they take no room which another part cannot use.


      function free_Place (the_Type : in ada_Type.view;
                           Bounds   : in ada_Variable.array_bounds_Vectors.Vector;
                           Place    : in Natural;
                           or_After : in Natural;
                           Step     : in Positive) return Natural
      --
      --  The place, in bits, of a base or a member: the one which is given or, where an empty class which it holds would be where
      --  another of that class is, the first after the other place, by its alignment, at which none is. It is noted as placed there.
      --
      is
         its_Own : empty_Parts;
         Result  : Natural := Place;


         function is_in_the_Way return Boolean
         is (for some Each of its_Own => placed_Here.contains (an_empty_Part'(Each.the_Class, Each.Offset + Result)));

      begin
         if not is_Crowded
         then
            return Place;
         end if;

         add_the_empty_Parts (the_Type, Bounds, 0, its_Own);

         if is_in_the_Way
         then
            Result := rounded_Up (or_After, Step);

            while is_in_the_Way
            loop
               Result := Result + Step;
            end loop;
         end if;

         for Each of its_Own
         loop
            placed_Here.append (an_empty_Part'(Each.the_Class, Each.Offset + Result));
         end loop;

         return Result;
      end free_Place;


      procedure place_an_empty_Base (the_Base      : in     ada_Type.view;
                                     its_Alignment : in     Natural;
                                     the_Place     :    out Natural)
      --
      --  An empty base class is at the start of the class, whatever else is there, or after all which the class has so far where
      --  another of its class is at the start. It takes no room, but the class is no smaller than its end.
      --
      is
         full_Size  : Natural;
         full_Align : Natural;
      begin
         the_Place := free_Place (the_Base, ada_Variable.array_bounds_Vectors.empty_Vector,
                                  Place    => 0,
                                  or_After => Position,
                                  Step     => its_Alignment);

         if size_Known (the_Base, ada_Variable.array_bounds_Vectors.empty_Vector, full_Size, full_Align)
         then
            Extent := Natural'Max (Extent, the_Place + full_Size);
         end if;

         Alignment := Natural'Max (Alignment, its_Alignment);
      end place_an_empty_Base;

   begin
      Size      := 0;
      Alignment := 8;
      data_Size := 0;
      own_Size  := 0;
      own_Align := 8;
      Places    := [others => <>];

      if        the_Record.has_lost_Layout                               -- A base class or a member could not be bound.
        or else (         the_Record.component_Count = 0                 -- A class which is declared and never defined
                 and then the_Record.layout_Name = ""                    -- cannot be told from one with no members.
                 and then not the_Record.is_Virtual
                 and then the_Record.base_Classes.is_Empty)
      then
         return False;
      end if;

      if the_Record.layout_is_not_Followed
      then
         --  An attribute places a member of the class otherwise than its type is aligned ('__attribute__ ((aligned
         --  (16)))' or 'packed' of a member, 'alignas' of one), or states an alignment of the class which is no
         --  number. It is not followed.
         --
         dlog ("An attribute changes the layout of the class of '" & the_Record.declaration_Package.qualified_Name & "' as is not followed.");
         return False;
      end if;

      if         the_Record.stated_Alignment /= 0
        and then (is_an_Extension or else is_Dynamic (the_Record))
      then
         --  A class with a pointer to a table whose alignment an attribute states: what that does to the places of
         --  its bases was not measured. It is not followed.
         --
         dlog ("The class of '" & the_Record.declaration_Package.qualified_Name & "' has a pointer to a table, and an alignment which an attribute states.");
         return False;
      end if;

      if         (for some Each in 1 .. the_Record.component_Count => the_Record.Components (Each).stated_Alignment /= 0)
        and then (is_an_Extension or else is_Dynamic (the_Record))
      then
         --  A class with a pointer to a table, a member of which an attribute aligns ('struct V { virtual ~V (); char c;
         --  alignas (32) int x; };'): its record is a tagged type of convention CPP, which can be given neither the
         --  size nor the alignment of the class. GNAT places an object of it as its components are aligned, and makes it
         --  no larger than they reach, where C++ makes the object to the end of the class (found on 2026-12-22: an
         --  object which Ada declared was at an address which was no multiple of the alignment, and the constructor
         --  wrote beyond one which Ada allocated). It is not followed.
         --
         dlog ("The class of '" & the_Record.declaration_Package.qualified_Name & "' has a pointer to a table, and a member whose alignment an attribute states.");
         return False;
      end if;

      if         (        the_Record.is_Packed
                  or else (         the_Record.Packing /= 0
                           and then the_Record.Packing * 8 < Standard'Address_Size))
        and then (is_an_Extension or else is_Dynamic (the_Record))
      then
         --  A class with a pointer to a table which is packed to less than a pointer: it is aligned as its packing
         --  has it, and is of a size which is no multiple of a pointer's, where a tagged type is aligned as a pointer
         --  is. It is not followed. (An attribute which packs the class packs the pointer to its table too: 'struct
         --  TF { virtual void f (); char c; long l; } __attribute__ ((packed));' is of 17 bytes.)
         --
         dlog ("The class of '" & the_Record.declaration_Package.qualified_Name & "' has a pointer to a table, and is packed to less than a pointer.");
         return False;
      end if;

      if is_an_Extension
      then
         --  A type extension: its class is derived from one with virtual functions, which is its parent in Ada, and its
         --  primary base in C++, at the start of the object, with the pointer to the table. C++ begins what the class
         --  adds in the unused tail of that base, as it does after any base which is no plain structure. (GNAT begins a
         --  type extension after the whole of its parent, so a record with a component for each member may be larger
         --  than its class: this is the layout of the class, by which the record is given its size, and a class which
         --  holds an object of it is laid out.)
         --
         --  Its virtual bases are after all else, as those of any class are: all of them, and not those alone which
         --  the record adds to that of its parent, so they are placed after the components (below). Until 2026-11-28 a
         --  class with a virtual base in it was not followed, and its record was left to GNAT.
         --
         declare
            use type ada.Containers.Count_type;

            the_Parent     : constant ada_Type.composite.a_record.view := as_Record (the_Record.base_Classes.first_Element);
            parent_Size    :          Natural;
            parent_Align   :          Natural;
            parent_Data    :          Natural;
            parent_Own     :          Natural;
            parent_Aligned :          Natural;
         begin
            if        the_Record.base_Classes.Length /= 1
              or else the_Parent = null
              or else not is_Dynamic (the_Parent)
            then
               return False;
            end if;

            if the_Record.parent_is_Virtual
            then
               --  The parent is a virtual base which has nothing but its pointer, and shares that of the class, at its
               --  start, where C++ takes it for the primary base too.
               --
               if shared_Base_of (the_Record) /= the_Parent
               then
                  dlog ("The primary base of '" & the_Record.declaration_Package.qualified_Name & "' is not its parent.");
                  return False;
               end if;

               the_Shared := the_Parent;
               Position   := Standard'Address_Size;
               Alignment  := capped (Standard'Address_Size, the_Record);
            else
               declare
                  parent_Places : component_Places (1 .. the_Parent.component_Count);
               begin
                  if not laid_Out_in_Parts (the_Parent, parent_Places, parent_Size, parent_Align, parent_Data, parent_Own, parent_Aligned)
                  then
                     return False;
                  end if;
               end;

               Position  := parent_Own;                             -- The part of the parent which is not its virtual bases, whose
               Alignment := capped (parent_Aligned, the_Record);    -- places are those of this class.
            end if;

            if is_Crowded
            then
               add_the_empty_Parts (the_Parent.all'Access, ada_Variable.array_bounds_Vectors.empty_Vector, 0, placed_Here);
            end if;
         end;

      elsif is_Dynamic (the_Record)
      then
         --  A class with no parent, and a pointer to a table. Its first base which has one, and which it does not inherit
         --  virtually, is its primary base, at the start of the object, and the class shares that pointer. (Of a class
         --  with virtual functions such a base has none, or it would be the parent of the type: it has the pointer for
         --  its virtual bases.) A primary base after another base is placed first by C++, which is not followed.
         --
         for Each in 1 .. the_Record.component_Count
         loop
            if         the_Record.Components (Each).is_base_Class
              and then not the_Record.Components (Each).is_virtual_Base
              and then as_Record (the_Record.Components (Each).my_Type) /= null
              and then is_Dynamic (as_Record (the_Record.Components (Each).my_Type))
            then
               Primary := Each;
               exit;
            end if;
         end loop;

         if Primary > 1
         then
            dlog ("The primary base of '" & the_Record.declaration_Package.qualified_Name & "' is not its first base.");
            return False;
         end if;

         if Primary = 0
         then
            --  With no such base the class has a pointer of its own, which comes first. A virtual base which has
            --  nothing else (a 'nearly empty' one, as the Itanium C++ ABI has it) may be the primary base: it shares
            --  the place of that pointer, at the start of the object ('c_Type.shared_Base' says which of them). One
            --  with virtual functions is the parent of the type of a class which has them, so the type of such a
            --  class has no parent only where that base has none.
            --
            Position   := Standard'Address_Size;
            Alignment  := capped (Standard'Address_Size, the_Record);
            the_Shared := shared_Base_of (the_Record);

            if         the_Record.is_Virtual
              and then the_Shared /= null
              and then the_Shared.is_Virtual
            then
               dlog ("The primary base of '" & the_Record.declaration_Package.qualified_Name & "' is a virtual base, which is not its parent.");
               return False;
            end if;

         elsif the_Record.is_Virtual
         then   -- The tag is the pointer of the primary base, whose component is the rest of it (below).
            Alignment := capped (Standard'Address_Size, the_Record);
         end if;
      end if;

      for Each in 1 .. the_Record.component_Count
      loop
         the_Component := the_Record.Components (Each);

         if         is_an_Extension
           and then the_Component.is_virtual_Base
         then
            goto next_Component;     -- Placed below, with those which the record of the parent has.
         end if;

         if not size_Known (the_Component.my_Type, the_Component.array_Bounds, component_Size, component_Align)
         then
            dlog (  "The size of '" & the_Component.my_Type.qualified_Name & "' is not known, for member '" & the_Component.Name
                  & "' of '" & the_Record.declaration_Package.qualified_Name & "'.");
            return False;
         end if;

         component_Align       := capped (component_Align, the_Record, Each);
         has_a_Part_of_no_Size := has_a_Part_of_no_Size or component_Size = 0;

         if         the_Component.is_virtual_Base
           and then in_own_Part
         then   -- The first virtual base: what has been placed is the part of the object which is not its virtual bases.
            own_Size    := rounded_Up (Natural'Max (Position, Extent), 8);
            own_Align   := Alignment;
            in_own_Part := False;
         end if;

         if         the_Component.is_base_Class
           and then the_Component.my_Type.all in ada_Type.composite.a_record.item'Class
         then   -- A base class takes less than its size, where C++ uses its tail: all but the tail, or nothing if it has no members.
            declare  -- One with virtual bases takes the part of it which is not those, whose places are its own class's.
               the_Base : constant ada_Type.composite.a_record.view := ada_Type.composite.a_record.view (the_Component.my_Type);
            begin
               if not base_Part (the_Base, component_Size, component_Align)
               then
                  return False;
               end if;

               component_Align := capped (component_Align, the_Record);

               if         Each = Primary
                 and then the_Record.is_Virtual
               then
                  --  The primary base of a tagged type with no parent: the tag is its pointer, and its component is
                  --  the rest of it, which may be nothing ('struct D0 : virtual Plain { int d; };  struct C : D0 {
                  --  virtual int f (); };' has four bytes of 'D0' after the tag).
                  --
                  Places (Each) := (First => Standard'Address_Size,
                                    Size  => Natural'Max (component_Size, Standard'Address_Size) - Standard'Address_Size);
                  Position      := Natural'Max (component_Size, Standard'Address_Size);
                  Alignment     := Natural'Max (Alignment, component_Align);

                  if is_Crowded
                  then
                     add_the_empty_Parts (the_Component.my_Type, the_Component.array_Bounds, 0, placed_Here);
                  end if;

                  goto next_Component;
               end if;

               if         the_Component.is_virtual_Base
                 and then the_Base = the_Shared
               then   -- At the start of the object, where it shares the place of the pointer to the table, which is the tag
                  Places (Each) := (First => 0,     -- of a tagged type: it then has no component.
                                    Size  => (if the_Record.is_Virtual then 0 else component_Size));
                  goto next_Component;
               end if;

               if         the_Component.is_virtual_Base
                 and then is_shared_by_a_Base (the_Base, of_the_Class => the_Record)
               then
                  --  A virtual base which a base of the class shares its pointer with is where that base is, and has no
                  --  place of its own ('struct N : virtual V0 {};  struct A : virtual N { int x; };  struct D : A { int d; };'
                  --  has 'N' at the start of 'A', and so of 'D'). It has no component: it would lie over that base. (Until
                  --  2026-11-28 it was placed after the members, and the class was taken to be larger than it is, which the
                  --  check of the wrapper found.)
                  --
                  Places (Each) := (First => Position, Size => 0);
                  goto next_Component;
               end if;

               if is_an_empty_Class (the_Base)
               then
                  Places (Each).Size := 0;
                  place_an_empty_Base (the_Component.my_Type, component_Align, Places (Each).First);
                  goto next_Component;
               end if;

               Position      := rounded_Up (Position, component_Align);
               Position      := free_Place (the_Component.my_Type, the_Component.array_Bounds, Position, Position + component_Align, component_Align);
               Places (Each) := (First => Position, Size => component_Size);
               Position      := Position + component_Size;
               Alignment     := Natural'Max (Alignment, component_Align);
            end;

         elsif the_Record.is_Union
         then
            Places (Each) := (First => 0, Size => (if the_Component.bit_Field >= 0 then the_Component.bit_Field else component_Size));
            Size          := Natural'Max (Size, component_Size);
            Alignment     := Natural'Max (Alignment, component_Align);

         elsif the_Component.bit_Field = 0
         then   -- A bit-field of no width ends the unit which holds the bit-fields before it.
            Position := rounded_Up (Position, component_Size);

         elsif the_Component.bit_Field > 0
         then   -- A bit-field does not cross a unit of its own type, unless its class is packed: it is then at the next
                -- bit, whatever the packing is (GCC leaves the rule out under a packing of 8 or of 16 too).
            if         the_Record.Packing = 0
              and then not the_Record.is_Packed
              and then Position / component_Size /= (Position + the_Component.bit_Field - 1) / component_Size
            then
               Position := rounded_Up (Position, component_Size);
            end if;

            Places (Each) := (First => Position, Size => the_Component.bit_Field);
            Position      := Position + the_Component.bit_Field;

            if not the_Component.is_anonymous_Bits     -- The type of a bit-field with no name does not align the record.
            then
               Alignment := Natural'Max (Alignment, component_Align);
            end if;

         else
            Position      := rounded_Up (Position, component_Align);
            Position      := free_Place (the_Component.my_Type, the_Component.array_Bounds, Position, Position + component_Align, component_Align);
            Places (Each) := (First => Position, Size => component_Size);
            Position      := Position + component_Size;
            Alignment     := Natural'Max (Alignment, component_Align);
         end if;

         <<next_Component>>
      end loop;

      if         is_an_Extension
        and then not the_Record.virtual_Bases.is_Empty
      then
         --  The virtual bases of a type extension: each which the class or a base of it inherits virtually, once, after
         --  all else, but for one which a class of them shares its pointer with, which is where that class is.
         --
         own_Size    := rounded_Up (Natural'Max (Position, Extent), 8);
         own_Align   := Alignment;
         in_own_Part := False;

         for Each of the_Record.virtual_Bases
         loop
            declare
               the_Base   : constant ada_Type.composite.a_record.view := as_Record (Each);
               base_Size  :          Natural;
               base_Align :          Natural;
            begin
               if the_Base = null
               then
                  return False;
               end if;

               if not (        the_Base = the_Shared
                       or else is_shared_by_a_Base (the_Base, of_the_Class => the_Record))
               then
                  if not base_Part (the_Base, base_Size, base_Align)
                  then
                     return False;
                  end if;

                  base_Align := capped (base_Align, the_Record);

                  if is_an_empty_Class (the_Base)
                  then
                     declare
                        Unused : Natural with Unreferenced;
                     begin
                        place_an_empty_Base (Each, base_Align, Unused);
                     end;
                  else
                     Position  := rounded_Up (Position, base_Align);
                     Position  := free_Place (Each, ada_Variable.array_bounds_Vectors.empty_Vector, Position, Position + base_Align, base_Align) + base_Size;
                     Alignment := Natural'Max (Alignment, base_Align);
                  end if;
               end if;
            end;
         end loop;
      end if;

      if not the_Record.is_Union
      then
         Size := Natural'Max (Position, Extent);
      end if;

      if is_an_empty_Class (the_Record)
      then
         --  A class of nothing but empty bases: one of them which has a base of its own keeps its component, as it lies over no
         --  member, unless it lies over another such base.
         --
         declare
            Last       : Natural := 0;
            full_Size  : Natural;
            full_Align : Natural;
         begin
            for Each in 1 .. the_Record.component_Count
            loop
               if         as_Record (the_Record.Components (Each).my_Type).component_Count > 0
                 and then Places (Each).First >= Last
                 and then size_Known (the_Record.Components (Each).my_Type, ada_Variable.array_bounds_Vectors.empty_Vector, full_Size, full_Align)
               then
                  Places (Each).Size := full_Size;
                  Last               := Places (Each).First + full_Size;
               end if;
            end loop;
         end;
      end if;

      if         Size = 0
        and then not has_a_Part_of_no_Size
        and then not the_Record.is_of_C
      then
         Size := 8;     -- A class with no members has the size of one byte. One whose members take no room ('struct
      end if;           -- bpf_raw_tracepoint_args { __u64 args [0]; };') takes none, as GCC has it (2026-12-20). Nor
                        -- does a structure of C with no members ('struct lock_class_key { };'), which GNU C gives no
                        -- size, so that what follows a member of one is where that member is. (Until 2026-12-27 it
                        -- was a byte in C too: the record of a structure which holds one was right, as GNAT gives a
                        -- null record no size either, and the check of its wrapper took it to be larger and failed.)

      data_Size := rounded_Up (Size, 8);

      --  The alignment which an attribute states of the class ('__attribute__ ((aligned (8)))'): the class is
      --  aligned to that at least, whatever its packing, and is of a multiple of it.
      --
      Alignment := Natural'Max (Alignment,   the_Record.stated_Alignment * 8);

      if in_own_Part
      then
         own_Size  := data_Size;
         own_Align := Alignment;
      end if;

      Size := rounded_Up (Size, Alignment);
      return True;
   end worked_Out_in_Parts;



   function laid_Out_in_Parts (the_Record : in     ada_Type.composite.a_record.view;
                               Places     :    out component_Places;
                               Size       :    out Natural;
                               Alignment  :    out Natural;
                               data_Size  :    out Natural;
                               own_Size   :    out Natural;
                               own_Align  :    out Natural) return Boolean
   is
      the_Question : a_Question with Unreferenced;
      Kept         : constant kept_layout_Maps.Cursor := kept_Layouts.find (the_Record);
      is_laid_Out  :          Boolean;
   begin
      if kept_layout_Maps.has_Element (Kept)
      then
         declare
            the_Layout : constant a_kept_Layout := kept_layout_Maps.Element (Kept);
         begin
            if the_Layout.Count = Places'Length     -- As it is, unless whoever asks gives room for more places than the record
            then                                    -- has components: such a one is answered afresh, as it was.
               Places    := the_Layout.Places;
               Size      := the_Layout.Size;
               Alignment := the_Layout.Alignment;
               data_Size := the_Layout.data_Size;
               own_Size  := the_Layout.own_Size;
               own_Align := the_Layout.own_Align;

               return the_Layout.is_laid_Out;
            end if;
         end;

         return worked_Out_in_Parts (the_Record, Places, Size, Alignment, data_Size, own_Size, own_Align);
      end if;

      is_laid_Out := worked_Out_in_Parts (the_Record, Places, Size, Alignment, data_Size, own_Size, own_Align);

      kept_Layouts.insert (the_Record, a_kept_Layout'(Count       => Places'Length,
                                                      is_laid_Out => is_laid_Out,
                                                      Places      => Places,
                                                      Size        => Size,
                                                      Alignment   => Alignment,
                                                      data_Size   => data_Size,
                                                      own_Size    => own_Size,
                                                      own_Align   => own_Align));
      return is_laid_Out;
   end laid_Out_in_Parts;



   function laid_Out (the_Record : in     ada_Type.composite.a_record.view;
                      Places     :    out component_Places;
                      Size       :    out Natural;
                      Alignment  :    out Natural;
                      data_Size  :    out Natural) return Boolean
   is
      own_Size  : Natural;
      own_Align : Natural;
   begin
      return laid_Out_in_Parts (the_Record, Places, Size, Alignment, data_Size, own_Size, own_Align);
   end laid_Out;



   function fits_its_Class (the_Record : in     ada_Type.composite.a_record.view;
                            own_Bytes  :    out Natural;
                            Alignment  :    out Natural) return Boolean
   is
      the_Question  : a_Question with Unreferenced;
      the_Places    : component_Places (1 .. the_Record.component_Count);
      the_Size      : Natural;
      the_Alignment : Natural;
      data_Size     : Natural;
   begin
      own_Bytes := 0;
      Alignment := 0;

      if        the_Record.base_Classes.is_Empty
        or else not laid_Out (the_Record, the_Places, the_Size, the_Alignment, data_Size)
      then
         return False;
      end if;

      declare
         the_Parent    : constant ada_Type.composite.a_record.view := ada_Type.composite.a_record.view (the_Record.base_Classes.first_Element);
         parent_Places :          component_Places (1 .. the_Parent.component_Count);
         parent_Size   :          Natural;
         parent_Align  :          Natural;
         parent_Data   :          Natural;
         parent_Bytes  :          Natural;
         parent_Fitted :          Natural;
      begin
         if        not laid_Out (the_Parent, parent_Places, parent_Size, parent_Align, parent_Data)     -- (Which it is, as the class is.)
           or else (         not the_Parent.base_Classes.is_Empty
                    and then not fits_its_Class (the_Parent, parent_Bytes, parent_Fitted))              -- The parent is larger than its class.
           or else the_Size < parent_Size
         then
            return False;
         end if;

         own_Bytes := (the_Size - parent_Size) / 8;
         Alignment := (if the_Alignment > parent_Align then the_Alignment / 8 else 0);
         return True;
      end;
   end fits_its_Class;



   function is_lowered_by_a_Typedef (the_Record : in ada_Type.composite.a_record.view;
                                     Index      : in Positive) return Boolean
   is (is_aligned_by_a_Typedef (the_Record.Components (Index), to_Less => True));



   function may_be_Displaced (the_Record : in ada_Type.composite.a_record.view;
                              Index      : in Positive) return Boolean
   --
   --  True for a component which the packing of its class places, or may place, where its type is not aligned: one of
   --  a type which is aligned to more than the packing, whatever its length (an array of no length is aligned as its
   --  elements are, 'int data [];'), or whose alignment is not known. The packing is that of the component
   --  ('Packing_of'): an attribute which packs the class packs its members, and not all of them.
   --
   is
      the_Component : constant access ada_Variable.item'Class := the_Record.Components (Index);
      of_one_Each   :          ada_Variable.array_bounds_Vectors.Vector;
      the_Size      :          Natural;
      the_Alignment :          Natural;
   begin
      if        the_Component.bit_Field >= 0     -- Placed by its bits, and never aliased.
        or else the_Component.is_raw_Storage     -- Bytes, which are aligned as a byte is.
      then
         return False;
      end if;

      --  One of a type which a typedef aligns to less than the type of Ada is aligned, whatever the packing: it is
      --  placed as the typedef says, which may be where its type is not aligned.
      --
      if is_aligned_by_a_Typedef (the_Component, to_Less => True)
      then
         return True;
      end if;

      if Packing_of (the_Record, Index) = 0
      then
         return False;
      end if;

      for Each of the_Component.array_Bounds
      loop
         of_one_Each.append (0);
      end loop;

      return        not size_Known (the_Component.my_Type, of_one_Each, the_Size, the_Alignment)
            or else capped (the_Alignment, the_Record, Index) < the_Alignment;     -- Which an alignment that is stated may raise.
   end may_be_Displaced;



   function Displacement (the_Record : in ada_Type.composite.a_record.view;
                          Index      : in Positive) return a_Displacement
   is
      the_Component : constant access ada_Variable.item'Class := the_Record.Components (Index);
      the_Type      :          ada_Type.view;
   begin
      if not may_be_Displaced (the_Record, Index)
      then
         return in_Place;
      end if;

      --  What it holds: its type, or the element of its array, through the dimensions of that.
      --
      the_Type := (if the_Component.my_Type.resolved_Type /= null then the_Component.my_Type.resolved_Type
                   else                                                 the_Component.my_Type);

      for Depth in 1 .. 8
      loop
         exit when the_Type.all not in ada_Type.composite.an_array.item'Class;

         the_Type := ada_Type.composite.an_array.view (the_Type).element_Type;

         if         the_Type /= null
           and then the_Type.resolved_Type /= null
         then
            the_Type := the_Type.resolved_Type;
         end if;

         if the_Type = null
         then
            return as_Storage;
         end if;
      end loop;

      return (if the_Type.all in ada_Type.composite.item'Class then as_Storage
              else                                                  Displaced);
   end Displacement;



   function needs_Layout (the_Record : in ada_Type.composite.a_record.view) return Boolean
   --
   --  True where GNAT would not lay the record out as C++ does: it has a bit-field, a base class which takes less
   --  than its size, a member which is storage alone (bytes, which GNAT does not align as C++ aligns the class
   --  that they are of: after a 'char' they were at the next byte, and all that followed was out of its place, which
   --  no check found, until 2026-11-27), or a component which a packing of its class displaces (so a union may need
   --  it too, which is then of another size and alignment than GNAT gives it). A type extension is left to GNAT, and
   --  its members are reached by functions.
   --
   is
      the_Question  : a_Question with Unreferenced;
      the_Places    : component_Places (1 .. the_Record.component_Count);
      the_Size      : Natural;
      the_Alignment : Natural;
      data_Size     : Natural;
      base_Size     : Natural;
      base_Align    : Natural;
   begin
      if not the_Record.base_Classes.is_Empty
      then
         return False;
      end if;

      if        the_Record.layout_is_not_Followed      -- It is no record which GNAT lays out as C does.
        or else the_Record.stated_Alignment /= 0       -- Its alignment, and so its size, are not those which GNAT would give it.
        or else (for some Each in 1 .. the_Record.component_Count     -- Nor where an attribute states the alignment of a member.
                 => the_Record.Components (Each).stated_Alignment /= 0)
      then
         return True;
      end if;

      --  A member of a type which a typedef aligns to less, or to more, than the type of Ada is aligned: GNAT would
      --  place it, and all that follows it, by the type.
      --
      if (for some Each in 1 .. the_Record.component_Count =>
            is_aligned_by_a_Typedef (the_Record.Components (Each), to_Less => False))
      then
         return True;
      end if;

      if the_Record.is_Union
      then
         return (for some Each in 1 .. the_Record.component_Count => may_be_Displaced (the_Record, Each));
      end if;

      if         (        the_Record.is_Packed
                  or else (         the_Record.Packing /= 0
                           and then the_Record.Packing * 8 < Standard'Address_Size))
        and then is_Dynamic (the_Record)
      then   -- It is not followed (see 'laid_Out_in_Parts'), and is no record which GNAT lays out as C++ does.
         return True;
      end if;

      if the_Record.contains_bit_Fields
      then
         return True;
      end if;

      if the_Record.has_virtual_Bases
      then   -- It has its virtual bases last, and, where it is not tagged, a pointer to a table, which GNAT does not give it.
         return True;
      end if;

      if not laid_Out (the_Record, the_Places, the_Size, the_Alignment, data_Size)
      then
         --  So that the warning is given. A packed class which is not followed, and whose packing may displace a member,
         --  is no record which GNAT may be left to lay out either. (A structure which ends in an array of numbers of no
         --  length was such a one until 2026-12-18; it is laid out now, and 'unsized_Kind' has its rule.)
         --
         return (for some Each in 1 .. the_Record.component_Count =>        the_Record.Components (Each).is_base_Class
                                                                    or else the_Record.Components (Each).is_raw_Storage
                                                                    or else may_be_Displaced (the_Record, Each));
      end if;

      if (for some Each in 1 .. the_Record.component_Count =>        the_Record.Components (Each).is_raw_Storage
                                                              or else may_be_Displaced (the_Record, Each))
      then
         return True;
      end if;

      for Each in 1 .. the_Record.component_Count
      loop
         if         the_Record.Components (Each).is_base_Class
           and then size_Known (the_Record.Components (Each).my_Type, ada_Variable.array_bounds_Vectors.empty_Vector, base_Size, base_Align)
           and then the_Places (Each).Size < base_Size
         then
            return True;
         end if;
      end loop;

      return False;
   end needs_Layout;



   function is_reduced_Base (the_Record : in ada_Type.composite.a_record.view;
                             Index      : in Positive;
                             Places     : in component_Places) return Boolean
   --
   --  True for a component which is a base class, and which takes less than the size of its type.
   --
   is
      the_Component : constant access ada_Variable.item'Class := the_Record.Components (Index);
      full_Size     :          Natural;
      full_Align    :          Natural;
   begin
      return          the_Component.is_base_Class
             and then size_Known (the_Component.my_Type, ada_Variable.array_bounds_Vectors.empty_Vector, full_Size, full_Align)
             and then Places (Index).Size < full_Size;
   end is_reduced_Base;



   function placed_Name (the_Record : in ada_Type.composite.a_record.view;
                         Index      : in Positive;
                         Places     : in component_Places) return String
   --
   --  The name of a component of a record which is laid out. A base class which takes less than its size is storage
   --  alone, as a component of its type would lie over the members which follow, and is reached by 'as_<base>'.
   --
   --  One which the transformer made storage alone is named so already ('is_raw_Storage': a base which is never
   --  constructed in Ada). (Until 2026-11-27 that was read from the name, by its last eight characters, so that a
   --  base class whose own name ends so, 'disk_storage', was not named as storage.)
   --
   --  A component which a packing of its class displaces, and which GNAT cannot place there by its type, is storage
   --  alone too (see 'Displacement').
   --
   is
      the_Component : constant access ada_Variable.item'Class := the_Record.Components (Index);
   begin
      return   to_String (the_Component.Name)
             & (if         (        is_reduced_Base (the_Record, Index, Places)
                            or else Displacement (the_Record, Index) = as_Storage)
                  and then not the_Component.is_raw_Storage
                then "_storage"
                else "");
   end placed_Name;

end ada_Layout;
