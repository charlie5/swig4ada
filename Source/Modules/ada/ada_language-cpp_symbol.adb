separate (ada_Language)


function cpp_Symbol (Self : access Item;   qualified_Name : in String;   Suffix           : in String;
                                                                      of_its_type_Info : in Boolean := False;
                                                                      is_of_the_standard_Library : in Boolean := False) return String
--
--  The symbol which C++ gives a variable or the destructor of a class, from its name as the core has it, or "" where
--  it cannot be made ('cpp_Mangling.Symbol').
--
--  With 'of_its_type_Info' the name is that of a class, and the symbol is that of its type information, by which an
--  exception of Ada stands for the class where C++ throws it ('cpp_Mangling.type_Info_Symbol'): the suffix is not
--  asked. 'is_of_the_standard_Library' is then whether the class is one which the standard library declares by
--  that name, which the library file that declares it says.
--
--  The name of an instance of a template says its arguments alone ('Ring<(8)>', 'Flag<(true)>'). The symbol says the
--  type of each which is a value, and that is the type which the template declares its parameter with, so it is found
--  here from the template: 'Ring<(8)>' of 'template <size_t N> struct Ring;' is 'Ring<((unsigned long)8)>' to the
--  maker of the symbol. So are the arguments which are not given, as the parameters have a default, those which are
--  of a pack, and what a typedef stands for.
--
--  (Until 2026-12-19 the name was given as the core has it: each number was taken for an 'int', 'true' and a literal
--  of an enumeration for the name of a type, and a typedef for a type of its own, so that a static member of such an
--  instance was imported by a symbol which no object has, with nothing said.)
--
is
   not_Made : exception;

   the_standard_Names : constant array (c_Expressions.a_standard_Type) of unbounded_String
     := [c_Expressions.a_bool                => +"bool",
         c_Expressions.a_char                => +"char",
         c_Expressions.a_signed_char         => +"signed char",
         c_Expressions.an_unsigned_char      => +"unsigned char",
         c_Expressions.a_short               => +"short",
         c_Expressions.an_unsigned_short     => +"unsigned short",
         c_Expressions.an_int                => +"int",
         c_Expressions.an_unsigned_int       => +"unsigned int",
         c_Expressions.a_long                => +"long",
         c_Expressions.an_unsigned_long      => +"unsigned long",
         c_Expressions.a_long_long           => +"long long",
         c_Expressions.an_unsigned_long_long => +"unsigned long long",
         c_Expressions.an_int128             => +"__int128",
         c_Expressions.an_unsigned_int128    => +"unsigned __int128",
         c_Expressions.a_float               => +"float",
         c_Expressions.a_double              => +"double",
         c_Expressions.a_long_double         => +"long double"];


   function typed_Name (the_Name : in String) return String;


   function typed_Type (the_Type : in String) return String
   --
   --  The type, through its typedefs, with the arguments of any instance which it names told as the symbol has them.
   --
   is
      Resolved : constant SwigType_Pointer := SwigType_typedef_resolve_all (SwigType_Pointer (to_Doh (the_Type)));
      Prefix   : constant String           := +doh_Item (SwigType_prefix (Resolved));     -- What it is a pointer, a reference or a 'const' of.
      the_Base : constant String           := +doh_Item (SwigType_base   (Resolved));
      Space    : constant Natural          := ada.Strings.fixed.Index (the_Base, " ");
      Name     : constant String           := (if         Space /= 0
                                                 and then the_Base (the_Base'First .. Space - 1) in "struct" | "class" | "union" | "enum"
                                               then the_Base (Space + 1 .. the_Base'Last)
                                               else the_Base);
      Standard : constant c_Expressions.a_type_Meaning := c_Expressions.standard_Type (Name);

      use type c_Expressions.a_type_Kind;
   begin
      if Name in   "wchar_t"  | "char8_t"  | "char16_t"  | "char32_t"      -- Each a type of its own to C++, which has a
                 | "_Float32" | "_Float64" | "_Float32x" | "_Float64x"     -- symbol of its own.
      then
         return Prefix & Name;

      elsif Standard.Kind = c_Expressions.a_known_Type
      then
         return Prefix & to_String (the_standard_Names (Standard.its_Type));
      else
         return Prefix & typed_Name (Name);
      end if;
   end typed_Type;


   function is_a_Value (the_Argument : in String) return Boolean
   --
   --  Whether an argument can be told for no type as it is written: a number, 'true', an expression, a literal of an
   --  enumeration.
   --
   is
      Found : constant Node_Pointer := (if the_Argument = "" then null
                                                             else Swig_symbol_clookup (const_String (to_Doh (the_Argument)), Swig_symbol_global_scope));
   begin
      return        the_Argument in "true" | "false" | "nullptr"
             or else (         the_Argument /= ""
                      and then the_Argument (the_Argument'First) not in 'a' .. 'z' | 'A' .. 'Z' | '_' | ':')
             or else (         Found /= null
                      and then Attribute (Found, "nodeType") = "enumitem");
   end is_a_Value;


   function typed_Value (the_Value : in String;   of_Type : in String) return String
   --
   --  The value of an argument with the type of its parameter ahead of it, as 'cpp_Mangling' reads one. Raises where
   --  it is none of an integer type or of an enumeration (a pointer, a reference), or is not worked out.
   --
   is
      use c_Expressions;
      use type DOH_Pointer;

      function the_Literal return Node_Pointer
      is (Swig_symbol_clookup (const_String (to_Doh (the_Value)), Swig_symbol_global_scope));

      function its_own_Type return String
      --
      --  That of the value itself, for a parameter which is 'auto'.
      --
      is
         Found : constant Node_Pointer := the_Literal;
      begin
         if         Found /= null
           and then Attribute (Found, "nodeType") = "enumitem"
         then
            declare
               Scope : constant String := (if DOH_Pointer (Swig_symbol_qualified (parent_Node (Found))) = null
                                           then ""
                                           else +doh_Item (Swig_symbol_qualified (parent_Node (Found))));
            begin
               return (if Scope = "" then "" else Scope & "::") & Attribute (parent_Node (Found), "name");
            end;
         end if;

         return to_String (the_standard_Names (Value_of (Self, the_Value).its_Type));
      end its_own_Type;

      Name     : constant String         := (if of_Type = "auto" then its_own_Type else of_Type);
      Standard : constant a_type_Meaning := standard_Type (Name);
   begin
      if Standard.Kind = a_known_Type
      then
         declare
            Converted_to_it : constant a_Value := converted (Value_of (Self, the_Value), Standard.its_Type);
         begin
            if not is_Integer (Converted_to_it)
            then
               raise not_Made;
            end if;

            return "(" & Name & ")" & Image (Converted_to_it.Whole);
         end;
      end if;

      if not Self.swig_type_Map_of_c_type.contains (+Name)
      then
         raise not_Made;
      end if;

      declare
         the_Type : constant c_Type.view := Self.swig_type_Map_of_c_type.Element (+Name);
         Number   : constant String      := (if c_Type."=" (the_Type.c_type_Kind, c_Type.Enum) then enum_Value (Self, the_Type, the_Value)
                                                                                               else "");
      begin
         if Number = ""
         then
            raise not_Made;
         end if;

         return "(" & Name & ")" & Number;
      end;
   end typed_Value;


   function typed_Arguments (the_Template : in String;   the_Arguments : in String) return String
   --
   --  The arguments ('(int,3)') of an instance of the template, each as the symbol has it.
   --
   is
      Template_Node   : constant Node_Pointer := Swig_symbol_clookup (const_String (to_Doh (the_Template)), Swig_symbol_global_scope);
      Scope           :          Symtab_Pointer;
      first_Parameter :          Node_Pointer;
      first_Argument  :          Node_Pointer;


      function Argument_for (the_Name : in String) return String
      --
      --  The type which is given for an earlier parameter of the template ('T', of 'template <class T, T Value>'), or
      --  "" where the name is that of none.
      --
      is
         Parameter : Node_Pointer := first_Parameter;
         Argument  : Node_Pointer := first_Argument;
      begin
         while    Parameter /= null
              and Argument  /= null
         loop
            if Attribute (Parameter, "name") = the_Name
            then
               return Attribute (Argument, "type");
            end if;

            Parameter := next_Sibling (Parameter);
            Argument  := next_Sibling (Argument);
         end loop;

         return "";
      end Argument_for;


      function as_Typed (the_Argument : in String;   Declared : in String) return String
      --
      --  An argument, of a parameter which is declared so: 'class', 'int', 'q(const).Colour', 'T'.
      --
      is
      begin
         if Declared in "class" | "typename"
         then
            if is_a_Value (the_Argument)     -- Of a parameter whose type the parser does not know.
            then
               raise not_Made;
            end if;

            return typed_Type (the_Argument);

         elsif      Declared'Length > 8
           and then Declared (Declared'First .. Declared'First + 7) = "template"     -- One which is a template itself, and is named alone.
         then
            return the_Argument;
         end if;

         declare
            its_Type : constant String := +doh_Item (SwigType_strip_qualifiers (SwigType_Pointer (to_Doh (Declared))));
            Given    : constant String := Argument_for (its_Type);
         begin
            return typed_Value (the_Argument,
                                of_Type => typed_Type (if Given /= ""
                                                       then Given
                                                       else +doh_Item (Swig_symbol_type_qualify (SwigType_Pointer (to_Doh (its_Type)), Scope))));
         end;
      end as_Typed;


      function declared_Type (Parameter : in Node_Pointer) return String
      --
      --  What a parameter is declared as. The parser takes a type which it does not know ('std::size_t', where its
      --  header is not read), and one which is itself a parameter ('T Value'), for a concept of C++ 20, and has the
      --  parameter as a 'typename' which that constrains. It notes there what was written.
      --
      is
         Declared : constant String := Attribute (Parameter, "type");

         use type c_Expressions.a_type_Kind;
      begin
         if         Attribute (Parameter, "constraint:unresolved") /= ""
           and then get_Attribute (Parameter, "constraint") /= null
         then
            declare
               Written : constant String := Attribute (Node_Pointer (get_Attribute (Parameter, "constraint")), "type");
            begin
               if        Argument_for (Written) /= ""
                 or else c_Expressions.standard_Type (Written).Kind = c_Expressions.a_known_Type
               then
                  return (if Declared (Declared'First .. Declared'First + 1) = "v." then "v." else "") & Written;
               end if;
            end;
         end if;

         return Declared;
      end declared_Type;


      the_Result : unbounded_String;
      Parameter  : Node_Pointer;
      Argument   : Node_Pointer;

   begin
      if        Template_Node = null
        or else Attribute (Template_Node, "nodeType") /= "template"
      then
         raise not_Made;
      end if;

      Scope           := Symtab_Pointer (get_Attribute (Template_Node, "sym:symtab"));
      first_Parameter := get_Attribute (Template_Node, "templateparms");
      first_Argument  := Node_Pointer (Swig_symbol_template_defargs (Parm_Pointer (SwigType_function_parms (SwigType_Pointer (to_Doh (the_Arguments)), null)),
                                                                     Parm_Pointer (first_Parameter),
                                                                     Swig_symbol_global_scope,
                                                                     Scope));
      Parameter       := first_Parameter;
      Argument        := first_Argument;

      while Parameter /= null
      loop
         declare
            Declared : constant String  := declared_Type (Parameter);
            is_Pack  : constant Boolean := Declared'Length > 2 and then Declared (Declared'First .. Declared'First + 1) = "v.";
         begin
            if the_Result /= ""
            then
               append (the_Result, ",");
            end if;

            if is_Pack
            then
               append (the_Result, "{");

               while Argument /= null
               loop
                  append (the_Result, as_Typed (Attribute (Argument, "type"), Declared (Declared'First + 2 .. Declared'Last)));
                  Argument := next_Sibling (Argument);

                  if Argument /= null
                  then
                     append (the_Result, ",");
                  end if;
               end loop;

               append (the_Result, "}");

            elsif Argument = null
            then
               raise not_Made;
            else
               append (the_Result, as_Typed (Attribute (Argument, "type"), Declared));
               Argument := next_Sibling (Argument);
            end if;

            Parameter := next_Sibling (Parameter);
         end;
      end loop;

      if Argument /= null
      then
         raise not_Made;
      end if;

      return "(" & to_String (the_Result) & ")";
   end typed_Arguments;


   function typed_Name (the_Name : in String) return String
   --
   --  The name, with the arguments of each instance in it as the symbol has them.
   --
   is
      Sought     : unbounded_String;     -- The name up to the part in hand, as the core has it.
      the_Result : unbounded_String;
   begin
      for Each of cpp_Mangling.split (the_Name, "::")
      loop
         declare
            Open : constant Natural := ada.Strings.fixed.Index (Each, "<(");
         begin
            if Sought /= ""
            then
               append (Sought,     "::");
               append (the_Result, "::");
            end if;

            if Open = 0
            then
               append (the_Result, Each);

            elsif Each (Each'Last - 1 .. Each'Last) /= ")>"
            then
               raise not_Made;
            else
               append (the_Result,   Each (Each'First .. Open)
                                   & typed_Arguments (the_Template  => to_String (Sought) & Each (Each'First .. Open - 1),
                                                      the_Arguments => Each (Open + 1 .. Each'Last - 1))
                                   & ">");
            end if;

            append (Sought, Each);
         end;
      end loop;

      return to_String (the_Result);
   end typed_Name;

begin
   return (if of_its_type_Info then cpp_Mangling.type_Info_Symbol (typed_Name (qualified_Name), is_of_the_standard_Library)
                               else cpp_Mangling.Symbol           (typed_Name (qualified_Name), Suffix));

exception
   when not_Made | Constraint_Error =>
      return "";
end cpp_Symbol;
