with
     c_Declarable,
     c_Type,
     ada.Strings.unbounded,
     ada.Containers.Vectors;


package c_Parameter
is
   use c_Declarable,
       ada.Strings.unbounded;


   type Mode_kind is (in_mode, in_out_mode, access_mode, out_mode);

   type Item is tagged
      record
         Name             : unbounded_String;
         my_Type          : c_Type.view;

         is_Pointer       : Boolean         := False;

         --  It is a reference to a constant ('const std::string &'), through its typedefs: the function reads what it is
         --  given, so a caller may give it an object of its own which lasts for the call (see 'String_form_Body' of the
         --  source generator).
         --
         is_a_constant_Reference : Boolean := False;

         --  It is a pointer or a reference to an object which is no constant ('std::string &', 'std::string *'),
         --  through its typedefs: the function may change the object of its caller. A parameter which is declared as
         --  an array is none, nor is an rvalue reference, whose object the function takes for its own, nor a pointer to
         --  a function. A form which '-thicken' adds gives such a string of C++ a copy of a string of Ada, and copies
         --  what the function leaves of it back (see 'String_form_Body' of the source generator).
         --
         may_change_its_Object : Boolean := False;

         --  It is a 'std::array', which the function takes by value, by a pointer or by a reference, or the place of
         --  one which the function returns ('Result'): it is given by a pointer to the first of its elements, which
         --  says nothing of their number, so one of characters is no string of C to a form which '-thicken' adds.
         --
         is_of_a_standard_Array : Boolean := False;

         --  Its default argument, where the function has one form alone, of all its arguments ('compactdefargs'), and it
         --  is worked out (see 'has_Default'). What kind of default it is, the parameter says: how it is written is for
         --  the Ada type of the parameter to say, and is not read out of its text.
         --
         Default            : unbounded_String;     -- A value as Ada writes it ('1'), or the number of a literal ('5'); or "".
         default_is_Null    : Boolean := False;     -- It is the null pointer ('0', 'NULL', 'nullptr').
         default_is_Literal : Boolean := False;     -- It is a literal of an enumeration, of which 'Default' is the number.
         default_is_Truth   : Boolean := False;     -- It is 'true' or 'false' of a 'bool', of which 'Default' is "1" or "0".
      end record;

   type View is access all Item'Class;


   -- Containers
   --

   package Vectors is new ada.containers.Vectors (Positive, View);

   subtype Vector is Vectors.Vector;
   subtype Cursor is Vectors.Cursor;


   --  Forge
   --

   function construct       (the_Name : in unbounded_String;
                             the_Type : in c_Type.view) return Item'Class;

   function new_c_Parameter (the_Name : in unbounded_String;
                             the_Type : in c_Type.view) return View;


   --  Attributes
   --

   function required_Types           (Self : in c_Parameter.Vector) return c_Declarable.c_Type_views;
   function depended_on_Declarations (Self : in c_Parameter.Vector) return c_Declarable.views;

   function depends_on               (Self : in c_Parameter.Vector;   the_Declarable : in c_Declarable.view) return Boolean;
   function depends_directly_on      (Self : in c_Parameter.Vector;   the_Declarable : in c_Declarable.view) return Boolean;

   function directly_depended_on_Declarations
                                     (Self : in c_Parameter.Vector) return c_Declarable.views;
end c_Parameter;
