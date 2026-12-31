with
     c_Declarable,
     GMP.discrete,

     ada.Containers.Vectors,
     ada.Containers.hashed_Maps,
     ada.Strings.unbounded.Hash;

limited
with
     c_nameSpace,
     c_Function,
     c_Variable;


package c_Type
--
--  Models any kind of C type.
--
is
   use ada.Strings.unbounded;


   type Item  is new c_Declarable.item with private;

   type View  is access all Item;
   type Views is array (Positive range <>) of View;

   type nameSpace_view is access all c_nameSpace.item'Class;
   type Function_view  is access all c_Function .item'Class;


   --  Containers
   --

   package Vectors is new ada.Containers.Vectors (Positive, View);

   subtype Vector is Vectors.Vector;
   subtype Cursor is Vectors.Cursor;


   package name_Maps_of_c_type is new ada.Containers.hashed_Maps (unbounded_String,
                                                                  c_Type.view,
                                                                  ada.Strings.Unbounded.Hash, "=");

   package name_Vectors is new ada.Containers.Vectors (Positive, unbounded_String);
   subtype name_Vector  is name_Vectors.Vector;

   --  Core Types
   --
   type a_c_type_Kind is (Unknown,
                          array_Type,
                          opaque_Struct,
                          incomplete_Class,
                          c_Class,
                          Enum,
                          standard_c_Type,    -- Models a c/c++ standard type (int, float, std::string, ie anything with a dedicated typemap).
                          function_Pointer,
                          typedef_Function,
                          type_Pointer,
                          Typedef,
                          virtual_class_Pointer);

   type an_import_Convention is (Unknown, import_as_C, import_as_CPP);


   --  Forge
   --

   function new_virtual_class_Pointer       (nameSpace : access c_nameSpace.item'Class := null;
                                             Name      : in     unbounded_String       := null_unbounded_String;
                                             base_Type : in     c_Type.view) return c_Type.view;

   function virtual_class_Pointer_construct (nameSpace : access c_nameSpace.item'Class := null;
                                             Name      : in     unbounded_String       := null_unbounded_String;
                                             base_Type : in     c_Type.view) return c_Type.item;

   function new_Typedef          (nameSpace         : access c_nameSpace.item'Class := null;
                                  Name              : in     unbounded_String       := null_unbounded_String;
                                  base_Type         : in     c_Type.view) return c_Type.view;

   function Typedef_construct    (nameSpace         : access c_nameSpace.item'Class := null;
                                  Name              : in     unbounded_String       := null_unbounded_String;
                                  base_Type         : in     c_Type.view) return c_Type.item;

   function new_type_Pointer     (nameSpace         : access c_nameSpace.item'Class := null;
                                  Name              : in     unbounded_String       := null_unbounded_String;
                                  accessed_Type     : in     c_Type.view) return c_Type.view;


   function new_function_Pointer (nameSpace         : access c_nameSpace.item'Class := null;
                                  Name              : in     unbounded_String       := null_unbounded_String;
                                  accessed_Function : access c_Function.item'Class) return c_Type.view;

   function new_typedef_Function (nameSpace      : access c_nameSpace.item'Class := null;
                                  Name           : in     unbounded_String       := null_unbounded_String;
                                  typed_Function : access c_Function.item'Class) return c_Type.view;

   function new_array_Type       (nameSpace      : access c_nameSpace.item'class := null;
                                  Name           : in     unbounded_String       := null_unbounded_String;
                                  element_Type   : in     c_Type.view) return c_Type.view;

   function new_standard_c_Type  (nameSpace      : access c_nameSpace.item'Class;              -- todo: Rename to 'standard_c_type' to core_c_type.
                                  Name           : in     unbounded_String) return c_Type.view;

   function c_opaque_Struct_construct
                                 (nameSpace      : access c_nameSpace.item'Class;
                                  Name           : in     unbounded_String) return c_Type.item;

   function new_opaque_Struct    (nameSpace      : access c_nameSpace.item'Class;
                                  Name           : in     unbounded_String) return c_Type.view;

   function c_incomplete_Class_construct
                                 (nameSpace      : access c_nameSpace.item'Class;
                                  Name           : in     unbounded_String) return c_Type.item;

   function new_incomplete_Class (nameSpace      : access c_nameSpace.item'Class;
                                  Name           : in     unbounded_String) return c_Type.view;


   function Enum_construct       (nameSpace      : access c_nameSpace.item'Class;
                                  Name           : in     unbounded_String) return c_Type.item;

   function new_Enum             (nameSpace      : access c_nameSpace.item'Class;
                                  Name           : in     unbounded_String) return c_Type.view;

   function c_Class_construct    (nameSpace      : access c_nameSpace.item'Class;
                                  Name           : in     unbounded_String) return c_Type.item;

   function new_c_Class          (nameSpace      : access c_nameSpace.item'Class;
                                  Name           : in     unbounded_String) return c_Type.view;

   function new_unknown_Type return c_Type.view;
   --
   --  Returned object is *mutable*.


   --  Attributes
   --

   function c_type_Kind           (Self : access Item)     return a_c_type_Kind;

   procedure Name_is              (Self : access Item;   Now : in unbounded_String);
   overriding
   function  Name                 (Self : access Item)     return unbounded_String;

   function  qualified_Name       (Self : access Item)     return unbounded_String;

   procedure bound_Name_is        (Self : access Item;   Now : in unbounded_String);
   function  bound_Name           (Self : access Item)     return unbounded_String;
   --
   --  The name which the Ada type is named after: that of the type, or the one which the module chose for it where
   --  another type of the module has its name ('ogg_Handle', of the typedef 'lib::ogg::Handle'; see
   --  'name_the_Types_of_one_Name' of 'top'). The name of the type stays the one which C++ has.


   procedure nameSpace_is         (Self : access Item;   Now : access c_nameSpace.item'Class);
   function  nameSpace            (Self : access Item)  return nameSpace_view;

   procedure import_Convention_is (Self : access Item;   Now : in an_import_Convention);

   overriding
   function  required_Types       (Self : access Item)  return c_declarable.c_Type_views;   -- The types on which this type depends.

   overriding
   function  depends_on           (Self : access Item;   a_Declarable : in c_Declarable.view) return Boolean;

   overriding
   function  depends_directly_on  (Self : access Item;   a_Declarable : in c_Declarable.view) return Boolean;

   function  depends_directly_on_one (Self : access Item;   is_One : not null access function (the_Declarable : in c_Declarable.view) return Boolean)
                                                           return Boolean;
   --
   --  Whether the type depends directly on a declaration of which 'is_One' is true.

   overriding
   function  directly_depended_on_Declarations
                                  (Self : access Item) return c_Declarable.views;

   function  is_Ignored           (Self : access Item) return Boolean;
   procedure ignore               (Self : access Item);

   function  is_defined_in_main_Module (Self : access Item) return Boolean;     -- True for a class declared in an imported module
   procedure is_defined_in_main_Module (Self : access Item);                    -- and defined in the module which imports it.

   function  defining_Module      (Self : access Item) return unbounded_String;     -- The name of the imported module which defines a class that
   procedure is_defined_in        (Self : access Item;   the_Module : in unbounded_String);     -- another module declares; null where there is none.

   function  array_Form           (Self : access Item) return View;     -- The array of the type, and the pointer to it, which are made
   function  pointer_Form         (Self : access Item) return View;     -- with it ('register'); null where it has none of its own.
   procedure array_Form_is        (Self : access Item;   Now : in View);
   procedure pointer_Form_is      (Self : access Item;   Now : in View);
   --
   --  A type is known by its name too, and so are its array and its pointer ('Foo[]', 'Foo*'), and where two types of
   --  different scopes share a name, that name is the first's. What is made of a type with its array and its pointer
   --  (the Ada types of them) takes them from the type itself, and not by those names.

   procedure become               (Self : access Item;   Now : in Item);
   --
   --  Makes a type which was made ahead of its declaration (one which is not known, or a class which is declared and
   --  not defined) into what the declaration says, and keeps the array and the pointer which were made with it: they
   --  are those of the type still. (Until 2026-12-05 the type was assigned whole, and lost them, so that they were
   --  sought by their names again, which are those of another type where two have one name.)

   function  ultimate_base_Type     (Self : access Item) return c_Type.view;
   function  is_ultimately_Unsigned (Self : access Item) return Boolean;

   function  is_declared_and_not_Defined (Self : access Item) return Boolean;
   --
   --  True for a class of which the interface gives the name alone ('struct sealed;', or a type which names it by
   --  its keyword), as it is or through its typedefs. Its size is not known, so nothing can hold one, take one or
   --  return one: it is used through a pointer.

   function  holds_what_is_not_Defined   (Self : access Item) return Boolean;
   --
   --  True for such a class, and for an array of them: an object of the type holds one.

   procedure a_Vector_of_the_Compiler_is (Self : access Item;   Now : in Boolean;   with_no_Name : in Boolean := False);
   function  is_a_Vector_of_the_Compiler (Self : access Item) return Boolean;
   function  is_a_Vector_with_no_Name    (Self : access Item) return Boolean;
   --
   --  True for a type which is not known because it is a vector type of the compiler, as it is or through its
   --  typedefs ('typedef float v4sf __attribute__ ((vector_size (16)));', and '__m128' where the compiler's own
   --  header is read): 16 bytes or more of its element, aligned to as many, which the compiler passes in a register.
   --  Ada has no type for one, so it is a type which is not known ('Unknown'), and what is of it is left out as
   --  what is of any such type is: this says why, for the warning. (Until 2027-01-01 the attribute was passed over,
   --  and such a typedef was bound as its element, with nothing said.)
   --
   --  One 'with_no_Name' is the type which the model has for a member that states the attribute itself ('float v
   --  __attribute__ ((vector_size (16)));'): no typedef names it, and its name is the module's own, so no warning
   --  tells of the type, as the one of its member does.

   function  leads_to_a_Vector_of_the_Compiler (Self : access Item) return Boolean;
   --
   --  True for a pointer to such a type, and for an array of them, at any depth: not known for the same reason.

   procedure a_Class_to_the_Compiler_is  (Self : access Item;   Now : in Boolean);
   function  is_a_Class_to_the_Compiler  (Self : access Item) return Boolean;
   --
   --  True for a class which is declared and not defined, as it is or through its typedefs, and which the compiler reads
   --  as a class too: a header declares it, or a type names it by its keyword. One which an interface file alone declares
   --  ('class LISP;') may be a pointer in truth, or a number, as the compiler is not given that file.

   function  may_be_a_Handle             (Self : access Item) return Boolean;
   --
   --  True for the other kind of class which is declared and not defined, as it is or through its typedefs: one which
   --  an interface file alone declares ('class LISP;'), and a typedef of a name which nothing declares ('typedef
   --  TSL_Code TF_Code;'). The compiler alone knows what the name is of: a pointer or a number, which is a handle, or
   --  a class. The type of Ada is an address, and a function of the wrapper which takes or returns one by value asks
   --  the compiler which it is: the address holds the handle itself, or is that of an object.
   --
   --  A typedef of an instance of a template of which the interface makes none, or of a type within one, is no such
   --  type ('unshown_Template', below): the tool knows it for what it is, and what takes or returns one is not bound.

   procedure asked_Name_is               (Self : access Item;   Now : in unbounded_String);
   function  asked_Name                  (Self : access Item) return unbounded_String;
   --
   --  The name by which the wrapper names the type, where the type is such a one and the binding has it by value with
   --  no function of the wrapper to ask what it is: in what a pointer to a function takes or returns, in a variable
   --  or in a member. There the binding is right for a handle of the size of an address alone, which the wrapper has
   --  the compiler hold ('handle_Checks' of the source generator). Null of any other type.

   procedure undefined_Name_is           (Self : access Item;   Now : in unbounded_String);
   function  undefined_Name              (Self : access Item) return unbounded_String;
   --
   --  Of such a type, the name of what it is at last, less each typedef of it which the tool is shown: the name which
   --  nothing that the tool is shown defines ('u_int32_t' of 'typedef u_int32_t count_t;', and 'LISP' of 'class
   --  LISP;'). It is the type whose definition is wanted, so a check of the wrapper and the warning of the tool name
   --  the type by it (since 2026-12-27: until then a check named the typedef by which a declaration has the type,
   --  which the tool is shown, as 61 checks of 'GL/glcorearb.h' named 'GLfloat' where 'khronos_float_t' is wanted).

   type an_unshown_Template is (None, Instance, Type_of_an_Instance);

   procedure unshown_Template_is         (Self : access Item;   Now : in an_unshown_Template);
   function  unshown_Template            (Self : access Item) return an_unshown_Template;
   --
   --  What a type stands for, as it is or through its typedefs, where a typedef alone names it and the interface shows
   --  nothing of it: an instance of a template of which the interface makes none ('using rectf = rectangle<double>;',
   --  with no '%template' of it), until that instance is made ('become'); or a type which is declared within an
   --  instance ('typedef std::vector<toc_item*>::const_iterator iterator;'). It is a class which is declared and
   --  not defined, and no declaration of the interface made it so: what it is, is not known (a class of any size, or
   --  a number), so one is not taken or returned as an address.

   procedure is_the_Character_of_UTF_8 (Self : access Item);
   function  is_a_Character_of_UTF_8   (Self : access Item) return Boolean;
   --
   --  True for the character of UTF-8 ('char8_t' of C++20), as it is or through its typedefs. The model has it as a
   --  typedef of 'char', which is what Ada has for it and for a typedef of it, and one which declares nothing: its
   --  type of Ada is that of 'char' itself. What it does not share with 'char' are its values, which have no sign,
   --  as those of an 'unsigned char': whatever works a value out asks this.

   function  is_a_standard_Integer  (Self : access Item) return Boolean;     -- 'int', 'long', 'short', 'long long', '__int128', or one of them unsigned.
   function  is_an_Integer          (Self : access Item) return Boolean;     -- One of those, 'size_t', 'ptrdiff_t', a fixed width integer
                                                                            -- ('int32_t'), or a typedef of any.
   function  is_a_standard_Real     (Self : access Item) return Boolean;     -- 'float' or 'double'.
   function  is_a_Real              (Self : access Item) return Boolean;     -- One of those, a 'long double', or a typedef of any.
   function  is_a_Number            (Self : access Item) return Boolean;     -- Either of those, or a 'char' with a sign, 'size_t', 'bool' or 'long double'.
   function  is_a_Character         (Self : access Item) return Boolean;     -- 'char', or a typedef of it.
   function  is_a_wide_Character    (Self : access Item) return Boolean;     -- 'wchar_t', 'char16_t' or 'char32_t', or a typedef of one.
   function  is_a_Truth             (Self : access Item) return Boolean;     -- 'bool', or a typedef of it.
   function  is_an_Enumeration      (Self : access Item) return Boolean;     -- An enumeration, or a typedef of one.
   function  is_a_String            (Self : access Item) return Boolean;     -- A pointer to 'char', or a typedef of it.
   function  wide_string_Element    (Self : access Item) return String;      -- 'wchar_t', 'char16_t' or 'char32_t' where it is a pointer to that, or a typedef of it. Otherwise "".
   function  less_its_Typedefs      (Self : access Item) return View;        -- The type which a typedef names at last, or the type itself.

   procedure resolved_Type_is       (Self : access Item;   Now : in c_Type.view);
   function  resolved_Type          (Self : access Item)     return c_Type.view;

   function  context_required_Type  (Self : access Item) return c_Type.view;

   overriding
   function  depended_on_Declarations (Self : access Item) return c_Declarable.views;


   --  Operations
   --

   procedure verify         (Self : access Item);


   --  'type_Pointer' Attributes
   --

   function accessed_Type (Self : access Item) return c_Type.view;


   --  'Enum' Attributes
   --

   type enum_Literal is
      record
         Name     : unbounded_String;
         Value    : gmp.discrete.Integer;
         is_Known : Boolean := True;      -- Its value is worked out. Where it is not, the compiler alone knows it, and
         Symbol   : unbounded_String;     -- this constant of the wrapper holds it (none, where a wrapper cannot name the literal).
         Comment  : unbounded_String;     -- The comment which the header has for it, as that of a declaration is kept (see 'c_Declarable').
      end record;

   package enum_literal_Vectors is new ada.containers.Vectors (Positive, enum_Literal);


   procedure add_Literal                  (Self : access Item;   Name         : in unbounded_String;
                                                                 Value        : in gmp.discrete.Integer;
                                                                 is_Known     : in Boolean          := True;
                                                                 Symbol       : in unbounded_String := null_unbounded_String;
                                                                 Comment      : in unbounded_String := null_unbounded_String);
   function  is_open_Enum                 (Self : access Item) return Boolean;
   --
   --  Whether a literal of the enumeration has a value which is not worked out (it is given by the call of a function,
   --  say, or depends on a parameter of a template). Such an enumeration is no enumeration type of Ada, whose values
   --  the spec must state: it is an integer type, and each literal a constant of it.
   function  contains_Literal             (Self : access Item;   Named        : in String)            return Boolean;
   function  has_the_Value                (Self : access Item;   the_Value    : in gmp.discrete.Integer) return Boolean;
   --
   --  Whether the type of Ada has the value: that of a literal, or any, of an enumeration which is an integer type.

   procedure add_transformed_Literal      (Self : access Item;   literal_Name : in unbounded_String);
   function  contains_transformed_Literal (Self : access Item;   Named        : in unbounded_String)  return Boolean;

   function  Literals                     (Self : access Item) return enum_literal_vectors.Vector;

   procedure enum_Size_is                 (Self : access Item;   Bits : in Natural);
   function  enum_Size                    (Self : access Item) return Natural;
   --
   --  The size of an enumeration which names its underlying type ('enum Small : unsigned char'), or which names none
   --  and has a literal that neither an 'int' nor an 'unsigned' holds, or 0.

   procedure enum_is_not_Defined          (Self : access Item);
   function  is_an_undefined_Enumeration  (Self : access Item) return Boolean;
   --
   --  The type is an enumeration which a header declares and nothing defines, and which names no underlying type
   --  ('enum level;', which GNU C takes), or a typedef of one: the compiler has no size for it either, so no object
   --  of it can be declared, and a function which takes or returns one as it is has no function of the wrapper. Its
   --  size is not known ('enum_Size_is_Known'). One which names its underlying type ('enum level : short;', 'enum
   --  class level;') is whole but for its literals, and is not such a one; nor is one which an interface file
   --  declares, of which the compiler may have the definition.
   --
   --  A pointer to one is bound, as one to a structure which is only declared is: it needs no size of what it points
   --  to, and Ada, which has no literal of the enumeration, can but hand it on ('reaches_no_known_Size' is not so of
   --  it). What takes, returns or holds the enumeration itself is left out.

   procedure enum_Size_is_not_Known       (Self : access Item);
   function  enum_Size_is_Known           (Self : access Item) return Boolean;
   --
   --  Whether the size is as 'enum_Size' has it. It is not where the underlying type which the enumeration names is
   --  not known, or an attribute packs it and the value of a literal of it is not worked out: it is then taken to be
   --  of the size of an 'int', with a warning, and nothing is worked out from that size. A class with a member of
   --  such an enumeration is one whose layout is not followed ('layout_is_not_Followed').

   procedure enum_is_Unsigned             (Self : access Item);
   function  enum_is_Unsigned             (Self : access Item) return Boolean;
   --
   --  Whether the underlying type which an enumeration names has no sign.

   procedure enum_Scope_is                (Self : access Item;   Name : in unbounded_String);
   function  enum_Scope                   (Self : access Item) return unbounded_String;
   --
   --  The innermost C++ namespace of an enumeration which is in no class ('NodeType' of 'YAML::NodeType::value'), or
   --  "". The C model has no namespace but those of its classes.


   --  'array_Type' Attributes
   --
   unConstrained : constant := -1;

   type array_dimension_upper_Bounds is array (Positive range <>) of Integer;


   function  element_Type                 (Self : access Item) return c_Type.view;
   procedure add_array_Dimension          (Self : access Item;   upper_Bound : in Integer := unConstrained);

   function  is_Unconstrained             (Self : access Item) return Boolean;
   function  is_an_Array_with_no_Bounds   (Self : access Item) return Boolean;     -- Of any type: one which is, or which names, such an array.

   function  array_dimension_Count        (Self : access Item) return Natural;
   function  array_Dimensions_upper_Bound (Self : access Item) return array_dimension_upper_Bounds;


   --  'c_Class' Attributes
   --

   type record_Components      is array (Positive range <>) of access c_Variable.item'Class;
   type record_Components_view is access record_Components;


   function  use_type_Text                       (Self : access Item) return String;

   function  is_Limited                          (Self : access Item) return Boolean;
   function  is_tagged_Type                      (Self : access Item) return Boolean;
   function  is_Virtual                          (Self : access Item) return Boolean;
   function  is_Union                            (Self : access Item) return Boolean;

   function  virtual_member_function_Count       (Self : access Item) return Natural;
   function  pure_virtual_member_function_Count  (Self : access Item) return Natural;
   function  total_virtual_member_function_Count (Self : access Item) return Natural;
   function  is_interface_Type                   (Self : access Item) return Boolean;

   function  base_Classes                        (Self : access Item) return c_Type.Vector;
   procedure add_Base                            (Self : access Item;   base_Class    : in     c_Type.view);

   procedure add_Component                       (Self : access Item;   new_Component : access c_Variable.item'Class);
   procedure add_Component_in_Order              (Self : access Item;   new_Component : access c_Variable.item'Class);
   --
   --  Places the component ahead of those at the end which are declared on a later line. In C the core gives the members which
   --  are declared with a structure that has no name ('struct { int val; } inner1, inner2;') after all of the others.
   procedure insert_Component                    (Self : access Item;   new_Component : access c_Variable.item'Class;
                                                                        Index         : in     Positive);
   --
   --  Places the component at the index, ahead of the one which was there.
   procedure remove_Component                    (Self : access Item;   Index         : in     Positive);
   function  component_Count                     (Self : access Item) return Natural;
   function  Components                          (Self : access Item) return record_Components;

   procedure is_Union                            (Self : access Item);

   procedure has_nontrivial_Members              (Self : access Item);
   procedure is_not_layout_Pod                   (Self : access Item);
   procedure lose_Layout                         (Self : access Item);
   function  has_lost_Layout                     (Self : access Item) return Boolean;
   procedure has_an_unknown_Base                 (Self : access Item);
   function  has_an_unknown_Base                 (Self : access Item) return Boolean;
   --
   -- True for a class which has a base class that SWIG was never shown, or is derived from one which has. Where
   -- such a base has virtual functions, the places of those of the class in the vtable are not known.
   --
   procedure says_that_it_Overrides              (Self : access Item);
   function  says_that_it_Overrides              (Self : access Item) return Boolean;
   --
   --  True for a class of which a member function, or the destructor, is marked 'override' or 'final', or which is
   --  derived from such a class. C++ takes either word of a virtual function alone, so the class has a virtual
   --  function, by a base class, whether or not the interface shows that base: the class says of itself what the
   --  tool may not see.
   --
   function  kind_is_a_Guess                     (Self : access Item) return String;
   --
   --  Whether C++ constructs a class decides how it is passed and returned (see 'is_constructed_by_Cpp'). For a
   --  class with a base class or a member which is not known, it can be told only from the rest of the class: that
   --  it is one is then sure, but that it is not is a guess. This gives, for the warning of such a base or member,
   --  a sentence which says so, or nothing where it is sure. (To take such a class for one which C++ constructs was
   --  tried, and was wrong of 18 classes of the suite and right of 2.)
   --
   procedure add_virtual_Base                    (Self : access Item;   the_Base : in c_Type.view);
   function  is_a_virtual_Base                   (Self : access Item;   the_Base : in c_Type.view) return Boolean;
   function  has_virtual_Bases                   (Self : access Item) return Boolean;
   --
   --  A base class which the class inherits virtually, which is also among its base classes. Such a base is not
   --  laid out with the other bases, but after all of the members, once for each of the classes which inherit it
   --  (see 'ada_Layout'). 'has_virtual_Bases' is true of a class with such a base, or with a base which has one.
   --
   function  all_virtual_Bases                   (Self : access Item) return c_Type.Vector;
   --
   --  Each base which the class, or a base of it, inherits virtually, once, in the order in which C++ places them: that
   --  in which a walk of the bases, depth first and from the left, first meets them ('struct U : virtual W' with
   --  'struct W : virtual V' has 'W' and then 'V').

   function  has_a_table_Pointer                 (Self : access Item) return Boolean;
   --
   --  Whether an object of the class has a pointer to a table: the class has virtual functions, or a virtual base,
   --  whose place the table holds.

   function  is_nearly_Empty                     (Self : access Item) return Boolean;
   --
   --  Whether an object of the class has nothing but that pointer, apart from its virtual bases (a 'nearly empty'
   --  class, as the Itanium C++ ABI has it): it has no members, and each base which it does not inherit virtually has
   --  none, at most one of them with a pointer, which is then nearly empty too. A class of which a base or a member is
   --  not known is not taken for one.

   function  shared_Base                         (Self : access Item) return c_Type.view;
   --
   --  The base which the class inherits virtually and shares the pointer to its table with, at the start of the object
   --  (its primary base, where that is a virtual one), or null. A class with a base which has a pointer, and which it
   --  does not inherit virtually, has the first such for its primary base, and shares none. Otherwise it is the first of
   --  its virtual bases, however far, which is nearly empty and which no class that it is derived from shares a pointer
   --  with already; or the first which is nearly empty, where each of them is shared so (the class then takes it from
   --  the class which had it).

   function  ada_Parent                          (Self : access Item) return c_Type.view;
   --
   --  The base class which is the parent of the tagged type of a class with virtual functions, or null where it has
   --  none: its primary base, as C++ has it, which is at the start of the object, and whose table that of the class
   --  begins with. That is its first base class with a pointer to a table which it does not inherit virtually; where it
   --  has none, the virtual base which it shares its pointer with ('shared_Base'). A primary base which has no virtual
   --  function has no tagged type, and the type of the class then has no parent. Any other virtual base is laid out
   --  after all else (see 'ada_Layout').
   --
   --  (Until 2026-11-28 the second was the first base which the class itself inherits virtually, with virtual functions,
   --  no members and no base. A class whose primary base is a virtual base of one of its bases, 'struct X : virtual M'
   --  with 'struct M : virtual Tag', or one which has a base, had no parent: its primitives were declared in another
   --  order than the table of C++ has them, and a dispatching call reached another function.)

   type a_base_Place is (at_the_Start,     -- A pointer to the class is one to the base too, as it stands.
                         Displaced,        -- It is not: the base is at an offset, or is found through the table of the object.
                         not_Known);       -- The model cannot tell which.

   function  place_of_Base                       (Self : access Item;   the_Base : in c_Type.view) return a_base_Place;
   --
   --  Where an object of the class has the base class, which may be a base of one of its bases, at any depth. It is
   --  what C++ goes by where a virtual function returns a pointer or a reference to the class and overrides one which
   --  returns that of the base: the result is adjusted where the base is displaced, and the function then has a place
   --  of its own in the table (Itanium C++ ABI, 2.5.2).
   --
   --  A base which is inherited virtually, at any step of the way to it, is displaced, though it be at the start: the
   --  compiler finds it through the table. Of the others, a class has at its start its primary base (the first with a
   --  pointer to a table); where it has none and no pointer of its own, its first base; and a base which is empty. Any
   --  other is displaced.
   --
   --  It is not known where the base is not among those which the model has of the class, where a class on the way to it
   --  has a base which the interface does not show, and in the two forms in which a base may be moved out of the way
   --  of an empty class of its own kind, which the layout alone tells ('ada_Layout'): a base which follows empty ones
   --  alone, and an empty one which follows one that is not, each in a class with no pointer to a table.

   function  holds                               (Self : access Item;   the_Class : in c_Type.view) return Boolean;
   --
   --  Whether an object of the type holds one of the class: the type is the class, a typedef or an array of it, or a
   --  class of which a base class or a member holds one. A pointer holds none.

   function  refused_Members                     (Self : access Item) return name_Vector;
   procedure forget_refused_Members              (Self : access Item);
   --
   --  The names of the members which a class refused, as each would hold an object of the class itself ('struct A {
   --  struct A inner; };', which no compiler takes): 'add_Component' and its like add no such member, so that no class
   --  of the model holds itself, which whatever walks the members of a class counts on. The class loses its layout,
   --  and the prune step warns of each, and then forgets them, as it does the base classes which are not known.

   procedure add_unknown_Base                    (Self : access Item;   Name : in String);
   function  unknown_Bases                       (Self : access Item) return name_Vector;
   procedure forget_unknown_Bases                (Self : access Item);
   --
   -- The names of the base classes of a class which are not known, which the prune step warns of once all of the
   -- class is known (see 'prune_unknown_C_Types'), and then forgets.
   --
   --  A class which has lost a base class or a member which could not be bound, so that its record does not match it.

   procedure layout_Name_is                      (Self : access Item;   Now : in unbounded_String);
   function  layout_Name                         (Self : access Item) return unbounded_String;
   --
   --  The name by which the wrapper file knows a class which is defined, for a check of its layout, or null.

   procedure Packing_is                          (Self : access Item;   Now : in Natural);
   function  Packing                             (Self : access Item) return Natural;
   --
   --  The packing which holds at the closing brace of a class ('#pragma pack (push, 1)'), in bytes, or 0 where
   --  there is none: no member, base or pointer to a table of the class is aligned to more than that.

   procedure is_defined_Constant                 (Self : access Item);
   function  is_defined_Constant                 (Self : access Item) return Boolean;
   --
   --  A class or an enumeration with no tag which is defined constant ('typedef const struct { int rows; } grid_t;',
   --  which the parser notes): the name which the typedef gives it is of a constant type, and C has no name for the
   --  type less its qualifier, so that a wrapper function can declare no object of it which it then gives a value. A
   --  pointer to one is as any other.

   procedure is_Packed                           (Self : access Item);
   function  is_Packed                           (Self : access Item) return Boolean;
   --
   --  An attribute packs the class ('__attribute__ ((packed))'): each member of it which is a plain structure, or
   --  packed itself, or no class, is aligned as a byte is. Its base classes are not.

   procedure stated_Alignment_is                 (Self : access Item;   Now : in Natural);
   function  stated_Alignment                    (Self : access Item) return Natural;

   procedure typedef_Alignment_is                (Self : access Item;   Now : in Natural);
   function  typedef_Alignment                   (Self : access Item) return Natural;
   --
   --  The alignment, in bytes, which a typedef states ('typedef long loose __attribute__ ((aligned (1)));'), or nought:
   --  the type which it makes is aligned so wherever it is a member, to less than the type which it names or to more.
   --  A typedef of an array is an array of the model ('typedef float vec4 [4] __attribute__ ((aligned (16)));').
   --
   --  The alignment which an attribute states of a class ('__attribute__ ((aligned (8)))', 'alignas (8)'), in bytes,
   --  or 0 where there is none: the class is aligned to that at least.

   procedure declared_with_its_Class_is          (Self : access Item;   Now : in Boolean);
   function  is_declared_with_its_Class          (Self : access Item) return Boolean;
   --
   --  The typedef of a class is declared in the package of its class, whatever its type ('typedef long rings_t;' of
   --  'Elm', where 'Oak' has declared a 'rings_t' first). A typedef of a number which a class declares is otherwise a
   --  type of the top package, where one whose name a typedef of another class has would be told apart by a number,
   --  which the order of the classes gives: the instances of a template each have the typedefs of the template, and a
   --  name would come to stand for another type where an instance is added ahead of the others.

   procedure length_is_not_Known                 (Self : access Item);
   function  length_is_not_Known                 (Self : access Item) return Boolean;
   --
   --  A dimension of the array type is not worked out ('typedef char pad_t [64 - sizeof (struct head)];'), so that
   --  its size is not known: its bounds are those of no elements. The function says it of a type which is a typedef
   --  or an array of such a type too. A class with a member of one is not followed ('layout_is_not_Followed'). An
   --  array which is written with no length, as a structure may end in, is another thing: it takes no room.

   procedure alignment_is_not_Known              (Self : access Item);
   function  alignment_is_not_Known              (Self : access Item) return Boolean;
   --
   --  A typedef states an alignment which is not worked out ('typedef long asked __attribute__ ((aligned (__alignof__
   --  (short))));'), so that where a member of it is placed is not known. The function says it of a type which is
   --  such a typedef, a typedef of one or an array of one. A class with such a member is one whose layout is not
   --  followed.

   function  is_of_a_Class                       (Self : access Item) return Boolean;
   --
   --  The type is a class, a typedef of one or an array of them.

   function  size_is_not_Known                   (Self : access Item) return Boolean;
   --
   --  The type is an enumeration whose size is not known ('enum_Size_is_Known'), a typedef of one or an array of
   --  them: an object of it is not of the size which the type of Ada has, so Ada may neither place it nor reach it.

   function  reaches_no_known_Size               (Self : access Item) return Boolean;
   --
   --  The type is a pointer or a reference to a type whose size is not known ('size_is_not_Known'), at any depth, a
   --  typedef or an array of such a pointer, or a pointer to a function which takes or returns such a pointer or, by
   --  value, a type whose size is not known: through it Ada would reach, or be passed with no function of the wrapper
   --  between, an object of another size than its type of Ada has. What is of such a type is left out by the prune
   --  step. A pointer to an enumeration which is never defined is none ('is_an_undefined_Enumeration').

   procedure is_aligned_by_its_Typedef           (Self : access Item);
   function  is_aligned_by_its_Typedef           (Self : access Item) return Boolean;
   --
   --  The class has no name of its own, and the typedef which names it states an alignment after that name
   --  ('typedef struct { long kept [13]; } T __attribute__ ((aligned (16)));'): the type is of the size of the class
   --  and is aligned as the typedef says, so its size may be no multiple of its alignment, as that of no other type
   --  is. Its layout is not followed, and the wrapper asks the storage of an object of it itself (G++ 16 compiles no
   --  'new' of a type of such a size from C++20).

   procedure layout_is_not_Followed              (Self : access Item);
   function  layout_is_not_Followed              (Self : access Item) return Boolean;
   --
   --  An attribute changes the place of a member of the class, or states an alignment which is not read, so that
   --  its layout is not worked out.

   procedure has_an_ineligible_Copy              (Self : access Item);
   function  has_an_ineligible_Copy              (Self : access Item) return Boolean;
   --
   --  The class is an instance of a template whose one copy constructor, or move constructor, has a constraint
   --  which does not hold in it ('note_what_is_said_of_its_Layout' of the module): it can be neither copied nor
   --  moved, and G++ passes it in registers all the same. C++ alone makes it.

   procedure cpp_Name_is                         (Self : access Item;   Now : in unbounded_String);
   function  cpp_Name                            (Self : access Item) return unbounded_String;
   --
   --  The name by which C++ knows a class, or null where it has none. The wrapper file may not be able to say it (a
   --  nested class which is not public), so it is the name for a check of the layout only where that can.

   function  is_layout_Pod                       (Self : access Item) return Boolean;
   --
   --  A class which is not a plain structure, as C++ lays one out: a class derived from it may have members in its unused tail.

   function  has_nontrivial_Members              (Self : access Item) return Boolean;
   --
   --  The class declares a destructor or a copy constructor, so C++ passes and returns it by reference.

   function  is_constructed_by_Cpp               (Self : access Item) return Boolean;
   --
   --  True for a class which is virtual or is not trivial (it declares a destructor or a copy constructor, or has a
   --  base class or a member which does), for a 'std::string', and for a typedef of either. C++ passes and returns
   --  such a type through a hidden pointer.

   procedure has_virtual_Members                 (Self : access Item);
   --
   --  The member functions of a class in an imported module are not collected, so that the class is virtual is noted when the class is declared.

   function contains_bit_Fields                  (Self : access Item) return Boolean;

   function requires_Interfaces_C_Int_use             (Self : access Item) return Boolean;
   function requires_Interfaces_C_Unsigned_use        (Self : access Item) return Boolean;
   function requires_Interfaces_C_Unsigned_Char_use   (Self : access Item) return Boolean;
   function requires_Interfaces_C_Extensions_bool_use (Self : access Item) return Boolean;

   function  has_virtual_Destructor (Self : access Item)     return Boolean;
   procedure has_virtual_Destructor (Self : access Item;   Now : in Boolean := True);

   --  Whether C++ takes the class for an abstract one, as the core says: it has a pure virtual function, or has one
   --  from a base class which it does not define, whether or not that function is bound.
   --
   function  is_an_abstract_Class   (Self : access Item)     return Boolean;
   procedure is_an_abstract_Class   (Self : access Item;   Now : in Boolean := True);

   --  Whether C++ throws the class, where its exceptions are to reach Ada ('-cpp-exceptions'): the interface file says
   --  so of it or of a base of it. Such a class is given an exception of Ada, which is imported by the symbol of its
   --  type information: there is none where that symbol cannot be made, or the wrapper cannot name the class.
   --
   function  is_Thrown              (Self : access Item)     return Boolean;
   procedure is_Thrown              (Self : access Item;   Now : in Boolean := True);

   --  Whether the class is a string of wide characters of the standard library ('std::wstring', 'std::u16string',
   --  'std::u32string'), which the library file that declares it says of it ('%feature ("ada:wide_string")'): a
   --  subprogram which takes or returns one has a form which takes and returns a string of Ada, with '-thicken'.
   --
   function  is_a_standard_wide_String (Self : access Item)     return Boolean;
   procedure is_a_standard_wide_String (Self : access Item;   Now : in Boolean := True);

   --  Whether the class is the view of a string of the standard library ('std::string_view'), which the library file
   --  that declares it says of it ('%feature ("ada:string_view")'): a subprogram which takes or returns one has a
   --  form which takes and returns a 'String', with '-thicken'.
   --
   function  is_a_standard_string_View (Self : access Item)     return Boolean;
   procedure is_a_standard_string_View (Self : access Item;   Now : in Boolean := True);

   function  type_info_Symbol       (Self : access Item)     return unbounded_String;
   procedure type_info_Symbol_is    (Self : access Item;   Now : in unbounded_String);

   --  The function of the wrapper which throws a copy of an object of the class, where Ada may throw one: a class which
   --  has its exception of Ada, and of which C++ can copy an object. It is null where there is none.
   --
   function  throw_Symbol           (Self : access Item)     return unbounded_String;
   procedure throw_Symbol_is        (Self : access Item;   Now : in unbounded_String);


   --  'function_Pointer' Attributes
   --

   function accessed_Function  (Self : access Item) return Function_view;


   --  'typedef_Function' Attributes
   --

   function typed_Function  (Self : access Item) return Function_view;


   --  'Typedef' Attributes
   --

   function base_Type (Self : access Item) return c_Type.view;



private

   package unbounded_string_Vectors is new ada.containers.Vectors (Positive, unbounded_String);
   use unbounded_string_Vectors;


   type Item_mutable (c_type_Kind : a_c_type_Kind := Unknown) is
      record
         nameSpace         : access c_nameSpace.item'class;
         Name              :        unbounded_String;
         bound_Name        :        unbounded_String;                      -- Null where it is bound by its own name.
         import_Convention :        an_import_Convention := Unknown;

         resolved_Type     :        c_Type.view;                           -- todo: Move this to 'Unknown' variant.
         Ignore            :        Boolean    := False;
         defined_in_main_Module :   Boolean    := False;
         defining_Module   :        unbounded_String;
         array_Form        :        c_Type.view;
         pointer_Form      :        c_Type.view;
         unshown_Template  :        an_unshown_Template := None;
         asked_Name        :        unbounded_String;                      -- See the function.
         undefined_Name    :        unbounded_String;                      -- See the function.
         is_a_Class_to_the_Compiler : Boolean := False;      -- Of a class which is declared and not defined (see the function).
         is_a_Vector_of_the_Compiler : Boolean := False;     -- Of a type which is not known (see the function).
         is_a_Vector_with_no_Name    : Boolean := False;     -- Such a one which no typedef names.
         is_defined_Constant :      Boolean    := False;
         alignment_is_not_Known :   Boolean    := False;     -- A typedef states one which is not worked out.
         length_is_not_Known    :   Boolean    := False;     -- An array type of which a dimension is not worked out.

         case c_type_Kind is
            when array_Type =>
               element_Type                 : c_Type.view;
               array_dimension_Count        : Natural := 0;
               array_Dimensions_upper_Bound : array_dimension_upper_Bounds (1 .. 55);
               array_Alignment              : Natural := 0;     -- What an attribute of a typedef of the array states, in bytes.

            when c_Class =>
               base_Classes    : c_Type.Vector;

               Components      : record_Components_view := new record_Components (1 .. 16);     -- The member variables, in storage which grows as they are added ('make_Room').
               component_Count : Natural := 0;

               is_Union                                  : Boolean := False;
               has_virtual_Members                       : Boolean := False;
               has_nontrivial_Members                    : Boolean := False;
               is_not_layout_Pod                         : Boolean := False;
               layout_Name                               : unbounded_String;
               Packing                                   : Natural := 0;
               is_Packed                                 : Boolean := False;
               stated_Alignment                          : Natural := 0;
               layout_is_not_Followed                    : Boolean := False;
               is_aligned_by_its_Typedef                 : Boolean := False;
               has_an_ineligible_Copy                    : Boolean := False;
               cpp_Name                                  : unbounded_String;
               has_lost_Layout                           : Boolean := False;
               has_an_unknown_Base                       : Boolean := False;
               says_that_it_Overrides                    : Boolean := False;
               unknown_Bases                             : name_Vector;
               refused_Members                           : name_Vector;     -- Those which would hold an object of the class itself.
               virtual_Bases                             : c_Type.Vector;
               requires_Interfaces_C_Int_use             : Boolean := False;
               requires_Interfaces_C_Unsigned_use        : Boolean := False;
               requires_Interfaces_C_Unsigned_Char_use   : Boolean := False;
               requires_Interfaces_C_Extensions_bool_use : Boolean := False;
               has_virtual_Destructor                    : Boolean := False;
               is_an_abstract_Class                      : Boolean := False;
               is_Thrown                                 : Boolean := False;
               is_a_standard_wide_String                 : Boolean := False;
               is_a_standard_string_View                 : Boolean := False;
               type_info_Symbol                          : unbounded_String;
               throw_Symbol                              : unbounded_String;

            when Enum =>
               Literals                   : enum_literal_vectors.Vector;
               transformed_literals_Names : unbounded_string_vectors.Vector;
               enum_Size                  : Natural := 0;
               enum_Size_is_Known         : Boolean := True;
               enum_is_not_Defined        : Boolean := False;     -- It is declared alone, with no underlying type (see 'is_an_undefined_Enumeration').
               enum_is_Unsigned           : Boolean := False;
               enum_Scope                 : unbounded_String;

            when function_Pointer =>
               accessed_Function          : access c_Function.item'Class;     -- Subprogram definition of an 'access subprogram' type declaration.

            when typedef_Function =>
               typed_Function             : access c_Function.item'Class;     -- Subprogram definition of an 'access subprogram' type declaration.

            when type_Pointer =>
               accessed_Type              : c_Type.view;                      -- The base type to which the access refers.

            when Typedef =>
               typedef_Alignment          : Natural := 0;                     -- What an attribute of the typedef states, in bytes.
               is_declared_with_its_Class : Boolean := False;                 -- In the package of its class (see 'is_declared_with_its_Class').
               base_Type                  : c_Type.view;                      -- The base type of the typedef (ie, the 'int' in   'typedef  int  Index_Type;').
               is_of_UTF_8                : Boolean := False;                 -- It is 'char8_t' itself (see 'is_a_Character_of_UTF_8').

            when virtual_class_Pointer =>
               pointee_Type               : c_Type.view;                      -- The pointed to virtual class type.

            when Unknown
               | opaque_Struct
               | incomplete_Class
               | standard_c_Type  =>
               null;
         end case;
      end record;


   type Item is new c_Declarable.item with
      record
         My : Item_mutable;
      end record;

end c_Type;



--- Design notes:
--

--  Using a mutable variant type to allow for object morphing.
--  This avoids the need for adding a level of indirection to cope with forward declared and forward 'referred' types.
--  The mutable type is wrapped in a record to allow access type use (since a mutable object allocated via 'new' becomes immmutable).
--  The wrapper type is tagged to allow 'object.operation' notation.
--  Note that the rules have changed for mutable types in Ada'05, and the wrapper is now not strictly necessary.
