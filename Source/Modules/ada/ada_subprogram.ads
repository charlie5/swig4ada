with
     ada_Type,
     ada_Parameter,
     ada_Variable,
     ada.Strings.unbounded,
     ada.Containers.Vectors;

limited
with
     ada_Package;


package ada_Subprogram
--
-- Models an Ada subprogram.
--
is
   use ada.Strings.unbounded;


   type access_Mode is (unknown, public_access, protected_access, private_access);

   type Item is tagged
      record
         Name               : unbounded_String;
         c_Name             : unbounded_String;      -- The name which C has it by, which its Ada name may differ from (a prefix, where it would be taken for another).
         c_Signature        : unbounded_String;      -- Of a place holder, the types of the parameters of the function whose place it holds (see the transformer).
         virtual_Key        : unbounded_String;      -- Of a function which C++ declares virtual, and of the place holder of one: what a function which overrides it is known by ('held_Key' of 'c_Function').
         Parameters         : ada_Parameter.Vector;
         return_Type        : ada_Type.view;

         is_Constructor     : Boolean := False;
         makes_an_Object    : Boolean := False;      -- It is 'new_Item' of a class which C++ alone makes: it has C++ construct an object by a constructor of the class, and returns the pointer to it.
         is_Destructor      : Boolean := False;
         is_Virtual         : Boolean := False;
         is_Abstract        : Boolean := False;
         is_Overriding      : Boolean := False;
         is_Hidden          : Boolean := False;      -- It overrides by a function which the package does not show, and is declared in its private part.
         Overridden         : access Item'Class;     -- The function which this one overrides, where the transformer found it.
         returns_an_Access  : Boolean := False;

         is_to_view_Conversion    : Boolean := False;
         is_to_pointer_Conversion : Boolean := False;

         constructor_Symbol : unbounded_String;
         access_Mode        : ada_Subprogram.access_Mode := Unknown;
         link_Symbol        : unbounded_String;
         is_in_Wrapper      : Boolean := False;     -- The link symbol is that of a function which the module adds to the wrapper file.
         reaches_a_Member   : Boolean := False;     -- It gives a pointer to a member of a class whose layout is not known (see 'reach_the_Members').
         reached_Member     : ada_Variable.view;    -- That member, where the function returns a pointer to the member itself, or to the first of its elements: not where it gives a value, or what a reference refers to. And the member which the core's function reads so (see the transformer).
         sets_a_Member      : Boolean := False;     -- It is the function by which the core sets a member variable, which keeps a pointer that it is given (see 'c_Function').
         set_Member         : ada_Variable.view;    -- The member which the core's function sets, where the one which reads it returns such a pointer: a member that a class adds to its base (see the transformer).

         director_Symbol      : unbounded_String;   -- That which the director of the class imports for this one (see 'c_Function').
         director_is_Abstract : Boolean := False;

         --  Of a constructor, what its function of the wrapper is made of (see 'c_Function'): a function which makes
         --  the object with 'new' is written from them, for a class which C++ alone makes.
         --
         construction_Parameters : unbounded_String;
         construction_Arguments  : unbounded_String;
         construction_Code       : unbounded_String;
         construction_Function   : unbounded_String;
         construction_Class      : unbounded_String;
         construction_is_Asked   : Boolean := False;

         --  Of a function whose function of the wrapper returns a class by value (see 'c_Function'), and the symbol of
         --  that function, where the subprogram imports one which calls it, so that it stays in the wrapper file.
         --
         value_Parameters : unbounded_String;
         value_Arguments  : unbounded_String;
         value_Result     : unbounded_String;
         adapted_Symbol   : unbounded_String;

         --  Of a function which gives its caller a new object: that it does, and the function of the wrapper which frees
         --  a result of it; and of the procedure which imports that one, that it frees a result of another (see
         --  'c_Function').
         --
         gives_a_new_Object : Boolean := False;
         freeing_Symbol     : unbounded_String;
         frees_a_Result     : Boolean := False;

         --  Of a function which returns a type of which the compiler is asked: the function of the wrapper which frees
         --  the copy that it gives of an object (see 'c_Function'). The procedure which imports that one is of the type,
         --  and the transformer gives it ('give_each_Copy_what_frees_it').
         --
         copy_Freer         : unbounded_String;

         --  How it gives what it returns, where that is no value: by a reference, or in the object which its last
         --  parameter, 'Result', points to (see 'c_Function').
         --
         returns_a_Reference           : Boolean := False;
         gives_its_Result_by_Parameter : Boolean := False;

         --  The comment which the header or the interface file has for the function, as the lines of a comment of Ada,
         --  where the tool is asked to keep it ('-doxygen'): see 'c_Declarable'.
         --
         Comment : unbounded_String;
      end record;

   type View is access all item'Class;


   --  Containers
   --

   package Vectors is new ada.containers.Vectors (Positive, View);

   subtype Vector is Vectors.Vector;
   subtype Cursor is Vectors.Cursor;


   --  Forge
   --
   function construct          (the_Name    : in unbounded_String;
                                return_Type : in ada_Type.view) return Item'Class;

   function new_ada_Subprogram (the_Name    : in unbounded_String;
                                return_Type : in ada_Type.view) return View;

   --  Attributes
   --
   function is_Procedure           (Self : access Item) return Boolean;
   function is_Function            (Self : access Item) return Boolean;

   function required_Types         (Self : access Item) return ada_Type.views;
   function context_required_Types (Self : access Item) return ada_Type.views;

   function depends_on             (Self : access Item;   a_Type : in ada_Type.view;
                                                          Depth  : in Natural) return Boolean;

   function depends_directly_on    (Self : access Item;   a_Type : in ada_Type.view;
                                                          Depth  : in Natural) return Boolean;

   function depends_on_any_pointer (Self : access Item) return Boolean;

   function pragma_import_Source   (Self : access Item;   declaration_Package  : access ada_Package.item'Class;
                                                          unique_function_Name : in     unbounded_String;
                                                          in_cpp_Mode          : in     Boolean) return unbounded_String;

   function pragma_CPP_Constructor_Source (Self : access Item;   declaration_Package  : access ada_Package.item'Class;
                                                                 unique_function_Name : in     unbounded_String;
                                                                 in_cpp_Mode          : in     Boolean) return unbounded_String;

   function member_function_link_Symbol_for (Self : access Item;   in_cpp_Mode : in Boolean) return unbounded_String;


   --  Operations
   --
   procedure verify (Self : access Item);

end ada_Subprogram;
