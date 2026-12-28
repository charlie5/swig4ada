with
     gmp.Discrete;


package ada_Type.elementary.scalar.discrete.enumeration
--
--  Models an enumeration type.
--
is

   type Item  is new ada_Type.elementary.scalar.discrete.item with private;

   type View  is access all Item;
   type Views is array (Positive range <>) of View;


   --  Containers
   --

   package Vectors is new ada.containers.Vectors (Positive, View);

   subtype Vector is Vectors.Vector;
   subtype Cursor is Vectors.Cursor;


   --  Forge
   --

   function new_Item (declaration_Package : access ada_Package.item'class := null;
                      Name                : in     unbounded_String       := null_unbounded_String) return View;



   --  Attributes
   --

   type enum_Literal is
      record
         Name     : unbounded_String;
         Value    : gmp.discrete.Integer;
         is_Known : Boolean := True;      -- Its value is worked out. Where it is not, this constant of the wrapper holds
         Symbol   : unbounded_String;     -- it (none, where a wrapper cannot name the literal).
         Comment  : unbounded_String;     -- The comment which the header has for it, as that of a type is kept (see 'ada_Type').
      end record;

   package enum_literal_Vectors is new ada.containers.Vectors (Positive, enum_Literal);


   procedure add_Literal                  (Self : access Item;   Name         : in unbounded_String;
                                                                 Value        : in gmp.discrete.Integer;
                                                                 is_Known     : in Boolean          := True;
                                                                 Symbol       : in unbounded_String := null_unbounded_String;
                                                                 Comment      : in unbounded_String := null_unbounded_String);
   function  is_Open                      (Self : access Item) return Boolean;
   --
   --  Whether a literal of the enumeration has a value which is not known. It is then written as an integer type, of
   --  which each literal is a constant, as the values of an enumeration type of Ada must be stated.

   procedure is_Unsigned                  (Self : access Item);
   function  is_Unsigned                  (Self : access Item) return Boolean;
   --
   --  Whether the underlying type which the C++ enumeration names has no sign.

   procedure is_a_Character               (Self : access Item);
   function  is_a_Character               (Self : access Item) return Boolean;
   --
   --  Whether it is a character type of Ada ('Character' and the wider two), which has no literal in the model: a
   --  value of it is known by its position.

   procedure is_a_Truth                   (Self : access Item);
   function  is_a_Truth                   (Self : access Item) return Boolean;
   --
   --  Whether it is the Boolean of the convention of C ('interfaces.C.C_bool', which 'swig.bool' is a subtype of). It
   --  has no literal in the model either: a value of it is written as one of the two of that type, by its full name.

   function  contains_Literal             (Self : access Item;   Named        : in String)           return Boolean;

   procedure add_transformed_Literal      (Self : access Item;   literal_Name : in unbounded_String);
   function  contains_transformed_Literal (Self : access Item;   Named        : in unbounded_String) return Boolean;

   function  Literals                     (Self : access Item) return enum_literal_vectors.Vector;

   procedure object_Size_is               (Self : access Item;   Bits : in Natural);
   function  object_Size                  (Self : access Item) return Natural;
   --
   --  The size of an enumeration whose C++ type names its underlying type, or 0.

   overriding
   function context_required_Types        (Self : access Item) return ada_Type.views;


   --  Operations
   --

   overriding
   procedure verify (Self : access Item);



private

   type Item is new ada_Type.elementary.scalar.discrete.item with
      record
         Literals                   : enum_literal_vectors.Vector;
         transformed_literals_Names : unbounded_string_vectors.Vector;
         object_Size                : Natural := 0;
         is_Unsigned                : Boolean := False;
         is_a_Character             : Boolean := False;
         is_a_Truth                 : Boolean := False;
      end record;

end ada_Type.elementary.scalar.discrete.enumeration;

