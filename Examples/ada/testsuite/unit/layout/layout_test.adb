with
     ada_Layout,
     ada_Package,
     ada_Variable,
     ada_Type.elementary.scalar.discrete.integer.signed,
     ada_Type.elementary.scalar.discrete.enumeration,
     ada_Type.elementary.scalar.real.float,
     ada_Type.a_subType,
     ada_Type.composite.a_record,
     ada_Type.composite.an_array,

     ada.Strings.unbounded,
     ada.Strings.fixed,
     ada.Calendar,

     Checks;


procedure layout_Test
--
--  Makes records by hand, and checks the place which the layout engine gives each of their
--  components against the place which GCC gives the members of the same class or structure.
--
is
   use ada_Layout,
       ada_Type,
       ada.Strings.unbounded,
       Checks;

   package Records  renames ada_Type.composite.a_record;
   package Integers renames ada_Type.elementary.scalar.discrete.integer.signed;

   function "+" (Text : in String) return unbounded_String
     renames to_unbounded_String;


   --  The packages and the standard types which the records are made of.
   --
   Standard_p   : constant ada_Package.view := ada_Package.new_ada_Package ("standard",                             is_Core => True);
   Interfaces_p : constant ada_Package.view := ada_Package.new_ada_Package ("interfaces", Parent => Standard_p,     is_Core => True);
   C_p          : constant ada_Package.view := ada_Package.new_ada_Package ("c",          Parent => Interfaces_p,   is_Core => True);
   Module_p     : constant ada_Package.view := ada_Package.new_ada_Package ("shapes",     Parent => Standard_p);
   Other_p      : constant ada_Package.view := ada_Package.new_ada_Package ("imported",   Parent => Standard_p);

   Char     : constant ada_Type.view := Integers.new_Item (C_p, +"char")    .all'Access;
   Short    : constant ada_Type.view := Integers.new_Item (C_p, +"short")   .all'Access;
   Int      : constant ada_Type.view := Integers.new_Item (C_p, +"int")     .all'Access;
   Unsigned : constant ada_Type.view := Integers.new_Item (C_p, +"unsigned").all'Access;
   Double   : constant ada_Type.view := Integers.new_Item (C_p, +"double")  .all'Access;


   function new_Record (Name : in String;   in_Package : in ada_Package.view := Module_p) return Records.view
   is
      the_Package : constant ada_Package.view := ada_Package.new_ada_Package (Name, Parent => in_Package);
   begin
      return Records.new_Item (the_Package, +"Item");
   end new_Record;


   procedure add (To : in Records.view;   Name              : in String;
                                          of_Type           : in ada_Type.view;
                                          Bits              : in Integer := ada_Variable.undefined_Bitfield;
                                          is_a_Base         : in Boolean := False;
                                          is_a_virtual_Base : in Boolean := False;
                                          Aligned           : in Natural := 0)     -- What an attribute states of the member, in bytes.
   is
      the_Component : constant ada_Variable.view := ada_Variable.new_ada_Variable (+Name, of_Type);
   begin
      the_Component.bit_Field        := Bits;
      the_Component.stated_Alignment := Aligned;
      the_Component.is_base_Class   := is_a_Base or is_a_virtual_Base;
      the_Component.is_virtual_Base := is_a_virtual_Base;
      To.add_Component (the_Component);

      if is_a_virtual_Base
      then   -- As the transformer tells the record of each base which its class inherits virtually.
         To.has_virtual_Bases;
         To.add_virtual_Base (of_Type);
      end if;
   end add;


   Size, Alignment, data_Size : Natural;

