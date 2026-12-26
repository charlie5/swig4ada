with
     c_Declarable,
     c_Type,
     c_Parameter,
     c_Variable,

     ada.Strings.unbounded,
     ada.Containers.Vectors;

--  limited
--  with
--       c_nameSpace;


package c_Function
--
-- Models a C function.
--
is
   use ada.Strings.unbounded;

   type access_Mode is (Unknown, public_Access, protected_Access, private_Access);

   type Item is new c_Declarable.item with
      record
         Name        : unbounded_String;
         Parameters  : c_Parameter.Vector;
         return_Type : c_Type.view;

         is_Static     : Boolean := False;
         is_Virtual    : Boolean := False;
         is_Abstract   : Boolean := False;
         is_Overriding : Boolean := False;
         is_Placeholder : Boolean := False;     -- A virtual function which is not bound, and only holds its place in the vtable.
         held_Key       : unbounded_String;     -- Of a virtual function: what one which overrides it is known by ('held_Key_of'), for where its place is held.
         is_a_Note      : Boolean := False;     -- No function: it notes that its class declares one of this key which overrides one of a parent, pure where 'is_Abstract' (see the transformer).
         is_Constant    : Boolean := False;     -- A member function which is 'const': one of its name and parameters which is not is another function.

         is_Constructor    : Boolean := False;
         is_Destructor     : Boolean := False;
         returns_an_Access : Boolean := False;
         result_has_a_Typemap : Boolean := False;     -- The interface file says by a 'ctype' typemap what the wrapper returns, of a class which is not defined.

         is_to_view_Conversion    : Boolean := False;
         is_to_pointer_Conversion : Boolean := False;

         access_Mode : c_function.access_Mode := Unknown;

         constructor_Symbol : unbounded_String;
         link_Symbol        : unbounded_String;
         is_in_Wrapper      : Boolean := False;     -- The link symbol is that of a function which the module adds to the wrapper file.

         --  The parts of the construction function of a constructor, from which that of the director of its class is
         --  made (see 'bind_the_Director'): its parameters as the wrapper takes them, the arguments of the call of the
         --  constructor (from those parameters), the parameters by their names alone, and the code which gives each
         --  parameter which the caller does not give its value.
         --
         construction_Parameters : unbounded_String;
         construction_Arguments  : unbounded_String;
         construction_Names      : unbounded_String;
         construction_Code       : unbounded_String;
         construction_is_Added   : Boolean := False;     -- The constructor is one which '%extend' adds, and no member of its class.
         construction_Function   : unbounded_String;     -- The function of the wrapper which is that added constructor, and makes its object with 'new'.
         construction_Class      : unbounded_String;     -- The class, as the wrapper names it.
         construction_is_Asked   : Boolean := False;     -- Whether C++ gives the class this default constructor, the compiler alone knows.

         --  Of a function whose function of the wrapper returns a class by value, as C returns a structure: its
         --  parameters, as that function takes them, its arguments by their names, and the class, as the wrapper names
         --  it. Where the class is one which C++ alone makes, a function which calls that one, and gives the result in
         --  an object of the caller, is written from them (see 'make_the_unsized_Classes_opaque' of the source generator).
         --
         value_Parameters : unbounded_String;
         value_Arguments  : unbounded_String;
         value_Result     : unbounded_String;

         --  Of a class which the interface file marks '%feature ("director")': the function of the wrapper which the
         --  director of the class imports for this one (a constructor, or a virtual function which Ada cannot call
         --  through the vtable), and whether the director leaves the function to be defined (one which is pure).
         --
         director_Symbol      : unbounded_String;
         director_is_Abstract : Boolean := False;

         --  Of a function which gives its caller a new object ('%newobject'), by a pointer or a reference: that it does,
         --  and the function of the wrapper which frees a result of it, or "" where nothing says how one is freed (see
         --  'bind_what_frees_its_Result'). And of the function which imports that one, that it frees a result of another.
         --
         gives_a_new_Object : Boolean := False;
         freeing_Symbol     : unbounded_String;
         frees_a_Result     : Boolean := False;

         --  Of a function which returns by value a type of which the compiler is asked ('is_asked_of_the_Compiler' of
         --  the module body), and so gives Ada the address of a copy where the type is an object: the function of the
         --  wrapper which frees that copy, and does nothing with a handle (see 'bind_what_frees_its_Copy').
         --
         copy_Freer         : unbounded_String;

         --  How it gives what it returns, where that is no value: by a reference, to an object which the function or
         --  its class still holds; or in an object of the caller, which its last parameter, 'Result', points to (a class
         --  which C++ constructs, returned by value: see 'new_c_Function').
         --
         returns_a_Reference           : Boolean := False;
         gives_its_Result_by_Parameter : Boolean := False;

         --  Of the function by which the core reads or sets a member variable which is no component that Ada reaches
         --  (one which a class adds to its base, whose component reserves its storage alone: see 'memberVariableHandler'):
         --  the member, and whether the function sets it.
         --
         accessed_Member : c_Variable.view;
         sets_its_Member : Boolean := False;
      end record;

   type View is access all item'Class;


   --------------
   --  Containers
   --
   package Vectors is new ada.containers.Vectors (Positive, View);

   subtype Vector is Vectors.Vector;
   subtype Cursor is Vectors.Cursor;


   ---------
   --  Forge
   --
   function construct      (the_Name    : in unbounded_String;
                            return_Type : in c_Type.view) return Item'Class;


   function new_c_Function (the_Name    : in unbounded_String;
                            return_Type : in c_Type.view) return View;


   --------------
   --  Attributes
   --

   function is_Procedure              (Self : access Item) return Boolean;
   function is_Function               (Self : access Item) return Boolean;

   function member_function_link_Symbol_for
                                      (Self : access Item;   in_cpp_Mode : in Boolean) return unbounded_String;

   overriding
   function Name                      (Self : access Item) return ada.Strings.Unbounded.unbounded_String;

   overriding
   function  required_Types           (Self : access Item) return c_declarable.c_Type_views;

   overriding
   function  depended_on_Declarations (Self : access Item) return c_Declarable.views;

   overriding
   function  depends_on               (Self : access Item;   a_Declarable : in c_Declarable.view) return Boolean;

   overriding
   function  depends_directly_on      (Self : access Item;   a_Declarable : in c_Declarable.view) return Boolean;

   overriding
   function  directly_depended_on_Declarations
                                      (Self : access Item) return c_Declarable.views;

   --------------
   --  Operations
   --
   procedure verify (Self : access Item);

end c_Function;
