with
     ada_Context,
     ada_Type.composite.a_record,
     ada_Type,
     ada_Subprogram,
     ada_Variable,

     ada.Strings.unbounded,
     ada.containers.Vectors,
     ada.containers.hashed_Sets,
     ada.containers.indefinite_hashed_Maps,
     ada.containers.indefinite_hashed_Sets,
     ada.Strings.Hash,
     pointer_Hash;


package ada_Package
--
-- Models an Ada package.
--
is
   use ada.strings.Unbounded;

   type Item is tagged private;
   type View is access all Item'class;


   -- Containers
   --

   --  Vector

   package Vectors is new ada.containers.Vectors (Positive, View);

   subtype Vector        is Vectors.Vector;
   subtype vector_Cursor is Vectors.Cursor;

   --  Set

   function to_Hash is new pointer_Hash (View);
   function equivalent_Views (Left : View;   Right : View) return Boolean renames "=";

   package Sets is new ada.containers.hashed_Sets (View, to_Hash, equivalent_Views);

   subtype Set        is sets.Set;
   subtype set_Cursor is sets.Cursor;


   --  Forge
   --

   function new_ada_Package (Name    : in String;
                             Parent  : in View    := null;
                             is_Core : in Boolean := False) return View;


   --  Attributes
   --

   type a_Kind is (Binding, module_Import, header_Import, Core);

   function  Kind                       (Self : access Item)     return a_Kind;
   procedure Kind_is                    (Self : access Item;   Now : in a_Kind);


   function  Parent                     (Self : access Item)     return View;

   function  ada_Name                   (Self : access Item)     return unbounded_String;
   procedure name_Suffix_is             (Self : access Item;   Now : in String);     -- Appended to the Ada name, to make it unique.
   --
   --  The simple name of the package in the generated Ada source, which is prefixed where the C name would clash.


   function  has_Ancestor               (Self : access Item;   possible_Ancestor : access ada_Package.item'Class)
                                                                 return Boolean;
   function  Name                       (Self : access Item)     return unbounded_String;
   procedure Name_is                    (Self : access Item;   Now : in String);

   function  qualified_Name             (Self : access Item)     return unbounded_String;

   function  is_Module                  (Self : access Item)     return Boolean;
   procedure is_Module                  (Self : access Item);

   function  is_Core                    (Self : access Item)     return Boolean;
   procedure is_Core                    (Self : access Item);

   procedure is_Unknown                 (Self : access Item);

   procedure is_enum_Proxy              (Self : access Item);


   procedure is_global_Namespace        (Self : access Item);
   function  is_global_Namespace        (Self : access Item)     return Boolean;


   function  models_a_virtual_cpp_Class (Self : access Item)     return Boolean;
   function  models_a_constructed_cpp_Class (Self : access Item) return Boolean;
   --
   --  True for a class which is virtual or is not trivial (see 'ada_Type.composite.a_record.is_constructed_by_Cpp').
   function  models_an_interface_Type   (Self : access Item)     return Boolean;


   procedure add                        (Self : access Item;   new_Subprogram : in ada_Subprogram.view);
   procedure add                        (Self : access Item;   new_Variable   : in ada_Variable.view);

   procedure add                        (Self : access Item;   new_Type       : in ada_Type.view);
   procedure rid                        (Self : access Item;   the_Type       : in ada_Type.view);
   procedure rid                        (Self : access Item;   the_Subprogram : in ada_Subprogram.view);
   procedure rid                        (Self : access Item;   the_Variable   : in ada_Variable.view);

   procedure models_cpp_class_Type      (Self : access Item;   new_Class      : in ada_Type.composite.a_record.view);
   function  cpp_class_Type             (Self : access Item)                return ada_Type.composite.a_record.view;
   --
   --  The modeled cpp_class_Type for the c++ class which the 'Self' ada_Package models.
   --  Returns 'null' when 'Self' does not model a c++ class.

   function  hides_a_Package            (Self : access Item;   Name : in String)   return Boolean;
   --
   --  Whether a declaration of the name, in the package, would hide a package by which its spec names what it uses:
   --  that of the module itself (or of the namespace which the module is within, which the names of its packages begin
   --  with), 'interfaces', 'swig', 'system', 'ada' or 'standard'. C tells names apart by their case, and Ada does not,
   --  so a module 'curl' may declare a type 'CURL', and a library of C a function 'system': within the package, and its
   --  children, nothing could then be named through the package which is hidden ('curl.Pointers', 'system.Address').
   --  What has such a name is given another, as what has the name of another declaration is.

   function  has_a_plain_Pointer        (Self : access Item)                return Boolean;
   --
   --  Whether the pointer type of the class of the package is a plain access type: that of a class which C++
   --  constructs, or which is virtual or abstract, and no union. Such a pointer type is declared in a package of its
   --  own beside that of the class ('pointer_Package' of the source generator), which any package may have the whole
   --  of; that of a plain structure is of 'interfaces.C.Pointers', which needs the whole of the structure, and is
   --  declared with it.

   function Context                     (Self : access Item) return ada_Context.view;
   function Subprograms                 (Self : access Item) return ada_subprogram.Vector;

   procedure add_director_Subprogram     (Self : access Item;   the_Subprogram : in ada_Subprogram.view);
   function  director_Subprograms        (Self : access Item) return ada_subprogram.Vector;
   --
   --  The functions which the class inherits and which its director lets Ada override (see 'bind_the_Director').
   --  They are declared by the director of the class alone, not by its package.
   function Variables                   (Self : access Item) return ada_variable.Vector;
   function Types                       (Self : access Item) return ada_type.Vector;

   function declares_a_Type             (Self : access Item;   Name          : in String) return Boolean;
   function declares_a_Literal          (Self : access Item;   Name          : in String;
                                                               as_a_Constant : in Boolean := False) return Boolean;
   function declares_a_Variable         (Self : access Item;   Name          : in String) return Boolean;
   function renames_a_Literal           (Self : access Item;   Name          : in String) return Boolean;
   function Subprograms_named           (Self : access Item;   Name          : in String) return ada_Subprogram.Vector;
   --
   --  Whether a type of the package, a literal of one of its enumerations, or a variable of it has the name, in whatever case.
   --  With 'as_a_Constant' a literal is sought among those alone which are constants, of an enumeration that is an integer
   --  type; and the subprograms of the package which have it. (Until 2026-12-21 whoever asked walked all
   --  which the package has: the time of a header with some thousands of
   --  classes or literals was as the square of their number.)
   --
   --  A literal which the package has by a renaming is one of its literals too: that of a subtype of an enumeration of
   --  another package, which is declared with a renaming of each ('renames_its_Literals'). Where the enumeration is an
   --  integer type the renaming is of a constant, and the literal is among the constants. Where it is not, the renaming
   --  is a function of the package, and 'renames_a_Literal' is true of its name: a pragma which imports a subprogram of
   --  that name would name the renaming too. (Until 2026-12-25 the package knew none of them, and nothing was held
   --  against their names.)

   procedure note_the_added_Literal     (Self : access Item;   Name          : in String);
   procedure note_the_renamed_Literal   (Self : access Item;   Name          : in String);
   --
   --  Notes a literal which is added to an enumeration of the package once the enumeration is in it: the one which the
   --  transformer gives an enumeration that C++ gives none, once the names of the module are known. The second notes it
   --  in the package which has a subtype of that enumeration, and so a renaming of the literal.

   function type_name_needs_Standard_prefix (Self : access Item'class;   Name     : in String;
                                                                         the_Type : in ada_Type.view) return Boolean;

   --  Operations
   --

   procedure verify (Self : access Item);



private

   package name_Sets is new ada.containers.indefinite_hashed_Sets (String, ada.Strings.Hash, "=");

   package subprogram_Maps is new ada.containers.indefinite_hashed_Maps (String, ada_Subprogram.Vector, ada.Strings.Hash, "=",
                                                                         ada_Subprogram.Vectors."=");
   type declared_Names is
      record
         Types          : name_Sets.Set;     -- Each name is in lower case.
         Literals       : name_Sets.Set;
         Constants      : name_Sets.Set;     -- The literals of the enumerations which are integer types.
         Renamings      : name_Sets.Set;     -- The literals which the package has by a renaming that is a function.
         Variables      : name_Sets.Set;
         Subprograms    : subprogram_Maps.Map;

         Types_seen       : Natural := 0;    -- How many of the types, the variables and the subprograms of the package are among them.
         Variables_seen   : Natural := 0;
         Subprograms_seen : Natural := 0;
      end record;


   type Item is tagged
      record
         a_Kind                : ada_Package.a_Kind;
         a_Parent              : ada_Package.view;
         a_Name                : unbounded_String;
         a_name_Suffix         : unbounded_String;

         a_is_Module           : Boolean := False;
         a_is_Import           : Boolean := False;
         a_is_Core             : Boolean := False;
         a_is_enum_Proxy       : Boolean := False;
         a_is_global_Namespace : Boolean := False;
         a_is_Unknown          : Boolean := False;

         Context               : aliased ada_Context.item;

         a_Subprograms         : ada_Subprogram.Vector;
         a_Directed            : ada_Subprogram.Vector;
         a_Variables           : ada_Variable  .Vector;
         a_Types               : ada_Type      .Vector;
         the_Names             : declared_Names;

         a_cpp_class_Type      : ada_Type.composite.a_record.view;   -- Convenience access to the 'c++ class' ada_Type which the package models.
      end record;

end ada_Package;
