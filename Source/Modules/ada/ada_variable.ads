with
     ada_Type,
     ada.containers.Vectors,
     ada.Strings.unbounded;


package ada_Variable
--
-- Models an Ada variable.
--
is
   use ada.Strings.unbounded;

   package array_Bounds_Vectors is new ada.containers.Vectors (index_type   => Positive,
                                                               element_type => Integer);

   undefined_Bitfield : constant := -1;

   --  What the text of the value of a constant is, which says how it is written (see 'c_Variable').
   --
   type a_value_Kind is (as_Written,       -- What Ada writes as it stands: a name, a character by its position, a string.
                         a_Number,         -- A number which has been worked out, as Ada writes it.
                         a_Character,      -- The character itself, which is written between quotes.
                         a_Truth,          -- 'true' or 'false', as C writes them: 'interfaces.C.True' and '.False', of 'swig.bool'.
                         a_Size,           -- The size of a C type, which is given by the size of the Ada type, 'sized_Type'.
                         an_Aggregate);    -- The elements of an array, in which one of an enumeration is marked.

   --  What string of Ada the value of a constant is, where that value is a string literal (see 'c_Variable').
   --
   type a_text_Kind is (no_Text,            -- Its value is no string literal.
                        plain_Text,         -- A 'String'.
                        wide_Text,          -- A 'Wide_String'.
                        wide_wide_Text,     -- A 'Wide_Wide_String'.
                        unstated_Text);     -- One with a character which its string of Ada cannot hold.

   type Item is tagged
      record
         Name      : unbounded_String;
         my_Type   : ada_Type.view;
         Value     : unbounded_String;
         value_Kind : a_value_Kind := as_Written;
         sized_Type : ada_Type.view;         -- The type whose size the value is, where it is one and the type is known.
         is_empty_String : Boolean := False; -- A constant whose value is a string of no characters, which 'Value' cannot tell from no value.
         is_null_Pointer : Boolean := False; -- A constant pointer which is null, which is written as its type has it (see 'null_of').
         from_Wrapper    : Boolean := False; -- A constant which the wrapper defines, which is imported (see 'c_Variable').
         text_Kind       : a_text_Kind := no_Text;     -- What string of Ada a constant is, whose value is a string literal,
         Text            : unbounded_String;           -- and that string as Ada writes it, an expression of its type.
         link_Symbol : unbounded_String;     -- The C++ symbol of a variable which is declared in a namespace.
         is_of_no_known_Size : Boolean := False;     -- It is of an enumeration whose size is not known (see 'c_Type.size_is_not_Known').
         is_Labelled : Boolean := False;     -- Its symbol is the name which '__asm__' gives the linker (see 'c_Variable').
         cpp_Name    : unbounded_String;     -- Its name as C++ has it, with its namespaces, by which two of one name are told apart.
         is_raw_Storage : Boolean := False;  -- A record component which only reserves the storage of its type.
         stated_Alignment : Natural := 0;    -- In bytes, what an attribute states of a member (see 'c_Variable'), or nought.
         storage_of     : unbounded_String;  -- The name which the member had, where its component is named as storage ('<name>_storage').
         is_anonymous_Part : Boolean := False;     -- A component which C++ has not: an anonymous union or structure, whose members are those of the class.

         bit_Field        : Integer                    := undefined_Bitfield;
         is_read_Only      : Boolean                   := False;     -- A bit-field or a pointer which is not set (see 'c_Variable').
         may_be_Set        : Boolean                   := False;     -- What it holds may be set (see 'c_Variable'), which the setting of a string asks ('-thicken').
         is_Private        : Boolean                   := False;     -- A member which C++ declares private (see 'c_Variable'), which '-thicken' gives no string.
         value_Type        : unbounded_String;                        -- Its type as C writes it.
         is_anonymous_Bits : Boolean                   := False;     -- A bit-field with no name, which only takes part in the layout of its record.
         is_base_Class     : Boolean                   := False;     -- A record component which is a base class of the class.
         is_virtual_Base   : Boolean                   := False;     -- One which is inherited virtually, and is laid out after the members.
         member_Name       : unbounded_String;                        -- The name of the member in the wrapper file, for a check of its place.
         referent_Name     : unbounded_String;                        -- That of a member which is a reference, by which the wrapper reaches what it refers to.
         is_named_as_a_Macro : Boolean                 := False;     -- Whose name is that of a macro where the input ends, and so in the wrapper file.
         array_Bounds     : array_bounds_vectors.Vector;
         is_Pointer       : Boolean                    := False;
         is_class_Pointer : Boolean                    := False;
         Comment          : unbounded_String;                         -- The comment which the header has for it, where the tool is asked to keep it ('-doxygen'): see 'c_Declarable'.
      end record;

   type View is access all item'Class;


   --  Containers
   --

   package Vectors is new ada.containers.Vectors (Positive, View);

   subtype Vector is Vectors.Vector;
   subtype Cursor is Vectors.Cursor;


   --  Forge
   --

   function new_ada_Variable (the_Name : in unbounded_String;
                              the_Type : in ada_Type.view;
                              Value    : in unbounded_String := null_unbounded_String) return View;

   --  Attributes
   --

   function is_Constant (Self : in Item'Class) return Boolean;

   function is_of_the_Implementation (Self : in Item'Class) return Boolean;
   --
   --  Whether a member is one of the implementation of C, which its name says: one which begins with two underscores
   --  is reserved for it ('__int_p_cs_precedes' of 'struct lconv'), and may be named otherwise where a wrapper is compiled.


   --  Operations
   --

   procedure verify (Self : access Item);

end ada_Variable;
