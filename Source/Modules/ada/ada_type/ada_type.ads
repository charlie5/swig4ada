with
     ada.Containers.Vectors,
     ada.Strings.unbounded.Hash,
     ada.Containers.hashed_Maps;

limited
with
     ada_Package;


package ada_Type
--
-- Models an Ada type.
--
is
   use ada.Strings.unbounded;


   type Item  is abstract tagged private;

   type View  is access all Item'Class;
   type Views is array (Positive range <>) of View;

   type Package_view is access all ada_Package.item'Class;


   --  Containers
   --

   package Vectors is new ada.Containers.Vectors (Positive, View);

   subtype Vector  is Vectors.Vector;
   subtype Cursor  is Vectors.Cursor;

   package name_Maps_of_ada_type is new ada.containers.hashed_Maps (unbounded_String,
                                                                    ada_Type.view,
                                                                    ada.Strings.unbounded.Hash,
                                                                    "=");
   --  General Types
   --

   type an_import_Convention is (Unknown, import_as_C, import_as_CPP);


   --  Attributes
   --

   function  required_Types         (Self : access Item) return ada_Type.views     is abstract;
   function  context_required_Types (Self : access Item) return ada_Type.views     is abstract;

   function  depends_on             (Self : access Item;   a_Type : in ada_Type.view;
                                                           Depth  : in Natural)        return Boolean   is abstract;

   function  depends_directly_on    (Self : access Item;   a_Type : in ada_Type.view;
                                                           Depth  : in Natural)        return Boolean   is abstract;

   procedure Name_is                (Self : access Item;   Now : in unbounded_String);
   function  Name                   (Self : access Item)     return unbounded_String;
   function  qualified_Name         (Self : access Item)     return unbounded_String;

   procedure declaration_Package_is (Self : access Item;   Now : access ada_Package.item'Class);
   function  declaration_Package    (Self : access Item)  return Package_view;

   procedure array_Type_is          (Self : access Item'Class;   Now : in ada_Type.view);
   function  array_Type             (Self : access Item'Class)     return ada_Type.view;
   --
   --  The array type of this type which the module declares beside it, where the transformer has noted it: its name
   --  is that of the type with '_array', but where that name is taken (below, and 'array_Name_of' of the transformer).

   procedure Comment_is             (Self : access Item'Class;   Now : in unbounded_String);
   function  Comment                (Self : access Item'Class)     return unbounded_String;
   --
   --  The comment which the header or the interface file has for the declaration of the type, as the lines of a
   --  comment of Ada, where the tool is asked to keep it ('-doxygen'): see 'c_Declarable'.

   function  is_ultimately_Unsigned (Self : access Item'Class) return Boolean;
   function  resolved_Type          (Self : access Item)       return ada_Type.view   is abstract;

   function  profile_Type           (Self : access Item)       return ada_Type.view;
   --
   --  The type by which this one takes part in a profile: Ada cannot tell two subprograms of one name apart where
   --  each parameter and the result of one is of the profile type of that of the other. It is what the type resolves
   --  to, but for a subtype of the model which Ada has as a type of its own, and for what is a subtype of such a one
   --  ('is_a_derived_Type' of 'ada_Type.a_subType'): 'interfaces.c.double' and 'interfaces.c.long_double' both
   --  resolve to 'long_Float' here, and are two types to Ada.

   function  Image                  (Self : access Item)  return String;
   function  Image                  (Self : in     Views) return String;


   --  Operations
   --

   procedure verify (Self : access Item) is null;


private

   package unbounded_string_Vectors is new ada.Containers.Vectors (Positive, unbounded_String);
   use unbounded_string_Vectors;

   type Item is abstract tagged
      record
         declaration_Package : access ada_Package.item'Class;
         Name                :        unbounded_String;
         array_Type          :        ada_Type.view;
         Comment             :        unbounded_String;
      end record;

end ada_Type;
