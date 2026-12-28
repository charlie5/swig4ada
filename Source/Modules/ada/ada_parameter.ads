with
     ada_Type,
     ada.Strings.unbounded,
     ada.containers.Vectors;


package ada_Parameter
--
-- Models an Ada parameter.
--
is
   use ada.Strings.unbounded;


   type Mode_kind is (in_mode, in_out_mode, access_mode, out_mode);


   type Item is tagged
      record
         Name             : unbounded_String;
         my_Type          : ada_Type.view;

         is_Pointer       : Boolean         := False;

         is_a_constant_Reference : Boolean := False;     -- It is a reference to a constant (see 'c_Parameter').
         may_change_its_Object   : Boolean := False;     -- It is a pointer or a reference to an object which is no constant, and which the function may change (see 'c_Parameter').
         is_of_a_standard_Array  : Boolean := False;     -- It is a 'std::array', given by a pointer to the first of its elements (see 'c_Parameter').

         --  Its default argument (see 'c_Parameter', and 'has_Default').
         --
         Default            : unbounded_String;     -- A value as Ada writes it, or the number of a literal; or "".
         default_is_Null    : Boolean := False;     -- It is the null pointer, which is written as the type of the parameter has it.
         default_is_Literal : Boolean := False;     -- It is a literal of an enumeration, of which 'Default' is the number.
         default_is_Truth   : Boolean := False;     -- It is a truth value, of which 'Default' is "1" or "0".
      end record;

   type View is access all Item'Class;


   --  Containers
   --
   package Vectors is new ada.containers.Vectors (Positive, View);

   subtype Vector is Vectors.Vector;
   subtype Cursor is Vectors.Cursor;


   --  Forge
   --

   function construct         (the_Name : in unbounded_String;
                               the_Type : in ada_Type.view) return item'Class;


   function new_ada_Parameter (the_Name : in unbounded_String;
                               the_Type : in ada_Type.view) return View;


   --  Attributes
   --

   function has_Default            (Self : in Item'Class) return Boolean;

   function required_Types         (Self : in ada_Parameter.Vector) return ada_Type.views;
   function context_required_Types (Self : in ada_Parameter.Vector) return ada_Type.views;

   function depends_on             (Self : in ada_Parameter.Vector;   the_Type  : in     ada_Type.view;
                                                                      Depth     : in     Natural)                return Boolean;
   function depends_directly_on    (Self : in ada_Parameter.Vector;   the_Type  : in     ada_Type.view;
                                                                      Depth     : in     Natural)                return Boolean;
end ada_Parameter;
