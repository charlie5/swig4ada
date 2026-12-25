with
     Logger,

     pointer_Hash,

     ada.Strings.unbounded,
     ada.Containers.hashed_Sets,
     ada.Containers.Vectors;

limited
with
     c_Type;


package c_Declarable
--
-- Models a C declaration.
--
is

   type Item  is abstract tagged private;
   type View  is access all Item'class;
   type Views is array (Positive range <>) of View;


   --------------
   --  Containers
   --

   package Vectors is new ada.containers.Vectors (Positive, View);

   subtype Vector is Vectors.Vector;
   subtype Cursor is Vectors.Cursor;

   function to_Views (Self : in Vector) return Views;


   function to_Hash is new pointer_Hash (View);
   package  Sets    is new ada.containers.hashed_Sets (View, to_Hash, "=");
   --
   --  A set is asked what it holds, and is never walked: its order is that of addresses, which differ from run to run.

   subtype Set is Sets.Set;


   --------------
   --  Attributes
   --

   function Name (Self : access Item) return ada.Strings.Unbounded.unbounded_String is abstract;


   type c_Type_views is array (Positive range <>) of access c_Type.Item'Class;

   function  required_Types (Self : access Item) return c_Type_views is abstract;
   --
   --  The types on which this type depends.


   function          depended_on_Declarations (Self : access Item) return c_Declarable.views is abstract;
   function directly_depended_on_Declarations (Self : access Item) return c_Declarable.views is abstract;

   function depends_on          (Self : access Item;   a_Declarable : in c_Declarable.view) return Boolean is abstract;
   function depends_directly_on (Self : access Item;   a_Declarable : in c_Declarable.view) return Boolean is abstract;


   --------------
   --  Operations
   --

   procedure warn (Self : access Item'Class;   Kind    : in Logger.warning_Kind;
                                               Message : in String);
   procedure warn (Self : access Item'Class;   Kind    : in Logger.warning_Kind;
                                               Message : in ada.Strings.unbounded.unbounded_String);
   --
   --  Gives a warning about the declaration, at the file and the line which were being read when it was made.

   function its_File (Self : access Item'Class) return String;
   function its_Line (Self : access Item'Class) return Natural;
   --
   --  The file and the line which were being read when the declaration was made.

   procedure Comment_is (Self : access Item'Class;   Now : in ada.Strings.unbounded.unbounded_String);
   function  Comment    (Self : access Item'Class)     return ada.Strings.unbounded.unbounded_String;
   --
   --  The comment which the header or the interface file has for the declaration, as the lines of a comment of Ada
   --  ('Lines_of' of 'c_Comments'), where the tool is asked to keep it ('-doxygen'); "" otherwise, and where it has none.



private

   type Item is abstract tagged
      record
         File : ada.Strings.unbounded.unbounded_String := ada.Strings.unbounded.to_unbounded_String (Logger.current_File);
         Line : Natural                                := Logger.current_Line;

         warning_Filter : ada.Strings.unbounded.unbounded_String := ada.Strings.unbounded.to_unbounded_String (Logger.current_Filter);

         Comment : ada.Strings.unbounded.unbounded_String;
      end record;

end c_Declarable;
