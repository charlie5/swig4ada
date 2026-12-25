with
     c_Declarable,
     c_Type,
     ada.Containers.Vectors,
     ada.Strings.unbounded;


package c_Variable
--
-- Models a C variable.
--
is
   use ada.Strings.unbounded;


   package array_Bounds_Vectors is new ada.Containers.Vectors (index_Type   => Positive,
                                                               element_Type => Integer);

   undefined_Bitfield : constant := -1;

   --  What the text of the value of a constant is, which says how Ada writes it: the source generator asks this, and
   --  does not read the text. (Until 2026-11-29 it did: a character by its position was known by 'char'Val (' within
   --  the text, the size of a type by 'sizeof(' at its start, and a number by its being all digits.)
   --
   type a_value_Kind is (as_Written,       -- What Ada writes as it stands: a name, a character by its position, a string.
                         a_Number,         -- A number which has been worked out, as Ada writes it.
                         a_Character,      -- The character itself, which Ada writes between quotes.
                         a_Truth,          -- 'true' or 'false', as C writes them.
                         a_Size,           -- The size of a C type ('sizeof(int)'), which 'sized_Type' is.
                         an_Aggregate);    -- The elements of an array, in which one of an enumeration is marked.

   --  What string of Ada the value of a constant is, where that value is a string literal: the constant is then a
   --  pointer to the characters of the literal, or an array of them ('#define NAME "abc"', 'const wchar_t* const name
   --  = L"abc";', 'const char name [] = "abc";'). The source generator gives such a constant that string beside it,
   --  where it is asked to ('-thicken'), and never reads the value of the constant to find one.
   --
   type a_text_Kind is (no_Text,            -- Its value is no string literal.
                        plain_Text,         -- Of 'char': a 'String', of which each character is a byte of the literal.
                        wide_Text,          -- Of 'wchar_t' or of 'char16_t': a 'Wide_String'.
                        wide_wide_Text,     -- Of 'char32_t': a 'Wide_Wide_String'.
                        unstated_Text);     -- One with a character which its string of Ada cannot hold.

   --  What a member whose type is not known is, where its size is known all the same, so that it keeps its storage
   --  in the record of its class.
   --
   type a_kept_Storage is (Not_kept,
                           a_Container,     -- A container of the standard library, whose size does not depend on what it holds.
                           a_Function,      -- A 'std::function', whose size does not depend on what it calls.
                           a_Value,         -- A small value of the standard library which is copied as it is ('std::error_code').
                           an_Atomic,       -- An atomic number, which takes what the number does ('std::atomic<int>', 'std::atomic_bool').
                           a_Pointer);      -- A pointer or a reference, to whatever it may be.

   type Item is new c_Declarable.Item with
      record
         Name             : unbounded_String;
         my_Type          : c_Type.view;
         Value            : unbounded_String;
         value_Kind       : a_value_Kind := as_Written;
         sized_Type       : c_Type.view;          -- The type whose size the value is, where it is one.
         is_empty_String  : Boolean := False;     -- A constant whose value is a string of no characters, which 'Value' cannot tell from no value.
         is_null_Pointer  : Boolean := False;     -- A constant pointer which is null, which is written as its Ada type has it.
         from_Wrapper     : Boolean := False;     -- A constant with no value which Ada can state, which the wrapper defines and Ada imports.
         text_Kind        : a_text_Kind := no_Text;     -- What string of Ada a constant is, whose value is a string literal,
         Text             : unbounded_String;           -- and that string as Ada writes it, an expression of its type (see 'note_the_Text').
         link_Symbol      : unbounded_String;     -- The C++ symbol of a variable which is declared in a namespace.
         is_Atomic        : Boolean := False;     -- A member which is declared with '_Atomic': GCC aligns a structure which is so otherwise than the structure.
         length_is_not_Known : Boolean := False;  -- An array of which a dimension is not worked out ('char pad [64 - sizeof (struct head)];'): its bounds are those of no elements.
         stated_Alignment : Natural := 0;         -- In bytes, what an attribute states of a member ('int x __attribute__ ((aligned (16)));', 'alignas (16) int x;'), or nought.
         is_Labelled      : Boolean := False;     -- Its symbol is the name which '__asm__' gives the linker, taken as it is written.
         cpp_Name         : unbounded_String;     -- The name of a variable as C++ has it, with its namespaces ('second::scale').
         owner_Class      : c_Type.view;          -- The class of a static member variable.

         bit_Field        : Integer := undefined_Bitfield;
         is_read_Only      : Boolean := False;    -- A bit-field or a pointer which is constant, or which the interface marks so ('%immutable').
         may_be_Set        : Boolean := False;    -- What it holds may be set: nothing of its type is constant, and the interface does not mark it '%immutable' (see 'may_be_Set' of 'ada_Language').
         is_Private        : Boolean := False;    -- A member which C++ declares private, or which is of a class with no name that is: no part of what its class offers, so '-thicken' gives it no string.
         value_Type        : unbounded_String;    -- The type of either as C writes it, by which the wrapper reads and sets it.
         is_anonymous_Bits : Boolean := False;    -- A bit-field with no name, which only takes part in the layout of its class.
         member_Name       : unbounded_String;    -- The name of a public member variable in the wrapper file, for a check of its place.
         referent_Name     : unbounded_String;    -- That of a public member which is a reference, of which no place is checked, and by which
                                                  -- the wrapper reaches what it refers to.
         is_ignored_Member : Boolean := False;    -- A member which the interface file ignores, and which only reserves its storage.
         is_anonymous_Part : Boolean := False;    -- A member which C++ has not: an anonymous union or structure, which is public, whose members are those of the class.
         Line              : Natural := 0;        -- The line on which a member variable is declared, where that is known.
         smart_Words       : Natural := 0;        -- The addresses of a member which is a smart pointer of the standard library
                                                  -- through a typedef ('using shared_memory_holder = std::shared_ptr<...>').
         kept_as           : a_kept_Storage := Not_kept;     -- What a member is whose size is known where its type may not be,
         kept_Words        : Natural        := 0;            -- and the addresses which it takes ('std::vector<Elem> elem_;' takes three), or
                                                             -- the bytes where it is atomic.

         is_Static        : Boolean := False;
         is_class_Pointer : Boolean := False;
         is_Pointer       : Boolean := False;

         array_Bounds     : array_bounds_vectors.Vector;
      end record;

   type View is access all item'Class;


   --  Containers
   --

   package Vectors is new ada.Containers.Vectors (Positive, View);

   subtype Vector  is Vectors.Vector;
   subtype Cursor  is Vectors.Cursor;


   --  Forge
   --

   function construct      (Name    : in unbounded_String;
                            of_Type : in c_Type.view) return Item'Class;


   function new_c_Variable (Name    : in unbounded_String;
                            of_Type : in c_Type.view) return View;


   --  Attributes
   --

   overriding
   function  Name                (Self : access Item) return ada.Strings.unbounded.unbounded_String;

   overriding
   function  required_Types      (Self : access Item) return c_Declarable.c_Type_views;

   overriding
   function  depended_on_Declarations
                                 (Self : access Item) return c_Declarable.views;
   overriding
   function  depends_on          (Self : access Item;   a_Declarable : in c_Declarable.view) return Boolean;

   overriding
   function  depends_directly_on (Self : access Item;   a_Declarable : in c_Declarable.view) return Boolean;

   overriding
   function  directly_depended_on_Declarations
                                 (Self : access Item) return c_Declarable.views;


   --  Operations
   --

   procedure verify (Self : access Item);


end c_Variable;