begin
   a_plain_structure :     -- struct { char c; int i; double d; }
   declare
      the_Record : constant Records.view := new_Record ("Plain");
      the_Places : component_Places (1 .. 3);
   begin
      add (the_Record, "c", Char);
      add (the_Record, "i", Int);
      add (the_Record, "d", Double);

      check (laid_Out (the_Record, the_Places, Size, Alignment, data_Size),   "a plain structure is laid out");
      check (the_Places (1).First = 0  and the_Places (1).Size = 8,           "its first member is at the start");
      check (the_Places (2).First = 32 and the_Places (2).Size = 32,          "an 'int' is aligned to four bytes");
      check (the_Places (3).First = 64,                                       "a 'double' is aligned to eight");
      check (Size = 128 and Alignment = 64,                                   "the structure has the size and alignment of C");
      check (not needs_Layout (the_Record),                                   "and GNAT lays it out the same, so it needs no clause");
      check (is_plain_Structure (the_Record),                                 "it is a plain structure");
   end a_plain_structure;

   bit_fields :            -- struct { unsigned a : 3; unsigned b : 5; unsigned c : 30; int d; }
   declare
      the_Record : constant Records.view := new_Record ("Bits");
      the_Places : component_Places (1 .. 4);
   begin
      add (the_Record, "a", Unsigned, Bits => 3);
      add (the_Record, "b", Unsigned, Bits => 5);
      add (the_Record, "c", Unsigned, Bits => 30);
      add (the_Record, "d", Int);

      check (laid_Out (the_Record, the_Places, Size, Alignment, data_Size),   "a structure with bit-fields is laid out");
      check (the_Places (1).First = 0 and the_Places (1).Size = 3,            "a bit-field is at the start");
      check (the_Places (2).First = 3 and the_Places (2).Size = 5,            "the next follows it within the same unit");
      check (the_Places (3).First = 32 and the_Places (3).Size = 30,          "one which would cross its unit begins the next unit");
      check (the_Places (4).First = 64,                                       "a member which is no bit-field follows, aligned");
      check (Size = 96,                                                       "the structure has the size of C");
      check (needs_Layout (the_Record),                                       "and needs a clause, as GNAT places bit-fields otherwise");
   end bit_fields;

   a_base_whose_tail_is_used :     -- struct Base { int i; char c; Base (); };   struct Derived : Base { char d; };
   declare
      the_Base    : constant Records.view := new_Record ("Base");
      the_Derived : constant Records.view := new_Record ("Derived");
      base_Places : component_Places (1 .. 2);
      the_Places  : component_Places (1 .. 2);
   begin
      add (the_Base, "i", Int);
      add (the_Base, "c", Char);
      the_Base.is_not_layout_Pod;     -- It declares a constructor.

      check (laid_Out (the_Base, base_Places, Size, Alignment, data_Size),    "a class with a constructor is laid out");
      check (Size = 64 and data_Size = 40,                                    "its size is eight bytes, of which five hold its members");

      add (the_Derived, "Base", the_Base.all'Access, is_a_Base => True);
      add (the_Derived, "d",    Char);
      the_Derived.is_not_layout_Pod;

      check (laid_Out (the_Derived, the_Places, Size, Alignment, data_Size),  "a class which is derived from it is laid out");
      check (the_Places (1).Size = 40,                                        "its base takes only what its members hold");
      check (the_Places (2).First = 40,                                       "so the member which it adds lies in the tail of the base");
      check (Size = 64,                                                       "and the class is no larger than its base");
      check (needs_Layout (the_Derived),                                      "it needs a clause");
      check (is_reduced_Base (the_Derived, 1, the_Places),                    "its base is a reduced one");
      check (placed_Name (the_Derived, 1, the_Places) = "Base_storage",       "which is storage alone, by name");
      check (placed_Name (the_Derived, 2, the_Places) = "d",                  "a member keeps its name");
   end a_base_whose_tail_is_used;

   the_name_of_a_base_which_is_storage :     -- Whether it is named as storage already, the component says, and not its name.
   declare
      the_Base    : constant Records.view := new_Record ("disk_storage");
      the_Derived : constant Records.view := new_Record ("small_disk");
      the_Other   : constant Records.view := new_Record ("other_disk");
      the_Places  : component_Places (1 .. 2);
   begin
      add (the_Base, "i", Int);
      add (the_Base, "c", Char);
      the_Base.is_not_layout_Pod;

      add (the_Derived, "disk_storage", the_Base.all'Access, is_a_Base => True);     -- struct small_disk : disk_storage { char d; };
      add (the_Derived, "d",            Char);
      the_Derived.is_not_layout_Pod;

      check (laid_Out (the_Derived, the_Places, Size, Alignment, data_Size),  "a class whose base has a name which ends in '_storage' is laid out");
      check (placed_Name (the_Derived, 1, the_Places) = "disk_storage_storage",
                                                                              "and the storage of that base is named as that of any other");

      add (the_Other, "Base_storage", the_Base.all'Access, is_a_Base => True);       -- One which the transformer made storage alone.
      add (the_Other, "d",            Char);
      the_Other.Components (1).is_raw_Storage := True;
      the_Other.is_not_layout_Pod;

      check (laid_Out (the_Other, the_Places, Size, Alignment, data_Size),    "a class whose base is storage alone already is laid out");
      check (placed_Name (the_Other, 1, the_Places) = "Base_storage",         "and that base keeps the name which says so");
   end the_name_of_a_base_which_is_storage;

   a_base_which_is_a_plain_structure :     -- struct Base { int i; char c; };   struct Derived : Base { char d; };
   declare
      the_Base    : constant Records.view := new_Record ("plain_Base");
      the_Derived : constant Records.view := new_Record ("plain_Derived");
      the_Places  : component_Places (1 .. 2);
   begin
      add (the_Base, "i", Int);
      add (the_Base, "c", Char);

      add (the_Derived, "plain_Base", the_Base.all'Access, is_a_Base => True);
      add (the_Derived, "d",          Char);
      the_Derived.is_not_layout_Pod;     -- It has a base class.

      check (laid_Out (the_Derived, the_Places, Size, Alignment, data_Size),  "a class which is derived from a plain structure is laid out");
      check (the_Places (1).Size = 64,                                        "its base takes the whole of its size");
      check (the_Places (2).First = 64,                                       "so the member which it adds follows the base");
      check (Size = 96,                                                       "and the class is larger than its base");
      check (not needs_Layout (the_Derived),                                  "GNAT lays it out the same");
   end a_base_which_is_a_plain_structure;

   a_class_of_another_module :
   declare
      the_Record : constant Records.view := new_Record ("Thing", in_Package => Other_p);
      the_Places : component_Places (1 .. 1);
   begin
      add (the_Record, "i", Int);

      --  The members of a class of an imported module are collected, so it is laid out as any other is.
      --
      check (laid_Out (the_Record, the_Places, Size, Alignment, data_Size),   "a class of an imported module is laid out");
      check (the_Places (1).First = 0 and Size = 32,                          "by the place and size of its members");
   end a_class_of_another_module;

   a_class_which_is_derived_from_a_virtual_one :     -- class Gate { int width;  virtual ~Gate (); };   class Door : public Gate { int bars; };
   declare
      the_Gate    : constant Records.view := new_Record ("Gate");
      the_Door    : constant Records.view := new_Record ("Door");
      the_House   : constant Records.view := new_Record ("House");     -- struct House { char letter;  Door front;  int rooms; };
      gate_Places : component_Places (1 .. 1);
      door_Places : component_Places (1 .. 1);
      the_Places  : component_Places (1 .. 3);
   begin
      add (the_Gate, "width", Int);
      the_Gate.has_virtual_Members;

      check (laid_Out (the_Gate, gate_Places, Size, Alignment, data_Size),    "a class with virtual functions is laid out");
      check (gate_Places (1).First = 64 and Size = 128 and data_Size = 96,    "its member follows the pointer to its table, and four bytes are left over");

      add (the_Door, "bars_storage", Int);
      the_Door.has_virtual_Members;
      the_Door.add_Base (the_Gate.all'Access);     -- Its parent, in Ada: the record is a type extension.

      check (laid_Out (the_Door, door_Places, Size, Alignment, data_Size),    "a class which is derived from it is laid out, as C++ has it");
      check (door_Places (1).First = 96,                                      "its member lies in the tail of its base");
      check (Size = 128,                                                      "and the class is no larger than its base");
      check (not needs_Layout (the_Door),                                     "the Ada record is left to GNAT, which begins it after its parent");

      add (the_House, "letter",        Char);
      add (the_House, "front_storage", the_Door.all'Access);
      add (the_House, "rooms",         Int);
      the_House.Components (2).is_raw_Storage := True;     -- As the transformer makes a member of a type extension.
      the_House.is_not_layout_Pod;

      check (laid_Out (the_House, the_Places, Size, Alignment, data_Size),    "a class with a member of it is laid out");
      check (the_Places (2).First = 64 and the_Places (2).Size = 128,         "the member is aligned as its class is, and takes the size of the class");
      check (the_Places (3).First = 192 and Size = 256,                       "and the member after it follows, in a class of the size of C++");
      check (needs_Layout (the_House),                                        "which needs a clause, as bytes are not aligned as the class is");
   end a_class_which_is_derived_from_a_virtual_one;

   a_type_extension_of_the_size_of_its_class :     -- What the record of a type extension reserves beyond its parent.
   declare
      long_Double : constant ada_Type.view := Integers.new_Item (C_p, +"long_double").all'Access;

      the_Gate    : constant Records.view := new_Record ("Gate");        -- class Gate { int width;  virtual ~Gate (); };
      the_Door    : constant Records.view := new_Record ("Door");        -- class Door   : public Gate   { int bars; };
      the_Wide    : constant Records.view := new_Record ("Wide");        -- class Wide   : public Gate   { double span; };
      the_Vault   : constant Records.view := new_Record ("Vault");       -- class Vault  : public Wide   { char lock;  int code; };
      the_Great   : constant Records.view := new_Record ("Great");       -- class Great  : public Gate   { long double weight; };
      the_Other   : constant Records.view := new_Record ("Other");       -- class Other   { int o;  virtual ~Other (); };
      the_Shared  : constant Records.view := new_Record ("Shared");      -- class Shared  : public Gate, virtual Other { int more; };
      the_Further : constant Records.view := new_Record ("Further");     -- class Further : public Shared { char far; };
      own_Bytes   : Natural;
      own_Align   : Natural;
   begin
      add (the_Gate, "width", Int);
      the_Gate.has_virtual_Members;

      add (the_Door, "bars_storage", Int);
      the_Door.has_virtual_Members;
      the_Door.add_Base (the_Gate.all'Access);

      add (the_Wide, "span_storage", Double);
      the_Wide.has_virtual_Members;
      the_Wide.add_Base (the_Gate.all'Access);

      add (the_Vault, "lock_storage", Char);
      add (the_Vault, "code_storage", Int);
      the_Vault.has_virtual_Members;
      the_Vault.add_Base (the_Wide.all'Access);

      add (the_Great, "weight_storage", long_Double);
      the_Great.has_virtual_Members;
      the_Great.add_Base (the_Gate.all'Access);

      add (the_Other, "o", Int);
      the_Other.has_virtual_Members;

      add (the_Shared, "more_storage",  Int);
      add (the_Shared, "Other_storage", the_Other.all'Access, is_a_virtual_Base => True);
      the_Shared.has_virtual_Members;
      the_Shared.add_Base (the_Gate.all'Access);

      add (the_Further, "far_storage", Char);     -- The record of its parent has the storage of the virtual base.
      the_Further.has_virtual_Members;
      the_Further.has_virtual_Bases;
      the_Further.add_virtual_Base (the_Other.all'Access);
      the_Further.add_Base (the_Shared.all'Access);

      check (not fits_its_Class (the_Gate, own_Bytes, own_Align),             "a class with no parent is no type extension");

      check (fits_its_Class (the_Door, own_Bytes, own_Align),                 "a type extension whose member lies in the tail of its base fits its class");
      check (own_Bytes = 0 and own_Align = 0,                                 "and reserves nothing beyond its parent");

      check (fits_its_Class (the_Wide, own_Bytes, own_Align),                 "one whose member is beyond its base fits its class");
      check (own_Bytes = 8,                                                   "and reserves the bytes of that member");

      check (fits_its_Class (the_Vault, own_Bytes, own_Align),                "one which is derived from another which fits does too");
      check (own_Bytes = 8,                                                   "and reserves what its class has beyond that one, to its alignment");

      check (fits_its_Class (the_Great, own_Bytes, own_Align),                "one whose member is aligned to more than its parent fits its class");
      check (own_Bytes = 16 and own_Align = 16,                               "and is given the alignment of its class");

      check (fits_its_Class (the_Shared, own_Bytes, own_Align),               "one with a virtual base fits its class");
      check (own_Bytes = 16,                                                  "and reserves its member, in the tail of its parent, and the virtual base after it");

      check (fits_its_Class (the_Further, own_Bytes, own_Align),              "one which is derived from that one does too, whose virtual base is further on");
      check (own_Bytes = 8,                                                   "and reserves what its class has beyond that one");
   end a_type_extension_of_the_size_of_its_class;

   a_parent_which_is_a_virtual_base :     -- The pointer which a class shares with a virtual base that has nothing else.
   declare
      the_Tag        : constant Records.view := new_Record ("Tag");         -- class Tag     { virtual ~Tag (); };
      the_Marked     : constant Records.view := new_Record ("Marked");      -- class Marked  : virtual Tag    { int n; };
      the_Stamped    : constant Records.view := new_Record ("Stamped");     -- class Stamped : public Marked  { int s; };
      the_Outer      : constant Records.view := new_Record ("Outer");       -- class Outer   : virtual Marked { int x; };
      marked_Places  : component_Places (1 .. 1);
      stamped_Places : component_Places (1 .. 1);
      outer_Places   : component_Places (1 .. 3);
      own_Bytes      : Natural;
      own_Align      : Natural;
   begin
      the_Tag.has_virtual_Members;

      add (the_Marked, "n_storage", Int);
      the_Marked.has_virtual_Members;
      the_Marked.has_virtual_Bases;
      the_Marked.add_virtual_Base (the_Tag.all'Access);
      the_Marked.add_Base (the_Tag.all'Access);     -- Its parent, which it inherits virtually,
      the_Marked.parent_is_Virtual;
      the_Marked.shares_the_Pointer_of (the_Tag.all'Access);     -- and shares the pointer of, as the transformer tells it.

      check (laid_Out (the_Marked, marked_Places, Size, Alignment, data_Size),   "a class whose parent is a virtual base with nothing but its pointer is laid out");
      check (marked_Places (1).First = 64 and Size = 128,                         "its member follows the pointer, which the two share");
      check (fits_its_Class (the_Marked, own_Bytes, own_Align),                   "and its record fits its class");
      check (own_Bytes = 8,                                                       "with that member beyond its parent");

      add (the_Stamped, "s_storage", Int);
      the_Stamped.has_virtual_Members;
      the_Stamped.has_virtual_Bases;
      the_Stamped.add_virtual_Base (the_Tag.all'Access);
      the_Stamped.add_Base (the_Marked.all'Access);

      check (laid_Out (the_Stamped, stamped_Places, Size, Alignment, data_Size),  "a class which is derived from that one is laid out");
      check (stamped_Places (1).First = 96,                                       "its member lies in the tail of its parent");
      check (Size = 128,                                                          "and the virtual base has no place of its own, as the parent shares its pointer");
      check (fits_its_Class (the_Stamped, own_Bytes, own_Align),                  "so its record fits its class");
      check (own_Bytes = 0,                                                       "and reserves nothing");

      add (the_Outer, "x",              Int);
      add (the_Outer, "Marked_storage", the_Marked.all'Access, is_a_virtual_Base => True);
      add (the_Outer, "Tag_storage",    the_Tag.all'Access,    is_a_virtual_Base => True);
      the_Outer.has_virtual_Members;
      the_Outer.shares_the_Pointer_of (the_Tag.all'Access);

      --  C++ has 'Outer' share the pointer of 'Tag', which it takes from 'Marked', so 'Tag' is the parent of its type
      --  ('c_Type.ada_Parent'). A record which shares the pointer of a base with virtual functions that is not its
      --  parent is not that of its class, which the engine does not lay out.
      --
      check (not laid_Out (the_Outer, outer_Places, Size, Alignment, data_Size),  "a class which shares the pointer of a base with virtual functions that is not its parent is not laid out");
   end a_parent_which_is_a_virtual_base;

   a_virtual_base_which_a_base_shares_its_pointer_with :
   declare
      the_V0   : constant Records.view := new_Record ("V0");     -- struct V0 { int a; };
      the_N    : constant Records.view := new_Record ("N");      -- struct N  : virtual V0 {};
      the_A    : constant Records.view := new_Record ("A");      -- struct A  : virtual N  { int x; };
      the_D    : constant Records.view := new_Record ("D");      -- struct D  : A          { int d; };
      a_Places : component_Places (1 .. 3);
      d_Places : component_Places (1 .. 4);
   begin
      add (the_V0, "a", Int);

      add (the_N, "V0", the_V0.all'Access, is_a_virtual_Base => True);

      add (the_A, "x",  Int);
      add (the_A, "N",  the_N.all'Access,  is_a_virtual_Base => True);
      add (the_A, "V0", the_V0.all'Access, is_a_virtual_Base => True);
      the_A.shares_the_Pointer_of (the_N.all'Access);

      check (laid_Out (the_A, a_Places, Size, Alignment, data_Size),          "a class whose virtual base has nothing but its pointer is laid out");
      check (a_Places (2).First = 0 and a_Places (1).First = 64,              "that base is at its start, where the two share the pointer, and its member follows");
      check (a_Places (3).First = 96 and Size = 128,                          "and the other virtual base is last");

      add (the_D, "A",  the_A.all'Access,  is_a_Base => True);
      add (the_D, "d",  Int);
      add (the_D, "N",  the_N.all'Access,  is_a_virtual_Base => True);
      add (the_D, "V0", the_V0.all'Access, is_a_virtual_Base => True);

      check (laid_Out (the_D, d_Places, Size, Alignment, data_Size),          "a class which is derived from that one is laid out");
      check (d_Places (1).First = 0 and d_Places (1).Size = 96,               "its base takes the part of it which is not its virtual bases");
      check (d_Places (2).First = 96,                                         "its member follows");
      check (d_Places (3).Size = 0,                                           "the virtual base which its base shares a pointer with has no place of its own");
      check (d_Places (4).First = 128 and Size = 192,                         "and the other is last, in a class of the size of C++");
   end a_virtual_base_which_a_base_shares_its_pointer_with;

   a_primary_base_with_no_virtual_function :     -- A class with virtual functions whose type has no parent, as its primary base has none.
   declare
      the_Plain    : constant Records.view := new_Record ("Flat");      -- struct Flat  { int p; };
      the_Loose    : constant Records.view := new_Record ("Loose");     -- struct Loose : virtual Flat {};
      the_Sheet    : constant Records.view := new_Record ("Sheet");     -- struct Sheet : virtual Loose { int lines;  virtual int fold (); };
      the_Wire     : constant Records.view := new_Record ("Wire");      -- struct Wire  : virtual Flat { int gauge; };
      the_Fence    : constant Records.view := new_Record ("Fence");     -- struct Fence : Wire { int posts;  virtual int climb (); };
      sheet_Places : component_Places (1 .. 3);
      fence_Places : component_Places (1 .. 3);
   begin
      add (the_Plain, "p", Int);
      add (the_Loose, "Flat", the_Plain.all'Access, is_a_virtual_Base => True);

      add (the_Sheet, "lines",         Int);
      add (the_Sheet, "Loose_storage", the_Loose.all'Access, is_a_virtual_Base => True);
      add (the_Sheet, "Flat_storage",  the_Plain.all'Access, is_a_virtual_Base => True);
      the_Sheet.has_virtual_Members;
      the_Sheet.shares_the_Pointer_of (the_Loose.all'Access);

      check (laid_Out (the_Sheet, sheet_Places, Size, Alignment, data_Size),  "a class which shares the pointer of a virtual base that has no virtual function is laid out");
      check (sheet_Places (1).First = 64,                                     "its member follows its tag, which is that pointer");
      check (sheet_Places (2).Size = 0,                                       "the base which shares it has no component, as the tag is there");
      check (sheet_Places (3).First = 96 and Size = 128,                      "and the other virtual base is last");

      add (the_Wire, "gauge", Int);
      add (the_Wire, "Flat",  the_Plain.all'Access, is_a_virtual_Base => True);

      add (the_Fence, "Wire_storage", the_Wire.all'Access,  is_a_Base => True);
      add (the_Fence, "posts",        Int);
      add (the_Fence, "Flat_storage", the_Plain.all'Access, is_a_virtual_Base => True);
      the_Fence.has_virtual_Members;

      check (laid_Out (the_Fence, fence_Places, Size, Alignment, data_Size),  "a class whose primary base is not virtual, and has no virtual function, is laid out");
      check (fence_Places (1).First = 64 and fence_Places (1).Size = 32,      "the component of that base is what it has after its pointer, which is the tag");
      check (fence_Places (2).First = 96,                                     "the member of the class follows");
      check (fence_Places (3).First = 128 and Size = 192,                     "and the virtual base is last, in a class of the size of C++");
   end a_primary_base_with_no_virtual_function;

   a_record_which_lacks_what_its_class_has :
   declare
      the_Whole   : constant Records.view := new_Record ("Whole");
      the_Lacking : constant Records.view := new_Record ("Lacking");
      the_Holder  : constant Records.view := new_Record ("Holding");
      the_Pointer : constant Records.view := new_Record ("Pointing");
      the_Child   : constant Records.view := new_Record ("Child");
   begin
      add (the_Whole,   "w", Int);

      add (the_Lacking, "l", Int);     -- struct Lacking { Unknown u;  int l; };
      the_Lacking.lose_Layout;

      add (the_Holder,  "first", Int);                          -- struct Holding { int first;  Lacking held; };
      add (the_Holder,  "held",  the_Lacking.all'Access);

      add (the_Pointer, "first", Int);                          -- struct Pointing { int first;  Whole held; };
      add (the_Pointer, "held",  the_Whole.all'Access);

      add (the_Child,   "Lacking_storage", the_Lacking.all'Access, is_a_Base => True);     -- struct Child : Lacking { int c; };
      add (the_Child,   "c",               Int);

      check (not is_Unsized (the_Whole),                                      "a record with all that its class has is of its size");
      check (    is_Unsized (the_Lacking),                                    "one which has lost a member is not");
      check (    is_Unsized (the_Holder),                                     "nor is one which holds such a record");
      check (not is_Unsized (the_Pointer),                                    "one which holds a whole record is");
      check (    is_Unsized (the_Child),                                      "and one which is derived from a record that lacks a member is not");
   end a_record_which_lacks_what_its_class_has;

   an_array_type_with_bounds_of_its_own :     -- typedef double triple [3];   typedef short grid [2][3];
   declare                                    -- struct Shaped { char c; triple t; grid g; char last; };
      package Arrays renames ada_Type.composite.an_array;

      the_Triple : constant ada_Type.view := Arrays.new_Item (Module_p, +"triple",
                                                              the_array_dimension_upper_Bounds => [1 => 2],
                                                              element_Type                     => Double).all'Access;
      the_Grid   : constant ada_Type.view := Arrays.new_Item (Module_p, +"grid",
                                                              the_array_dimension_upper_Bounds => [1 => 1, 2 => 2],
                                                              element_Type                     => Short).all'Access;
      the_Open   : constant ada_Type.view := Arrays.new_Item (Module_p, +"open",
                                                              the_array_dimension_upper_Bounds => [1 => Arrays.unConstrained],
                                                              element_Type                     => Double).all'Access;
      the_Record : constant Records.view  := new_Record ("Shaped");
      the_Places :          component_Places (1 .. 4);

      the_Vague  : constant Records.view  := new_Record ("Vague");     -- struct Vague { int n;  open o; };, of a typedef of no given length.
      no_Places  :          component_Places (1 .. 2);
   begin
      add (the_Record, "c",    Char);
      add (the_Record, "t",    the_Triple);
      add (the_Record, "g",    the_Grid);
      add (the_Record, "last", Char);

      check (laid_Out (the_Record, the_Places, Size, Alignment, data_Size),   "a structure with members of array types which have bounds of their own is laid out");
      check (the_Places (2).First = 64  and the_Places (2).Size = 192,        "such a member is as many elements as its bounds say, aligned as one of them");
      check (the_Places (3).First = 256 and the_Places (3).Size = 96,         "one of two dimensions");
      check (the_Places (4).First = 352,                                      "and what follows them is in its place");
      check (Size = 384 and Alignment = 64,                                   "the structure has the size and alignment of C");

      add (the_Vague, "n", Int);
      add (the_Vague, "o", the_Open);
      check (    laid_Out (the_Vague, no_Places, Size, Alignment, data_Size)   -- Until 2026-12-18 its size was not known.
             and no_Places (2).First = 64 and no_Places (2).Size = 0
             and Size = 64 and Alignment = 64
             and is_of_no_Length (the_Vague, 2),                              "a member of an array type of no given length takes no room, and is aligned as an element of it");
   end an_array_type_with_bounds_of_its_own;

   integers_of_the_size_of_an_Address :     -- struct { uintptr_t low : 4;  intptr_t mid : 5;  uintptr_t high : 40;  int after; }
   declare                                  -- struct { char c;  intptr_t back;  char d;  uintptr_t forth; }
      Swig_p     : constant ada_Package.view := ada_Package.new_ada_Package ("swig", Parent => Standard_p,   is_Core => True);
      intptr_t   : constant ada_Type.view    := Integers.new_Item (Swig_p, +"intptr_t") .all'Access;
      uintptr_t  : constant ada_Type.view    := Integers.new_Item (Swig_p, +"uintptr_t").all'Access;

      the_Reach  : constant Records.view := new_Record ("Reach");
      the_Span   : constant Records.view := new_Record ("Span");
      the_Places : component_Places (1 .. 4);
   begin
      add (the_Reach, "low",   uintptr_t, Bits => 4);
      add (the_Reach, "mid",   intptr_t,  Bits => 5);
      add (the_Reach, "high",  uintptr_t, Bits => 40);
      add (the_Reach, "after", Int);

      --  (Until 2026-12-11 the size of neither type was known, and no class with a member of one was laid out.)
      --
      check (laid_Out (the_Reach, the_Places, Size, Alignment, data_Size),    "a structure with bit-fields of the integers of the size of an address is laid out");
      check (the_Places (1).First = 0 and the_Places (2).First = 4,           "the bit-fields follow one another");
      check (the_Places (3).First = 9 and the_Places (3).Size = 40,           "one of forty bits is within the unit of its type, which is of 64");
      check (the_Places (4).First = 64 and Size = 128 and Alignment = 64,     "and the structure is aligned as an address is");

      add (the_Span, "c",     Char);
      add (the_Span, "back",  intptr_t);
      add (the_Span, "d",     Char);
      add (the_Span, "forth", uintptr_t);

      check (laid_Out (the_Span, the_Places, Size, Alignment, data_Size),     "a structure with members of them is laid out");
      check (the_Places (2).First = 64 and the_Places (2).Size = 64,          "an 'intptr_t' is of the size of an address, and aligned to it");
      check (the_Places (4).First = 192 and Size = 256,                       "as is a 'uintptr_t'");
   end integers_of_the_size_of_an_Address;

   typedefs_of_Numbers :     -- struct { char a;  unit16_t u;  char b;  again16_t v;  char c;  big_t big;  char d;  wide_t w; }
   declare                   -- struct { unit16_t a : 4;  unit16_t b : 10;  unit16_t c : 5;  int after; }
      package Subtypes   renames ada_Type.a_subType;
      package Characters renames ada_Type.elementary.scalar.discrete.enumeration;
      package Floats     renames ada_Type.elementary.scalar.real.float;

      --  The types as the forge makes them: a character of C is a subtype of one of Ada, and 'long double' of
      --  'long_Float', each of another size than the type which it is a subtype of.
      --
      wide_Character : constant ada_Type.view := Characters.new_Item (Standard_p, +"Wide_Character").all'Access;
      long_Float     : constant ada_Type.view := Floats    .new_Item (Standard_p, +"long_Float")    .all'Access;

      char16_t       : constant ada_Type.view := Subtypes.new_Subtype (C_p, +"char16_t",    base_Type => wide_Character).all'Access;
      wchar_t        : constant ada_Type.view := Subtypes.new_Subtype (C_p, +"wchar_t",     base_Type => wide_Character).all'Access;
      long_double    : constant ada_Type.view := Subtypes.new_Subtype (C_p, +"long_double", base_Type => long_Float)    .all'Access;

      --  The typedefs of the module, each a subtype of the type which it names.
      --
      unit16_t       : constant ada_Type.view := Subtypes.new_Subtype (Module_p, +"unit16_t",  base_Type => char16_t)   .all'Access;
      again16_t      : constant ada_Type.view := Subtypes.new_Subtype (Module_p, +"again16_t", base_Type => unit16_t)   .all'Access;
      big_t          : constant ada_Type.view := Subtypes.new_Subtype (Module_p, +"big_t",     base_Type => long_double).all'Access;
      wide_t         : constant ada_Type.view := Subtypes.new_Subtype (Module_p, +"wide_t",    base_Type => wchar_t)    .all'Access;

      the_Renamed : constant Records.view := new_Record ("Renamed");
      the_Units   : constant Records.view := new_Record ("Units");
      the_Places  : component_Places (1 .. 8);
   begin
      add (the_Renamed, "a",   Char);
      add (the_Renamed, "u",   unit16_t);
      add (the_Renamed, "b",   Char);
      add (the_Renamed, "v",   again16_t);
      add (the_Renamed, "c",   Char);
      add (the_Renamed, "big", big_t);
      add (the_Renamed, "d",   Char);
      add (the_Renamed, "w",   wide_t);

      --  The size of each is that of the first of its types which the engine knows by name. (Until 2026-12-11 it asked
      --  the typedef and the last of them alone, and took a typedef of 'char16_t' for 32 bits and one of 'long double'
      --  for 64.)
      --
      check (laid_Out (the_Renamed, the_Places, Size, Alignment, data_Size),  "a structure with members of typedefs of numbers is laid out");
      check (    the_Places (2).First = 16 and the_Places (2).Size = 16
             and the_Places (3).First = 32,                                   "a typedef of 'char16_t' is of sixteen bits");
      check (    the_Places (4).First = 48 and the_Places (4).Size = 16
             and the_Places (5).First = 64,                                   "as is a typedef of that typedef");
      check (    the_Places (6).First = 128 and the_Places (6).Size = 128
             and the_Places (7).First = 256,                                  "a typedef of 'long double' is of its size, and aligned to it");
      check (    the_Places (8).First = 288 and the_Places (8).Size = 32
             and Size = 384 and Alignment = 128,                              "and one of 'wchar_t' of its own");

      add (the_Units, "a",     unit16_t, Bits => 4);
      add (the_Units, "b",     unit16_t, Bits => 10);
      add (the_Units, "c",     unit16_t, Bits => 5);
      add (the_Units, "after", Int);

      check (laid_Out (the_Units, the_Places, Size, Alignment, data_Size),    "a structure with bit-fields of a typedef of 'char16_t' is laid out");
      check (the_Places (1).First = 0 and the_Places (2).First = 4,           "the bit-fields follow one another");
      check (the_Places (3).First = 16 and the_Places (3).Size = 5,           "one which does not fit the unit of its type, of sixteen bits, begins the next");
      check (the_Places (4).First = 32 and Size = 64 and Alignment = 32,      "and the member after them is in its place");
   end typedefs_of_Numbers;

   packed_classes :     -- Classes which '#pragma pack' packs, each laid out as GCC packs it.
   declare
      package Arrays renames ada_Type.composite.an_array;

      the_Trio    : constant ada_Type.view := Arrays.new_Item (Module_p, +"trio",     -- typedef int trio [3];
                                                               the_array_dimension_upper_Bounds => [1 => 2],
                                                               element_Type                     => Int).all'Access;

      the_Loose   : constant Records.view := new_Record ("Loose");        -- struct Loose  { char c;  int i; };, which is not packed.
      the_Plain   : constant Records.view := new_Record ("Plain");        -- struct Plain  { double d;  char t; };, likewise.

      the_Packed  : constant Records.view := new_Record ("Packed");       -- struct Packed { char kind;  double start;  int id; };
      the_Header  : constant Records.view := new_Record ("Header");       -- struct Header { char kind;  int length; };
      the_Holder  : constant Records.view := new_Record ("Holds");        -- struct Holds  { char c;  Loose loose;  Header head;  trio ids;  char last; };
      the_Mixed   : constant Records.view := new_Record ("Mixed");        -- union  Mixed  { int i;  double d;  char c; };
      the_Based   : constant Records.view := new_Record ("Based");        -- struct Based : Plain { char c; };
      the_Zero    : constant Records.view := new_Record ("Zero");         -- struct Zero   { char c;  int : 0;  char d; };
      the_Tabled  : constant Records.view := new_Record ("Tabled");       -- struct Tabled { virtual ~Tabled ();  char c;  double l; };
      the_Child   : constant Records.view := new_Record ("Child");        -- struct Child : Tabled8 { char c; };, packed to one byte.
      the_Two     : constant Records.view := new_Record ("Two");          -- struct Two    { char c;  int i;  double d;  short s;  char e; };, to two.
      the_Bits    : constant Records.view := new_Record ("Bits8");        -- struct Bits8  { unsigned a : 3;  unsigned b : 7;  unsigned c : 30;  char d; };, to eight.
      the_Eight   : constant Records.view := new_Record ("Eight");        -- struct Eight  { char c;  double d;  int i; };, to eight.
      the_Tabled8 : constant Records.view := new_Record ("Tabled8");      -- struct Tabled8 { virtual ~Tabled8 ();  int width; };, to eight.
      the_Open    : constant Records.view := new_Record ("Open");         -- struct Open   { char c;  int data []; };, to one.
      the_Text    : constant Records.view := new_Record ("Text");         -- struct Text   { char c;  char text []; };, to one.
      the_Ends    : constant Records.view := new_Record ("Ends");         -- struct Ends   { int count;  double data []; };, which is not packed.
      the_Even    : constant Records.view := new_Record ("Even");         -- struct Even   { char c;  int n;  int data []; };, to four.

      the_Places  : component_Places (1 .. 5);
   begin
      add (the_Loose, "c", Char);
      add (the_Loose, "i", Int);

      add (the_Plain, "d", Double);
      add (the_Plain, "t", Char);

      add (the_Packed, "kind",  Char);
      add (the_Packed, "start", Double);
      add (the_Packed, "id",    Int);
      the_Packed.Packing_is (1);

      check (laid_Out (the_Packed, the_Places (1 .. 3), Size, Alignment, data_Size),   "a structure which is packed to one byte is laid out");
      check (    the_Places (2).First = 8 and the_Places (2).Size = 64
             and the_Places (3).First = 72,                                   "each member follows the one before it, with nothing between");
      check (Size = 104 and Alignment = 8,                                    "the structure is of the size of its members, and aligned as a byte is");
      check (needs_Layout (the_Packed),                                       "and needs a clause, as GNAT aligns each member");
      check (    Displacement (the_Packed, 1) = in_Place
             and Displacement (the_Packed, 2) = Displaced
             and Displacement (the_Packed, 3) = Displaced,                    "a number which is out of its alignment is displaced, and one of a byte is not");

      add (the_Header, "kind",   Char);
      add (the_Header, "length", Int);
      the_Header.Packing_is (1);

      add (the_Holder, "c",     Char);
      add (the_Holder, "loose", the_Loose .all'Access);
      add (the_Holder, "head",  the_Header.all'Access);
      add (the_Holder, "ids",   the_Trio);
      add (the_Holder, "last",  Char);
      the_Holder.Packing_is (1);

      check (laid_Out (the_Holder, the_Places, Size, Alignment, data_Size),   "a packed structure which holds structures and an array is laid out");
      check (    the_Places (2).First = 8   and the_Places (2).Size = 64
             and the_Places (3).First = 72  and the_Places (3).Size = 40
             and the_Places (4).First = 112 and the_Places (4).Size = 96
             and the_Places (5).First = 208 and Size = 216,                   "each of them where GCC has it");
      check (Displacement (the_Holder, 2) = as_Storage,                       "a structure which is not packed, out of its alignment, is storage");
      check (placed_Name (the_Holder, 2, the_Places) = "loose_storage",       "and is named so");
      check (Displacement (the_Holder, 3) = in_Place,                         "one which is packed itself is in its place wherever it is");
      check (placed_Name (the_Holder, 3, the_Places) = "head",                "and keeps its name");
      check (Displacement (the_Holder, 4) = Displaced,                        "an array of numbers is displaced");

      add (the_Mixed, "i", Int);
      add (the_Mixed, "d", Double);
      add (the_Mixed, "c", Char);
      the_Mixed.is_Union;

      check (not needs_Layout (the_Mixed),                                    "a union which is not packed needs no clause");
      the_Mixed.Packing_is (1);
      check (laid_Out (the_Mixed, the_Places (1 .. 3), Size, Alignment, data_Size),   "a packed union is laid out");
      check (Size = 64 and Alignment = 8,                                     "it is aligned as a byte is");
      check (needs_Layout (the_Mixed),                                        "and needs a clause, for its alignment");

      add (the_Based, "Plain", the_Plain.all'Access, is_a_Base => True);
      add (the_Based, "c",     Char);
      the_Based.Packing_is (1);

      check (laid_Out (the_Based, the_Places (1 .. 2), Size, Alignment, data_Size),   "a packed class with a base class is laid out");
      check (the_Places (2).First = 128 and Size = 136 and Alignment = 8,     "the base takes its whole size, and the class is not aligned as the base is");
      check (Displacement (the_Based, 1) = as_Storage,                        "the base is storage, as it is out of its alignment");

      add (the_Zero, "c", Char);
      add (the_Zero, "",  Int, Bits => 0);
      add (the_Zero, "d", Char);
      the_Zero.Components (2).is_anonymous_Bits := True;
      the_Zero.Packing_is (1);

      check (laid_Out (the_Zero, the_Places (1 .. 3), Size, Alignment, data_Size),   "a packed structure with a bit-field of no width is laid out");
      check (the_Places (3).First = 32 and Size = 40 and Alignment = 8,       "the bit-field ends the unit of its type, whatever the packing");

      add (the_Two, "c", Char);
      add (the_Two, "i", Int);
      add (the_Two, "d", Double);
      add (the_Two, "s", Short);
      add (the_Two, "e", Char);
      the_Two.Packing_is (2);

      check (laid_Out (the_Two, the_Places, Size, Alignment, data_Size),      "a structure which is packed to two bytes is laid out");
      check (    the_Places (2).First = 16  and the_Places (3).First = 48
             and the_Places (4).First = 112 and the_Places (5).First = 128,   "no member is aligned to more than two bytes");
      check (Size = 144 and Alignment = 16,                                   "nor is the structure");
      check (    Displacement (the_Two, 2) = Displaced
             and Displacement (the_Two, 4) = in_Place,                        "a member of four bytes is displaced, and one of two is not");

      add (the_Bits, "a", Unsigned, Bits => 3);
      add (the_Bits, "b", Unsigned, Bits => 7);
      add (the_Bits, "c", Unsigned, Bits => 30);
      add (the_Bits, "d", Char);

      check (laid_Out (the_Bits, the_Places (1 .. 4), Size, Alignment, data_Size),   "bit-fields which are not packed are laid out");
      check (the_Places (3).First = 32 and Size = 96,                         "one which would cross its unit begins the next");
      the_Bits.Packing_is (8);
      check (laid_Out (the_Bits, the_Places (1 .. 4), Size, Alignment, data_Size),   "and so are they under a packing of eight bytes");
      check (the_Places (3).First = 10 and the_Places (4).First = 40,         "where the same bit-field is at the next bit, across its unit");
      check (Size = 64 and Alignment = 32,                                    "and the structure is smaller");

      add (the_Eight, "c", Char);
      add (the_Eight, "d", Double);
      add (the_Eight, "i", Int);
      the_Eight.Packing_is (8);

      check (laid_Out (the_Eight, the_Places (1 .. 3), Size, Alignment, data_Size),   "a structure under a packing which displaces nothing is laid out");
      check (the_Places (2).First = 64 and the_Places (3).First = 128 and Size = 192 and Alignment = 64,   "as it is with none");
      check (not needs_Layout (the_Eight),                                    "and needs no clause");

      add (the_Tabled, "c", Char);
      add (the_Tabled, "l", Double);
      the_Tabled.has_virtual_Members;
      the_Tabled.Packing_is (1);

      check (not laid_Out (the_Tabled, the_Places (1 .. 2), Size, Alignment, data_Size),   "a class with virtual functions which is packed to less than a pointer is not followed");
      check (needs_Layout (the_Tabled) and is_Unsized (the_Tabled),           "and is no record which GNAT is left to lay out");

      add (the_Tabled8, "width", Int);
      the_Tabled8.has_virtual_Members;
      the_Tabled8.Packing_is (8);

      check (laid_Out (the_Tabled8, the_Places (1 .. 1), Size, Alignment, data_Size),   "one which is packed to eight bytes is laid out");
      check (the_Places (1).First = 64 and Size = 128 and Alignment = 64,     "as it is with no packing");
      check (not needs_Layout (the_Tabled8) and not is_Unsized (the_Tabled8), "and is left to GNAT");

      the_Child.has_virtual_Members;
      the_Child.add_Base (the_Tabled8.all'Access);
      the_Child.Packing_is (1);

      check (is_Unsized (the_Child),                                          "a packed class which is derived from one with virtual functions is not of the size of its record, with no member of its own");

      add (the_Open, "c",    Char);
      add (the_Open, "data", Arrays.new_Item (Module_p, +"int_array",
                                              the_array_dimension_upper_Bounds => [1 => Arrays.unConstrained],
                                              element_Type                     => Int).all'Access);
      the_Open.Components (2).array_Bounds.append (-1);
      the_Open.Packing_is (1);

      check (needs_Layout (the_Open) and is_Unsized (the_Open),               "a packed structure which ends in an array of numbers of no length is not left to GNAT");

      add (the_Text, "c",    Char);
      add (the_Text, "text", Arrays.new_Item (C_p, +"char_array",
                                              the_array_dimension_upper_Bounds => [1 => Arrays.unConstrained],
                                              element_Type                     => Char).all'Access);
      the_Text.Components (2).array_Bounds.append (-1);
      the_Text.Packing_is (1);

      check (not needs_Layout (the_Text) and not is_Unsized (the_Text),       "one which ends in such an array of bytes is, as nothing of it is displaced");

      --  An array of no length takes no room, and is placed as its element is aligned. (Until 2026-12-18 no structure
      --  which ends in one was laid out, so the wrapper held no check of it.)
      --
      check (    laid_Out (the_Text, the_Places (1 .. 2), Size, Alignment, data_Size)
             and the_Places (2).First = 8 and the_Places (2).Size = 0
             and Size = 8 and Alignment = 8
             and is_of_no_Length (the_Text, 2) and not is_of_no_Length (the_Text, 1),
                                                                              "and it is laid out, its array taking no room after its last member");
      check (    laid_Out (the_Open, the_Places (1 .. 2), Size, Alignment, data_Size)
             and the_Places (2).First = 8 and the_Places (2).Size = 0
             and Displacement (the_Open, 2) /= in_Place,                      "the array of numbers is known to be out of its alignment, where GNAT takes no clause of it");

      add (the_Ends, "count", Int);
      add (the_Ends, "data",  Arrays.new_Item (Module_p, +"double_array",
                                               the_array_dimension_upper_Bounds => [1 => Arrays.unConstrained],
                                               element_Type                     => Double).all'Access);
      the_Ends.Components (2).array_Bounds.append (-1);

      check (    laid_Out (the_Ends, the_Places (1 .. 2), Size, Alignment, data_Size)
             and the_Places (2).First = 64 and the_Places (2).Size = 0
             and Size = 64 and Alignment = 64,                                "a structure which is not packed and ends in such an array is aligned as the element of that is, and the array follows its padding");
      check (not needs_Layout (the_Ends) and not is_Unsized (the_Ends),       "and is left to GNAT, which places it so");

      add (the_Even, "c",    Char);
      add (the_Even, "n",    Int);
      add (the_Even, "data", Arrays.new_Item (Module_p, +"int_array",
                                              the_array_dimension_upper_Bounds => [1 => Arrays.unConstrained],
                                              element_Type                     => Int).all'Access);
      the_Even.Components (3).array_Bounds.append (-1);
      the_Even.Packing_is (4);

      check (    laid_Out (the_Even, the_Places (1 .. 3), Size, Alignment, data_Size)
             and the_Places (2).First = 32
             and the_Places (3).First = 64 and the_Places (3).Size = 0
             and Size = 64 and Alignment = 32
             and not is_Unsized (the_Even),                                   "one whose packing leaves such an array in its alignment is of the size of its structure");
   end packed_classes;

   attributed_classes :     -- Classes whose layout an attribute states ('__attribute__ ((packed))', 'aligned (n)'), with the places of G++.
   declare
      use type a_Displacement;

      the_Plain   : constant Records.view := new_Record ("At_plain");     -- struct At_plain   { double l;  char t; };
      the_Made    : constant Records.view := new_Record ("At_made");      -- struct At_made    { double l;  char t;  At_made (); };, no plain structure.

      the_Packed  : constant Records.view := new_Record ("At_packed");    -- struct At_packed  { char c;  double l;  int i; } __attribute__ ((packed));
      the_Derived : constant Records.view := new_Record ("At_derived");   -- struct At_derived : At_made { char d;  int i; } __attribute__ ((packed));
      the_Holds   : constant Records.view := new_Record ("At_holds");     -- struct At_holds   { char c;  At_plain p;  At_made m;  char e;  double after; } __attribute__ ((packed));
      the_Aligned : constant Records.view := new_Record ("At_aligned");   -- struct At_aligned { char c;  int i; } __attribute__ ((aligned (16)));
      the_Lesser  : constant Records.view := new_Record ("At_lesser");    -- struct At_lesser  { char c;  double d; } __attribute__ ((aligned (2)));
      the_Both    : constant Records.view := new_Record ("At_both");      -- struct At_both    { char c;  double l;  int i; } __attribute__ ((packed, aligned (8)));
      the_Paired  : constant Records.view := new_Record ("At_paired");    -- struct At_paired  { char c;  double d; } __attribute__ ((aligned (8)));, under '#pragma pack (2)'.
      the_Twice   : constant Records.view := new_Record ("At_twice");     -- struct At_twice   { char c;  int i; } __attribute__ ((packed));, under '#pragma pack (2)'.
      the_Bits    : constant Records.view := new_Record ("At_bits");      -- struct At_bits    { char c;  int a : 3;  int b : 30;  char d; } __attribute__ ((packed));
      the_Either  : constant Records.view := new_Record ("At_either");    -- union  At_either  { char c;  double l; } __attribute__ ((packed));
      the_Tabled  : constant Records.view := new_Record ("At_tabled");    -- struct At_tabled  { virtual ~At_tabled ();  char c;  double l; } __attribute__ ((packed));
      the_Wide    : constant Records.view := new_Record ("At_wide");      -- struct At_wide    { virtual ~At_wide ();  char c; } __attribute__ ((aligned (16)));
      the_Member  : constant Records.view := new_Record ("At_member");    -- struct At_member  { char c;  int d __attribute__ ((packed));  char e; };
      the_Raised  : constant Records.view := new_Record ("At_raised");    -- struct At_raised  { char c;  alignas (16) int x;  char d; };
      the_Kept    : constant Records.view := new_Record ("At_kept");      -- struct At_kept    { char c;  int x __attribute__ ((aligned (4)));  char e; } __attribute__ ((packed));
      the_Capped  : constant Records.view := new_Record ("At_capped");    -- struct At_capped  { char c;  int x __attribute__ ((aligned (8)));  char e; };, under '#pragma pack (1)'.
      the_Lowered : constant Records.view := new_Record ("At_lowered");   -- struct At_lowered { char c;  double d __attribute__ ((aligned (2))); };
      the_Joined  : constant Records.view := new_Record ("At_joined");    -- union  At_joined  { char c;  int x __attribute__ ((aligned (32))); };
      the_Virtual : constant Records.view := new_Record ("At_virtual");   -- struct At_virtual { virtual ~At_virtual ();  char c;  alignas (32) int x; };

      the_Places  : component_Places (1 .. 5);
   begin
      add (the_Plain, "l", Double);
      add (the_Plain, "t", Char);

      add (the_Made, "l", Double);
      add (the_Made, "t", Char);
      the_Made.is_not_layout_Pod;     -- It declares a constructor.

      add (the_Packed, "c", Char);
      add (the_Packed, "l", Double);
      add (the_Packed, "i", Int);
      the_Packed.is_Packed;

      check (laid_Out (the_Packed, the_Places (1 .. 3), Size, Alignment, data_Size),   "a structure which an attribute packs is laid out");
      check (    the_Places (2).First = 8 and the_Places (3).First = 72
             and Size = 104 and Alignment = 8,                                "its members follow one another, and it is aligned as a byte is");
      check (    needs_Layout (the_Packed)
             and Displacement (the_Packed, 2) = Displaced,                    "it needs a clause, and a number which is out of its alignment is displaced");

      --  G++ does not pack a base class: it is where its type is aligned, and the members of the class are in its tail.
      --
      add (the_Derived, "At_made", the_Made.all'Access, is_a_Base => True);
      add (the_Derived, "d",       Char);
      add (the_Derived, "i",       Int);
      the_Derived.is_not_layout_Pod;
      the_Derived.is_Packed;

      check (laid_Out (the_Derived, the_Places (1 .. 3), Size, Alignment, data_Size),   "a class with a base class which an attribute packs is laid out");
      check (    the_Places (1).First = 0  and the_Places (1).Size = 72
             and the_Places (2).First = 72 and the_Places (3).First = 80,     "its members are packed, in the tail of the base");
      check (Size = 128 and Alignment = 64,                                   "and it is aligned as its base is, which the attribute does not pack");
      check (    Displacement (the_Derived, 1) = in_Place
             and Displacement (the_Derived, 3) = Displaced,                   "the base is in its place, and a member is displaced");

      --  Nor a member which is a class that is no plain structure; one which is, it packs, and the members which follow.
      --
      add (the_Holds, "c",     Char);
      add (the_Holds, "p",     the_Plain.all'Access);
      add (the_Holds, "m",     the_Made .all'Access);
      add (the_Holds, "e",     Char);
      add (the_Holds, "after", Double);
      the_Holds.is_not_layout_Pod;
      the_Holds.is_Packed;

      check (laid_Out (the_Holds, the_Places, Size, Alignment, data_Size),    "a packed class which holds a plain structure, and a class which is none, is laid out");
      check (    the_Places (2).First = 8   and the_Places (2).Size = 128
             and the_Places (3).First = 192 and the_Places (3).Size = 128
             and the_Places (4).First = 320 and the_Places (5).First = 328,   "the plain structure is packed, the class is aligned as its type is, and what follows it is packed");
      check (Size = 448 and Alignment = 64,                                   "the class is aligned as the member which is not packed");
      check (    Displacement (the_Holds, 2) = as_Storage
             and Displacement (the_Holds, 3) = in_Place
             and Displacement (the_Holds, 5) = Displaced,                     "the plain structure is storage, the class is in its place, and the number after it is displaced");

      --  An alignment which is stated: it raises that of the class, and the size is a multiple of it.
      --
      add (the_Aligned, "c", Char);
      add (the_Aligned, "i", Int);
      the_Aligned.stated_Alignment_is (16);

      check (laid_Out (the_Aligned, the_Places (1 .. 2), Size, Alignment, data_Size),   "a structure which an attribute aligns is laid out");
      check (the_Places (2).First = 32 and Size = 128 and Alignment = 128,    "its members are where they were, and it is of sixteen bytes, aligned to sixteen");
      check (needs_Layout (the_Aligned),                                      "it needs a clause, as GNAT would give it another size");

      add (the_Lesser, "c", Char);
      add (the_Lesser, "d", Double);
      the_Lesser.stated_Alignment_is (2);

      check (laid_Out (the_Lesser, the_Places (1 .. 2), Size, Alignment, data_Size),   "one which an attribute aligns to less than its members is laid out");
      check (the_Places (2).First = 64 and Size = 128 and Alignment = 64,     "and is aligned as it was: the attribute raises an alignment, and lowers none");

      add (the_Both, "c", Char);
      add (the_Both, "l", Double);
      add (the_Both, "i", Int);
      the_Both.is_Packed;
      the_Both.stated_Alignment_is (8);

      check (laid_Out (the_Both, the_Places (1 .. 3), Size, Alignment, data_Size),   "a structure which is packed and aligned is laid out");
      check (    the_Places (2).First = 8 and the_Places (3).First = 72
             and Size = 128 and Alignment = 64,                               "its members are packed, and it is of a multiple of its alignment");

      add (the_Paired, "c", Char);
      add (the_Paired, "d", Double);
      the_Paired.Packing_is (2);
      the_Paired.stated_Alignment_is (8);

      check (laid_Out (the_Paired, the_Places (1 .. 2), Size, Alignment, data_Size),   "one which a pragma packs and an attribute aligns is laid out");
      check (the_Places (2).First = 16 and Size = 128 and Alignment = 64,     "its members by the pragma, and the structure by the attribute");

      add (the_Twice, "c", Char);
      add (the_Twice, "i", Int);
      the_Twice.Packing_is (2);
      the_Twice.is_Packed;

      check (laid_Out (the_Twice, the_Places (1 .. 2), Size, Alignment, data_Size),   "one which a pragma packs to two bytes and an attribute packs is laid out");
      check (the_Places (2).First = 8 and Size = 40 and Alignment = 8,        "by the attribute, which packs to one");

      add (the_Bits, "c", Char);
      add (the_Bits, "a", Int, Bits => 3);
      add (the_Bits, "b", Int, Bits => 30);
      add (the_Bits, "d", Char);
      the_Bits.is_Packed;

      check (laid_Out (the_Bits, the_Places (1 .. 4), Size, Alignment, data_Size),   "bit-fields which an attribute packs are laid out");
      check (    the_Places (2).First = 8  and the_Places (3).First = 11
             and the_Places (4).First = 48 and Size = 56 and Alignment = 8,   "each at the next bit, across the unit of its type");

      add (the_Either, "c", Char);
      add (the_Either, "l", Double);
      the_Either.is_Union;
      the_Either.is_Packed;

      check (laid_Out (the_Either, the_Places (1 .. 2), Size, Alignment, data_Size),   "a union which an attribute packs is laid out");
      check (Size = 64 and Alignment = 8 and needs_Layout (the_Either),       "it is aligned as a byte is, and needs a clause for that");

      --  What is not followed.
      --
      add (the_Tabled, "c", Char);
      add (the_Tabled, "l", Double);
      the_Tabled.has_virtual_Members;
      the_Tabled.is_Packed;

      check (not laid_Out (the_Tabled, the_Places (1 .. 2), Size, Alignment, data_Size),   "a class with virtual functions which an attribute packs is not followed");
      check (needs_Layout (the_Tabled) and is_Unsized (the_Tabled),           "and is no record which GNAT is left to lay out");

      add (the_Wide, "c", Char);
      the_Wide.has_virtual_Members;
      the_Wide.stated_Alignment_is (16);

      check (not laid_Out (the_Wide, the_Places (1 .. 1), Size, Alignment, data_Size),   "nor is one whose alignment an attribute states");
      check (needs_Layout (the_Wide) and is_Unsized (the_Wide),               "which is not left to GNAT either");

      add (the_Member, "c", Char);
      add (the_Member, "d", Int);
      add (the_Member, "e", Char);
      the_Member.layout_is_not_Followed;

      check (not laid_Out (the_Member, the_Places (1 .. 3), Size, Alignment, data_Size),   "a structure in which an attribute packs a member is not laid out");
      check (needs_Layout (the_Member) and is_Unsized (the_Member),           "and is one which C alone makes");

      --  An alignment which an attribute states of a member: it is aligned so at least, and its class with it.
      --
      add (the_Raised, "c", Char);
      add (the_Raised, "x", Int, Aligned => 16);
      add (the_Raised, "d", Char);

      check (laid_Out (the_Raised, the_Places (1 .. 3), Size, Alignment, data_Size),   "a structure with a member which an attribute aligns is laid out");
      check (    the_Places (2).First = 128 and the_Places (3).First = 160
             and Size = 256 and Alignment = 128,                              "the member is aligned to sixteen bytes, and so is the structure");
      check (    needs_Layout (the_Raised)
             and Displacement (the_Raised, 2) = in_Place,                     "it needs a clause, and the member is in its place");

      add (the_Kept, "c", Char);
      add (the_Kept, "x", Int, Aligned => 4);
      add (the_Kept, "e", Char);
      the_Kept.is_Packed;

      check (laid_Out (the_Kept, the_Places (1 .. 3), Size, Alignment, data_Size),   "one which an attribute packs is laid out");
      check (    the_Places (2).First = 32 and the_Places (3).First = 64
             and Size = 96 and Alignment = 32,                                "the attribute of the member holds against that of the class");
      check (Displacement (the_Kept, 2) = in_Place,                           "and the member is in its place");

      add (the_Capped, "c", Char);
      add (the_Capped, "x", Int, Aligned => 8);
      add (the_Capped, "e", Char);
      the_Capped.Packing_is (1);

      check (laid_Out (the_Capped, the_Places (1 .. 3), Size, Alignment, data_Size),   "one which a pragma packs is laid out");
      check (    the_Places (2).First = 8 and the_Places (3).First = 40
             and Size = 48 and Alignment = 8,                                 "the pragma holds against the attribute of the member");
      check (Displacement (the_Capped, 2) = Displaced,                        "and the member is displaced");

      add (the_Lowered, "c", Char);
      add (the_Lowered, "d", Double, Aligned => 2);

      check (laid_Out (the_Lowered, the_Places (1 .. 2), Size, Alignment, data_Size),   "one whose member an attribute aligns to less than its type is laid out");
      check (the_Places (2).First = 64 and Size = 128 and Alignment = 64,     "and the member is aligned as its type is");

      add (the_Joined, "c", Char);
      add (the_Joined, "x", Int, Aligned => 32);
      the_Joined.is_Union;

      check (laid_Out (the_Joined, the_Places (1 .. 2), Size, Alignment, data_Size),   "a union with a member which an attribute aligns is laid out");
      check (Size = 256 and Alignment = 256 and needs_Layout (the_Joined),    "it is of the alignment of that member, and needs a clause for that");

      add (the_Virtual, "c", Char);
      add (the_Virtual, "x", Int, Aligned => 32);
      the_Virtual.has_virtual_Members;

      check (not laid_Out (the_Virtual, the_Places (1 .. 2), Size, Alignment, data_Size),   "a class with virtual functions and a member which an attribute aligns is not followed");
      check (needs_Layout (the_Virtual) and is_Unsized (the_Virtual),         "and is no record which GNAT is left to lay out");
   end attributed_classes;

   empty_classes_which_are_kept_apart :     -- struct Empty {};  struct Other {};  struct Part : Empty { int n; };  struct Whole : Empty { Part part; int m; };
   declare                                 -- struct Left : Empty {};  struct Right : Empty {};  struct Aside : Other {};
      function new_empty_Class (Name : in String;   Base : in Records.view := null) return Records.view
      is
         use type Records.view;

         Result : constant Records.view := new_Record (Name);
      begin
         Result.layout_Name_is (+Name);     -- One with no member is told by it from one which is never defined.

         if Base /= null
         then
            add (Result, "Base", Base.all'Access, is_a_Base => True);
            Result.is_not_layout_Pod;
         end if;

         return Result;
      end new_empty_Class;

      the_Empty  : constant Records.view := new_empty_Class ("Empty");
      the_Other  : constant Records.view := new_empty_Class ("Other");
      the_Left   : constant Records.view := new_empty_Class ("Left",  Base => the_Empty);
      the_Right  : constant Records.view := new_empty_Class ("Right", Base => the_Empty);
      the_Aside  : constant Records.view := new_empty_Class ("Aside", Base => the_Other);

      the_Part   : constant Records.view := new_empty_Class ("Part",  Base => the_Empty);
      the_Whole  : constant Records.view := new_empty_Class ("Whole", Base => the_Empty);
      the_Both   : constant Records.view := new_empty_Class ("Both",  Base => the_Left);
      the_Alike  : constant Records.view := new_empty_Class ("Alike", Base => the_Left);
      the_Apart  : constant Records.view := new_empty_Class ("Apart", Base => the_Left);
      the_Places : component_Places (1 .. 3);
   begin
      add (the_Part,  "n",     Int);
      add (the_Whole, "part",  the_Part.all'Access);
      add (the_Whole, "m",     Int);
      add (the_Both,  "Right", the_Right.all'Access, is_a_Base => True);
      add (the_Both,  "c",     Char);
      add (the_Alike, "Right", the_Right.all'Access, is_a_Base => True);
      add (the_Apart, "Aside", the_Aside.all'Access, is_a_Base => True);

      check (laid_Out (the_Part, the_Places (1 .. 2), Size, Alignment, data_Size),    "a class with an empty base is laid out");
      check (the_Places (1).Size = 0 and the_Places (2).First = 0 and Size = 32,      "the base takes no room");

      check (laid_Out (the_Whole, the_Places, Size, Alignment, data_Size),            "one which holds an object with the same empty base is laid out");
      check (the_Places (1).First = 0 and the_Places (2).First = 32
             and the_Places (3).First = 64 and Size = 96,                             "that object is moved from where the base is");
      check (needs_Layout (the_Whole),                                                "which needs a clause");

      check (laid_Out (the_Both, the_Places, Size, Alignment, data_Size),             "one with two bases which have one empty base is laid out");
      check (the_Places (1).First = 0 and the_Places (2).First = 8
             and the_Places (3).First = 0 and Size = 16,                              "the second is after the first, and the member at the start");

      check (laid_Out (the_Alike, the_Places (1 .. 2), Size, Alignment, data_Size),   "two such bases, with no member, are laid out");
      check (Size = 16 and the_Places (2).First = 8 and not needs_Layout (the_Alike), "each has a place, and its component");

      check (laid_Out (the_Apart, the_Places (1 .. 2), Size, Alignment, data_Size),   "two whose empty bases are of two classes are laid out");
      check (Size = 8 and the_Places (1).Size = 8 and the_Places (2).Size = 0,        "both are at the start, and the first alone has its component");
   end empty_classes_which_are_kept_apart;

   structures_of_no_size :     -- struct none { };  struct holder { int before;  struct none nothing;  int after; };
   declare                     -- struct twice { struct none a;  struct none b; };  struct deep { struct twice t;  int n; };
      package Arrays renames ada_Type.composite.an_array;     -- struct bits { unsigned low : 3;  struct none e;  unsigned high : 5;  char c; };
                                                              -- struct rows { char c;  struct none many [3];  short s; };
                                                              -- And of either language:  struct Flex { int data [0]; };
                                                              -- struct Flexed { unsigned low : 3;  Flex f;  unsigned high : 5;  char c; };
                                                              -- struct Flexes { char c;  Flex many [3];  int n; };
      function new_Structure (Name : in String;   of_C : in Boolean := True) return Records.view
      is
         Result : constant Records.view := new_Record (Name);
      begin
         Result.layout_Name_is (+Name);     -- One with no member is told by it from one which is never defined.

         if of_C
         then
            Result.is_of_C;
         end if;

         return Result;
      end new_Structure;

      the_None   : constant Records.view := new_Structure ("none");
      the_Holder : constant Records.view := new_Structure ("holder");
      the_Twice  : constant Records.view := new_Structure ("twice");
      the_Deep   : constant Records.view := new_Structure ("deep");
      the_Bits   : constant Records.view := new_Structure ("bits");
      the_Rows   : constant Records.view := new_Structure ("rows");

      the_Class  : constant Records.view := new_Structure ("Class",   of_C => False);     -- The same two, of C++.
      the_Keeper : constant Records.view := new_Structure ("Keeper",  of_C => False);

      the_Flex   : constant Records.view := new_Structure ("Flex",    of_C => False);
      the_Flexed : constant Records.view := new_Structure ("Flexed",  of_C => False);
      the_Flexes : constant Records.view := new_Structure ("Flexes",  of_C => False);

      the_Places : component_Places (1 .. 4);
   begin
      add (the_Holder, "before",  Int);
      add (the_Holder, "nothing", the_None.all'Access);
      add (the_Holder, "after",   Int);

      add (the_Twice,  "a",       the_None.all'Access);
      add (the_Twice,  "b",       the_None.all'Access);

      add (the_Deep,   "t",       the_Twice.all'Access);
      add (the_Deep,   "n",       Int);

      add (the_Bits,   "low",     Unsigned, Bits => 3);
      add (the_Bits,   "e",       the_None.all'Access);
      add (the_Bits,   "high",    Unsigned, Bits => 5);
      add (the_Bits,   "c",       Char);

      add (the_Rows,   "c",       Char);
      add (the_Rows,   "many",    Arrays.new_Item (Module_p, +"none_array",
                                                   the_array_dimension_upper_Bounds => [1 => Arrays.unConstrained],
                                                   element_Type                     => the_None.all'Access).all'Access);
      the_Rows.Components (2).array_Bounds.append (2);
      add (the_Rows,   "s",       Short);

      add (the_Keeper, "before",  Int);
      add (the_Keeper, "nothing", the_Class.all'Access);
      add (the_Keeper, "after",   Int);

      add (the_Flex,   "data",    Arrays.new_Item (Module_p, +"int_array",
                                                   the_array_dimension_upper_Bounds => [1 => Arrays.unConstrained],
                                                   element_Type                     => Int).all'Access);
      the_Flex.Components (1).array_Bounds.append (-1);

      add (the_Flexed, "low",     Unsigned, Bits => 3);
      add (the_Flexed, "f",       the_Flex.all'Access);
      add (the_Flexed, "high",    Unsigned, Bits => 5);
      add (the_Flexed, "c",       Char);

      add (the_Flexes, "c",       Char);
      add (the_Flexes, "many",    Arrays.new_Item (Module_p, +"flex_array",
                                                   the_array_dimension_upper_Bounds => [1 => Arrays.unConstrained],
                                                   element_Type                     => the_Flex.all'Access).all'Access);
      the_Flexes.Components (2).array_Bounds.append (2);
      add (the_Flexes, "n",       Int);

      check (laid_Out (the_None, the_Places (1 .. 0), Size, Alignment, data_Size),    "a structure of C with no members is laid out");
      check (Size = 0 and Alignment = 8,                                              "it has no size, as GNU C has it");

      check (laid_Out (the_Holder, the_Places (1 .. 3), Size, Alignment, data_Size),  "a structure which holds one is laid out");
      check (    the_Places (2).First = 32 and the_Places (2).Size = 0
             and the_Places (3).First = 32 and Size = 64,                             "what follows the member is where the member is");
      check (not needs_Layout (the_Holder) and takes_no_Room (the_Holder, 2),         "it needs no clause, as GNAT gives a null record no size either");

      check (laid_Out (the_Twice, the_Places (1 .. 2), Size, Alignment, data_Size),   "one of nothing but two such members is laid out");
      check (the_Places (2).First = 0 and Size = 0,                                   "both are at the start, as two objects of a type may be in C, and it has no size");

      check (laid_Out (the_Deep, the_Places (1 .. 2), Size, Alignment, data_Size),    "one which holds that one is laid out");
      check (the_Places (2).First = 0 and Size = 32 and takes_no_Room (the_Deep, 1),  "which takes no room in it");

      check (laid_Out (the_Bits, the_Places, Size, Alignment, data_Size),             "one with such a member between bit-fields is laid out");
      check (    the_Places (2).First = 8  and the_Places (3).First = 8
             and the_Places (4).First = 16 and Size = 32,                             "the member ends the byte of the bit-field ahead of it");
      check (needs_Layout (the_Bits) and takes_no_Room (the_Bits, 2),                 "and is given its place where the others are");

      check (laid_Out (the_Rows, the_Places (1 .. 3), Size, Alignment, data_Size),    "one with an array of them is laid out as C has it");
      check (    the_Places (2).Size = 0 and the_Places (3).First = 16
             and Size = 32,                                                           "the array takes no room");
      check (    holds_Elements_of_no_Size (the_Rows, 2) and is_Unsized (the_Rows)
             and not holds_Elements_of_no_Size (the_Holder, 2)
             and not is_Unsized (the_Holder),                                         "and its record is none which Ada lays out so, as GNAT gives each element room: C alone makes one");

      check (laid_Out (the_Class, the_Places (1 .. 0), Size, Alignment, data_Size)
             and Size = 8,                                                            "a class of C++ with no members has its byte still");
      check (laid_Out (the_Keeper, the_Places (1 .. 3), Size, Alignment, data_Size)
             and the_Places (3).First = 64 and Size = 96,                             "and what follows a member of one is after it");

      check (laid_Out (the_Flex, the_Places (1 .. 1), Size, Alignment, data_Size)
             and Size = 0 and Alignment = 32,                                         "a structure of nothing but an array of no length has no size, in either language");
      check (laid_Out (the_Flexed, the_Places, Size, Alignment, data_Size),           "one with such a member between bit-fields is laid out");
      check (    the_Places (2).First = 32 and the_Places (2).Size = 0
             and the_Places (3).First = 32 and the_Places (4).First = 40
             and Size = 64,                                                           "the member is where its type is aligned to, and what follows it is there");
      check (needs_Layout (the_Flexed) and takes_no_Room (the_Flexed, 2),             "and is given its place where the others are");
      check (holds_Elements_of_no_Size (the_Flexes, 2) and is_Unsized (the_Flexes),   "and one with an array of them is none which Ada lays out as its class is");
   end structures_of_no_size;

   long_chains_of_classes :     -- struct E0 {};  struct E1 : E0 {};  ...  struct E14 : E13 {};
   declare                      -- struct D0 { int i; char c; };  struct D1 : D0 { char c1; };  ...  struct D28 : D27 { char c28; };
      --
      --  The engine asks for the layout of a base more than once while it works out that of the class, and until
      --  2026-12-28 worked it out afresh each time: four times as long for each empty class more, and twice as long for
      --  any other, so that these two chains took minutes, where they now take no time which is counted.
      --
      use ada.Calendar,
          ada.Strings,
          ada.Strings.fixed;

      Begun       : constant Time := Clock;

      empty_Depth : constant := 14;
      full_Depth  : constant := 28;

      the_Empties : array (0 .. empty_Depth) of Records.view;
      the_Fulls   : array (0 .. full_Depth)  of Records.view;
      the_Places  : component_Places (1 .. 2);


      function Named (Prefix : in String;   Number : in Natural) return String
      is (Prefix & trim (Number'Image, Left));

   begin
      for Each in the_Empties'Range
      loop
         the_Empties (Each) := new_Record (Named ("E", Each));
         the_Empties (Each).layout_Name_is (+Named ("E", Each));     -- By which one with no member is told from one which is never defined.

         if Each > 0
         then
            add (the_Empties (Each), "Base", the_Empties (Each - 1).all'Access, is_a_Base => True);
            the_Empties (Each).is_not_layout_Pod;
         end if;
      end loop;

      the_Fulls (0) := new_Record ("D0");
      add (the_Fulls (0), "i", Int);
      add (the_Fulls (0), "c", Char);

      for Each in 1 .. full_Depth
      loop
         the_Fulls (Each) := new_Record (Named ("D", Each));
         add (the_Fulls (Each), "Base",            the_Fulls (Each - 1).all'Access, is_a_Base => True);
         add (the_Fulls (Each), Named ("c", Each), Char);
         the_Fulls (Each).is_not_layout_Pod;
      end loop;

      check (laid_Out (the_Empties (empty_Depth), the_Places (1 .. 1), Size, Alignment, data_Size),   "the last of a chain of fifteen empty classes is laid out");
      check (Size = 8 and Alignment = 8,                                      "it is of one byte, as each of them is");
      check (not is_Unsized (the_Empties (empty_Depth)),                      "and is a record of the size of its class");

      check (laid_Out (the_Fulls (1), the_Places, Size, Alignment, data_Size),                        "a class which is derived from a plain structure is laid out");
      check (the_Places (1).Size = 64 and the_Places (2).First = 64 and Size = 96,                    "its member is after the whole of the structure");

      check (laid_Out (the_Fulls (2), the_Places, Size, Alignment, data_Size),                        "a class which is derived from that one is laid out");
      check (the_Places (1).Size = 72 and the_Places (2).First = 72 and Size = 96,                    "its member is in the tail of its base");

      check (laid_Out (the_Fulls (5), the_Places, Size, Alignment, data_Size),                        "the fifth of the chain is laid out");
      check (the_Places (2).First = 96 and Size = 128,                                                "its member is where the tail has ended, and the class is larger");

      check (laid_Out (the_Fulls (full_Depth), the_Places, Size, Alignment, data_Size),               "the last of a chain of twenty nine classes is laid out");
      check (    the_Places (1).First = 0 and the_Places (1).Size = (7 + full_Depth) * 8
             and the_Places (2).First = (7 + full_Depth) * 8 and the_Places (2).Size = 8,             "its member follows those of every class before it");
      check (Size = 36 * 8 and Alignment = 32 and data_Size = 36 * 8,                                 "and it has the size and the alignment which G++ gives it");
      check (needs_Layout (the_Fulls (full_Depth)) and not is_Unsized (the_Fulls (full_Depth)),       "it needs a clause, and is a record of the size of its class");

      check (Clock - Begun < 30.0,                                            "and the chains are laid out in no time which grows as a power of their length");
   end long_chains_of_classes;

   finish;
end layout_Test;
