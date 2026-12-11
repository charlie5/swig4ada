with
     swig_Core.Binding,
     swig_Core.Pointers,
     DOHs.Pointers;


package body ada_Language.c_expression_Resolver
is
   use swig_Core.Binding,
       swig_Core.Pointers,
       DOHs.Pointers;


   function Scope_of (the_Node : in doh_Node) return String
   is
      use type swig_Core.Pointers.Node_Pointer;
      use type swig_Core.Pointers.Symtab_Pointer;
      use type DOHs.Pointers.DOH_Pointer;

      Each      : Node_Pointer := the_Node;
      the_Scope : Symtab_Pointer;
   begin
      --  A declaration names the scope which it is in. One which does not (a literal of an enumeration which is not
      --  public) is in the scope of what holds it: that which a class or a namespace has for its own declarations,
      --  or the one which an enumeration is in.
      --
      while Each /= null
      loop
         if get_Attribute (Each, "sym:symtab") /= null
         then
            the_Scope := Symtab_Pointer (get_Attribute (Each, "sym:symtab"));
            exit;
         end if;

         Each := parent_Node (Each);

         if         Each /= null
           and then get_Attribute (Each, "symtab") /= null
         then
            the_Scope := Symtab_Pointer (get_Attribute (Each, "symtab"));
            exit;
         end if;
      end loop;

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


   function current_Scope (Self : access Item) return String
   is
      use type swig_Core.Pointers.Node_Pointer;
   begin
      return (if Self.current_c_Node = null then "" else Scope_of (Self.current_c_Node));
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


   function Value_of (Self : access Item;   the_Expression : in String) return c_Expressions.a_Value
   is
      use c_Expressions;

      Scope : constant String := current_Scope (Self);

      function Type_of (type_Name : in String) return a_type_Meaning
      --
      --  What a name is where it is that of a type of the module, which is sought as it is written, and then within
      --  the scope and each scope which holds that one.
      --
      is
         Name   : constant String  := (if         type_Name'Length > 2
                                         and then type_Name (type_Name'First .. type_Name'First + 1) = "::"
                                       then type_Name (type_Name'First + 2 .. type_Name'Last)
                                       else type_Name);
         Within : unbounded_String := +Scope;
      begin
         if Self.swig_type_Map_of_c_type.contains (+Name)
         then
            return standard_Type_of (Self.swig_type_Map_of_c_type.Element (+Name));
         end if;

         while Length (Within) > 0
         loop
            if Self.swig_type_Map_of_c_type.contains (Within & Name)
            then
               return standard_Type_of (Self.swig_type_Map_of_c_type.Element (Within & Name));
            end if;

            declare     -- The scope which holds this one: 'a::b::' is within 'a::'.
               Outer : constant Natural := (if Length (Within) <= 2 then 0
                                            else Index (Within, "::", From => Length (Within) - 2, Going => ada.Strings.Backward));
            begin
               Within := (if Outer = 0 then null_unbounded_String else unbounded_Slice (Within, 1, Outer + 1));
            end;
         end loop;

         return (Kind => not_a_Type, its_Type => an_int);
      end Type_of;

   begin
      --  A real number is of the type which its suffix says, which the scanner of the core leaves on it (a local
      --  change, 2026-11-28). Until then the core took the suffix off a 'long double', and said only that the whole
      --  value was one, so every real number of such a value was read as a 'long double': 'const long double m = 0.1
      --  + 1.0L;' was given the sum of two of them, which is not the sum of a 'double' and one.
      --
      return Value_of (the_Expression, Self.known_Values, Scope, Type_of'Access,
                       is_Cpp => Self.in_cpp_Mode);
   end Value_of;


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


   procedure note_the_Value (Self : access Item;   Name      : in String;
                                                   the_Value : in c_Expressions.a_Value;
                                                   Scope     : in String)
   is
   begin
      Self.known_Values.include (+(Scope & Name), the_Value);

      if Scope = ""
      then   -- The name alone is its own now.
         Self.scope_of_a_Name_alone.exclude (+Name);

      elsif not Self.known_Values.contains (+Name)
      then
         Self.known_Values         .insert (+Name, the_Value);
         Self.scope_of_a_Name_alone.insert (+Name, +Scope);

      elsif      Self.scope_of_a_Name_alone.contains (+Name)
        and then Self.scope_of_a_Name_alone.Element  (+Name) = Scope
      then   -- It gave the name alone its value, and is kept again: a literal of an enumeration, once its enumeration is whole.
         Self.known_Values.replace (+Name, the_Value);
      end if;
   end note_the_Value;


   procedure note_the_Value (Self : access Item;   Name      : in String;
                                                   the_Value : in c_Expressions.a_Value)
   is
   begin
      note_the_Value (Self, Name, the_Value, Scope => current_Scope (Self));
   end note_the_Value;

end ada_Language.c_expression_Resolver;
