with
     c_Variable,
     c_nameSpace,
     c_Function,
     ada_Utility,
     Logger,

     ada.Characters.handling;


package body c_Type
is
   use enum_literal_Vectors,
       GMP.discrete,
       c_nameSpace,
       ada_Utility,
       Logger,

       ada.Characters.handling;


   -----------
   --  Globals
   --

   NL : constant String := new_line_Token;

   function "+" (Self : in String) return ada.Strings.unbounded.unbounded_String
     renames ada.Strings.unbounded.to_unbounded_String;

   procedure make_Room (Self : access Item);


   ---------
   --  Forge
   --

   function virtual_class_Pointer_construct (nameSpace           : access c_nameSpace.item'Class := null;
                                             Name                : in     unbounded_String       := null_unbounded_String;
                                             base_Type           : in     c_Type.view) return c_Type.item
   is
   begin
      return (c_Declarable.item with My => (c_type_Kind       => virtual_class_Pointer,
                                            nameSpace         => nameSpace,
                                            Name              => Name,
                                            bound_Name        => <>,
                                            import_Convention => Unknown,
                                            Ignore            => False,
                                            defined_in_main_Module => False,
                                            defining_Module        => <>,
                                            array_Form             => null,
                                            unshown_Template       => None,
                                            asked_Name             => <>,
                                            undefined_Name         => <>,
                                            is_a_Class_to_the_Compiler => False,
                                            is_a_Vector_of_the_Compiler => False,
                                            is_a_Vector_with_no_Name    => False,
                                            is_defined_Constant    => False,
                                            alignment_is_not_Known => False,
                                            length_is_not_Known    => False,
                                            pointer_Form           => null,
                                            pointee_Type      => base_Type,
                                            resolved_Type     => null));
   end virtual_class_Pointer_construct;



   function new_virtual_class_Pointer (nameSpace : access c_nameSpace.item'class := null;
                                       Name      : in     unbounded_String       := null_unbounded_String;
                                       base_Type : in     c_Type.view) return c_Type.view
   is
   begin
      return new c_Type.item' (virtual_class_Pointer_construct (nameSpace, Name, base_Type));
   end new_virtual_class_Pointer;



   function Typedef_construct (nameSpace : access c_nameSpace.item'Class := null;
                               Name      : in     unbounded_String       := null_unbounded_String;
                               base_Type : in     c_Type.view) return c_Type.item
   is
   begin
      return (c_Declarable.item with My => (c_type_Kind       => Typedef,
                                            nameSpace         => nameSpace,
                                            Name              => Name,
                                            bound_Name        => <>,
                                            import_Convention => Unknown,
                                            Ignore            => False,
                                            defined_in_main_Module => False,
                                            defining_Module        => <>,
                                            array_Form             => null,
                                            unshown_Template       => None,
                                            asked_Name             => <>,
                                            undefined_Name         => <>,
                                            is_a_Class_to_the_Compiler => False,
                                            is_a_Vector_of_the_Compiler => False,
                                            is_a_Vector_with_no_Name    => False,
                                            is_defined_Constant    => False,
                                            alignment_is_not_Known => False,
                                            length_is_not_Known    => False,
                                            pointer_Form           => null,
                                            typedef_Alignment => 0,
                                            is_declared_with_its_Class => False,
                                            base_Type         => base_Type,
                                            is_of_UTF_8       => False,
                                            resolved_Type     => null));
   end Typedef_construct;



   function new_Typedef (nameSpace : access c_nameSpace.item'Class := null;
                         Name      : in     unbounded_String       := null_unbounded_String;
                         base_Type : in     c_Type.view) return c_Type.view
   is
   begin
      return new c_Type.item' (Typedef_construct (nameSpace,  Name,  base_Type));
   end new_Typedef;



   function new_type_Pointer (nameSpace     : access c_nameSpace.item'Class := null;
                              Name          : in     unbounded_String       := null_unbounded_String;
                              accessed_Type : in     c_Type.view) return c_Type.view
   is
   begin
      return new c_Type.item' (c_Declarable.item with My => (c_type_Kind      => type_Pointer,
                                                            nameSpace         => nameSpace,
                                                            Name              => Name,
                                                            import_Convention => Unknown,
                                                            accessed_Type     => accessed_Type,
                                                            others            => <>));
   end new_type_Pointer;



   function new_function_Pointer (nameSpace         : access c_nameSpace.item'Class := null;
                                  Name              : in     unbounded_String       := null_unbounded_String;
                                  accessed_Function : access c_Function.item'Class) return c_Type.view
   is
   begin
      return new c_Type.item' (c_Declarable.item with My => (c_type_Kind       => function_Pointer,
                                                             nameSpace         => nameSpace,
                                                             Name              => Name,
                                                             accessed_Function => accessed_Function,
                                                             others            => <>));
   end new_function_Pointer;



   function new_typedef_Function (nameSpace      : access c_nameSpace.item'Class := null;
                                  Name           : in     unbounded_String       := null_unbounded_String;
                                  typed_Function : access c_Function.item'Class) return c_Type.view
   is
   begin
      return new c_Type.item' (c_Declarable.item with My => (c_type_Kind    => typedef_Function,
                                                             nameSpace      => nameSpace,
                                                             Name           => Name,
                                                             typed_function => typed_Function,
                                                             others         => <>));
   end new_typedef_Function;



   function new_array_Type (nameSpace    : access c_nameSpace.item'Class := null;
                            Name         : in     unbounded_String       := null_unbounded_String;
                            element_Type : in     c_Type.view) return c_Type.view
   is
   begin
      return new c_Type.item' (c_Declarable.item with My => (c_type_Kind  => array_Type,
                                                             nameSpace    => nameSpace,
                                                             Name         => Name,
                                                             element_Type => element_Type,
                                                             others       => <>));
   end new_array_Type;



   function new_standard_c_Type (nameSpace : access c_nameSpace.item'Class;
                                 Name      : in     unbounded_String) return c_Type.view
   is
   begin
      return new c_Type.item' (c_Declarable.item with My => (c_type_Kind         => standard_c_Type,
                                                             nameSpace           => nameSpace,
                                                             Name                => Name,
                                                             import_Convention   => Unknown,
                                                             others              => <>));
   end new_standard_c_Type;



   function c_opaque_Struct_construct (nameSpace : access c_nameSpace.item'Class;
                                       Name      : in     unbounded_String) return c_Type.item
   is
   begin
      return c_Type.item' (c_Declarable.item with My => (c_type_Kind       => opaque_Struct,
                                                         nameSpace         => nameSpace,
                                                         Name              => Name,
                                                         import_Convention => Unknown,
                                                         others            => <>));
   end c_opaque_Struct_construct;




   function new_opaque_Struct (nameSpace : access c_nameSpace.item'Class;
                               Name      : in     unbounded_String) return c_Type.view
   is
   begin
      return new c_Type.item' (c_Declarable.item with My => (c_type_Kind       => opaque_Struct,
                                                             nameSpace         => nameSpace,
                                                             Name              => Name,
                                                             import_Convention => Unknown,
                                                             others            => <>));
   end new_opaque_Struct;



   function c_incomplete_Class_construct (nameSpace : access c_nameSpace.item'Class;
                                          Name      : in     unbounded_String) return c_Type.item
   is
   begin
      return c_Type.item' (c_Declarable.item with My => (c_type_Kind       => incomplete_Class,
                                                         nameSpace         => nameSpace,
                                                         Name              => Name,
                                                         import_Convention => Unknown,
                                                         others            => <>));
   end c_incomplete_Class_construct;



   function new_incomplete_Class (nameSpace : access c_nameSpace.item'Class;
                                  Name      : in     unbounded_String) return c_Type.view
   is
   begin
      return new c_Type.item' (c_Declarable.item with My => (c_type_Kind       => incomplete_Class,
                                                             nameSpace         => nameSpace,
                                                             Name              => Name,
                                                             import_Convention => Unknown,
                                                             others            => <>));
   end new_incomplete_Class;



   function Enum_construct (nameSpace : access c_nameSpace.item'Class;
                            Name      : in     unbounded_String) return c_Type.item
   is
   begin
      return (c_Declarable.item with My => (c_type_Kind       => Enum,
                                            nameSpace         => nameSpace,
                                            Name              => Name,
                                            import_Convention => Unknown,
                                            others            => <>));
   end Enum_construct;



   function new_Enum (nameSpace : access c_nameSpace.item'Class;
                      Name      : in     unbounded_String) return c_Type.view
   is
   begin
      return new c_Type.item' (Enum_construct (nameSpace,  Name));
   end new_Enum;



   function c_Class_construct (nameSpace : access c_nameSpace.item'Class;
                               Name      : in     unbounded_String) return c_Type.item
   is
   begin
      return (c_Declarable.item with My => (c_type_Kind       => c_Class,
                                            nameSpace         => new_c_nameSpace (to_String (Name),  nameSpace.all'Access),
                                            Name              => Name,
                                            import_Convention => Unknown,
                                            others            => <>));
   end c_Class_construct;



   function new_c_Class (nameSpace : access c_nameSpace.item'Class;
                         Name      : in      unbounded_String) return c_Type.view
   is
   begin
      return new c_Type.item' (c_Class_construct (nameSpace,  Name));
   end new_c_Class;



   function new_unknown_Type return c_Type.view    -- nb: Returned object is *mutable*.
   is
   begin
      return new c_Type.item;   -- Default is a mutable object of c_type_Kind 'Unknown'.
   end new_unknown_Type;



   --------------
   --  Attributes
   --

   --  General
   --

   function c_type_Kind (Self : access Item) return a_c_type_Kind
   is
   begin
      return Self.my.c_type_Kind;
   end c_type_Kind;



   procedure Name_is (Self : access Item;   Now  : in unbounded_String)
   is
   begin
      Self.my.Name := Now;
   end Name_is;


   overriding
   function Name (Self : access Item) return unbounded_String
   is
   begin
      return Self.my.Name;
   end Name;



   procedure bound_Name_is (Self : access Item;   Now : in unbounded_String)
   is
   begin
      Self.my.bound_Name := Now;
   end bound_Name_is;



   function bound_Name (Self : access Item) return unbounded_String
   is
   begin
      return (if Self.my.bound_Name /= "" then Self.my.bound_Name
                                          else Self.my.Name);
   end bound_Name;



   function qualified_Name (Self : access Item) return unbounded_String
   is
   begin
      if Self.my.nameSpace = null
      then
         dlog ("Null nameSpace !");
      end if;

      if Self.my.nameSpace.Name = "std"
      then
         return Self.my.Name;
      else
         return Self.my.nameSpace.qualified_Name & "." & Self.my.Name;
      end if;
   end qualified_Name;



   procedure nameSpace_is (Self : access Item;   Now : access c_nameSpace.item'Class)
   is
   begin
      Self.my.nameSpace := Now;
   end nameSpace_is;



   function nameSpace (Self : access Item) return nameSpace_view
   is
   begin
      return nameSpace_view (Self.my.nameSpace);
   end nameSpace;



   function is_Ignored (Self : access Item) return Boolean
   is
   begin
      return Self.my.Ignore;
   end is_Ignored;


   procedure ignore (Self : access Item)
   is
   begin
      Self.my.Ignore := True;
   end ignore;



   function is_defined_in_main_Module (Self : access Item) return Boolean
   is
   begin
      return Self.my.defined_in_main_Module;
   end is_defined_in_main_Module;



   procedure is_defined_in_main_Module (Self : access Item)
   is
   begin
      Self.my.defined_in_main_Module := True;
   end is_defined_in_main_Module;



   function defining_Module (Self : access Item) return unbounded_String
   is
   begin
      return Self.my.defining_Module;
   end defining_Module;



   procedure is_defined_in (Self : access Item;   the_Module : in unbounded_String)
   is
   begin
      Self.my.defining_Module := the_Module;
   end is_defined_in;



   function array_Form (Self : access Item) return View
   is
   begin
      return Self.my.array_Form;
   end array_Form;



   function pointer_Form (Self : access Item) return View
   is
   begin
      return Self.my.pointer_Form;
   end pointer_Form;



   procedure array_Form_is (Self : access Item;   Now : in View)
   is
   begin
      Self.my.array_Form := Now;
   end array_Form_is;



   procedure pointer_Form_is (Self : access Item;   Now : in View)
   is
   begin
      Self.my.pointer_Form := Now;
   end pointer_Form_is;



   procedure become (Self : access Item;   Now : in Item)
   is
      the_Array   : constant View := Self.my.array_Form;
      the_Pointer : constant View := Self.my.pointer_Form;
   begin
      Self.all             := Now;
      Self.my.array_Form   := the_Array;
      Self.my.pointer_Form := the_Pointer;
   end become;



   procedure import_Convention_is (Self : access Item;   Now : in an_import_Convention)
   is
   begin
      Self.my.import_Convention := Now;
   end import_Convention_is;



   function my_import_Convention (Self : access Item) return an_import_Convention
   is
   begin
      return Self.my.import_Convention;
   end my_import_Convention;

   pragma Unreferenced (my_import_Convention);



   function is_declared_and_not_Defined (Self : access Item) return Boolean
   is
   begin
      return Self.ultimate_base_Type.c_type_Kind in opaque_Struct | incomplete_Class;
   end is_declared_and_not_Defined;



   procedure a_Vector_of_the_Compiler_is (Self : access Item;   Now : in Boolean;   with_no_Name : in Boolean := False)
   is
   begin
      Self.my.is_a_Vector_of_the_Compiler := Now;
      Self.my.is_a_Vector_with_no_Name    := Now and with_no_Name;
   end a_Vector_of_the_Compiler_is;



   function is_a_Vector_with_no_Name (Self : access Item) return Boolean
   is
   begin
      return Self.my.is_a_Vector_with_no_Name;
   end is_a_Vector_with_no_Name;



   function is_a_Vector_of_the_Compiler (Self : access Item) return Boolean
   is
   begin
      return Self.ultimate_base_Type.my.is_a_Vector_of_the_Compiler;
   end is_a_Vector_of_the_Compiler;



   function leads_to_a_Vector_of_the_Compiler (Self : access Item) return Boolean
   is
      the_Base : constant c_Type.view := Self.ultimate_base_Type;
   begin
      case the_Base.my.c_type_Kind
      is
         when type_Pointer =>
            return          the_Base.my.accessed_Type /= null
                   and then (        the_Base.my.accessed_Type.is_a_Vector_of_the_Compiler
                             or else the_Base.my.accessed_Type.leads_to_a_Vector_of_the_Compiler);

         when array_Type =>
            return          the_Base.my.element_Type /= null
                   and then (        the_Base.my.element_Type.is_a_Vector_of_the_Compiler
                             or else the_Base.my.element_Type.leads_to_a_Vector_of_the_Compiler);

         when others =>
            return False;
      end case;
   end leads_to_a_Vector_of_the_Compiler;



   procedure a_Class_to_the_Compiler_is (Self : access Item;   Now : in Boolean)
   is
   begin
      Self.my.is_a_Class_to_the_Compiler := Now;
   end a_Class_to_the_Compiler_is;



   function is_a_Class_to_the_Compiler (Self : access Item) return Boolean
   is
      the_Base : constant c_Type.view := Self.ultimate_base_Type;
   begin
      return          the_Base.c_type_Kind in opaque_Struct | incomplete_Class
             and then the_Base.my.is_a_Class_to_the_Compiler;
   end is_a_Class_to_the_Compiler;



   function may_be_a_Handle (Self : access Item) return Boolean
   is
      the_Base : constant c_Type.view := Self.ultimate_base_Type;
   begin
      return          the_Base.c_type_Kind in opaque_Struct | incomplete_Class
             and then not the_Base.my.is_a_Class_to_the_Compiler
             and then the_Base.my.unshown_Template = None;
   end may_be_a_Handle;



   procedure asked_Name_is (Self : access Item;   Now : in unbounded_String)
   is
   begin
      Self.my.asked_Name := Now;
   end asked_Name_is;



   function asked_Name (Self : access Item) return unbounded_String
   is
   begin
      return Self.my.asked_Name;
   end asked_Name;



   procedure undefined_Name_is (Self : access Item;   Now : in unbounded_String)
   is
   begin
      Self.my.undefined_Name := Now;
   end undefined_Name_is;



   function undefined_Name (Self : access Item) return unbounded_String
   is
   begin
      return Self.my.undefined_Name;
   end undefined_Name;



   procedure unshown_Template_is (Self : access Item;   Now : in an_unshown_Template)
   is
   begin
      Self.my.unshown_Template := Now;
   end unshown_Template_is;



   function unshown_Template (Self : access Item) return an_unshown_Template
   is
      the_Base : constant c_Type.view := Self.ultimate_base_Type;
   begin
      if the_Base.c_type_Kind in opaque_Struct | incomplete_Class
      then   return the_Base.my.unshown_Template;
      else   return None;
      end if;
   end unshown_Template;



   function holds_what_is_not_Defined (Self : access Item) return Boolean
   is
      the_Held : c_Type.view := Self.ultimate_base_Type;
   begin
      while      the_Held.c_type_Kind  = array_Type
        and then the_Held.element_Type /= null
      loop
         the_Held := the_Held.element_Type.ultimate_base_Type;
      end loop;

      return the_Held.c_type_Kind in opaque_Struct | incomplete_Class;
   end holds_what_is_not_Defined;



   function ultimate_base_Type (Self : access Item) return c_Type.view
   is
   begin
      case Self.my.c_type_Kind
      is
         when array_Type
            | opaque_Struct
            | incomplete_Class
            | standard_c_Type
            | function_Pointer
            | typedef_Function
            | type_Pointer
            | c_Class
            | Enum
            | virtual_class_Pointer
            | Unknown =>

            return Self.all'Access;

         when Typedef =>
            return Self.my.base_Type.ultimate_base_Type;
      end case;
   end ultimate_base_Type;



   function is_ultimately_Unsigned (Self : access Item) return Boolean
   is
   begin
      return Index (to_Lower (Self.ultimate_base_Type.Name), "unsigned") /= 0;
   end is_ultimately_Unsigned;



   function is_a_standard_Integer (Self : access Item) return Boolean
   is
   begin
      return to_String (Self.Name) in   "int"   | "unsigned int"   | "long"      | "unsigned long"
                                      | "short" | "unsigned short" | "long long" | "unsigned long long"
                                      | "__int128"                 | "unsigned __int128";     -- Of GCC and Clang (since 2026-12-23).
   end is_a_standard_Integer;



   function is_an_Integer (Self : access Item) return Boolean
   --
   --  Whether a constant of the type is given its value, as an integer which is worked out. (Until 2026-11-25 only a
   --  standard integer was, so that 'static constexpr size_t AI_MAXLEN = 1024;', of Assimp, had none, and the length of
   --  an array of it was not known.)
   --
   is
      the_Type : constant c_Type.view := (if Self.my.c_type_Kind = Typedef then Self.ultimate_base_Type else Self.all'Access);
   begin
      return          the_Type /= null
             and then (        the_Type.is_a_standard_Integer
                       or else to_String (the_Type.Name) in "signed char" | "unsigned char"     -- Which a typedef may name ('byte_t').
                                                          | "size_t"  | "ptrdiff_t" | "ssize_t"   | "intptr_t" | "uintptr_t"
                                                          | "int8_t"  | "int16_t"   | "int32_t"   | "int64_t"
                                                          | "uint8_t" | "uint16_t"  | "uint32_t"  | "uint64_t");
   end is_an_Integer;



   function is_a_standard_Real (Self : access Item) return Boolean
   is
   begin
      return to_String (Self.Name) in "float" | "double";
   end is_a_standard_Real;



   function is_a_Real (Self : access Item) return Boolean
   --
   --  Whether a constant of the type is given its value, as a real number. (Until 2026-11-25 only one of 'float' or
   --  'double' was, so that 'static const ai_real ai_epsilon = (ai_real) 1e-6;', of Assimp, was left out.)
   --
   is
      the_Type : constant c_Type.view := (if Self.my.c_type_Kind = Typedef then Self.ultimate_base_Type else Self.all'Access);
   begin
      return          the_Type /= null
             and then (        the_Type.is_a_standard_Real
                       or else to_String (the_Type.Name) = "long double");
   end is_a_Real;



   function is_a_Number (Self : access Item) return Boolean
   is
   begin
      return        Self.is_a_standard_Integer
             or else Self.is_a_standard_Real
             or else to_String (Self.Name) in "signed char" | "unsigned char" | "size_t" | "bool" | "long double";
   end is_a_Number;



   function less_its_Typedefs (Self : access Item) return View
   --
   --  The type which a typedef names at last, or the type itself: what is asked of the kind of a type, which a
   --  typedef of it shares (whether a constant of it is a character, a truth value or a number), is asked of this.
   --
   is
      the_Type : constant c_Type.view := (if Self.my.c_type_Kind = Typedef then Self.ultimate_base_Type else Self.all'Access);
   begin
      return (if the_Type /= null then the_Type else Self.all'Access);
   end less_its_Typedefs;



   function is_a_Character (Self : access Item) return Boolean
   --
   --  Whether a constant of the type is a 'char', which Ada has as a character and gives by its position. (Until
   --  2026-12-11 the name of the type was asked for this, wherever a constant is given its value, so that one of a
   --  typedef of 'char' had none: 'typedef char letter_t;  const letter_t first = 'a';' was left out.)
   --
   is
      the_Type : constant c_Type.view := Self.less_its_Typedefs;
   begin
      return          the_Type.my.c_type_Kind = standard_c_Type
             and then to_String (the_Type.Name) = "char";
   end is_a_Character;



   function is_a_wide_Character (Self : access Item) return Boolean
   is
      the_Type : constant c_Type.view := Self.less_its_Typedefs;
   begin
      return          the_Type.my.c_type_Kind = standard_c_Type
             and then to_String (the_Type.Name) in "wchar_t" | "char16_t" | "char32_t";
   end is_a_wide_Character;



   procedure is_the_Character_of_UTF_8 (Self : access Item)
   is
   begin
      Self.my.is_of_UTF_8 := True;
   end is_the_Character_of_UTF_8;



   function is_a_Character_of_UTF_8 (Self : access Item) return Boolean
   --
   --  It is asked of each typedef which leads to the type, as the last of them names 'char', which is not one.
   --
   is
      the_Type : c_Type.view := Self.all'Access;
   begin
      while      the_Type /= null
        and then the_Type.my.c_type_Kind = Typedef
      loop
         if the_Type.my.is_of_UTF_8
         then
            return True;
         end if;

         the_Type := the_Type.my.base_Type;
      end loop;

      return False;
   end is_a_Character_of_UTF_8;



   function is_a_Truth (Self : access Item) return Boolean
   is
      the_Type : constant c_Type.view := Self.less_its_Typedefs;
   begin
      return          the_Type.my.c_type_Kind = standard_c_Type
             and then to_String (the_Type.Name) = "bool";
   end is_a_Truth;



   function is_an_Enumeration (Self : access Item) return Boolean
   --
   --  Whether a constant of the type has the value of a literal of an enumeration. (Until 2026-12-20 the kind of the
   --  type itself was asked for this, so that a constant of a typedef of an enumeration was left out, and a static
   --  member of a class which was one was imported by a symbol which it has not.)
   --
   is
   begin
      return Self.less_its_Typedefs.my.c_type_Kind = Enum;
   end is_an_Enumeration;



   function is_a_String (Self : access Item) return Boolean
   --
   --  Whether a constant of the type is a string: the pointer to 'char', which Ada has as 'chars_ptr', or a typedef
   --  of it. A pointer to a typedef of 'char' is none, as Ada has it for a pointer of that typedef. (Until
   --  2026-12-11 the name of the type was asked for this, so that a constant string of a typedef had no value:
   --  'typedef const char* text_t;  const text_t greeting = "abc";' was left out.)
   --
   is
      the_Type : constant c_Type.view := Self.less_its_Typedefs;
   begin
      return          the_Type.my.c_type_Kind = type_Pointer
             and then the_Type.my.accessed_Type /= null
             and then the_Type.my.accessed_Type.my.c_type_Kind = standard_c_Type
             and then to_String (the_Type.my.accessed_Type.Name) = "char";
   end is_a_String;



   function wide_string_Element (Self : access Item) return String
   --
   --  The type of the characters of a wide string, where a constant of the type is one: the pointer to 'wchar_t', to
   --  'char16_t' or to 'char32_t', or a typedef of it. Otherwise "".
   --
   is
      the_Type : constant c_Type.view := Self.less_its_Typedefs;
   begin
      if         the_Type.my.c_type_Kind = type_Pointer
        and then the_Type.my.accessed_Type /= null
        and then the_Type.my.accessed_Type.my.c_type_Kind = standard_c_Type
        and then to_String (the_Type.my.accessed_Type.Name) in "wchar_t" | "char16_t" | "char32_t"
      then
         return to_String (the_Type.my.accessed_Type.Name);
      end if;

      return "";
   end wide_string_Element;



   procedure resolved_Type_is (Self : access Item;   Now : in c_Type.view)
   is
   begin
      Self.my.resolved_Type := Now;
   end resolved_Type_is;



   function resolved_Type (Self : access Item) return c_Type.view   -- todo: Move this into 'Language' ... it's app code.
   is
   begin
      if Self.nameSpace.Kind = header_Import
      then
         case Self.my.c_type_Kind
         is
            when opaque_Struct
               | incomplete_Class
               | standard_c_Type
               | function_Pointer
               | typedef_Function
               | c_Class
               | Enum                  -- todo: When moved to 'Language', make 'Enum' type resolve to 'interfaces.C.int'.
               | Unknown =>

               return Self.all'Access;

            when type_Pointer =>
               return Self.my.accessed_Type.resolved_Type;

            when array_Type =>
               return Self.my.element_Type.resolved_Type;

            when Typedef =>
               return Self.my.base_Type.resolved_Type;

            when virtual_class_Pointer =>
               return Self.my.pointee_Type.resolved_Type;
         end case;

      else
         return Self.all'Access;
      end if;
   end resolved_Type;



   function context_required_Type (Self : access Item) return c_Type.view
   is
   begin
      case Self.my.c_type_Kind
      is
         when opaque_Struct
            | incomplete_Class
            | standard_c_Type
            | function_Pointer
            | typedef_Function
            | c_Class
            | Enum
            | Unknown =>

            return Self.all'Access;

         when type_Pointer =>
            return Self.my.accessed_Type;

         when array_Type =>
            return Self.my.element_Type;

         when Typedef =>
            return Self.my.base_Type;

         when virtual_class_Pointer =>
            return null;
      end case;
   end context_required_Type;


   overriding
   function  depended_on_Declarations (Self : access Item) return c_Declarable.views
   is
      use c_Declarable;
   begin
      case Self.my.c_type_Kind
      is
         when array_Type =>
            return   Self.my.element_Type.all'Access
                   & Self.my.element_Type.depended_on_Declarations;

         when c_Class =>
            declare
               the_Types : c_Declarable.Vector;     -- Of any length: a class depends on what each of its members depends on.
            begin
               for Each in 1 .. Self.my.component_Count
               loop
                  if not (         Self.my.Components (Each).my_Type.c_type_Kind   = type_Pointer     -- Detect and ignore a Self-referential pointer.
                          and then Self.my.Components (Each).my_Type.accessed_Type = Self)            --
                  then
                     the_Types.append (Self.my.Components (Each).my_Type.all'Access);

                     for Dependency of Self.my.Components (Each).my_Type.depended_on_Declarations
                     loop
                        the_Types.append (Dependency);
                     end loop;
                  end if;
               end loop;

               return c_Declarable.to_Views (the_Types);
            end;

         when opaque_Struct
            | incomplete_Class
            | Enum
            | standard_c_Type
            | Unknown =>

            return [1 .. 0 => <>];    -- No types are required.

         when function_Pointer =>
            return   Self.my.accessed_Function.all'Access
                   & Self.my.accessed_Function.depended_on_Declarations;

         when typedef_Function =>
            return   Self.my.typed_Function.all'Access
                   & Self.my.typed_Function.depended_on_Declarations;


         when type_Pointer =>
            return   Self.my.accessed_Type.all'Access
                   & Self.my.accessed_Type.depended_on_Declarations;


         when Typedef =>
            return   Self.my.base_Type.all'Access
                   & Self.my.base_Type.depended_on_Declarations;


         when virtual_class_Pointer =>
            return [1 .. 0 => <>];    -- No types are required.
      end case;
   end depended_on_Declarations;


   overriding
   function required_Types (Self : access Item) return c_Declarable.c_Type_views
   is
   begin
      case Self.my.c_type_Kind
      is
         when array_Type =>
            return [1 => Self.my.element_Type];

         when c_Class =>
            declare
               the_Types : c_Declarable.c_Type_views (1 .. Self.my.component_Count);
               Count     : Natural := 0;
            begin
               for Each in the_Types'Range
               loop
                  if         Self.my.Components (Each).my_Type.c_type_Kind   = type_Pointer   -- Detect and ignore a Self-referential pointer.
                    and then Self.my.Components (Each).my_Type.accessed_Type = Self           --
                  then
                     Count             := Count + 1;
                     the_Types (Count) := Self.my.Components (Each).my_Type.resolved_Type;
                  end if;
               end loop;

               return the_Types (1 .. Count);
            end;

         when opaque_Struct
            | incomplete_Class
            | Enum
            | standard_c_Type
            | Unknown          =>
            return [1 .. 0 => <>];    -- No types are required.

         when function_Pointer =>
            return Self.my.accessed_Function.required_Types;

         when typedef_Function =>
            return Self.my.typed_Function.required_Types;

         when type_Pointer =>
            return [1 => Self.my.accessed_Type];

         when Typedef =>
            return [1 => Self.my.base_Type];

         when virtual_class_Pointer =>
            return [1 .. 0 => <>];    -- No types are required.
      end case;
   end required_Types;


   overriding
   function depends_on (Self : access Item;   a_Declarable : in c_Declarable.view) return Boolean
   is
      use type c_Declarable.view;
   begin
      --  By way of the declarations which the type depends on, which are gathered without
      --  following a pointer of a class to itself, so that this ends for such a class too.
      --
      return (for some Each of Self.depended_on_Declarations => Each = a_Declarable);
   end depends_on;


   overriding
   function depends_directly_on (Self : access Item;   a_Declarable : in c_Declarable.view) return Boolean
   is
      use type c_Declarable.view;

      function is_it (the_Declarable : in c_Declarable.view) return Boolean
      is (the_Declarable = a_Declarable);
   begin
      return Self.depends_directly_on_one (is_it'Access);
   end depends_directly_on;


   function depends_directly_on_one (Self : access Item;   is_One : not null access function (the_Declarable : in c_Declarable.view) return Boolean)
                                    return Boolean
   is
   begin
      case Self.my.c_type_Kind
      is
         when array_Type =>
            return is_One (Self.my.element_Type.all'Access);

         when c_Class =>
            declare
               the_component_Type : c_Type.view;
            begin
               for Each in 1 .. Self.my.component_Count
               loop
                  the_component_Type := Self.my.Components (Each).my_Type;

                  if not (         the_component_Type.c_type_Kind   = type_Pointer      -- Detect and ignore a Self-referential pointer.
                          and then the_component_Type.accessed_Type = Self)             --
                  then
                     if is_One (the_component_Type.all'Access)
                     then
                        return True;
                     end if;
                  end if;
               end loop;

               return False;
            end;

         when opaque_Struct
            | incomplete_Class
            | Enum
            | standard_c_Type
            | Unknown =>
            return False;

         when function_Pointer =>
            return is_One (Self.my.accessed_Function.all'Access);

         when typedef_Function =>
            return is_One (Self.my.typed_Function.all'Access);

         when type_Pointer =>
            return is_One (Self.my.accessed_Type.all'Access);

         when Typedef =>
            return is_One (Self.my.base_Type.all'Access);

         when virtual_class_Pointer =>
            return False;
      end case;
   end depends_directly_on_one;


   overriding
   function  directly_depended_on_Declarations (Self : access Item) return c_Declarable.views
   is
      use c_Declarable;
   begin
      case Self.my.c_type_Kind
      is
         when array_Type =>
            return    [1 => Self.my.element_Type.all'Access];

         when c_Class =>
            declare
               the_depended_on_Declarations : c_Declarable.views (1 .. Self.my.component_Count);
            begin
               for Each in the_depended_on_Declarations'Range
               loop
                  the_depended_on_Declarations (Each) := Self.my.Components (Each).my_Type.all'Access;
               end loop;

               return the_depended_on_Declarations;
            end;

         when opaque_Struct
            | incomplete_Class
            | Enum
            | standard_c_Type
            | Unknown =>
            return [1 .. 0 => <>];

         when function_Pointer =>
            return   Self.my.accessed_Function.all'Access
                   & Self.my.accessed_Function.directly_depended_on_Declarations;

         when typedef_Function =>
            return   Self.my.typed_Function.all'Access
                   & Self.my.typed_Function.directly_depended_on_Declarations;

         when type_Pointer =>
            return [1 => Self.my.accessed_Type.all'Access];

         when Typedef =>
            return [1 => Self.my.base_Type.all'Access];

         when virtual_class_Pointer =>
            return [1 .. 0 => <>];
      end case;
   end directly_depended_on_Declarations;



   procedure verify (Self : access Item)
   is
   begin
      Self.my.Name := to_ada_Identifier (Self.my.Name);

      case Self.my.c_type_Kind
      is
         when array_Type
            | opaque_Struct
            | incomplete_Class
            | standard_c_Type
            | function_Pointer
            | typedef_Function
            | virtual_class_Pointer =>
            null;

         when type_Pointer =>
            null;

         when Typedef =>
            null;

         when Unknown =>
            null;

         when c_Class =>
            transform_non_virtual_base_Classes_to_record_Components :
            declare
               use c_variable,
                   c_Type.Vectors;
               Cursor   : c_Type.Cursor := Last (Self.my.base_Classes);      -- We go in reverse so the order is correct using prepend (below).
               the_Base : c_Type.view;
            begin
               while has_Element (Cursor)
               loop
                  the_Base := Element (Cursor);

                  if not is_Virtual (the_Base)
                  then
                     delete   (Self.my.base_Classes, Cursor);
                     Cursor := Last (Self.my.base_Classes);

                     make_Room (Self);
                     Self.my.component_Count                           := Self.my.component_Count + 1;                            -- Prepend the base type.
                     Self.my.Components (2 .. Self.my.component_Count) := Self.my.Components (1 .. Self.my.component_Count - 1);  --
                     Self.my.Components (1)                            := new_c_Variable (name => +"TODO55", -- the_Base.my.nameSpace.Name & "_base",
                                                                                          of_type => null);  -- the_Base);
                  else
                     previous (Cursor);
                  end if;
               end loop;
            end transform_non_virtual_base_Classes_to_record_Components;

            --  Correct component Identifier names.
            --
            for Each in 1 .. Self.my.component_Count
            loop
               Self.my.Components (Each).Name := to_ada_Identifier (Self.my.Components (Each).Name);
            end loop;

            --  Detect if 'use' of interfaces.c.int, unsigned, etc, is required.
            --
            for Each in 1 .. Self.my.component_Count
            loop
               if Self.my.Components (Each).bit_Field /= c_Variable.undefined_Bitfield
               then
                  if Self.my.Components (Each).my_Type.qualified_Name = "interfaces.c.Int"
                  then
                     Self.my.requires_Interfaces_C_Int_use := True;

                  elsif Self.my.Components (Each).my_Type.qualified_Name = "interfaces.c.Unsigned"
                  then
                     Self.my.requires_Interfaces_C_Unsigned_use := True;

                  elsif Self.my.Components (Each).my_Type.qualified_Name = "interfaces.c.unsigned_Char"
                  then
                     Self.my.requires_Interfaces_C_Unsigned_use := True;

                  elsif Self.my.Components (Each).my_Type.qualified_Name = "interfaces.c.extensions.bool"
                  then
                     Self.my.requires_Interfaces_C_Extensions_bool_use := True;
                  end if;
               end if;
            end loop;

         when Enum =>
            for Each in 1 .. Natural (Length (Self.my.Literals))
            loop
               replace_Element (Self.my.Literals, Each, (Element (Self.my.Literals, Each) with delta
                                                           Name => to_ada_Identifier (Element (Self.my.Literals, Each).Name)));
            end loop;

            correct_any_name_Clash :
            declare
               Clash_found : Boolean := False;       -- Occurs when any of an enun's literals matches its name (disregarding case).
            begin

               for Each in 1 .. Natural (Length (Self.my.Literals))
               loop
                  if to_Lower (+Element (Self.my.Literals, Each).Name) = to_Lower (+Self.my.Name)
                  then
                     Clash_found := True;
                  end if;
               end loop;

               if Clash_found
               then
                  append (Self.my.Name, "_enum");
               end if;
            end correct_any_name_Clash;

            sort_Literals :
            declare
               function less_than (Left, Right : enum_Literal) return Boolean
               is
               begin
                  return Left.Value < Right.Value;
               end less_than;

               package Sorter is new enum_literal_vectors.generic_Sorting ("<" => less_than);
            begin
               if not Self.is_open_Enum     -- Whose literals are not all of a value which is known, and are kept as they are declared.
               then
                  Sorter.sort (Self.my.Literals);
               end if;
            end sort_Literals;
      end case;
   end verify;



   function contains_bit_Fields (Self : access Item) return Boolean
   is
      use c_Variable;
   begin
      for Each in 1 .. Self.my.component_Count
      loop
         if Self.my.Components (Each).bit_Field /= undefined_Bitfield
         then
            return True;
         end if;
      end loop;

      return False;
   end contains_bit_Fields;


   ----------------------------
   --  'array_Type' Subprograms
   --

   function element_Type (Self : access Item) return c_Type.view
   is
   begin
      return Self.my.element_Type;
   end element_Type;



   procedure add_array_Dimension (Self : access Item;   upper_Bound : in Integer := unConstrained)
   is
   begin
      if Self.my.array_dimension_Count = Self.my.array_Dimensions_upper_Bound'Last
      then
         raise Constraint_Error with   "The array type '" & to_String (Self.Name) & "' has more than"
                                     & Natural'Image (Self.my.array_Dimensions_upper_Bound'Last) & " dimensions, which is the most that is allowed for.";
      end if;

      Self.my.array_dimension_Count                                        := Self.my.array_dimension_Count + 1;
      Self.my.array_Dimensions_upper_Bound (Self.my.array_dimension_Count) := upper_Bound;
   end add_array_Dimension;



   function is_Unconstrained (Self : access Item) return Boolean
   is
   begin
      for Each in 1 .. Self.my.array_dimension_Count
      loop
         if Self.my.array_Dimensions_upper_Bound (Each) = -1
         then
            return True;
         end if;
      end loop;

      return False;
   end is_Unconstrained;



   function is_an_Array_with_no_Bounds (Self : access Item) return Boolean
   is
      the_Type : constant c_Type.view := Self.ultimate_base_Type;
   begin
      return     the_Type.my.c_type_Kind = array_Type
        and then the_Type.is_Unconstrained;
   end is_an_Array_with_no_Bounds;



   function array_dimension_Count (Self : access Item) return Natural
   is
   begin
      return Self.my.array_dimension_Count;
   end array_dimension_Count;



   function  array_Dimensions_upper_Bound (Self : access Item) return array_dimension_upper_Bounds
   is
   begin
      return Self.my.array_Dimensions_upper_Bound (1 .. Self.my.array_dimension_Count);
   end array_Dimensions_upper_Bound;



   ------------------------------
   --  'type_Pointer' Subprograms
   --

   function accessed_Type (Self : access Item) return c_Type.view
   is
   begin
      return Self.my.accessed_Type;
   end accessed_Type;



   ----------------------
   --  'Enum' Subprograms
   --

   procedure add_Literal (Self : access Item;   Name     : in unbounded_String;
                                                Value    : in gmp.discrete.Integer;
                                                is_Known : in Boolean          := True;
                                                Symbol   : in unbounded_String := null_unbounded_String;
                                                Comment  : in unbounded_String := null_unbounded_String)
   is
   begin
      append (Self.my.Literals, enum_Literal'(Name     => Name,
                                              Value    => Value,
                                              is_Known => is_Known,
                                              Symbol   => Symbol,
                                              Comment  => Comment));
   end add_Literal;



   function is_open_Enum (Self : access Item) return Boolean
   is
   begin
      if Self.my.c_type_Kind /= Enum
      then
         return False;
      end if;

      for Each in 1 .. Natural (Length (Self.my.Literals))
      loop
         if not Element (Self.my.Literals, Each).is_Known
         then
            return True;
         end if;
      end loop;

      return False;
   end is_open_Enum;



   function has_the_Value (Self : access Item;   the_Value : in gmp.discrete.Integer) return Boolean
   is
   begin
      return        Self.is_open_Enum
             or else (for some Each in 1 .. Natural (Length (Self.my.Literals)) => Element (Self.my.Literals, Each).Value = the_Value);
   end has_the_Value;



   function contains_Literal (Self  : access Item;
                              Named : in     String) return Boolean
   is
      Cursor : enum_literal_Vectors.Cursor := First (Self.my.Literals);
   begin
      while has_Element (Cursor)
      loop
         if Element (Cursor).Name = Named then
            return True;
         end if;

         next (Cursor);
      end loop;

      return False;
   end contains_Literal;



   procedure add_transformed_Literal (Self         : access Item;
                                      literal_Name : in     unbounded_String)
   is
   begin
      append (Self.my.transformed_literals_Names, literal_Name);
   end add_transformed_Literal;



   function contains_transformed_Literal (Self  : access Item;
                                          Named : in     unbounded_String)  return Boolean
   is
   begin
      return contains (Self.my.transformed_literals_Names, Named);
   end contains_transformed_Literal;



   function Literals (Self : access Item) return enum_literal_Vectors.Vector
   is
   begin
      return Self.my.Literals;
   end Literals;



   procedure enum_is_Unsigned (Self : access Item)
   is
   begin
      Self.my.enum_is_Unsigned := True;
   end enum_is_Unsigned;



   function enum_is_Unsigned (Self : access Item) return Boolean
   is
   begin
      return Self.my.enum_is_Unsigned;
   end enum_is_Unsigned;



   procedure enum_Size_is (Self : access Item;   Bits : in Natural)
   is
   begin
      Self.my.enum_Size := Bits;
   end enum_Size_is;



   function enum_Size (Self : access Item) return Natural
   is
   begin
      return Self.my.enum_Size;
   end enum_Size;



   procedure enum_is_not_Defined (Self : access Item)
   is
   begin
      Self.my.enum_is_not_Defined := True;
      Self.my.enum_Size_is_Known  := False;
   end enum_is_not_Defined;



   function is_an_undefined_Enumeration (Self : access Item) return Boolean
   is
      its_Base : constant c_Type.view := Self.ultimate_base_Type;
   begin
      return          its_Base /= null
             and then its_Base.my.c_type_Kind = Enum
             and then its_Base.my.enum_is_not_Defined;
   end is_an_undefined_Enumeration;



   procedure enum_Size_is_not_Known (Self : access Item)
   is
   begin
      Self.my.enum_Size_is_Known := False;
   end enum_Size_is_not_Known;



   function enum_Size_is_Known (Self : access Item) return Boolean
   is
   begin
      return Self.my.enum_Size_is_Known;
   end enum_Size_is_Known;



   procedure enum_Scope_is (Self : access Item;   Name : in unbounded_String)
   is
   begin
      Self.my.enum_Scope := Name;
   end enum_Scope_is;



   function enum_Scope (Self : access Item) return unbounded_String
   is
   begin
      return Self.my.enum_Scope;
   end enum_Scope;


   -------------------------
   --  'c_Class' Subprograms
   --

   function  use_type_Text (Self : access Item) return String
   is
      the_Source : unbounded_String;
   begin
      case Self.my.c_type_Kind
      is
         when array_Type
            | opaque_Struct
            | incomplete_Class
            | Enum                   -- Enum representation occurs as part of the declaration_Text (not in package private part).
            | standard_c_Type
            | type_Pointer
            | Typedef
            | function_Pointer
            | typedef_Function
            | virtual_class_Pointer
            | Unknown   =>
            null;

         when c_Class =>
            --  Components which are bitfields, and are signed, require a 'use type ...' so that the negation operator '-' is visible
            --  during the components '... range -2**n .. 2**n - 1;' definition.
            --
            declare
               use c_Variable;
               the_Component : access c_Variable.item;
            begin
               for Each in 1 .. Self.my.component_Count
               loop
                  the_Component := Self.my.Components (Each);

                  if the_Component.bit_Field /= undefined_Bitfield
                  then
                     if Index (to_unbounded_String (to_Lower (to_String (the_Component.my_Type.Name))), "unsigned") = 0
                     then -- Must be signed.
                        declare
                           the_Text : constant String := to_String (NL & "   use type " & the_Component.my_Type.qualified_Name & ";");
                        begin
                           if Index (the_Source, the_Text) = 0   -- Don't include more than once.
                           then
                              append (the_Source,  the_Text);
                           end if;
                        end;
                     end if;
                  end if;
               end loop;
            end;
      end case;

      return to_String (the_Source);
   end use_type_Text;



   procedure add_Base (Self       : access Item;
                       base_Class : in     c_Type.view)
   is
      use c_Type.Vectors;
   begin
      append (Self.my.base_Classes, base_Class);
   end add_Base;



   function base_Classes (Self : access Item) return c_Type.Vector
   is
   begin
      return Self.my.base_Classes;
   end base_Classes;



   procedure make_Room (Self : access Item)
   --
   --  Makes room for one more component, where there is none. A class may have any number of members.
   --
   is
   begin
      if Self.my.component_Count = Self.my.Components'Last
      then
         declare
            Larger : constant record_Components_view := new record_Components (1 .. 2 * Self.my.Components'Last);
         begin
            Larger (1 .. Self.my.component_Count) := Self.my.Components (1 .. Self.my.component_Count);
            Self.my.Components                    := Larger;
         end;
      end if;
   end make_Room;



   function holds (Self : access Item;   the_Class : in c_Type.view) return Boolean
   is
      Seen : c_Type.Vector;     -- A type is looked into once.

      function holds_it (the_Type : in c_Type.view) return Boolean
      is
      begin
         if the_Type = null
         then
            return False;

         elsif the_Type = the_Class
         then
            return True;

         elsif Seen.contains (the_Type)
         then
            return False;
         end if;

         Seen.append (the_Type);

         case the_Type.my.c_type_Kind
         is
            when Typedef =>
               return holds_it (the_Type.my.base_Type);

            when array_Type =>
               return holds_it (the_Type.my.element_Type);

            when c_Class =>
               declare
                  the_Bases : constant c_Type.Vector := the_Type.my.base_Classes;
               begin
                  for Each of the_Bases
                  loop
                     if holds_it (Each)
                     then
                        return True;
                     end if;
                  end loop;
               end;

               for Each in 1 .. the_Type.my.component_Count
               loop
                  if holds_it (the_Type.my.Components (Each).my_Type)
                  then
                     return True;
                  end if;
               end loop;

               return False;

            when others =>
               return False;
         end case;
      end holds_it;

   begin
      return holds_it (Self.all'Access);
   end holds;



   function is_Refused (Self : access Item;   new_Component : access c_Variable.item'Class) return Boolean
   --
   --  Whether the class refuses the member, as it would hold an object of the class itself. One which is refused is
   --  noted, and the class loses its layout.
   --
   is
   begin
      if         new_Component.my_Type /= null
        and then new_Component.my_Type.holds (Self.all'Access)
      then
         Self.my.refused_Members.append (new_Component.Name);
         Self.my.has_lost_Layout := True;

         return True;
      end if;

      return False;
   end is_Refused;



   function refused_Members (Self : access Item) return name_Vector
   is
   begin
      if Self.my.c_type_Kind /= c_Class
      then
         return name_Vectors.empty_Vector;
      end if;

      return Self.my.refused_Members;
   end refused_Members;



   procedure forget_refused_Members (Self : access Item)
   is
   begin
      if Self.my.c_type_Kind = c_Class
      then
         Self.my.refused_Members.clear;
      end if;
   end forget_refused_Members;



   procedure add_Component (Self          : access Item;
                            new_Component : access c_Variable.item'Class)
   is
   begin
      if is_Refused (Self, new_Component)
      then
         return;
      end if;

      make_Room (Self);
      Self.my.component_Count                      := Self.my.component_Count + 1;
      Self.my.Components (Self.my.component_Count) := new_Component;
   end add_Component;


   procedure add_Component_in_Order (Self          : access Item;
                                     new_Component : access c_Variable.item'Class)
   is
      Place : Positive := Self.my.component_Count + 1;
   begin
      if is_Refused (Self, new_Component)
      then
         return;
      end if;

      make_Room (Self);

      if new_Component.Line > 0
      then
         while      Place > 1
           and then Self.my.Components (Place - 1).Line > new_Component.Line
         loop
            Place := Place - 1;
         end loop;
      end if;

      Self.my.Components (Place + 1 .. Self.my.component_Count + 1) := Self.my.Components (Place .. Self.my.component_Count);
      Self.my.Components (Place)                                    := new_Component;
      Self.my.component_Count                                       := Self.my.component_Count + 1;
   end add_Component_in_Order;



   procedure insert_Component (Self          : access Item;
                               new_Component : access c_Variable.item'Class;
                               Index         : in     Positive)
   is
   begin
      if is_Refused (Self, new_Component)
      then
         return;
      end if;

      make_Room (Self);

      Self.my.Components (Index + 1 .. Self.my.component_Count + 1) := Self.my.Components (Index .. Self.my.component_Count);
      Self.my.Components (Index)                                    := new_Component;
      Self.my.component_Count                                       := Self.my.component_Count + 1;
   end insert_Component;



   procedure remove_Component (Self  : access Item;
                               Index : in     Positive)
   is
   begin
      Self.my.Components (Index .. Self.my.component_Count - 1) := Self.my.Components (Index + 1 .. Self.my.component_Count);
      Self.my.component_Count                                   := Self.my.component_Count - 1;
   end remove_Component;



   function component_Count (Self : access Item) return Natural
   is
   begin
      return Self.my.component_Count;
   end component_Count;


   function Components (Self : access Item) return record_Components
   is
   begin
      return Self.my.Components (1 .. Self.my.component_Count);
   end Components;



   procedure is_Union (Self : access Item)
   is
   begin
      Self.my.is_Union := True;
   end is_Union;



   procedure has_virtual_Members (Self : access Item)
   is
   begin
      Self.my.has_virtual_Members := True;
   end has_virtual_Members;



   procedure has_nontrivial_Members (Self : access Item)
   is
   begin
      Self.my.has_nontrivial_Members := True;
   end has_nontrivial_Members;



   procedure is_not_layout_Pod (Self : access Item)
   is
   begin
      Self.my.is_not_layout_Pod := True;
   end is_not_layout_Pod;



   procedure lose_Layout (Self : access Item)
   is
   begin
      if Self.my.c_type_Kind = c_Class
      then
         Self.my.has_lost_Layout := True;
      end if;
   end lose_Layout;



   function has_lost_Layout (Self : access Item) return Boolean
   is
   begin
      return         Self.my.c_type_Kind = c_Class
            and then Self.my.has_lost_Layout;
   end has_lost_Layout;



   procedure has_an_unknown_Base (Self : access Item)
   is
   begin
      if Self.my.c_type_Kind = c_Class
      then
         Self.my.has_an_unknown_Base := True;
      end if;
   end has_an_unknown_Base;



   function has_an_unknown_Base (Self : access Item) return Boolean
   is
   begin
      if Self.my.c_type_Kind /= c_Class
      then
         return False;
      end if;

      return        Self.my.has_an_unknown_Base
            or else (for some Each of Self.base_Classes => Each.has_an_unknown_Base);
   end has_an_unknown_Base;



   procedure says_that_it_Overrides (Self : access Item)
   is
   begin
      if Self.my.c_type_Kind = c_Class
      then
         Self.my.says_that_it_Overrides := True;
      end if;
   end says_that_it_Overrides;



   function says_that_it_Overrides (Self : access Item) return Boolean
   is
   begin
      if Self.my.c_type_Kind /= c_Class
      then
         return False;
      end if;

      return        Self.my.says_that_it_Overrides
            or else (for some Each of Self.base_Classes => Each.says_that_it_Overrides);
   end says_that_it_Overrides;



   function kind_is_a_Guess (Self : access Item) return String
   is
   begin
      if Self.is_constructed_by_Cpp
      then
         return "";
      end if;

      return " Nothing else of the class says that C++ constructs it, so it is bound as a plain record, which is passed"
           & " and returned as a C structure is; where what is not known has a destructor or a copy constructor of its"
           & " own, C++ constructs the class, and its functions are bound wrongly.";
   end kind_is_a_Guess;



   procedure add_virtual_Base (Self : access Item;   the_Base : in c_Type.view)
   is
   begin
      if Self.my.c_type_Kind = c_Class
      then
         Self.my.virtual_Bases.append (the_Base);
      end if;
   end add_virtual_Base;



   function is_a_virtual_Base (Self : access Item;   the_Base : in c_Type.view) return Boolean
   is
   begin
      return          Self.my.c_type_Kind = c_Class
             and then Self.my.virtual_Bases.contains (the_Base);
   end is_a_virtual_Base;



   function has_virtual_Bases (Self : access Item) return Boolean
   is
   begin
      if Self.my.c_type_Kind /= c_Class
      then
         return False;
      end if;

      return        not Self.my.virtual_Bases.is_Empty
            or else (for some Each of Self.base_Classes => Each.has_virtual_Bases);
   end has_virtual_Bases;



   function all_virtual_Bases (Self : access Item) return c_Type.Vector
   is
      the_Bases : c_Type.Vector;
      Walked    : c_Type.Vector;     -- A class which is reached again, by another path, has no more to give: without
                                     -- this each diamond of a hierarchy doubled the walk (2026-11-29).
      procedure walk (the_Class : in c_Type.view)
      is
      begin
         if        the_Class.c_type_Kind /= c_Class     -- A base which is known only by a typedef, say.
           or else Walked.contains (the_Class)
         then
            return;
         end if;

         Walked.append (the_Class);

         for Each of the_Class.base_Classes
         loop
            if         the_Class.is_a_virtual_Base (Each)
              and then not the_Bases.contains (Each)
            then
               the_Bases.append (Each);
            end if;

            walk (Each);
         end loop;
      end walk;

   begin
      if Self.my.c_type_Kind = c_Class
      then
         walk (Self.all'Access);
      end if;

      return the_Bases;
   end all_virtual_Bases;



   function has_a_table_Pointer (Self : access Item) return Boolean
   is
   begin
      return        Self.is_Virtual
            or else Self.has_virtual_Bases;
   end has_a_table_Pointer;



   function is_nearly_Empty (Self : access Item) return Boolean
   is
      function is_Empty (the_Class : in c_Type.view) return Boolean
      --
      --  Whether the class has no members, no pointer to a table, and no base which has either.
      --
      is
      begin
         return          the_Class.c_type_Kind = c_Class
                and then the_Class.component_Count = 0
                and then not the_Class.has_a_table_Pointer
                and then (for all Each of the_Class.base_Classes => is_Empty (Each));
      end is_Empty;

      with_a_Pointer : Natural := 0;     -- The bases which are not virtual, and are nearly empty.

   begin
      if        Self.my.c_type_Kind /= c_Class
        or else not Self.has_a_table_Pointer
        or else Self.my.component_Count /= 0
        or else Self.has_lost_Layout              -- A member of it was left out, which is so only once the whole of the
        or else Self.has_an_unknown_Base          -- module is known: the class is not taken for one before or after.
      then
         return False;
      end if;

      for Each of Self.base_Classes
      loop
         if not Self.is_a_virtual_Base (Each)
         then
            if Each.is_nearly_Empty
            then
               with_a_Pointer := with_a_Pointer + 1;

            elsif not is_Empty (Each)
            then
               return False;
            end if;
         end if;
      end loop;

      return with_a_Pointer <= 1;
   end is_nearly_Empty;



   function shared_Base (Self : access Item) return c_Type.view
   is
      the_First : c_Type.view;

      function is_shared_already (the_Base : in c_Type.view) return Boolean
      --
      --  Whether a class which this one is derived from, however far, shares its pointer with the base.
      --
      is
         Seen : c_Type.Vector;

         function among_the_Bases (of_the_Class : in c_Type.view) return Boolean
         is
         begin
            if of_the_Class.c_type_Kind /= c_Class
            then
               return False;
            end if;

            for Each of of_the_Class.base_Classes
            loop
               if not Seen.contains (Each)
               then
                  Seen.append (Each);

                  if        Each.shared_Base = the_Base
                    or else among_the_Bases (Each)
                  then
                     return True;
                  end if;
               end if;
            end loop;

            return False;
         end among_the_Bases;

      begin
         return among_the_Bases (Self.all'Access);
      end is_shared_already;

   begin
      if        Self.my.c_type_Kind /= c_Class
        or else not Self.has_virtual_Bases
        or else (for some Each of Self.base_Classes =>          not Self.is_a_virtual_Base (Each)
                                                       and then Each.has_a_table_Pointer)
      then
         return null;
      end if;

      for Each of Self.all_virtual_Bases
      loop
         if Each.is_nearly_Empty
         then
            if not is_shared_already (Each)
            then
               return Each;
            end if;

            if the_First = null
            then
               the_First := Each;
            end if;
         end if;
      end loop;

      return the_First;
   end shared_Base;



   function ada_Parent (Self : access Item) return c_Type.view
   is
   begin
      if Self.my.c_type_Kind /= c_Class
      then
         return null;
      end if;

      --  The first base which has a pointer to a table, and which the class does not inherit virtually, is its primary
      --  base. One with no virtual function (it has the pointer for its virtual bases) has no tagged type, and the type
      --  of the class then has no parent. (Until 2026-11-28 such a base was passed over, for the first after it which
      --  has virtual functions, whose table that of the class does not begin with.)
      --
      for Each of Self.base_Classes
      loop
         if         not Self.is_a_virtual_Base (Each)
           and then Each.has_a_table_Pointer
         then
            return (if Each.is_Virtual then Each else null);
         end if;
      end loop;

      declare
         the_Shared : constant c_Type.view := Self.shared_Base;
      begin
         if         the_Shared /= null
           and then the_Shared.is_Virtual
         then
            return the_Shared;     -- A nearly empty virtual base, whose table that of the class begins with.
         end if;
      end;

      return null;
   end ada_Parent;



   function place_of_Base (Self : access Item;   the_Base : in c_Type.view) return a_base_Place
   is
      type a_Truth is (Yes, No, Unsure);

      function is_Empty (the_Class : in c_Type.view) return a_Truth
      --
      --  Whether an object of the class takes no room in an object of a class which is derived from it: it has no
      --  members, no pointer to a table, and no base which has either.
      --
      is
         Result : a_Truth := Yes;
      begin
         if the_Class.c_type_Kind /= c_Class
         then
            return Unsure;
         end if;

         if        the_Class.component_Count /= 0
           or else the_Class.has_a_table_Pointer
         then
            return No;
         end if;

         if the_Class.my.has_an_unknown_Base
         then
            Result := Unsure;
         end if;

         for Each of the_Class.base_Classes
         loop
            case is_Empty (Each)
            is
               when Yes    => null;
               when No     => return No;
               when Unsure => Result := Unsure;
            end case;
         end loop;

         return Result;
      end is_Empty;


      function Step (the_Class : in c_Type.view;   its_Base : in c_Type.view) return a_base_Place
      --
      --  Where the class has a base which it names itself.
      --
      is
         Primary  : c_Type.view;     -- Its first base with a pointer to a table which it does not inherit virtually.
         is_First : Boolean := True;
         Before   : a_Truth := Yes;  -- Whether each base ahead of this one is empty.
      begin
         if the_Class.is_a_virtual_Base (its_Base)
         then
            return Displaced;
         end if;

         if the_Class.my.has_an_unknown_Base     -- Which may be its primary base, or lie ahead of this one.
         then
            return not_Known;
         end if;

         for Each of the_Class.base_Classes
         loop
            if         not the_Class.is_a_virtual_Base (Each)
              and then Each.has_a_table_Pointer
            then
               Primary := Each;
               exit;
            end if;
         end loop;

         if Primary = its_Base
         then
            return at_the_Start;
         end if;

         --  A class with a pointer to a table begins with it, or with its primary base. A base which is empty takes
         --  no room, and is at the start all the same.
         --
         if        Primary /= null
           or else the_Class.has_a_table_Pointer
         then
            return (case is_Empty (its_Base)
                    is
                       when Yes    => at_the_Start,
                       when No     => Displaced,
                       when Unsure => not_Known);
         end if;

         --  One with none has its bases in their order.
         --
         for Each of the_Class.base_Classes
         loop
            exit when Each = its_Base;

            is_First := False;

            case is_Empty (Each)
            is
               when Yes    => null;
               when No     => Before := No;   exit;
               when Unsure => Before := Unsure;
            end case;
         end loop;

         case is_Empty (its_Base)
         is
            when Unsure =>
               return (if is_First then at_the_Start else not_Known);

            when Yes =>
               return (if Before = Yes then at_the_Start     -- Each of another class, or the base would be one of two.
                                       else not_Known);      -- A member of the one ahead may be of its class, and at the start.
            when No =>
               return (if    is_First     then at_the_Start
                       elsif Before = No  then Displaced
                       else                    not_Known);   -- It may hold a class of one ahead, and be moved for it.
         end case;
      end Step;


      Walked : c_Type.Vector;

      function Place (the_Class : in c_Type.view;   is_Found : out Boolean) return a_base_Place
      --
      --  Where the class has the base, by the first way to it which is found: C++ takes a covariant result only where
      --  there is one way, or where each way is through a class which is inherited virtually.
      --
      is
         Result : a_base_Place;
      begin
         is_Found := False;

         if        the_Class.c_type_Kind /= c_Class
           or else Walked.contains (the_Class)
         then
            return not_Known;
         end if;

         Walked.append (the_Class);

         for Each of the_Class.base_Classes
         loop
            if Each = the_Base
            then
               is_Found := True;
               return Step (the_Class, Each);
            end if;

            Result := Place (Each, is_Found);

            if is_Found
            then
               declare
                  the_Step : constant a_base_Place := Step (the_Class, Each);
               begin
                  return (if    Displaced in the_Step | Result then Displaced     -- Whatever the other is: no offset is less than none.
                          elsif not_Known in the_Step | Result then not_Known
                          else                                      at_the_Start);
               end;
            end if;
         end loop;

         return not_Known;
      end Place;

      is_Found : Boolean;

   begin
      if        the_Base = null
        or else Self.my.c_type_Kind /= c_Class
      then
         return not_Known;
      end if;

      if the_Base = Self.all'Access
      then
         return at_the_Start;
      end if;

      return Place (Self.all'Access, is_Found);
   end place_of_Base;



   procedure add_unknown_Base (Self : access Item;   Name : in String)
   is
   begin
      if Self.my.c_type_Kind = c_Class
      then
         Self.my.unknown_Bases.append (to_unbounded_String (Name));
      end if;
   end add_unknown_Base;



   function unknown_Bases (Self : access Item) return name_Vector
   is
   begin
      if Self.my.c_type_Kind /= c_Class
      then
         return name_Vectors.empty_Vector;
      end if;

      return Self.my.unknown_Bases;
   end unknown_Bases;



   procedure forget_unknown_Bases (Self : access Item)
   is
   begin
      if Self.my.c_type_Kind = c_Class
      then
         Self.my.unknown_Bases.clear;
      end if;
   end forget_unknown_Bases;



   procedure layout_Name_is (Self : access Item;   Now : in unbounded_String)
   is
   begin
      Self.my.layout_Name := Now;
   end layout_Name_is;



   procedure Packing_is (Self : access Item;   Now : in Natural)
   is
   begin
      Self.my.Packing := Now;
   end Packing_is;



   function Packing (Self : access Item) return Natural
   is
   begin
      return (if Self.my.c_type_Kind = c_Class then Self.my.Packing else 0);
   end Packing;



   procedure is_defined_Constant (Self : access Item)
   is
   begin
      Self.my.is_defined_Constant := True;
   end is_defined_Constant;



   function is_defined_Constant (Self : access Item) return Boolean
   is
   begin
      return Self.my.is_defined_Constant;
   end is_defined_Constant;



   procedure is_Packed (Self : access Item)
   is
   begin
      Self.my.is_Packed := True;
   end is_Packed;



   function is_Packed (Self : access Item) return Boolean
   is
   begin
      return Self.my.c_type_Kind = c_Class and then Self.my.is_Packed;
   end is_Packed;



   procedure stated_Alignment_is (Self : access Item;   Now : in Natural)
   is
   begin
      Self.my.stated_Alignment := Now;
   end stated_Alignment_is;



   function stated_Alignment (Self : access Item) return Natural
   is
   begin
      return (if Self.my.c_type_Kind = c_Class then Self.my.stated_Alignment else 0);
   end stated_Alignment;



   procedure typedef_Alignment_is (Self : access Item;   Now : in Natural)
   is
   begin
      if Self.my.c_type_Kind = Typedef
      then
         Self.my.typedef_Alignment := Now;

      elsif Self.my.c_type_Kind = array_Type
      then
         Self.my.array_Alignment := Now;
      end if;
   end typedef_Alignment_is;



   function typedef_Alignment (Self : access Item) return Natural
   is
   begin
      return (if    Self.my.c_type_Kind = Typedef    then Self.my.typedef_Alignment
              elsif Self.my.c_type_Kind = array_Type then Self.my.array_Alignment
              else                                        0);
   end typedef_Alignment;



   procedure declared_with_its_Class_is (Self : access Item;   Now : in Boolean)
   is
   begin
      if Self.my.c_type_Kind = Typedef
      then
         Self.my.is_declared_with_its_Class := Now;
      end if;
   end declared_with_its_Class_is;



   function is_declared_with_its_Class (Self : access Item) return Boolean
   is
   begin
      return Self.my.c_type_Kind = Typedef and then Self.my.is_declared_with_its_Class;
   end is_declared_with_its_Class;



   procedure length_is_not_Known (Self : access Item)
   is
   begin
      Self.my.length_is_not_Known := True;
   end length_is_not_Known;



   function length_is_not_Known (Self : access Item) return Boolean
   is
      Each : c_Type.view := c_Type.view (Self);
   begin
      for Depth in 1 .. 64     -- A typedef of a typedef, or an array of one: each leads to what it is made of.
      loop
         if Each = null
         then
            return False;

         elsif Each.my.length_is_not_Known
         then
            return True;

         elsif Each.my.c_type_Kind = Typedef
         then
            Each := Each.my.base_Type;

         elsif Each.my.c_type_Kind = array_Type
         then
            Each := Each.my.element_Type;

         else
            return False;
         end if;
      end loop;

      return False;
   end length_is_not_Known;



   procedure alignment_is_not_Known (Self : access Item)
   is
   begin
      Self.my.alignment_is_not_Known := True;
   end alignment_is_not_Known;



   function alignment_is_not_Known (Self : access Item) return Boolean
   is
      Each : c_Type.view := c_Type.view (Self);
   begin
      for Depth in 1 .. 64     -- A typedef of a typedef, or an array of one: each leads to what it is made of.
      loop
         if Each = null
         then
            return False;

         elsif Each.my.alignment_is_not_Known
         then
            return True;

         elsif Each.my.c_type_Kind = Typedef
         then
            Each := Each.my.base_Type;

         elsif Each.my.c_type_Kind = array_Type
         then
            Each := Each.my.element_Type;

         else
            return False;
         end if;
      end loop;

      return False;
   end alignment_is_not_Known;



   procedure layout_is_not_Followed (Self : access Item)
   is
   begin
      Self.my.layout_is_not_Followed := True;
   end layout_is_not_Followed;



   procedure is_aligned_by_its_Typedef (Self : access Item)
   is
   begin
      Self.my.is_aligned_by_its_Typedef := True;
   end is_aligned_by_its_Typedef;



   function is_aligned_by_its_Typedef (Self : access Item) return Boolean
   is
   begin
      return          Self.my.c_type_Kind = c_Class
             and then Self.my.is_aligned_by_its_Typedef;
   end is_aligned_by_its_Typedef;



   procedure has_an_ineligible_Copy (Self : access Item)
   is
   begin
      Self.my.has_an_ineligible_Copy := True;
   end has_an_ineligible_Copy;



   function has_an_ineligible_Copy (Self : access Item) return Boolean
   is
   begin
      return         Self.my.c_type_Kind = c_Class
            and then Self.my.has_an_ineligible_Copy;
   end has_an_ineligible_Copy;



   function is_of_a_Class (Self : access Item) return Boolean
   is
      Each : c_Type.view := c_Type.view (Self);
   begin
      for Depth in 1 .. 64     -- A typedef, or an array: each leads to what it is made of.
      loop
         if Each = null
         then
            return False;

         elsif Each.my.c_type_Kind = c_Class
         then
            return True;

         elsif Each.my.c_type_Kind = Typedef
         then
            Each := Each.my.base_Type;

         elsif Each.my.c_type_Kind = array_Type
         then
            Each := Each.my.element_Type;

         else
            return False;
         end if;
      end loop;

      return False;
   end is_of_a_Class;



   function size_is_not_Known (Self : access Item) return Boolean
   is
      Each : c_Type.view := c_Type.view (Self);
   begin
      for Depth in 1 .. 64     -- A typedef, or an array: each leads to what it is made of.
      loop
         if Each = null
         then
            return False;

         elsif Each.my.c_type_Kind = Enum
         then
            return not Each.my.enum_Size_is_Known;

         elsif Each.my.c_type_Kind = Typedef
         then
            Each := Each.my.base_Type;

         elsif Each.my.c_type_Kind = array_Type
         then
            Each := Each.my.element_Type;

         else
            return False;
         end if;
      end loop;

      return False;
   end size_is_not_Known;



   function reaches_no_known_Size (Self : access Item) return Boolean
   is
      function reaches (the_Type : in c_Type.view;   Depth : in Natural) return Boolean
      is
         Each       : c_Type.view := the_Type;
         is_Pointed : Boolean     := False;
      begin
         for Step in 1 .. 64     -- A typedef, an array or a pointer: each leads to what it is made of.
         loop
            if Each = null
            then
               return False;
            end if;

            case Each.my.c_type_Kind
            is
               when Typedef =>
                  Each := Each.my.base_Type;

               when array_Type =>
                  Each := Each.my.element_Type;

               when type_Pointer =>
                  Each       := Each.my.accessed_Type;
                  is_Pointed := True;

               when Enum =>
                  return          is_Pointed
                         and then not Each.my.enum_Size_is_Known
                         and then not Each.my.enum_is_not_Defined;     -- A pointer to one which is never defined is handed on, and no more.

               when function_Pointer
                  | typedef_Function =>
                  declare
                     the_Function : constant Function_view := (if Each.my.c_type_Kind = function_Pointer then Function_view (Each.my.accessed_Function)
                                                                                                         else Function_view (Each.my.typed_Function));

                     function is_passed_Wrongly (the_Passed : in c_Type.view) return Boolean
                     is (         the_Passed /= null
                         and then (        the_Passed.size_is_not_Known
                                   or else reaches (the_Passed, Depth - 1)));
                  begin
                     if        the_Function = null
                       or else Depth        = 0
                     then
                        return False;
                     end if;

                     return        is_passed_Wrongly (the_Function.return_Type)
                           or else (for some Parameter of the_Function.Parameters => is_passed_Wrongly (Parameter.my_Type));
                  end;

               when others =>
                  return False;
            end case;
         end loop;

         return False;
      end reaches;

   begin
      return reaches (c_Type.view (Self), Depth => 8);
   end reaches_no_known_Size;



   function layout_is_not_Followed (Self : access Item) return Boolean
   is
   begin
      if Self.my.c_type_Kind /= c_Class
      then
         return False;
      end if;

      if Self.my.layout_is_not_Followed
      then
         return True;
      end if;

      --  A member of a type whose alignment a typedef states, and which is not worked out, or of an enumeration whose
      --  size is not known (an attribute packs it and a literal of it is not worked out, or the underlying type which
      --  it names is not known): where it is placed, or what follows it, is not known. (Until 2026-12-18 such an
      --  enumeration was laid out as an 'int', and the structure failed its check of layout.) So it is with a member
      --  which is an atomic structure ('_Atomic struct eight t;'), which GCC aligns as it does not align the
      --  structure. And with a member which is an array of which a dimension is not worked out ('char pad [64 -
      --  sizeof (struct head)];'), whose bounds in the model are those of no elements. (Until 2026-12-18 the record
      --  of such a class was left to GNAT, with that member of no elements, and nothing checked it: an object which
      --  Ada declared was smaller than the class.) And with a bit field whose alignment an attribute states, which
      --  GCC places by a rule of its own ('int b : 3 __attribute__ ((aligned (8)));').
      --
      for i in 1 .. Self.my.component_Count
      loop
         if        Self.my.Components (i).length_is_not_Known
           or else (         Self.my.Components (i).stated_Alignment /= 0
                    and then Self.my.Components (i).bit_Field /= c_Variable.undefined_Bitfield)
         then
            return True;
         end if;

         if         Self.my.Components (i).my_Type /= null
           and then (        Self.my.Components (i).my_Type.alignment_is_not_Known
                     or else Self.my.Components (i).my_Type.length_is_not_Known
                     or else Self.my.Components (i).my_Type.size_is_not_Known
                     or else (         Self.my.Components (i).is_Atomic
                              and then Self.my.Components (i).my_Type.is_of_a_Class))
         then
            return True;
         end if;
      end loop;

      return False;
   end layout_is_not_Followed;



   function layout_Name (Self : access Item) return unbounded_String
   is
   begin
      return (if Self.my.c_type_Kind = c_Class then Self.my.layout_Name else null_unbounded_String);
   end layout_Name;



   procedure cpp_Name_is (Self : access Item;   Now : in unbounded_String)
   is
   begin
      Self.my.cpp_Name := Now;
   end cpp_Name_is;



   function cpp_Name (Self : access Item) return unbounded_String
   is
   begin
      return (if Self.my.c_type_Kind = c_Class then Self.my.cpp_Name else null_unbounded_String);
   end cpp_Name;



   function is_layout_Pod (Self : access Item) return Boolean
   is
   begin
      return        Self.my.c_type_Kind /= c_Class
            or else not Self.my.is_not_layout_Pod;
   end is_layout_Pod;



   function is_constructed_by_Cpp (Self : access Item) return Boolean
   is
   begin
      case Self.my.c_type_Kind
      is
         when Typedef =>
            return Self.ultimate_base_Type.is_constructed_by_Cpp;

         when c_Class =>
            if        Self.my.has_nontrivial_Members
              or else Self.is_Virtual
            then
               return True;
            end if;

            declare
               the_Bases : constant c_Type.Vector := Self.base_Classes;
            begin
               for Each of the_Bases
               loop
                  if Each.is_constructed_by_Cpp
                  then
                     return True;
                  end if;
               end loop;
            end;

            for Each in 1 .. Self.my.component_Count
            loop
               if         Self.my.Components (Each).my_Type /= null
                 and then Self.my.Components (Each).my_Type.is_constructed_by_Cpp
               then
                  return True;
               end if;
            end loop;

            return False;

         when others =>
            return Self.Name = "std::string";
      end case;
   end is_constructed_by_Cpp;



   function has_nontrivial_Members (Self : access Item) return Boolean
   is
   begin
      return         Self.my.c_type_Kind = c_Class
            and then Self.my.has_nontrivial_Members;
   end has_nontrivial_Members;



   function virtual_member_function_Count (Self : access Item) return Natural
   is
      use c_Function.Vectors;
      the_Count : Natural := 0;
   begin
      for Each in 1 .. Natural (Length (Self.my.nameSpace.Subprograms))
      loop
         if Element (Self.my.nameSpace.Subprograms, Each).is_Virtual
         then
            the_Count := the_Count + 1;
         end if;
      end loop;

      return the_Count;
   end virtual_member_function_Count;



   function is_Union (Self : access Item) return Boolean
   is
   begin
      return Self.my.is_Union;
   end is_Union;



   function is_Virtual (Self : access Item) return Boolean
   is
   begin
      return total_virtual_member_function_Count (Self) > 0;
   end is_Virtual;



   function is_tagged_Type (Self : access Item) return Boolean
   is
   begin
      return         is_Virtual        (Self)
        and then not is_interface_Type (Self);
   end is_tagged_Type;



   function is_Limited (Self : access Item) return Boolean
   is
      use c_Type.Vectors;
      Cursor : c_Type.Cursor := First (Self.my.base_Classes);
   begin
      while has_Element (Cursor)
      loop
         if Element (Cursor).is_interface_Type then
            return True;
         end if;

         next (Cursor);
      end loop;

      return False;
   end is_Limited;



   function pure_virtual_member_function_Count (Self : access Item) return Natural
   is
      use c_Function.Vectors;
      the_Count       :          Natural           := 0;
      the_Subprograms : constant c_Function.Vector := Self.my.nameSpace.Subprograms;
   begin
      for Each in 1 .. Natural (Length (the_Subprograms))
      loop
         if          Element (the_Subprograms, Each).is_Virtual
            and then Element (the_Subprograms, Each).is_Abstract
         then
            the_Count := the_Count + 1;
         end if;
      end loop;

      return the_Count;
   end pure_virtual_member_function_Count;



   function total_virtual_member_function_Count (Self : access Item) return Natural
   is
      use c_Type.Vectors;
      the_Count : Natural;
   begin
      if Self.my.c_type_Kind /= c_Class     -- Such as a base class which is not known, or is known only by a typedef.
      then
         return 0;
      end if;

      the_Count := virtual_member_function_Count (Self);

      if         the_Count = 0
        and then Self.my.c_type_Kind = c_Class
        and then Self.my.has_virtual_Members
      then
         the_Count := 1;
      end if;

      for Each in 1 .. Natural (Length (Self.my.base_Classes))
      loop
         the_Count := the_Count + total_virtual_member_function_Count (Element (Self.my.base_Classes,
                                                                                Each));
      end loop;

      return the_Count;
   end total_virtual_member_function_Count;



   function  is_interface_Type (Self : access Item) return Boolean
   --
   --  A C++ class which has only pure virtual functions and no data members is not modelled as an Ada interface.
   --  An interface is laid out as a secondary base of the classes which derive from it, which matches C++ only
   --  when the class is used as a second or later base class, and multiple inheritance is not supported.
   --  Such a class is modelled as an abstract tagged type, like any other abstract class.
   --
   is
      pragma Unreferenced (Self);
   begin
      return False;
   end is_interface_Type;



   function requires_Interfaces_C_Int_use (Self : access Item) return Boolean
   is
   begin
      return Self.my.requires_Interfaces_C_Int_use;
   end requires_Interfaces_C_Int_use;



   function requires_Interfaces_C_Unsigned_use (Self : access Item) return Boolean
   is
   begin
      return Self.my.requires_Interfaces_C_Unsigned_use;
   end requires_Interfaces_C_Unsigned_use;



   function requires_Interfaces_C_Unsigned_Char_use (Self : access Item) return Boolean
   is
   begin
      return Self.my.requires_Interfaces_C_Unsigned_Char_use;
   end requires_Interfaces_C_Unsigned_Char_use;



   function requires_Interfaces_C_Extensions_bool_use (Self : access Item) return Boolean
   is
   begin
      return Self.my.requires_Interfaces_C_Extensions_bool_use;
   end requires_Interfaces_C_Extensions_bool_use;



   function has_virtual_Destructor (Self : access Item) return Boolean
   is
   begin
      return Self.my.has_virtual_Destructor;
   end has_virtual_Destructor;


   procedure has_virtual_Destructor (Self : access Item;   Now : in Boolean := True)
   is
   begin
      Self.my.has_virtual_Destructor := Now;
   end has_virtual_Destructor;



   function is_an_abstract_Class (Self : access Item) return Boolean
   is
   begin
      return Self.my.is_an_abstract_Class;
   end is_an_abstract_Class;


   procedure is_an_abstract_Class (Self : access Item;   Now : in Boolean := True)
   is
   begin
      Self.my.is_an_abstract_Class := Now;
   end is_an_abstract_Class;



   function is_Thrown (Self : access Item) return Boolean
   is
   begin
      return Self.my.c_type_Kind = c_Class and then Self.my.is_Thrown;
   end is_Thrown;


   procedure is_Thrown (Self : access Item;   Now : in Boolean := True)
   is
   begin
      Self.my.is_Thrown := Now;
   end is_Thrown;



   function is_a_standard_wide_String (Self : access Item) return Boolean
   is
   begin
      return Self.my.c_type_Kind = c_Class and then Self.my.is_a_standard_wide_String;
   end is_a_standard_wide_String;


   procedure is_a_standard_wide_String (Self : access Item;   Now : in Boolean := True)
   is
   begin
      Self.my.is_a_standard_wide_String := Now;
   end is_a_standard_wide_String;



   function is_a_standard_string_View (Self : access Item) return Boolean
   is
   begin
      return Self.my.c_type_Kind = c_Class and then Self.my.is_a_standard_string_View;
   end is_a_standard_string_View;


   procedure is_a_standard_string_View (Self : access Item;   Now : in Boolean := True)
   is
   begin
      Self.my.is_a_standard_string_View := Now;
   end is_a_standard_string_View;



   function type_info_Symbol (Self : access Item) return unbounded_String
   is
   begin
      return (if Self.my.c_type_Kind = c_Class then Self.my.type_info_Symbol else null_unbounded_String);
   end type_info_Symbol;


   procedure type_info_Symbol_is (Self : access Item;   Now : in unbounded_String)
   is
   begin
      Self.my.type_info_Symbol := Now;
   end type_info_Symbol_is;



   function throw_Symbol (Self : access Item) return unbounded_String
   is
   begin
      return (if Self.my.c_type_Kind = c_Class then Self.my.throw_Symbol else null_unbounded_String);
   end throw_Symbol;


   procedure throw_Symbol_is (Self : access Item;   Now : in unbounded_String)
   is
   begin
      Self.my.throw_Symbol := Now;
   end throw_Symbol_is;



   --------------------------------
   --  function_Pointer Subprograms
   --

   function accessed_Function  (Self : access Item) return Function_view
   is
   begin
      return Function_view (Self.my.accessed_Function);
   end accessed_Function;



   --------------------------------
   --  typedef_Function Subprograms
   --

   function typed_Function  (Self : access Item) return Function_view
   is
   begin
      return Function_view (Self.my.typed_Function);
   end typed_Function;



   -----------------------
   --  Typedef Subprograms
   --

   function base_Type (Self : access Item) return c_Type.view
   is
   begin
      return Self.my.base_Type;
   end base_Type;

end c_Type;
