with
     ada_Variable,
     ada_Subprogram;


package ada_Type.composite.a_record
--
-- Models an Ada 'record'.
--
is

   type Item is new ada_Type.composite.item with private;

   type View  is access all Item;
   type Views is array (Positive range <>) of View;


   --  Containers
   --

   package Vectors is new ada.Containers.Vectors (Positive, View);

   subtype Vector is Vectors.Vector;
   subtype Cursor is Vectors.Cursor;


   --  Forge
   --

   function new_Item (declaration_Package : access ada_Package.item'Class := null;
                      Name                : in     unbounded_String       := null_unbounded_String) return View;


   --  Attributes
   --

   type record_Components      is array (Positive range <>) of access ada_Variable.item'Class;
   type record_Components_view is access record_Components;

   function  use_type_Text  (Self : access Item) return String;

   function  is_Limited     (Self : access Item) return Boolean;
   function  is_tagged_Type (Self : access Item) return Boolean;
   function  is_Virtual     (Self : access Item) return Boolean;
   function  is_Abstract    (Self : access Item) return Boolean;

   --  The pure virtual functions of the class, and those of its base classes which the class does not implement: it
   --  is abstract where it has one.
   --
   function  unimplemented_pure_virtual_Functions (Self : access Item) return ada_Subprogram.Vector;

   --  C++ takes its class for an abstract one. The type is abstract then, whatever is bound of the class: its pure
   --  function may be one whose place a place holder has, which is not abstract.
   --
   procedure is_an_abstract_Class (Self : access Item);

   function  is_Union       (Self : access Item) return Boolean;
   procedure is_Union       (Self : access Item);
   procedure has_virtual_Members (Self : access Item);

   procedure has_nontrivial_Members (Self : access Item);
   procedure is_not_layout_Pod      (Self : access Item);
   procedure lose_Layout            (Self : access Item);
   function  has_lost_Layout        (Self : access Item) return Boolean;              -- It has lost a base class or a member, and does not match its class.
   procedure make_Opaque            (Self : access Item);
   function  is_Opaque              (Self : access Item) return Boolean;              -- Its layout is not known: it has no component, and C++ alone makes an object of it.
   procedure has_an_unknown_Base    (Self : access Item);
   function  has_an_unknown_Base    (Self : access Item) return Boolean;              -- A base class of its class, or of one of those, was never shown to SWIG.
   procedure has_virtual_Bases      (Self : access Item);
   function  has_virtual_Bases      (Self : access Item) return Boolean;              -- Its class, or a base of it, inherits a base class virtually.
   procedure layout_Name_is         (Self : access Item;   Now : in unbounded_String);
   function  layout_Name            (Self : access Item) return unbounded_String;     -- The name of the class in the wrapper file, or null.
   procedure type_info_Symbol_is    (Self : access Item;   Now : in unbounded_String);
   function  type_info_Symbol       (Self : access Item) return unbounded_String;     -- The symbol of the type information of its class, where C++ throws it ('-cpp-exceptions'), or null.
   procedure throw_Symbol_is        (Self : access Item;   Now : in unbounded_String);
   function  throw_Symbol           (Self : access Item) return unbounded_String;     -- The function of the wrapper which throws a copy of an object of its class, or null.
   procedure Packing_is             (Self : access Item;   Now : in Natural);
   function  Packing                (Self : access Item) return Natural;              -- The packing of its class ('#pragma pack'), in bytes, or 0.
   procedure is_Packed              (Self : access Item);
   function  is_Packed              (Self : access Item) return Boolean;              -- An attribute packs its class ('__attribute__ ((packed))').
   procedure stated_Alignment_is    (Self : access Item;   Now : in Natural);
   function  stated_Alignment       (Self : access Item) return Natural;              -- The alignment which an attribute states of its class, in bytes, or 0.
   procedure layout_is_not_Followed (Self : access Item);
   function  layout_is_not_Followed (Self : access Item) return Boolean;              -- An attribute places a member of its class as the layout engine does not.
   procedure is_aligned_by_its_Typedef (Self : access Item);
   function  is_aligned_by_its_Typedef (Self : access Item) return Boolean;           -- Its class has no name but that of a typedef which states an alignment: its size may be no multiple of that.
   procedure is_of_C                (Self : access Item);
   function  is_of_C                (Self : access Item) return Boolean;              -- It is a structure or a union of C: with no members it has no size, as GNU C has it, where C++ gives an empty class a byte.

   procedure is_a_standard_wide_String (Self : access Item);
   function  is_a_standard_wide_String (Self : access Item) return Boolean;           -- Its class is a string of wide characters of the standard library ('std::wstring').

   procedure is_a_standard_string_View (Self : access Item);
   function  is_a_standard_string_View (Self : access Item) return Boolean;           -- Its class is the view of a string of the standard library ('std::string_view').

   procedure has_an_ineligible_Copy (Self : access Item);
   function  has_an_ineligible_Copy (Self : access Item) return Boolean;              -- See 'has_an_ineligible_Copy' of 'c_Type'.
   procedure cpp_Name_is            (Self : access Item;   Now : in unbounded_String);
   function  cpp_Name               (Self : access Item) return unbounded_String;     -- The name by which C++ knows the class, or null.
   function  is_of_the_standard_Library (Self : access Item) return Boolean;          -- Its class is of the namespace 'std', which its name in the wrapper file begins with.
   function  is_layout_Pod          (Self : access Item) return Boolean;
   --
   --  The C++ class declares a destructor or a copy constructor.

   function  is_Nontrivial  (Self : access Item) return Boolean;
   --
   --  The C++ class is not trivially copyable: it declares a destructor or a copy constructor, or has a base class
   --  or a member which does. C++ passes and returns such a class by reference, and only C++ can construct it.

   function  is_constructed_by_Cpp (Self : access Item) return Boolean;
   --
   --  True for a virtual class and for one which is not trivial. Either is a limited
   --  type of convention CPP, whose objects are made by an imported C++ constructor.

   function  virtual_member_function_Count       (Self : access Item) return Natural;
   function  pure_virtual_member_function_Count  (Self : access Item) return Natural;
   function  total_virtual_member_function_Count (Self : access Item) return Natural;
   function  is_interface_Type                   (Self : access Item) return Boolean;

   procedure add_Base        (Self : access Item;   base_Class : in ada_Type.view);
   function  base_Classes    (Self : access Item) return ada_Type.Vector;

   procedure parent_is_Virtual (Self : access Item);
   function  parent_is_Virtual (Self : access Item) return Boolean;              -- Its parent is a base which its class inherits virtually.

   procedure shares_the_Pointer_of (Self : access Item;   the_Base : in ada_Type.view);
   function  shared_Base           (Self : access Item) return ada_Type.view;
   --
   --  The base which its class inherits virtually and shares the pointer to its table with, at the start of the object
   --  (see 'c_Type.shared_Base'), or null. It is the parent, where the parent is a base which the class inherits
   --  virtually.

   procedure add_virtual_Base  (Self : access Item;   the_Base : in ada_Type.view);
   function  virtual_Bases     (Self : access Item) return ada_Type.Vector;
   --
   --  Each base which the class, or a base of it, inherits virtually, once, in the order in which C++ places them (that
   --  in which a walk of the bases, depth first and from the left, first meets them). The components of a type extension
   --  hold only those which the record of its parent has not: these are all of them, which its class is laid out by.

   procedure add_Component   (Self : access Item;   new_Component : access ada_Variable.item'Class);
   function  component_Count (Self : access Item) return Natural;
   function  Components      (Self : access Item) return record_Components;
   function  shown_Components (Self : access Item) return record_Components;     -- Those which it has, or had until it was made opaque: what its class shows.

   function contains_bit_Fields (Self : access Item) return Boolean;

   function requires_Interfaces_C_Int_use             (Self : access Item) return Boolean;
   function requires_Interfaces_C_Unsigned_use        (Self : access Item) return Boolean;
   function requires_Interfaces_C_Unsigned_Char_use   (Self : access Item) return Boolean;
   function requires_Interfaces_C_Extensions_bool_use (Self : access Item) return Boolean;

   overriding
   procedure verify         (Self : access Item);

   overriding
   function  required_Types (Self : access Item) return ada_Type.views;

   overriding
   function  context_required_Types
                            (Self : access Item) return ada_Type.views;
   overriding
   function  depends_on     (Self : access Item;   a_Type    : in     ada_Type.view;
                                                   Depth     : in     Natural) return Boolean;
   overriding
   function  depends_directly_on
                            (Self : access Item;   a_Type    : in     ada_Type.view;
                                                   Depth     : in     Natural) return Boolean;
   overriding
   function resolved_Type (Self : access Item) return ada_Type.view;



private

   type Item is new ada_Type.composite.item with
      record
         base_Classes    : ada_Type.Vector;

         Components      : record_Components_view := new record_Components (1 .. 16);     -- In storage which grows as components are added ('make_Room').
         component_Count : Natural := 0;
         shown_Count     : Natural := 0;     -- How many it had when it was made opaque.

         is_Union                                  : Boolean := False;
         has_virtual_Members                       : Boolean := False;
         is_an_abstract_Class                      : Boolean := False;
         has_nontrivial_Members                    : Boolean := False;
         is_not_layout_Pod                         : Boolean := False;
         is_a_standard_wide_String                 : Boolean := False;
         is_a_standard_string_View                 : Boolean := False;
         layout_Name                               : unbounded_String;
         type_info_Symbol                          : unbounded_String;
         throw_Symbol                              : unbounded_String;
         Packing                                   : Natural := 0;
         is_Packed                                 : Boolean := False;
         stated_Alignment                          : Natural := 0;
         layout_is_not_Followed                    : Boolean := False;
         is_aligned_by_its_Typedef                 : Boolean := False;
         is_of_C                                   : Boolean := False;
         has_an_ineligible_Copy                    : Boolean := False;
         cpp_Name                                  : unbounded_String;
         has_lost_Layout                           : Boolean := False;
         is_Opaque                                 : Boolean := False;
         has_an_unknown_Base                       : Boolean := False;
         has_virtual_Bases                         : Boolean := False;
         parent_is_Virtual                         : Boolean := False;
         shared_Base                               : ada_Type.view;
         virtual_Bases                             : ada_Type.Vector;
         requires_Interfaces_C_Int_use             : Boolean := False;
         requires_Interfaces_C_Unsigned_use        : Boolean := False;
         requires_Interfaces_C_Unsigned_Char_use   : Boolean := False;
         requires_Interfaces_C_Extensions_bool_use : Boolean := False;
      end record;

end ada_Type.composite.a_record;
