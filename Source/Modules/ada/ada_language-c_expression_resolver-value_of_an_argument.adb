separate (ada_Language.c_expression_Resolver)


function Value_of_an_Argument (the_Argument : in doh_Item;   Declared       : in doh_Item;
                               Scope        : in doh_Item;   Declared_Scope : in doh_Item) return doh_Item
--
--  The parser calls this, so nothing is raised out of it, and nothing is asked of the model, which is not made yet.
--
is
   use c_Expressions;
   use type Node_Pointer;
   use type interfaces.C.int;

   deepest : constant := 64;     -- How far one name may lead to another ('const int a = a;' leads nowhere).

   type a_Kind is (of_Numbers, an_Enumeration, another_Type, no_Type, no_known_Type);     -- 'no_Type' is a function or a value.

   type a_Meaning is
      record
         Kind     : a_Kind          := no_known_Type;
         its_Type : a_standard_Type := an_int;
         is_Apart : Boolean         := False;     -- A type of its own to C++, which the evaluator has as another ('wchar_t').
         is_Fixed : Boolean         := True;      -- Not an enumeration which has no type of its own.
      end record;

   the_Values   : value_Maps.Map;            -- Those which are worked out, by the node of the name.
   is_not_Plain : Boolean := False;          -- The type of the argument may be none which the evaluator can say.


   function Place_of (the_Node : in Node_Pointer) return unbounded_String
   is (+system.storage_Elements.to_Integer (the_Node.all'Address)'Image);


   function Symbol (the_Name : in String;   Within : in Symtab_Pointer) return Node_Pointer
   is (Swig_symbol_clookup (const_String (to_Doh (the_Name)), Within));


   function has_its_own_Type (the_Enumeration : in Node_Pointer) return Boolean
   --
   --  Whether it is declared over a type, as one with a scope is, be it written ('enum class Depth : short') or not.
   --
   is (Attribute (the_Enumeration, "enumbase") /= "" or else Attribute (the_Enumeration, "scopedenum") /= "");


   function Type_of_the_Literals (the_Enumeration : in Node_Pointer;   Depth : in Natural) return an_integer_Type;
   --
   --  That which a literal of the enumeration, or a constant of it, is taken for in an expression which stands outside
   --  it: the type which it is declared over, or the first of 'int', 'unsigned', 'long' and 'unsigned long' which holds
   --  every literal ('None' of 'enum { None, All = 0xFFFFFFFF }' has no sign).


   function Meaning_of (the_Type : in String;   Within : in Symtab_Pointer;   Depth : in Natural) return a_Meaning
   --
   --  What a type is, as the core writes one, through its typedefs.
   --
   is
      Plain   : constant SwigType_Pointer := SwigType_strip_qualifiers (SwigType_Pointer (to_Doh (the_Type)));
      Written : constant String           := +doh_Item (Plain);
      Name    : constant String           := (if         Written'Length > 5
                                                and then Written (Written'First .. Written'First + 4) = "enum "
                                              then Written (Written'First + 5 .. Written'Last)
                                              else Written);
      Found   :          Node_Pointer;
   begin
      if Depth > deepest
      then
         raise Constraint_Error with "'" & the_Type & "' leads to no type.";

      elsif String'(+doh_Item (SwigType_prefix (Plain))) /= ""
      then   -- A pointer, a reference, an array or a function.
         return (Kind => another_Type, others => <>);
      end if;

      Found := Symbol (Name, Within);

      if Found = null
      then
         declare
            Standard : constant a_type_Meaning := standard_Type (if         Name'Length > 2
                                                                  and then Name (Name'First .. Name'First + 1) = "::"
                                                                then Name (Name'First + 2 .. Name'Last)
                                                                else Name);
         begin
            return (Kind     => (if Standard.Kind = a_known_Type then of_Numbers else no_known_Type),
                    its_Type => Standard.its_Type,
                    is_Apart => Name in "wchar_t" | "char8_t" | "char16_t" | "char32_t",
                    others   => <>);
         end;

      elsif Attribute (Found, "nodeType") in "enum" | "enumforward"
      then
         return (Kind     => an_Enumeration,
                 its_Type => Type_of_the_Literals (Found, Depth + 1),
                 is_Apart => True,
                 is_Fixed => has_its_own_Type (Found));

      elsif      Attribute (Found, "storage") = "typedef"
        and then Attribute (Found, "decl")    = ""
      then
         return Meaning_of (Attribute (Found, "type"), Symbols_about (Found), Depth + 1);

      elsif      Attribute (Found, "nodeType") = "enumitem"
        or else (         Attribute (Found, "nodeType") = "cdecl"
                 and then Attribute (Found, "storage") /= "typedef")
      then
         return (Kind => no_Type, others => <>);
      end if;

      return (Kind => another_Type, others => <>);
   end Meaning_of;


   function evaluated (the_Text    : in String;
                       Within      : in Symtab_Pointer;
                       Depth       : in Natural;
                       Enumeration : in Node_Pointer := null) return a_Value;
   --
   --  The value of an expression whose names are sought in the scope, and ahead of it among the literals of the
   --  enumeration, where it is the value of one of them.


   function its_own_Type (the_Enumeration : in Node_Pointer;   Depth : in Natural) return an_integer_Type
   is
      the_Base : constant String := Attribute (the_Enumeration, "enumbase");
   begin
      if the_Base = ""
      then
         return an_int;
      end if;

      return Meaning_of (the_Base, Symbols_about (the_Enumeration), Depth + 1).its_Type;
   end its_own_Type;


   function Place_within (the_Literal : in Node_Pointer) return unbounded_String
   is (Place_of (the_Literal) & " within");
   --
   --  Where 'the_Values' has the value which a literal has within its enumeration.


   procedure work_out_the_Literals (the_Enumeration : in Node_Pointer;   Depth : in Natural;   up_to : in Node_Pointer := null)
   --
   --  Gives 'the_Values' that which each literal has within the braces of its enumeration, in their order, as the value
   --  of one may name those ahead of it. It is there of the type of what it is given ('A = 1u' has no sign, and 'B = 'a''
   --  is a character), unless the enumeration has its own.
   --
   is
      is_its_own : constant Boolean         := has_its_own_Type (the_Enumeration);
      its_Type   : constant an_integer_Type := (if is_its_own then its_own_Type (the_Enumeration, Depth) else an_int);
      Previous   :          a_Value         := to_Value (-1, an_int);
      Each       :          Node_Pointer    := first_Child (the_Enumeration);

      use type gmp.discrete.Integer;
   begin
      while Each /= null
      loop
         if Attribute (Each, "nodeType") = "enumitem"
         then
            if the_Values.contains (Place_within (Each))
            then
               Previous := the_Values.Element (Place_within (Each));
            else
               if Attribute (Each, "enumvalue") /= ""
               then
                  Previous := evaluated (Attribute (Each, "enumvalue"), Symbols_about (Each), Depth + 1, the_Enumeration);
               else
                  declare
                     Next : constant gmp.discrete.Integer := Previous.Whole + gmp.discrete.to_Integer (1);
                  begin
                     Previous := (if holds (Previous.its_Type, Next) then to_Value (Next, Previous.its_Type)
                                                                     else to_Value (Next));
                  end;
               end if;

               if is_its_own
               then
                  Previous := converted (Previous, its_Type);
               end if;

               the_Values.insert (Place_within (Each), Previous);
            end if;
         end if;

         exit when Each = up_to;
         Each := next_Sibling (Each);
      end loop;
   end work_out_the_Literals;


   function Type_of_the_Literals (the_Enumeration : in Node_Pointer;   Depth : in Natural) return an_integer_Type
   is
      known_Type : constant String := "ada:type_of_literals";     -- An enumeration may have thousands, and be named as often.
   begin
      if has_its_own_Type (the_Enumeration)
      then
         return its_own_Type (the_Enumeration, Depth);

      elsif Attribute (the_Enumeration, known_Type) /= ""
      then
         return an_integer_Type'Value (Attribute (the_Enumeration, known_Type));

      elsif Attribute (the_Enumeration, "nodeType") /= "enum"
      then
         raise Constraint_Error with "The enumeration is not defined.";
      end if;

      work_out_the_Literals (the_Enumeration, Depth + 1);

      for the_Type in an_integer_Type range an_int .. an_unsigned_long
      loop
         declare
            Each      : Node_Pointer := first_Child (the_Enumeration);
            holds_All : Boolean      := True;
         begin
            while Each /= null and then holds_All
            loop
               holds_All :=         Attribute (Each, "nodeType") /= "enumitem"
                            or else holds (the_Type, the_Values.Element (Place_within (Each)).Whole);
               Each      := next_Sibling (Each);
            end loop;

            if holds_All
            then
               set_Attribute (the_Enumeration, known_Type, the_Type'Image);
               return the_Type;
            end if;
         end;
      end loop;

      raise Constraint_Error with "No type holds the literals of the enumeration.";
   end Type_of_the_Literals;


   function Value_of_Literal (the_Literal : in Node_Pointer;   Depth : in Natural) return a_Value
   --
   --  As it is outside its enumeration.
   --
   is
      its_Enumeration : constant Node_Pointer := parent_Node (the_Literal);
   begin
      if its_Enumeration = null
      then
         raise Constraint_Error with "The enumeration of a literal is not whole.";
      end if;

      work_out_the_Literals (its_Enumeration, Depth + 1, up_to => the_Literal);

      return converted (the_Values.Element (Place_within (the_Literal)),
                        Type_of_the_Literals (its_Enumeration, Depth + 1));
   end Value_of_Literal;


   function evaluated (the_Text    : in String;
                       Within      : in Symtab_Pointer;
                       Depth       : in Natural;
                       Enumeration : in Node_Pointer := null) return a_Value
   is
      function Value_of_Constant (the_Constant : in Node_Pointer) return a_Value
      --
      --  That which it is declared with, of its type. The names of it are sought where it is declared.
      --
      is
         its_Scope : constant Symtab_Pointer := Symbols_about (the_Constant);
         the_Type  : constant String         := Attribute (the_Constant, "type");
         Worked    : constant a_Value        := evaluated (Attribute (the_Constant, "value"), its_Scope, Depth + 1);
         Meaning   :          a_Meaning;
      begin
         if String'(+doh_Item (SwigType_strip_qualifiers (SwigType_Pointer (to_Doh (the_Type))))) = "auto"
         then
            return Worked;
         end if;

         Meaning := Meaning_of (the_Type, its_Scope, Depth + 1);

         case Meaning.Kind
         is
            when of_Numbers =>
               is_not_Plain := is_not_Plain or else Meaning.is_Apart;
               return converted (Worked, Meaning.its_Type);

            when an_Enumeration =>
               is_not_Plain := True;
               return converted (Worked, Meaning.its_Type);

            when others =>
               raise Constraint_Error with "A constant is of a type which is not known.";
         end case;
      end Value_of_Constant;


      function is_a_Constant (the_Node : in Node_Pointer) return Boolean
      is (         Attribute (the_Node, "nodeType") = "cdecl"
          and then Attribute (the_Node, "storage") /= "typedef"
          and then Attribute (the_Node, "decl")     = ""
          and then Attribute (the_Node, "value")   /= ""
          and then (        SwigType_isconst (SwigType_Pointer (get_Attribute (the_Node, "type"))) /= 0
                    or else ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "constexpr") /= 0));


      function Value_of_Name (the_Name : in String;   is_Found : out Boolean) return a_Value
      is
         Found : Node_Pointer := (if Enumeration = null then null else first_Child (Enumeration));
      begin
         is_Found := False;

         while Found /= null
         loop
            exit when         Attribute (Found, "nodeType") = "enumitem"
                     and then Attribute (Found, "name")     = the_Name;

            Found := next_Sibling (Found);
         end loop;

         if Found /= null
         then   -- A literal ahead of the one whose value this is.
            work_out_the_Literals (Enumeration, Depth + 1, up_to => Found);
            is_Found     := True;
            is_not_Plain := True;
            return the_Values.Element (Place_within (Found));
         end if;

         Found := Symbol (the_Name, Within);

         if Found = null
         then
            return to_Value (0, an_int);

         elsif the_Values.contains (Place_of (Found))
         then
            is_Found := True;
            return the_Values.Element (Place_of (Found));

         elsif Attribute (Found, "nodeType") = "enumitem"
         then
            is_Found     := True;
            is_not_Plain := True;
            the_Values.insert (Place_of (Found), Value_of_Literal (Found, Depth));

         elsif is_a_Constant (Found)
         then
            is_Found := True;
            the_Values.insert (Place_of (Found), Value_of_Constant (Found));

         else
            return to_Value (0, an_int);
         end if;

         return the_Values.Element (Place_of (Found));
      end Value_of_Name;


      function Type_of (type_Name : in String) return a_type_Meaning
      --
      --  The evaluator leaves a value as it is in a cast to a type of which it knows no more. What is worked out here
      --  says which class an instance is, so a cast to a class, or to a type which is not known, is refused: it may
      --  give any number. So is one to an enumeration with no type of its own, which C++ leaves undefined where the
      --  number is beyond the literals. A cast to 'void' gives none, and only a comma may follow it ('((void) 0, true)').
      --
      is
         Meaning : constant a_Meaning := (if type_Name = "void" then (Kind => another_Type, others => <>)
                                                                else Meaning_of (type_Name, Within, Depth + 1));
      begin
         if type_Name = "void"
         then
            return (an_unknown_Type, an_int);
         end if;

         case Meaning.Kind
         is
            when of_Numbers =>
               is_not_Plain := is_not_Plain or else Meaning.is_Apart;
               return (a_known_Type, Meaning.its_Type);

            when no_Type =>     -- The call of a function ('twice (3)'), which is not worked out.
               return (not_a_Type, an_int);

            when an_Enumeration =>
               if Meaning.is_Fixed
               then
                  is_not_Plain := True;
                  return (a_known_Type, Meaning.its_Type);
               end if;

            when others =>
               null;
         end case;

         raise Constraint_Error with "What a cast to '" & type_Name & "' gives is not known.";
      end Type_of;

      Nothing : value_Maps.Map;

   begin
      if Depth > deepest
      then
         raise Constraint_Error with "'" & the_Text & "' has no end.";
      end if;

      return Value_of (the_Text, Nothing,
                       Type_of       => Type_of'Access,
                       Value_of_Name => Value_of_Name'Access);
   end evaluated;


   function Digits_of (the_Value : in a_Value;   Suffix : in String := "") return String
   --
   --  A number as C++ takes it: one which no 'long' holds has no sign, and the least of them cannot be written.
   --
   is
   begin
      if         is_Signed (the_Value.its_Type)
        and then not holds (a_long, the_Value.Whole)
      then
         raise Constraint_Error with "The number is beyond 'long'.";

      elsif Image (the_Value) = "-9223372036854775808"
      then
         raise Constraint_Error with "The number has no literal.";
      end if;

      return Image (the_Value) & (if         Suffix = ""
                                    and then not holds (a_long, the_Value.Whole)
                                  then "UL"
                                  else Suffix);
   end Digits_of;


   function Truth_of (the_Value : in a_Value) return String
   is (if Image (the_Value) = "0" then "false" else "true");


   function written (the_Value : in a_Value) return String
   --
   --  As an argument of its type is written.
   --
   is
   begin
      case an_integer_Type (the_Value.its_Type)
      is
         when a_bool =>
            return Truth_of (the_Value);

         when a_char | a_signed_char | an_unsigned_char =>
            for Each in Character range '0' .. 'z'
            loop
               if         Each in '0' .. '9' | 'A' .. 'Z' | 'a' .. 'z'
                 and then Image (the_Value) = ada.Strings.fixed.Trim (Character'Pos (Each)'Image, ada.Strings.Both)
               then
                  return "'" & Each & "'";
               end if;
            end loop;

            return Digits_of (the_Value);

         when others =>
            return Digits_of (the_Value);
      end case;
   end written;


   the_Text     : constant String := +the_Argument;
   the_Declared : constant String := +Declared;
   Parameter    :          a_Meaning;
   the_Value    :          a_Value;

begin
   if the_Declared /= "auto"
   then
      Parameter := Meaning_of (the_Declared, Symtab_Pointer (Declared_Scope), Depth => 0);

      if Parameter.Kind in an_Enumeration | another_Type | no_Type
      then
         return null;
      end if;
   end if;

   the_Value := evaluated (the_Text, Symtab_Pointer (Scope), Depth => 0);

   if not is_Integer (the_Value)
   then
      return null;

   elsif the_Declared = "auto"
   then   -- The value says the type of the parameter.
      if        is_not_Plain
        or else ada.Strings.fixed.Index (the_Text, "'") /= 0     -- A character may be of five types.
      then
         return null;
      end if;

      return doh_Item (to_Doh (case an_integer_Type (the_Value.its_Type)
                               is
                                  when a_bool                => Truth_of  (the_Value),
                                  when an_int                => (if Image (the_Value) = "-2147483648"
                                                                 then raise Constraint_Error with "The number has no literal."
                                                                 else Digits_of (the_Value)),
                                  when an_unsigned_int       => Digits_of (the_Value, "U"),
                                  when a_long                => Digits_of (the_Value, "L"),
                                  when an_unsigned_long      => Digits_of (the_Value, "UL"),
                                  when a_long_long           => Digits_of (the_Value, "LL"),
                                  when an_unsigned_long_long => Digits_of (the_Value, "ULL"),
                                  when others                => raise Constraint_Error with "No literal is of the type."));

   elsif Parameter.Kind = no_known_Type
   then
      if is_not_Plain
      then
         return null;
      end if;

      return doh_Item (to_Doh (if the_Value.its_Type = a_bool then Truth_of  (the_Value)
                                                              else Digits_of (the_Value)));

   elsif not (Parameter.its_Type in an_integer_Type and then fits (the_Value, Parameter.its_Type))
   then   -- C++ refuses one which its type does not hold.
      return null;
   end if;

   return doh_Item (to_Doh (written (converted (the_Value, Parameter.its_Type))));

exception
   when others =>     -- It is not worked out.
      return null;
end Value_of_an_Argument;
