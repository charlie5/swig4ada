with
     swig_Core.Binding,
     swig_Core.Pointers,
     DOHs.Pointers,
     swigg.Utility,
     interfaces.C.Strings,
     ada.Strings.fixed,
     System.storage_Elements;


package body ada_Language.c_expression_Resolver
is
   use swig_Core.Binding,
       swig_Core.Pointers,
       DOHs.Pointers;


   function Symbols_about (the_Node : in Node_Pointer) return Symtab_Pointer
   --
   --  The table of the symbols of the scope which the declaration of the node is in, or null.
   --
   is
      use type swig_Core.Pointers.Node_Pointer;

      Each : Node_Pointer := the_Node;
   begin
      --  A declaration names the scope which it is in. One which does not (a literal of an enumeration which is not
      --  public) is in the scope of what holds it: that which a class or a namespace has for its own declarations,
      --  or the one which an enumeration is in.
      --
      while Each /= null
      loop
         if get_Attribute (Each, "sym:symtab") /= null
         then
            return Symtab_Pointer (get_Attribute (Each, "sym:symtab"));
         end if;

         Each := parent_Node (Each);

         if         Each /= null
           and then get_Attribute (Each, "symtab") /= null
         then
            return Symtab_Pointer (get_Attribute (Each, "symtab"));
         end if;
      end loop;

      return null;
   end Symbols_about;


   function Scope_of (the_Node : in doh_Node) return String
   is
      use type swig_Core.Pointers.Symtab_Pointer;
      use type DOHs.Pointers.DOH_Pointer;

      the_Scope : constant Symtab_Pointer := Symbols_about (the_Node);
   begin
      if the_Scope = null
      then
         return "";
      end if;

      declare
         the_Name : constant DOH_Pointer := DOH_Pointer (Swig_symbol_qualifiedscopename (the_Scope));
      begin
         if        the_Name = null
           or else String'(+the_Name) = ""
         then
            return "";
         end if;

         return String'(+the_Name) & "::";
      end;
   end Scope_of;


   function plain_Name (the_Node : in Node_Pointer) return String
   is
      the_Name : constant String  := Attribute (the_Node, "name");
      Colons   : constant Natural := ada.Strings.fixed.Index (the_Name, "::", Going => ada.Strings.Backward);
   begin
      return (if Colons = 0 then the_Name else the_Name (Colons + 2 .. the_Name'Last));
   end plain_Name;


   function sought_from (Self : access Item) return Node_Pointer
   --
   --  The declaration in whose scope a name is sought: the one which is now being bound, or a member of a class with no
   --  name, which is bound ahead of its outer class and belongs to no module by itself.
   --
   is
      use type swig_Core.Pointers.Node_Pointer;
   begin
      return (if Self.seeking_Node /= null then Self.seeking_Node else Self.current_c_Node);
   end sought_from;


   function seeking_Scope (Self : access Item) return Symtab_Pointer
   --
   --  The symbols of the scope from which a name of the declaration which is now being bound is sought.
   --
   is
      use type swig_Core.Pointers.Node_Pointer,
               swig_Core.Pointers.Symtab_Pointer;

      Within : constant Symtab_Pointer := (if sought_from (Self) = null then null else Symbols_about (sought_from (Self)));
   begin
      return (if Within = null then Swig_symbol_global_scope else Within);
   end seeking_Scope;


   function Declaration_of (Self : access Item;   the_Name : in String) return Node_Pointer
   is
   begin
      return Swig_symbol_clookup (const_String (-the_Name), seeking_Scope (Self));
   end Declaration_of;


   function current_Scope (Self : access Item) return String
   is
      use type swig_Core.Pointers.Node_Pointer;
   begin
      return (if sought_from (Self) = null then "" else Scope_of (sought_from (Self)));
   end current_Scope;


   function standard_Type_of (the_Type : in c_Type.view) return c_Expressions.a_type_Meaning
   is
      use c_Expressions;
      use type c_Type.view;
      use type c_Type.a_c_type_Kind;

      the_Base : constant c_Type.view := (if         the_Type /= null
                                            and then the_Type.c_type_Kind = c_Type.Typedef
                                          then the_Type.ultimate_base_Type
                                          else the_Type);
   begin
      if the_Base = null
      then
         return (Kind => not_a_Type, its_Type => an_int);

      elsif the_Type.is_a_Character_of_UTF_8
      then   -- Which the model has as a typedef of 'char', and whose values have no sign ('char8_t' of C++20).
         return standard_Type ("char8_t");

      elsif the_Base.c_type_Kind = c_Type.standard_c_Type
      then
         declare
            the_Standard : constant a_type_Meaning := standard_Type (to_String (the_Base.Name));
         begin
            if the_Standard.Kind = a_known_Type
            then
               return the_Standard;
            end if;
         end;
      end if;

      return (Kind => an_unknown_Type, its_Type => an_int);
   end standard_Type_of;


   function Bytes_of (the_Type : in c_Type.view) return Natural
   --
   --  The size of a type of the module, as 'sizeof' gives it, where the model says it, or 0: of a number, of an
   --  enumeration, of a pointer, of an array of those, and of a typedef of any of them. The size of a class is not
   --  known as a constant is worked out, as its record is laid out later.
   --
   is
      use c_Expressions;
      use type c_Type.view;
   begin
      if the_Type = null
      then
         return 0;
      end if;

      case the_Type.c_type_Kind
      is
         when c_Type.Typedef =>
            return Bytes_of (the_Type.base_Type);

         when c_Type.standard_c_Type =>
            declare
               the_Standard : constant a_type_Meaning := standard_Type (to_String (the_Type.Name));
            begin
               return (if the_Standard.Kind = a_known_Type then Bytes (the_Standard.its_Type) else 0);
            end;

         when c_Type.Enum =>     -- Of the size of an 'int', but where it names another or is packed into less.
            return (if    not the_Type.enum_Size_is_Known then 0
                    elsif the_Type.enum_Size = 0          then Bytes (an_int)
                    else                                       the_Type.enum_Size / system.storage_Unit);

         when c_Type.type_Pointer
            | c_Type.function_Pointer =>
            return system.Address'Size / system.storage_Unit;

         when c_Type.array_Type =>
            declare
               the_Size : Natural := Bytes_of (the_Type.element_Type);
            begin
               if        the_Type.is_Unconstrained
                 or else the_Type.array_dimension_Count = 0
               then
                  return 0;
               end if;

               for Each of the_Type.array_Dimensions_upper_Bound
               loop
                  if Each < 0     -- A length which is not known.
                  then
                     return 0;
                  end if;

                  the_Size := the_Size * (Each + 1);
               end loop;

               return the_Size;
            end;

         when others =>
            return 0;
      end case;
   end Bytes_of;



   function evaluated (Self : access Item;   the_Expression : in     String;
                                             stand_In       : in     Boolean;
                                             stood_In       :    out Boolean;
                                             of_a_Pointer   : in     Boolean := False) return c_Expressions.a_Value
   --
   --  The value of the expression, as 'Value_of' gives it. With 'stand_In', the size of a class which the model does
   --  not say is taken to be 1, and 'stood_In' says that one was: what is returned is then not the value, but it is
   --  of the type which C gives the expression, as that does not depend on a size.
   --
   is
      use c_Expressions;
      use type c_Type.view;

      Scope : constant String := current_Scope (Self);

      function less_its_Keyword (type_Name : in String) return String
      --
      --  The name of a type less the keyword which it is written with ('struct point', 'enum shade'): a type is
      --  entered by its name alone.
      --
      is
         Space : constant Natural := ada.Strings.fixed.Index (type_Name, " ");
      begin
         if         Space /= 0
           and then type_Name (type_Name'First .. Space - 1) in "struct" | "union" | "class" | "enum"
         then
            return swigg.Utility.Name_of_the_Tag (ada.Strings.fixed.Trim (type_Name (Space + 1 .. type_Name'Last), ada.Strings.Both),
                                                  Keyword => type_Name (type_Name'First .. Space - 1));     -- Which a few keep.
         end if;

         return type_Name;
      end less_its_Keyword;

      function the_Compiler_sizes (type_Name : in String) return Boolean
      --
      --  True where the name is that of a class which is defined, of an enumeration, or of a typedef or an array of
      --  one, and is one which stands for that type outside any scope, where the wrapper writes it: the compiler
      --  then knows its size there. The model knows a type by its name alone too ('Deep', of 'deep::Deep'), which
      --  a macro that is written within the namespace may name, and the wrapper cannot: so the core's table of
      --  symbols is asked for the name from the outermost scope, as the compiler would seek it.
      --
      is
         use type swig_Core.Pointers.Node_Pointer;
         Name : constant String := (if         type_Name'Length > 2
                                      and then type_Name (type_Name'First .. type_Name'First + 1) = "::"
                                    then type_Name (type_Name'First + 2 .. type_Name'Last)
                                    else type_Name);

         function is_Sized (the_Type : in c_Type.view) return Boolean
         is
         begin
            if the_Type = null
            then
               return False;
            end if;

            case the_Type.c_type_Kind
            is
               when c_Type.Typedef =>
                  return is_Sized (the_Type.base_Type);

               when c_Type.array_Type =>
                  return          not the_Type.is_Unconstrained
                         and then the_Type.array_dimension_Count > 0
                         and then is_Sized (the_Type.element_Type);

               when c_Type.c_Class
                  | c_Type.Enum =>
                  return True;

               when others =>     -- One which is declared and not defined has no size.
                  return False;
            end case;
         end is_Sized;

      begin
         if not Self.swig_type_Map_of_c_type.contains (+Name)
         then
            return False;
         end if;

         if not is_Sized (Self.swig_type_Map_of_c_type.Element (+Name))
         then
            return False;
         end if;

         declare
            Found : constant Node_Pointer := Swig_symbol_clookup (const_String (-Name), Swig_symbol_global_scope);
         begin
            if Found = null
            then
               return False;
            end if;

            declare
               its_Kind : constant String := +node_Type (Found);
            begin
               return        its_Kind in "class" | "enum" | "using"
                      or else (         its_Kind = "cdecl"
                               and then Attribute (Found, "storage") = "typedef");
            end;
         end;
      end the_Compiler_sizes;

      function Type_declared_by (the_Node : in Node_Pointer) return c_Type.view
      --
      --  The type of the module which a declaration makes, or null. A typedef in a class may be known to the model by its
      --  name alone, which another class may have too, so one which is not known by its name within its scope is followed
      --  to the type which it names.
      --
      is
         use type swig_Core.Pointers.Node_Pointer;

         Each : Node_Pointer := the_Node;
      begin
         for Unused in 1 .. 64     -- How far one typedef may lead to another ('typedef struct foo foo;' leads nowhere).
         loop
            declare
               its_Name : constant unbounded_String := +(Scope_of (Each) & plain_Name (Each));
               the_Type : constant String           := Attribute (Each, "type");
               Scope    : constant Symtab_Pointer   := Symbols_about (Each);
            begin
               if Self.swig_type_Map_of_c_type.contains (its_Name)
               then
                  return Self.swig_type_Map_of_c_type.Element (its_Name);

               elsif     Attribute (Each, "storage") /= "typedef"
                 or else Attribute (Each, "decl")    /= ""
               then
                  return null;
               end if;

               Each := Swig_symbol_clookup (const_String (-the_Type), Scope);

               if Each = null
               then
                  return (if Self.swig_type_Map_of_c_type.contains (+the_Type) then Self.swig_type_Map_of_c_type.Element (+the_Type)
                                                                               else null);
               end if;
            end;
         end loop;

         return null;
      end Type_declared_by;

      function Type_named (type_Name : in String) return c_Type.view
      --
      --  The type of the module which a name is, or null: that of the declaration which the name stands for, or, where the
      --  core knows none, as it is written, and then within the scope and each scope which holds that one. (Until
      --  2026-12-20 the name was sought as it is written first, so that 'num', in a namespace which declares one, was
      --  the 'num' which is declared outside it.)
      --
      is
         use type swig_Core.Pointers.Node_Pointer;

         Name   : constant String  := (if         type_Name'Length > 2
                                         and then type_Name (type_Name'First .. type_Name'First + 1) = "::"
                                       then type_Name (type_Name'First + 2 .. type_Name'Last)
                                       else type_Name);
         Found  : constant Node_Pointer := (if Self.in_cpp_Mode then Declaration_of (Self, type_Name) else null);
         Within : unbounded_String := +Scope;
      begin
         if         Found /= null
           and then Type_declared_by (Found) /= null
         then
            return Type_declared_by (Found);
         end if;

         if Self.swig_type_Map_of_c_type.contains (+Name)
         then
            return Self.swig_type_Map_of_c_type.Element (+Name);
         end if;

         while Length (Within) > 0
         loop
            if Self.swig_type_Map_of_c_type.contains (Within & Name)
            then
               return Self.swig_type_Map_of_c_type.Element (Within & Name);
            end if;

            declare     -- The scope which holds this one: 'a::b::' is within 'a::'.
               Outer : constant Natural := (if Length (Within) <= 2 then 0
                                            else Index (Within, "::", From => Length (Within) - 2, Going => ada.Strings.Backward));
            begin
               Within := (if Outer = 0 then null_unbounded_String else unbounded_Slice (Within, 1, Outer + 1));
            end;
         end loop;

         return null;
      end Type_named;

      function Type_of (type_Name : in String) return a_type_Meaning
      --
      --  What a name is where it is that of a type of the module.
      --
      is
         the_Type : constant c_Type.view := Type_named (type_Name);
      begin
         return (if the_Type = null then (Kind => not_a_Type, its_Type => an_int)
                                    else standard_Type_of (the_Type));
      end Type_of;

      function Key_of_Name (the_Name : in String) return String
      --
      --  That by which the known values have what the name stands for ('note_the_Value'), or "" where the core knows no
      --  declaration of the name. The names of C have no scopes.
      --
      --  A literal may be named through its enumeration, or a typedef of that, though it is no scope ('Colour::Red'), of
      --  which the core knows nothing.
      --
      --  A macro may name a member of a class by its name alone ('#define BOTH (FIRST | SECOND)'), as it is to be used
      --  within the class. It is that of the one scope which has the name, where one alone has.
      --
      is
         use type swig_Core.Pointers.Node_Pointer;

         Found  : constant Node_Pointer := (if Self.in_cpp_Mode then Declaration_of (Self, the_Name) else null);
         Colons : constant Natural      := ada.Strings.fixed.Index (the_Name, "::", Going => ada.Strings.Backward);
      begin
         if Found /= null
         then
            return Scope_of (Found) & plain_Name (Found);

         elsif      Self.in_cpp_Mode
           and then Colons > the_Name'First
         then
            declare
               Holder : constant Node_Pointer
                 := Swig_symbol_clookup_resolve_typedef (const_String (-the_Name (the_Name'First .. Colons - 1)), seeking_Scope (Self));
            begin
               return (if         Holder /= null
                         and then Attribute (Holder, "nodeType") = "enum"
                         and then first_Child (Holder) /= null
                       then Scope_of (first_Child (Holder)) & the_Name (Colons + 2 .. the_Name'Last)
                       else "");
            end;

         elsif      Self.scope_of_a_Name_alone.contains (+the_Name)
           and then (        not Self.in_cpp_Mode
                     or else Attribute (Self.current_c_Node, "nodeType") = "constant")
         then
            return to_String (Self.scope_of_a_Name_alone.Element (+the_Name)) & the_Name;
         end if;

         return "";
      end Key_of_Name;

      function is_a_Function (the_Name : in String) return Boolean
      --
      --  Whether the name is that of a function, or of a template of one, where the constant is declared.
      --
      is
         use type swig_Core.Pointers.Node_Pointer,
                  DOHs.Pointers.DOH_Pointer,
                  interfaces.C.int;

         Found : constant Node_Pointer := Declaration_of (Self, the_Name);
      begin
         return          Found /= null
                and then Attribute (Found, "storage") /= "typedef"
                and then get_Attribute (Found, "decl") /= null
                and then SwigType_isFunction (SwigType_Pointer (get_Attribute (Found, "decl"))) /= 0;
      end is_a_Function;

      function Size_of_Type (type_Name : in String) return Natural
      --
      --  The size of a type of the module which is no standard type of numbers ('sizeof (colour)', of an enumeration;
      --  'sizeof (ref_t)', of a typedef of a pointer), or 0 where the model does not say it. (Until 2026-12-18 the
      --  evaluator was told of no such size, and a constant of one was not worked out.)
      --
      --  A type which is written with its keyword ('sizeof (enum shade)') is sought by its name. (Until 2026-12-18
      --  it was sought with the keyword, and was not found.)
      --
      --  That of a type of the standard library which the tool is not shown is known where a member of it would keep its
      --  storage ('sizeof (std::error_code)', the length of a member of Boost's 'error_code'; 2026-12-20).
      --
      is
         Named    : constant String  := less_its_Keyword (type_Name);
         the_Size : constant Natural := Bytes_of (Type_named (Named));
      begin
         if         the_Size = 0
           and then stand_In
           and then the_Compiler_sizes (Named)
         then
            stood_In := True;
            return 1;

         elsif      the_Size = 0
           and then Self.in_cpp_Mode
         then
            return Bytes_of_the_standard_Library (SwigType_Pointer (to_Doh (Named)), seeking_Scope (Self));
         end if;

         return the_Size;
      end Size_of_Type;

      function Size_of_Object (the_Text : in String) return Natural
      --
      --  The size of the variable which a name stands for, or of an element of it ('buffer', 'table [0]'), or 0 where the
      --  text is neither or the size is not known. That of a class, or of an array of them, stands in as that of a type does.
      --
      is
         use type swig_Core.Pointers.Node_Pointer,
                  DOHs.Pointers.DOH_Pointer,
                  interfaces.C.int;

         Bracket : constant Natural      := ada.Strings.fixed.Index (the_Text, "[");
         Name    : constant String       := ada.Strings.fixed.Trim ((if Bracket = 0 then the_Text
                                                                                    else the_Text (the_Text'First .. Bracket - 1)), ada.Strings.Both);
         is_Name : constant Boolean      :=          Name /= ""
                                            and then Name (Name'First) not in '0' .. '9'
                                            and then (for all Each of Name => Each in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_' | ':');
         Found   : constant Node_Pointer := (if is_Name then Declaration_of (Self, Name) else null);
         Depth   :          Natural      := 0;
         Reached :          Natural      := 0;     -- How many elements are chosen ('table [0] [1]').


         function Size_of_Operand return Natural
         --
         --  That of any other operand whose type the parser works out ('(table) [0]', 'table [0].width', '*next'), where it is
         --  a number, a pointer, or an array of either. (Until 2026-12-20 it was not asked.)
         --
         is
            use type swig_Core.Pointers.SwigType_Pointer;

            function swig4ada_type_of_an_operand (the_Operand : in interfaces.C.Strings.chars_Ptr;
                                                  Purpose     : in interfaces.C.int;
                                                  the_Scope   : in swig_Core.Pointers.Symtab_Pointer) return SwigType_Pointer with Import, Convention => C;

            the_Operand : interfaces.C.Strings.chars_Ptr := interfaces.C.Strings.new_String (the_Text);
            the_Type    : constant SwigType_Pointer      := swig4ada_type_of_an_operand (the_Operand, Character'Pos ('S'), seeking_Scope (Self));
            Elements    : Natural                        := 1;
         begin
            interfaces.C.Strings.free (the_Operand);

            if the_Type = null
            then
               return 0;
            end if;

            while SwigType_isarray (the_Type) /= 0
            loop
               Elements := Elements * array_Dimension (Self, the_Type, 0);

               declare
                  Unused : constant swig_Core.Pointers.String_Pointer := SwigType_pop (the_Type) with Unreferenced;
               begin
                  null;
               end;
            end loop;

            if        SwigType_ispointer         (the_Type) /= 0
              or else SwigType_isfunctionpointer (the_Type) /= 0
            then
               return Elements * (system.Address'Size / system.storage_Unit);
            end if;

            declare
               its_Name : constant String         := less_its_Keyword (+doh_Item (SwigType_strip_qualifiers (the_Type)));
               Standard : constant a_type_Meaning := standard_Type (its_Name);
            begin
               return Elements * (if Standard.Kind = a_known_Type then Bytes (Standard.its_Type)
                                                                  else Bytes_of (Type_named (its_Name)));
            end;
         end Size_of_Operand;

      begin
         if        Found = null
           or else Attribute (Found, "nodeType") /= "cdecl"
           or else Attribute (Found, "storage")   = "typedef"
         then
            return Size_of_Operand;
         end if;

         if Bracket /= 0
         then
            for Each in Bracket .. the_Text'Last
            loop
               if    the_Text (Each) = '['
               then
                  Depth := Depth + 1;

               elsif the_Text (Each) = ']'
               then
                  Depth := Depth - 1;

                  if Depth = 0
                  then
                     Reached := Reached + 1;
                  end if;

               elsif      Depth = 0
                 and then the_Text (Each) /= ' '
               then
                  return Size_of_Operand;     -- Some other expression ('table [0].width').
               end if;
            end loop;
         end if;

         declare
            the_Type : constant SwigType_Pointer := SwigType_Pointer (to_Doh (Attribute (Found, "decl") & Attribute (Found, "type")));

            procedure take_off_the_First
            is
               Unused : constant swig_Core.Pointers.String_Pointer := SwigType_pop (the_Type) with Unreferenced;
            begin
               null;
            end take_off_the_First;

            Elements : Natural := 1;
         begin
            if        SwigType_isreference        (the_Type) /= 0
              or else SwigType_isrvalue_reference (the_Type) /= 0
            then
               take_off_the_First;
            end if;

            for Each in 1 .. Reached
            loop
               if         SwigType_isarray   (the_Type) = 0
                 and then SwigType_ispointer (the_Type) = 0
               then
                  return 0;
               end if;

               take_off_the_First;
            end loop;

            while SwigType_isarray (the_Type) /= 0
            loop
               Elements := Elements * array_Dimension (Self, the_Type, 0);
               take_off_the_First;
            end loop;

            if        SwigType_ispointer         (the_Type) /= 0
              or else SwigType_isfunctionpointer (the_Type) /= 0
            then
               return Elements * (system.Address'Size / system.storage_Unit);
            end if;

            declare
               its_Name  : constant String         := less_its_Keyword (+doh_Item (SwigType_strip_qualifiers (the_Type)));
               Standard  : constant a_type_Meaning := standard_Type (its_Name);
               its_Size  : constant Natural        := (if Standard.Kind = a_known_Type then Bytes (Standard.its_Type)
                                                                                       else Bytes_of (Type_named (its_Name)));
            begin
               if         its_Size = 0
                 and then Elements > 0
                 and then stand_In
                 and then Swig_symbol_clookup (const_String (-Name), Swig_symbol_global_scope) = Found
               then
                  stood_In := True;
                  return 1;
               end if;

               return Elements * its_Size;
            end;
         end;

      exception
         when Constraint_Error =>     -- A length is not worked out.
            return 0;
      end Size_of_Object;

   begin
      --  A real number is of the type which its suffix says, which the scanner of the core leaves on it (a local
      --  change, 2026-11-28). Until then the core took the suffix off a 'long double', and said only that the whole
      --  value was one, so every real number of such a value was read as a 'long double': 'const long double m = 0.1
      --  + 1.0L;' was given the sum of two of them, which is not the sum of a 'double' and one.
      --
      stood_In := False;

      return Value_of (the_Expression, Self.known_Values, Scope, Type_of'Access,
                       is_Cpp         => Self.in_cpp_Mode,
                       Size_of_Type   => Size_of_Type'Access,
                       Size_of_Object => Size_of_Object'Access,
                       is_a_Function  => is_a_Function'Access,
                       Key_of_Name    => Key_of_Name'Access,
                       of_a_Pointer   => of_a_Pointer);
   end evaluated;



   function Value_of (Self : access Item;   the_Expression : in String) return c_Expressions.a_Value
   is
      Unused : Boolean;
   begin
      return evaluated (Self, the_Expression, stand_In => False, stood_In => Unused);
   end Value_of;



   function c_Name_of (the_Standard : in c_Expressions.a_standard_Type) return String
   is
      use c_Expressions;
   begin
      return (case the_Standard
              is
                 when a_bool                => "bool",
                 when a_char                => "char",
                 when a_signed_char         => "signed char",
                 when an_unsigned_char      => "unsigned char",
                 when a_short               => "short",
                 when an_unsigned_short     => "unsigned short",
                 when an_int                => "int",
                 when an_unsigned_int       => "unsigned int",
                 when a_long                => "long",
                 when an_unsigned_long      => "unsigned long",
                 when a_long_long           => "long long",
                 when an_unsigned_long_long => "unsigned long long",
                 when an_int128             => "__int128",
                 when an_unsigned_int128    => "unsigned __int128",
                 when a_float               => "float",
                 when a_double              => "double",
                 when a_long_double         => "long double");
   end c_Name_of;


   function underlying_Type_of (the_Enumeration : in c_Type.view) return c_Expressions.a_standard_Type
   is
      use c_Expressions;

      is_Unsigned : constant Boolean := the_Enumeration.enum_is_Unsigned;
   begin
      return (case the_Enumeration.enum_Size
              is
                 when 8      => (if is_Unsigned then an_unsigned_char      else a_signed_char),
                 when 16     => (if is_Unsigned then an_unsigned_short     else a_short),
                 when 64     => (if is_Unsigned then an_unsigned_long_long else a_long_long),
                 when others => (if is_Unsigned then an_unsigned_int       else an_int));
   end underlying_Type_of;


   function Type_less_its_Sizes (Self : access Item;   the_Expression : in String) return c_Expressions.a_type_Meaning
   is
      use c_Expressions;

      stood_In  : Boolean;
      the_Value : a_Value;
   begin
      the_Value := evaluated (Self, the_Expression, stand_In => True, stood_In => stood_In);

      return (if stood_In then (Kind => a_known_Type, its_Type => the_Value.its_Type)
                          else (Kind => not_a_Type,   its_Type => an_int));
   exception
      when Constraint_Error =>     -- It is not worked out for another reason.
         return (Kind => not_a_Type, its_Type => an_int);
   end Type_less_its_Sizes;


   function Value_of (Self : access Item;   the_Expression : in String;
                                            of_Type        : in c_Type.view) return c_Expressions.a_Value
   is
      use c_Expressions;

      the_Declared : constant a_type_Meaning := standard_Type_of (of_Type);
   begin
      if the_Declared.Kind /= a_known_Type
      then
         raise Constraint_Error with "The type is no standard number.";
      end if;

      return converted (Value_of (Self, the_Expression), the_Declared.its_Type);
   end Value_of;


   function Address_of (Self : access Item;   the_Expression : in String;
                                              noted_as       : in String := "") return gmp.discrete.Integer
   is
      Unused    : Boolean;
      the_Value : constant c_Expressions.a_Value := evaluated (Self, the_Expression, stand_In     => False,
                                                                                     stood_In     => Unused,
                                                                                     of_a_Pointer => True);
   begin
      if not c_Expressions.is_Integer (the_Value)
      then
         raise Constraint_Error with "'" & the_Expression & "' is no address.";
      end if;

      if noted_as /= ""
      then
         declare
            the_Address : c_Expressions.a_Value := c_Expressions.to_Value (the_Value.Whole,
                                                                           of_Type => c_Expressions.an_unsigned_long);
         begin
            the_Address.is_an_Address := True;     -- A null pointer is written as a number ('0').
            note_the_Value (Self, noted_as, the_Address);
         end;
      end if;

      return the_Value.Whole;
   end Address_of;


   function integer_Value_of (Self : access Item;   the_Expression : in String) return gmp.discrete.Integer
   is
      the_Value : constant c_Expressions.a_Value := Value_of (Self, the_Expression);
   begin
      if not c_Expressions.is_Integer (the_Value)
      then
         raise Constraint_Error with "'" & the_Expression & "' is no integer.";
      end if;

      return the_Value.Whole;
   end integer_Value_of;


   function declared_Integer_of (Self : access Item;   the_Expression : in String) return gmp.discrete.Integer
   is
      use type interfaces.C.int,
               swig_Core.Pointers.Symtab_Pointer;
   begin
      return integer_Value_of (Self, the_Expression);

   exception
      when Constraint_Error =>
         declare
            use type doh_Item;

            Sought : constant doh_Item := (if   Self.in_cpp_Mode
                                           then Value_of_an_Argument (doh_Item (to_Doh (the_Expression)), doh_Item (to_Doh ("long")),
                                                                      doh_Item (seeking_Scope (Self)),
                                                                      doh_Item (Swig_symbol_global_scope))
                                           else doh_Item' (null));
         begin
            if Sought = null
            then
               raise;
            end if;

            return integer_Value_of (Self, String'(+Sought));
         end;
   end declared_Integer_of;


   function Type_of_the_Literals (the_Enumeration : in Node_Pointer) return c_Expressions.a_type_Meaning
   --
   --  What gives the value of a literal notes the type of its enumeration on the node of that.
   --
   is
      use type Node_Pointer;

      the_Literal : Node_Pointer := first_Child (the_Enumeration);
   begin
      while      the_Literal /= null
        and then Attribute (the_Literal, "nodeType") /= "enumitem"
      loop
         the_Literal := next_Sibling (the_Literal);
      end loop;

      if the_Literal = null
      then
         return (Kind => c_Expressions.not_a_Type, others => <>);
      end if;

      declare
         the_Scope : constant doh_Item := doh_Item (Symbols_about (the_Literal));
         Unused    : constant doh_Item := Value_of_an_Argument (doh_Item (to_Doh (Attribute (the_Literal, "name"))),
                                                                doh_Item (to_Doh ("auto")),
                                                                the_Scope, the_Scope) with Unreferenced;
         the_Type  : constant String   := Attribute (the_Enumeration, "ada:type_of_literals");
      begin
         if the_Type = ""
         then
            return (Kind => c_Expressions.not_a_Type, others => <>);
         end if;

         return (Kind     => c_Expressions.a_known_Type,
                 its_Type => c_Expressions.an_integer_Type'Value (the_Type));
      end;
   end Type_of_the_Literals;


   function array_Dimension (Self : access Item;   the_Array : in SwigType_Pointer;
                                                   Which     : in interfaces.C.int) return Integer
   --
   --  The text of it is taken as the core keeps it, by which the values are known ('Pool<(8)>::count'). (Until 2026-12-20 it
   --  was that of 'SwigType_array_getdim', which gives the name of an instance as C++ has it, 'Pool< 8 >::count', so a length
   --  which a member of an instance gives was not worked out, with warning 863.)
   --
   is
      the_Rest : constant SwigType_Pointer := SwigType_Pointer (to_Doh (String'(+doh_Item (the_Array))));     -- A copy.
   begin
      for Each in 1 .. Which
      loop
         declare
            Unused : constant swig_Core.Pointers.String_Pointer := SwigType_pop (the_Rest) with Unreferenced;
         begin
            null;
         end;
      end loop;

      return Integer (gmp.discrete.Value (declared_Integer_of (Self, String'(+doh_Item (SwigType_parm (the_Rest))))));
   end array_Dimension;


   procedure note_the_Value (Self : access Item;   Name      : in String;
                                                   the_Value : in c_Expressions.a_Value;
                                                   Scope     : in String)
   is
      use c_Expressions;
      use type gmp.discrete.Integer,
               interfaces.C.long_double;

      several_Scopes : constant String := "several scopes ";     -- Which no scope is called, so nothing is known by it.
   begin
      Self.known_Values.include (+(Scope & Name), the_Value);

      if not Self.scope_of_a_Name_alone.contains (+Name)
      then
         Self.scope_of_a_Name_alone.insert (+Name, +Scope);
         return;
      end if;

      declare
         the_Key : constant unbounded_String := Self.scope_of_a_Name_alone.Element (+Name) & Name;
      begin
         if         Self.known_Values.contains (the_Key)
           and then (        Self.known_Values.Element (the_Key).Whole /= the_Value.Whole
                     or else Self.known_Values.Element (the_Key).Real  /= the_Value.Real)
         then
            Self.scope_of_a_Name_alone.replace (+Name, +several_Scopes);
         end if;
      end;
   end note_the_Value;


   procedure note_the_Value (Self : access Item;   Name      : in String;
                                                   the_Value : in c_Expressions.a_Value)
   is
   begin
      note_the_Value (Self, Name, the_Value, Scope => current_Scope (Self));
   end note_the_Value;


   ----------------------------
   --- Arguments of a Template
   --

   function Value_of_an_Argument (the_Argument : in doh_Item;   Declared       : in doh_Item;
                                  Scope        : in doh_Item;   Declared_Scope : in doh_Item) return doh_Item
   is separate;

end ada_Language.c_expression_Resolver;
