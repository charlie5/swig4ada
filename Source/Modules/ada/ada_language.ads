with
     swigMod.Language,

     c_Variable,
     c_Parameter,
     c_Function,
     c_Declarable,

     ada_Variable,
     ada_Parameter,
     ada_Subprogram,
     ada_Package,

     swig.Pointers,
     swig_Core.Pointers,

     doh_Support,

     ada.Strings.unbounded,
     interfaces.C;

private
with
     swig_Module,

     c_Type,
     c_nameSpace,

     ada_Type,

     c_Expressions,
     GMP.discrete,

     ada.Containers.hashed_Maps,
     ada.Containers.hashed_Sets,
     ada.Containers.indefinite_Vectors,
     ada.Containers.Vectors,
     ada.Strings.unbounded.Hash,
     pointer_Hash,

     System;


package ada_Language
--
-- Provides the derived Ada language class.
--
is
   use ada_Parameter,
       ada_Subprogram,

       doh_Support,
       swig_Core.Pointers,

       Interfaces,
       ada.Strings.unbounded;

   type Item is new swigMod.Language.item with private;
   type View is access all Item'class;


   ---------------
   --- Operations
   --

   overriding
   procedure main (Self : in out Item;
                   argC : in     C.int;
                   argV : in     swig.pointers.chars_ptr_Pointer);
   overriding
   function  top  (Self : access Item;
                   N    : in     Node_Pointer) return C.int;


   ----------------------------------------
   --- Handlers for Specific C Declarations
   --

   overriding
   function classForwardDeclaration     (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function nativeDirective             (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function functionWrapper             (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function globalVariableHandler       (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function enumDeclaration             (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function enumValueDeclaration        (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function enumforwardDeclaration      (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function constantWrapper             (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function importDirective             (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function extendDirective             (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function cDeclaration                (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function constantDirective           (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function classHandler                (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function usingDeclaration            (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function memberFunctionHandler       (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function staticMemberFunctionHandler (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function constructorHandler          (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function destructorHandler           (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function memberVariableHandler       (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function staticMembervariableHandler (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function memberConstantHandler       (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function typedefHandler              (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function insertDirective             (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function namespaceDeclaration        (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function moduleDirective             (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;
   overriding
   function includeDirective            (Self : access Item;
                                         n    : in     Node_Pointer) return C.int;

   overriding
   function nestedClassesSupport        (Self : access Item) return swigMod.Language.NestedClassSupport;
   --
   --  Ada has no class within a class, so the core moves each nested class out beside the class which holds
   --  it, as it does for one which is marked '%feature ("flatnested")'. Without this it ignores them.

   ------------
   ---  Utility
   --

   function main_Package      (Self : access Item) return ada_Package.view;     -- The top package of the main module.
   function top_Package_of    (Self : access Item;   the_Module : in unbounded_String) return ada_Package.view;     -- That of the module of the name.
   function binds_C           (Self : access Item) return Boolean;             -- The run binds C, and not C++.

   function to_ada_subProgram (Self : access Item;   the_c_Function   : in c_Function.view)    return ada_subProgram.view;
   function to_ada_Parameters (Self : access Item;   the_c_Parameters : in c_parameter.Vector) return ada_Parameter .vector;
   function to_ada_Variable   (Self : access Item;   the_c_Variable   : in c_Variable.view)    return ada_Variable  .view;
   function to_Descriptor     (Self : access Item;   swig_Type        : in doh_swigType)       return unbounded_String;

   Aborted : exception;



private

   use c_Declarable;


   --  Hook to swig_main (on the c-side).
   --
   function swig_ada return system.Address;
   pragma Export (C, swig_ada);



   the_enumeration_Marker : constant String := "$element'by_number";
   --
   --  What stands, in the value of an array of an enumeration, for the name of the Ada type of its elements and the
   --  attribute which gives a value of that type by its number ('x.Hue'Enum_Val'). The module writes the value while
   --  it gathers the declarations, and the Ada model names the type later, so the source generator puts it in.


   the_position_Marker : constant String := "$type'by_position";
   --
   --  What stands, in a number below zero of a type whose operators a spec does not see, for the name of that type
   --  and the attribute which gives a value of it by its position ('interfaces.Integer_64'Val'): see 'integer_Image'
   --  of the body. The source generator puts in the name by which the declaration of the value names the type, so
   --  that the spec which sees the one sees the other.



   ------------------
   --- namespace_Sets
   --
   package namespace_Sets is new ada.Containers.hashed_Sets (unbounded_String,
                                                             ada.Strings.unbounded.Hash,
                                                             "=");
   use namespace_Sets;


   ----------------
   --- keyword_Maps
   --
   package keyword_Maps is new ada.Containers.hashed_Maps (unbounded_String,
                                                           unbounded_String,
                                                           ada.Strings.unbounded.Hash,
                                                           "=");


   ---------------
   --- member_Maps
   --
   use type Node_Pointer;

   package node_Vectors is new ada.Containers.Vectors (Positive, Node_Pointer);


   --  The member variable of the model which is made of each declaration of one in the parse tree, and the functions
   --  by which a smart pointer reads and sets a member, each with the declaration of that member: its class may be
   --  walked after the smart pointer is, so each function is told of its member once every class has its own
   --  ('process_all_Modules'). The map is asked, and nothing is written in its order.
   --
   function Hashed is new pointer_Hash (Node_Pointer);
   use type c_Variable.view;

   package node_member_Maps is new ada.Containers.hashed_Maps (Key_type        => Node_Pointer,
                                                               Element_type    => c_Variable.view,
                                                               Hash            => Hashed,
                                                               equivalent_Keys => "=");
   type a_reaching_Function is
      record
         the_Function : c_Function.view;
         the_Member   : Node_Pointer;
      end record;

   package reaching_function_Vectors is new ada.Containers.Vectors (Positive, a_reaching_Function);

   use type c_Type.name_Vector;
   package name_vector_Maps is new ada.Containers.hashed_Maps (unbounded_String,
                                                               c_Type.name_Vector,
                                                               ada.Strings.unbounded.Hash,
                                                               "=");

   package member_Maps  is new ada.Containers.hashed_Maps (unbounded_String,
                                                           node_Vectors.Vector,
                                                           ada.Strings.unbounded.Hash,
                                                           "=",
                                                           node_Vectors."=");


   ----------------------------
   --- swig_type_Maps_of_c_type
   --
   subtype swig_Type is unbounded_String;

   use type c_Type.view;
   package swig_type_Maps_of_c_type is new ada.Containers.hashed_Maps (swig_Type,
                                                                       c_Type.view,
                                                                       ada.Strings.unbounded.Hash,
                                                                       "=");
   use swig_type_Maps_of_c_type;


   ------------------
   --- String Vectors
   --
   package String_Vectors is new ada.Containers.indefinite_Vectors (Positive, String);
   subtype String_Vector  is String_Vectors.Vector;


   -------------------------
   --- The wrapper functions
   --
   --  Each function which is written into the wrapper file for a function or a constructor of the library is noted,
   --  with its place in its section, so that one which no spec comes to import can be taken out again (see
   --  'leave_out_the_unused_wrapper_Functions' of 'top'). So is each constant which the wrapper defines.
   --
   type a_wrapper_Section is (of_the_Wrappers,      -- 'f_Wrappers': the wrapper function of a function.
                              of_Ada);              -- 'f_Ada': the construction function of a constructor, and a constant.

   type a_wrapper_Function is
      record
         Symbol  : unbounded_String;      -- Its name ('Ada_Foo_bar', 'ada_new_Foo').
         Section : a_wrapper_Section;
         First   : Natural;               -- Where it begins in the section, counted from nought,
         Last    : Natural;               -- and where what follows it begins.

         is_Replaced : Boolean := False;  -- Another of its symbol was written after it, and stands for it: this one is left out.
      end record;

   package wrapper_function_Vectors is new ada.Containers.Vectors (Positive, a_wrapper_Function);


   ----------------------------
   --- The construction warnings
   --
   --  The warning that a class is given no construction function tells of something lost only where Ada makes an
   --  object of the class. Whether it does is not known while the class is read: a class whose layout is not known is
   --  one which C++ alone makes, with no construction function whatever else is so of it, and which classes are so
   --  the Ada model says once it is whole. Such a warning is therefore noted, with the place and the filter of the
   --  declaration which it is about, and given once that is known, of each class which is not so (see
   --  'warn_of_what_is_not_constructed' of the source generator).
   --
   type a_construction_Warning is
      record
         the_Class : c_Type.view;
         Message   : unbounded_String;
         File      : unbounded_String;
         Line      : Natural;
         Filter    : unbounded_String;
      end record;

   package construction_warning_Vectors is new ada.Containers.Vectors (Positive, a_construction_Warning);


   -----------------
   --- abstract_Shim
   --
   --  An abstract class cannot be constructed, so its constructors are those of a concrete class of the wrapper
   --  which is derived from it (see 'bind_constructors_of_abstract_Class'). This holds the name of that class,
   --  where one is being made, with its constructors and the functions which call them, and the name of the one
   --  which was made last, of the class which is being bound, if one was (from which its director is derived).
   --
   --  A class which is not abstract has such a class too, its stand-in, where C++ calls a virtual function of it by a
   --  table which no type of Ada replaces (the same step). Its construction functions are written as the walk meets
   --  its constructors, each making an object of the class itself, and are kept here ('Constructions'), so that each
   --  may be written again, to make the stand-in, once the class is whole and is known to have one.
   --
   type a_Construction is
      record
         Symbol    : unbounded_String;     -- The name of the construction function.
         Making    : unbounded_String;     -- All of it up to the name of the class which it makes an object of.
         Arguments : unbounded_String;     -- What the constructor is given.
         Place     : Natural := 0;         -- Where it is noted among the functions of the wrapper, or 0 where it is not.
      end record;

   package construction_Vectors is new ada.Containers.Vectors (Positive, a_Construction);

   type abstract_Shim is
      record
         Name          : unbounded_String;
         Constructors  : unbounded_String;
         Profiles      : unbounded_String;     -- The types of the parameters of each constructor, '(int,char *,)'.
         Functions     : unbounded_String;
         Made          : unbounded_String;

         Noting        : unbounded_String;     -- What each constructor of the concrete class does, where the class hands calls on.
         Constructions : construction_Vectors.Vector;
         is_given_what_its_Class_takes : Boolean := False;     -- 'Made' is the stand-in of a class which is not abstract: its
      end record;                                              -- constructor takes whatever one of the class does.


   ---------------------
   --- ada_Language Item
   --
   type a_Modelling is     -- What is kept while a declaration of an imported module is handed on (see 'begin_the_Model_alone').
      record
         is_Begun      : Boolean := False;
         was_Importing : C.int   := 0;
         the_Wrappers  : swig_Core.Pointers.File_Pointer;
         the_Ada       : swig_Core.Pointers.File_Pointer;
         a_Header      : swig_Core.Pointers.File_Pointer;     -- Which takes the place of the header, and is thrown away.
         Silences      : Natural := 0;                         -- How deep the silence of the logger was, where it is suspended.
      end record;


   type Item is new swigMod.Language.item with
      record
         --  Maps
         --
         name_Map_of_c_type             : c_Type  .name_Maps_of_c_type  .Map;
         name_Map_of_ada_type           : ada_Type.name_Maps_of_ada_type.Map;

         swig_type_Map_of_c_type        : swig_type_Maps_of_c_type            .Map;
         c_type_Map_of_ada_type         : swig_Module.c_type_Maps_of_ada_type .Map;

         c_type_Map_of_ada_subprogram   : swig_Module.c_type_Maps_of_ada_subprogram  .Map;
         c_namespace_Map_of_ada_Package : swig_Module.c_namespace_Maps_of_ada_Package.Map;

         known_Values                   : c_Expressions.value_Maps.Map;     -- The values of the constants which are known, by name, for a later expression which names one.
         scope_of_a_Name_alone          : keyword_Maps.Map;                 -- The scope which has a constant of the name, where one alone has ('note_the_Value').

         --  Modules
         --
         name_Map_of_module :         swig_Module.name_Maps_of_module.Map;
         new_Modules        :         swig_Module.module_Vectors.Vector;
         imported_Classes_defined_here : c_Type.Vector;     -- Classes declared in an imported module, and defined in the main module.
         Module_core        : aliased swig_Module.item;
         Module_top         : aliased swig_Module.item;

         --  C Namespaces
         --
         nameSpace_std     : c_nameSpace.view;
         c_namespace_Stack : c_nameSpace.Vector;

         --  The module whose function pointer types are being made, after the walk of the tree ('process_all_Modules'):
         --  a type which is made for one of them is of that module, and not of the one which was walked last.
         --
         resolving_Module     : swig_Module.swig_Module_view;

         --  The swig types by which a type that is declared in a class is known for its name alone ('Mode', 'p.Mode' and
         --  the like, of 'Engine::Mode'), each with that type: a type of the name which is declared outside any class
         --  takes them (see 'yield_the_Name').
         --
         member_Names         : swig_type_Maps_of_c_type.Map;

         --  The typedefs which are declared in a class, each by its whole scope, as the core names it wherever a
         --  declaration names it ('curly::Hair::shade_t', which the model has as 'Hair::shade_t', by its class): a
         --  typedef which names one finds it here (see the typedef handler). What else names one finds the type
         --  which it stands for, as before.
         --
         typedefs_by_Scope    : swig_type_Maps_of_c_type.Map;

         --  The names by which types are entered, by what the core resolves each to, and those which it has not been asked of
         --  yet: see 'Names_which_resolve_to'.
         --
         resolved_Names       : name_vector_Maps.Map;
         Names_asked_of       : namespace_Sets.Set;
         Names_to_ask_of      : c_Type.name_Vector;

         --  The types which have been added to a module: see 'add_new_c_Type'.
         --
         added_Types          : c_Declarable.Set;

         --  The classes which a type of the interface names by its keyword ('struct node *next;'), each with the
         --  keyword, as the type pass of the core notes them on the top node: see 'keyword_of'.
         --
         named_by_Keyword     : doh_Node;

         --  The classes and enumerations whose name another declaration of their scope hides ('struct stat' beside the
         --  function 'stat'), each by its name with its scopes, with its keyword: see 'note_the_hidden_Tags' of 'top'.
         --
         hidden_Tags          : keyword_Maps.Map;

         --  The tags of the enumerations which the structures of C declare: see 'note_the_Tags_which_keep_their_Keyword'.
         --
         nested_enum_Tags     : namespace_Sets.Set;

         --  The classes which a keyword alone has declared so far: none of them by a declaration of its own ('struct
         --  node;') or by a typedef of it, each of which takes its class out of these. See 'prune_unknown_C_Types'.
         --
         declared_by_Keyword  : c_Type.Vector;

         class_typedef_Names  : String_Vectors.Vector;     -- The names of the typedefs which are declared in classes (see 'is_declared_with_its_Class' of 'c_Type').

         --  A template instance whose template has default arguments is known by two swig types: that of its '%template'
         --  ('std::set<(int)>') and that with the defaults given ('std::set<(int,std::less<(int)>)>'), which is how the core
         --  writes it as the type of a parameter. Each pair is held here, the form with the defaults first.
         --
         template_full_Forms  : String_Vectors.Vector;
         template_plain_Forms : String_Vectors.Vector;

         wrapper_Symbols      : namespace_Sets.Set;         -- The names of the functions which the module itself adds to the wrapper file.
         overload_Names       : namespace_Sets.Set;         -- The names of the overloaded functions which have a function of the wrapper, each with its module.
         member_Functions     : member_Maps.Map;            -- The functions of each class which has been asked for them, by their name in C++ ('is_called_as_Another').
         given_a_Passing      : namespace_Sets.Set;         -- The types which the module has given the typemap that moves an object which is passed by value, or asks.
         results_Freed        : keyword_Maps.Map;           -- The functions, each by its class, name and type of result, for which a procedure that frees a result is bound,
                                                            -- with the function of the wrapper which that procedure imports.
         copies_Freed         : keyword_Maps.Map;           -- The types of which the compiler is asked and which a function returns, each by its module and its name, with
                                                            -- the function of the wrapper which frees a copy of one ('bind_what_frees_its_Copy').
         asked_with_no_Wrapper : c_Type.Vector;             -- The types which the binding has by value as an address with nothing to ask what each is ('asked_Name' of 'c_Type').

         construction_Warnings : construction_warning_Vectors.Vector;     -- Those which wait until the Ada model says which classes C++ alone makes, in the order of their classes.

         a_Namespaces      : namespace_sets.Set;                 -- TODO: Make a hashed set, as length ordering is no longer important.

         --  'Standard' Ada Packages
         --
         Package_standard             : ada_Package.view;
         Package_system               : ada_Package.view;
         Package_interfaces           : ada_Package.view;
         Package_interfaces_c         : ada_Package.view;
         Package_interfaces_c_strings : ada_Package.view;
         Package_swig                 : ada_Package.view;
         Package_swig_pointers        : ada_Package.view;
         Package_swig_std_strings     : ada_Package.view;

         --  'current' Declarations
         --
         current_c_Node      : doh_Node;
         seeking_Node        : doh_Node;     -- The member from whose scope the names of its length are sought, where it is not the current node.
         c_class_Stack       : c_Type.Vector;                    -- The last element is 'current_c_Class'.
         prior_c_Declaration : c_Declarable.view;

         --  Enums
         --
         current_c_Enum          : c_Type.view;
         current_c_enum_is_Typed : Boolean                        := False;                  -- It names an underlying type which is known, or is scoped (and so of an 'int').
         current_c_enum_Type     : c_Expressions.an_integer_Type := c_Expressions.an_int;   -- That type, which each of its literals has.
         last_c_enum_rep_value   : GMP.discrete.Integer          := GMP.discrete.to_Integer (-1);     -- Of any size: one of 64 bits with no sign is beyond a 'long_long_Integer'.
         last_c_enum_Type        : c_Expressions.an_integer_Type := c_Expressions.an_int;   -- The type which the last literal has within the braces, where the enumeration names none.
         last_c_enum_is_Known    : Boolean                        := True;                   -- The value of the last literal was worked out.
         wide_Enumerations       : node_Vectors.Vector;                                      -- Those of C of eight bytes which have yet to be given the typemaps of their width.
         anonymous_c_enum_Count : Natural           :=  0;
         anonymous_enum_Count   : Natural           :=  0;

         --  Flags
         --
         in_cpp_Mode                   : Boolean := False;
         native_function_Flag          : Boolean := False;
         static_flag                   : Boolean := False;       -- Flag for wrapping a static functions or member variables.
         wrapping_member_flag          : Boolean := False;       -- Flag for wrapping a member variable/enum/const.
         Shim                          : abstract_Shim;          -- The concrete class of the abstract class which is being bound, if any.

         accessor_member_Name          : unbounded_String;       -- The member variable whose 'get' and 'set' functions are being wrapped, if any.
         accessor_Element              : unbounded_String;       -- The type of a pointer to its first element, where that member is a 'std::array', or to the member, where it is of an array type of its own.
         accessor_Member               : c_Variable.view;        -- That member in the model, where it is one of the class itself whose component reserves its storage alone.
         Members_made                  : node_member_Maps.Map;   -- The member of the model which is made of each declaration of a member variable.
         reaching_Functions            : reaching_function_Vectors.Vector;     -- The functions by which a smart pointer reads and sets a member, each with the declaration of the member.
         variable_wrapper_flag         : Boolean := False;       -- Flag for wrapping a nonstatic member variable. TODO: possibly oboslete.
         doing_constructorDeclaration  : Boolean := False;
         only_the_Model                : Boolean := False;       -- The members of a class of an imported module are being handed on: what is written of them is thrown away.
         Modelling                     : a_Modelling;            -- What is kept meanwhile.
         adding_Module                 : swig_Module.swig_Module_view;     -- The module which adds, by '%extend', the members being handed on to a class of a module which it imports.
         adds_to_an_imported_Class     : Boolean := False;       -- Whether there is one.
         asked_Extension               : Node_Pointer;           -- The '%extend' which 'module_which_adds' was last asked of,
         its_Adder                     : swig_Module.swig_Module_view;     -- and what it answered.

         --  C Runtime
         --
         f_Begin    : swig_Core.Pointers.File_Pointer;     -- The wrapper file itself, which the other sections are added to at the end.
         f_Runtime  : swig_Core.Pointers.File_Pointer;
         f_Header   : swig_Core.Pointers.File_Pointer;
         f_Wrappers : swig_Core.Pointers.File_Pointer;
         f_Init     : swig_Core.Pointers.File_Pointer;
         f_Ada      : swig_Core.Pointers.File_Pointer;           -- Contains Ada specific C++ declarations and code.

         wrapper_Functions : wrapper_function_Vectors.Vector;       -- Those of 'f_Wrappers' and of 'f_Ada', in the order in which they are written.

         virtuals_placed_upto : Node_Pointer;                       -- The member of the current class up to which its hidden virtual functions have been given a place.
         destructor_is_Bound  : Boolean := False;                   -- The destructor of the current class has been handled, or given its places.
         following_a_using_Declaration : Boolean := False;          -- The functions of a 'using' declaration of the current class are being handed on.
         uses_std_Strings  : Boolean := False;                      -- A spec of the module needs 'swig.std_Strings', whose functions the wrapper must then hold.
         all_layout_Checks : Boolean := True;                       -- Check the layout of every class in the wrapper file (unless '-no-check-layout').
         checks_the_Handles : Boolean := True;                      -- Check in the wrapper file that a type which no wrapper function asks of is a handle (unless '-no-check-handles').
         passes_cpp_Exceptions : Boolean := False;                  -- A C++ exception leaves the wrapper, for Ada to handle ('-cpp-exceptions').
         gives_String_Forms    : Boolean := False;                  -- A subprogram which takes or returns a string of C has a form which takes and returns a 'String', and a constant which is one has it as a string of Ada ('-thicken').
         keeps_Comments        : Boolean := False;                  -- A declaration of a spec has the comment which the header or the interface file has for it: one of Doxygen ('-doxygen'), or a plain one too ('-comments').
         is_of_Cpp_20      : Boolean := False;                      -- The interface is of C++20 or later ('-std=c++20'), as its wrapper is then compiled.
         is_before_Cpp_17  : Boolean := False;                      -- The interface is said to be of a standard before C++17 ('-std=c++11'), likewise.

         Package_namespace : ada_Package.view;                      -- The package which holds the packages of each module ('-namespace'), if any.

         current_linkage_Symbol : unbounded_String;
         current_lStr           : unbounded_String;

         --  Of the function of the wrapper which was written last, where it returns a class by value as C returns a
         --  structure (see 'value_Parameters' of 'c_Function').
         --
         value_Symbol     : unbounded_String;
         value_Parameters : unbounded_String;
         value_Arguments  : unbounded_String;
         value_Result     : unbounded_String;

         incomplete_access_to_Type_i_c_pointer_List : ada_Type.Vector;
      end record;


   function  current_c_Namespace   (Self : access Item) return c_nameSpace.view;
   function  current_c_Class       (Self : access Item) return c_Type.view;       -- The class record curently being processed.

   function  new_c_Function        (Self : access Item;   the_Node       : in doh_Node;
                                                          function_Name  : in unbounded_String;
                                                          nameSpace      : in c_nameSpace.view;
                                                          is_Destructor  : in Boolean;
                                                          is_Constructor : in Boolean := False;
                                                          is_Overriding  : in Boolean := False) return c_Function.view;

   function  to_c_Parameters       (Self : access Item;   swig_Parameters     : in doh_ParmList;
                                                          through_the_Wrapper : in Boolean     := False) return c_Parameter.Vector;

   procedure add_array_Bounds_to   (Self : access Item;   the_Variable    : in c_Variable.view;
                                                          from_swig_Type  : in doh_swigType);


   procedure register              (Self : access Item;   the_c_Type              : in     c_Type.view;
                                                          to_swig_Type            : in     doh_swigType;
                                                          is_core_C_type          : in     Boolean := False;
                                                          create_array_Type       : in     Boolean := True;
                                                          add_level_3_Indirection : in     Boolean := False);

   procedure prune_unknown_C_Types (Self : in out Item);
   procedure process_all_Modules   (Self : in out Item);


   ------------
   --- Utility
   --

   function  fetch_ada_Type    (Self : access Item;   Named     : in unbounded_String) return ada_Type.view;
   function  fetch_c_Type      (Self : access Item;   Named     : in unbounded_String) return   c_Type.view;
   function  demand_c_Type_for (Self : access Item;   swig_Type          : in doh_swigType;
                                                      written_in_a_Class : in Boolean := False) return c_Type.view;
   procedure add_new_c_Type    (Self : access Item;   new_Type  : in c_Type.view);

   function  known_in_another_template_Form
                               (Self : access Item;   Named     : in unbounded_String) return   c_Type.view;

   function  current_Module    (Self : access Item)                                    return swig_Module.swig_Module_view;
   function  demand_Module     (Self : access Item;   Named     : in unbounded_String) return swig_Module.swig_Module_view;

   function  my_stripped       (Self : access Item;   swig_Type : in doh_swigType)     return unbounded_String;

   procedure associate         (Self : access Item;   the_Ada   : in ada_Type.view;
                                                      with_C    : in   c_Type.view);

   procedure add_Namespace     (Self : access Item;   Named     : in unbounded_String);
   --
   --  The same namespace may safely be added twice (is add is ignored after the 1st)


   function  current_class_namespace_Prefix (Self : access Item) return unbounded_String;
   --
   --  Returns the c++ prefix of the current_Class, or an empty string if there is no current_Class.

   function  get_overloaded_Name (for_Node       : in doh_Node) return String;

   function  makeParameterName   (parameter_List : in doh_parmList;
                                  the_Parameter  : in doh_Parm;
                                  arg_Num        : in Integer) return String;

   function "+" (From : in String) return unbounded_String
                 renames to_unbounded_String;
end ada_Language;
