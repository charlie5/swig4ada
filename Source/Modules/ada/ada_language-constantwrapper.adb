with
     ada.Characters.handling;

separate (ada_Language)


overriding
function constantWrapper (Self : access Item;
                          N    : in     Node_Pointer) return C.int
--
--  Makes a constant of the C model from a constant of the interface file ('#define', '%constant', an enumeration
--  item). Its value is worked out where it can be, is otherwise given as it is written where that is an expression
--  of Ada, and failing that the constant is left out, with a warning.
--
is
   the_Node       : Node_Pointer renames N;

   the_Name       : constant unbounded_String := +Attribute (the_Node, "sym:name");
   the_swigType   : constant SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Node, "type"));

   the_Type       : c_Type.view;
   new_c_Constant : c_Variable.view;


   function is_of_a_taken_Name return Boolean
   --
   --  Whether another constant which no class declares has the name of this one: one of another namespace, or of a macro which
   --  another namespace defines again.
   --
   is
      Other : constant Node_Pointer := Self.symbolLookup (-the_Name, Self.symbol_Scope);
   begin
      return          Other /= null
             and then Other /= the_Node
             and then String' (+node_Type (Other)) = "constant";
   end is_of_a_taken_Name;


   procedure enter_the_Constant
   --
   --  Adds the constant to the model, with its namespaces, by which two of one name are told apart ('a_LIMIT' and 'b_LIMIT'), as
   --  two variables are. One which has the name, the type and the value of another is that one: a macro has no namespace, and a
   --  header which defines it may be included within two ('detail/encoding/aliases_def.hpp', of Boost). (Until 2026-12-20 the
   --  second was an error, which failed the run, and the spec had the name twice.)
   --
   is
      use type c_Type.view;
   begin
      new_c_Constant.cpp_Name := +current_Scope (Self) & the_Name;     -- The scope has its '::'.
      new_c_Constant.Comment_is (Comment_of (Self, the_Node));         -- Where the tool is asked to keep it ('-doxygen').

      if        not is_of_a_taken_Name
        or else (for all Each of Self.current_Module.C.new_c_Variables =>         Each.Name    /= new_c_Constant.Name
                                                                          or else Each.my_Type /= new_c_Constant.my_Type
                                                                          or else Each.Value   /= new_c_Constant.Value
                                                                          or else Each.Value    = "")
      then
         Self.current_Module.C.new_c_Variables   .append (new_c_Constant);
         Self.current_Module.C.new_c_Declarations.append (new_c_Constant.all'Access);
      end if;
   end enter_the_Constant;

   is_typed_by_its_Prefix : Boolean := False;     -- A string of UTF-16 or of UTF-32 which nothing else gives its type (see below).

   --  A '#define' whose value is an expression of names ('#define NOW THIRD', '#define BOTH (FIRST | SECOND)') is
   --  handed on by the core's preprocessor as a constant of this type, which is no type: the preprocessor cannot know
   --  what the names are, and upstream drops each such macro. It is a constant where the names are known here (see
   --  'the_Type_of_a_named_Define'), and nothing otherwise. (Until 2026-12-05 the core dropped it, with no warning:
   --  'CURLVERSION_NOW' of libcurl, the name which a program is meant to give, was no constant of the binding.)
   --
   is_a_named_Define : constant Boolean := String'(+DOH_Pointer (the_swigType)) = "swig_ada_named_define";
   the_Kind       : c_Variable.a_value_Kind := c_Variable.as_Written;     -- What the text of the value is, as each step which makes it says.
   the_sized_Type : c_Type.view;                                          -- The type whose size the value is, where it is one.


   function the_Base return c_Type.view
   --
   --  The type of the constant less its typedefs. What the type is (a character, a truth value, a real number, a
   --  number at all) is asked of this, so that a constant of a typedef of a standard type is one of that type; it is
   --  declared with the typedef still. (Until 2026-12-11 the name of the type itself was asked: '%constant letter_t
   --  A = 'k';', of a typedef of 'char', was taken for a number which is not worked out and is written as it stands,
   --  'k', which did not compile.)
   --
   is (the_Type.less_its_Typedefs);



   function model_Type_of (the_Standard : in c_Expressions.a_standard_Type) return c_Type.view
   --
   --  The type of the C model which the standard type is, or null.
   --
   is
      the_Name : constant String := c_Name_of (the_Standard);
   begin
      return (if Self.swig_type_Map_of_c_type.contains (+the_Name) then Self.swig_type_Map_of_c_type.Element (+the_Name)
                                                                   else null);
   end model_Type_of;



   function the_Type_of_a_named_Define return c_Type.view
   --
   --  The type of the constant which a '#define' of names is, or null where it is none. One which names a literal of
   --  an enumeration, and no more, is a constant of that enumeration, which a program gives where the enumeration is
   --  asked for. Any other is an 'int' where its value is worked out, as an expression of such literals and of the
   --  constants of the module is in C. Where a name of it is not known (a function, a variable, or what the interface
   --  does not show), it is no constant.
   --
   --  A name which is a type of numbers is the type of a cast ('#define XML_TRUE ((XML_Bool) 1)' of expat, '#define
   --  PNG_SIZE_MAX ((size_t) (-1))' of libpng): the constant is then of the type which C gives the whole, and is
   --  written with the first such name where that is the type ('XML_Bool', for an 'unsigned char'). A cast to any
   --  other type is none: a pointer is no number ('#define SQLITE_TRANSIENT ((sqlite3_destructor_type) -1)'). (Until
   --  2026-12-05 a macro with a cast to a named type was no constant, and the core's preprocessor did not hand it on.)
   --
   is
      use type c_Type.a_c_type_Kind;

      function without_Brackets (the_Text : in String) return String
      is (if         the_Text'Length > 2
            and then the_Text (the_Text'First) = '('
            and then the_Text (the_Text'Last)  = ')'
            and then (for all Each of the_Text (the_Text'First + 1 .. the_Text'Last - 1) => Each not in '(' | ')')
          then ada.Strings.fixed.Trim (the_Text (the_Text'First + 1 .. the_Text'Last - 1), ada.Strings.Both)
          else the_Text);

      the_Value : constant String := without_Brackets (ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both));

      function enumeration_named (the_Literal : in String) return c_Type.view
      --
      --  The enumeration of a literal which is named through its scope ('Colour::Red', of an 'enum class'; 'Shape::Square',
      --  of an enumeration of a class; 'paint::gloss', of one of a namespace), or null. The core says which declaration
      --  the name stands for, and the model has the enumeration by the type which the declaration of it gave it, as the
      --  handler of an enumeration enters it. (Until 2026-12-18 a literal was sought by its own name alone, and a
      --  macro which names one through its scope was not handed on by the core's preprocessor.)
      --
      is
         the_Item : constant Node_Pointer := Declaration_of (Self, the_Literal);
      begin
         if        the_Item = null
           or else String'(+node_Type (the_Item)) /= "enumitem"
           or else parent_Node (the_Item) = null
           or else get_Attribute (parent_Node (the_Item), "enumtype") = null
         then
            return null;
         end if;

         declare
            the_Key : doh_Item := doh_Copy (doh_Item (get_Attribute (parent_Node (the_Item), "enumtype")));
         begin
            swigg.Utility.strip_all_qualifiers (the_Key);

            if         Self.swig_type_Map_of_c_type.contains (+the_Key)
              and then Self.swig_type_Map_of_c_type.Element  (+the_Key).c_type_Kind = c_Type.Enum
            then
               return Self.swig_type_Map_of_c_type.Element (+the_Key);
            end if;
         end;

         return null;
      end enumeration_named;

      function enumeration_of (the_Literal : in String) return c_Type.view
      --
      --  The enumeration of a literal which is named by its name alone, or null. Where the core knows no declaration of
      --  the name from where the macro stands, it is a literal of a class, within which the macro is to be used: that of
      --  the one enumeration which has it, where one alone has. (Until 2026-12-20 the first which had one was taken,
      --  whatever the name stands for.)
      --
      is
         the_Enumeration : c_Type.view := null;
         Count           : Natural     := 0;

         procedure seek_among (the_Types : in c_Type.Vector)
         is
         begin
            for Each of the_Types
            loop
               if         Each.c_type_Kind = c_Type.Enum
                 and then (for some each_Literal of Each.Literals => each_Literal.Name = the_Literal)
               then
                  Count           := Count + 1;
                  the_Enumeration := (if the_Enumeration = null then Each else the_Enumeration);
               end if;
            end loop;
         end seek_among;

      begin
         if         Self.in_cpp_Mode
           and then Declaration_of (Self, the_Literal) /= null
         then
            return enumeration_named (the_Literal);
         end if;

         seek_among (Self.Module_top.C.new_c_Types);

         for each_Module of Self.new_Modules
         loop
            seek_among (each_Module.C.new_c_Types);
         end loop;

         return (if Count > 1 and Self.in_cpp_Mode then null else the_Enumeration);
      end enumeration_of;

      function is_a_Name_alone (the_Text : in String;   with_a_Scope : in Boolean) return Boolean
      --
      --  Whether the text is one name: of letters, digits and underlines, and, with a scope, of '::' between them.
      --
      is (         the_Text /= ""
          and then (for all Each of the_Text => Each in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_' | ':')
          and then (ada.Strings.fixed.Index (the_Text, ":") /= 0) = with_a_Scope);

   begin
      if         is_a_Name_alone (the_Value, with_a_Scope => False)
        and then enumeration_of (the_Value) /= null
      then
         return enumeration_of (the_Value);

      elsif      is_a_Name_alone (the_Value, with_a_Scope => True)
        and then enumeration_named (the_Value) /= null
      then
         return enumeration_named (the_Value);
      end if;

      --  Each name of it is one whose value is known: a literal of an enumeration, or a constant which has been
      --  bound; or it is a type of numbers, which makes the brackets around it a cast. A name which is any other
      --  type ('#define SQLITE_TRANSIENT ((sqlite3_destructor_type) -1)', a pointer to a function) is none.
      --
      declare
         use c_Expressions;

         First    : Natural     := 0;
         Each     : Natural     := the_Value'First;
         the_Cast : c_Type.view := null;     -- The first type which a cast names.

         function is_a_known_Value (the_Name : in String) return Boolean
         --
         --  Whether the name is one whose value is known ('sides', 'Shape::sides', 'paint::finish::gloss'): which the
         --  evaluator works out, as it seeks a name as C++ does.
         --
         is
         begin
            declare
               Unused : constant a_Value := Value_of (Self, the_Name) with Unreferenced;     -- Which raises where it is not worked out.
            begin
               return True;
            end;
         exception
            when Constraint_Error =>
               return False;
         end is_a_known_Value;

      begin
         while Each <= the_Value'Last + 1
         loop
            if         Each <= the_Value'Last
              and then the_Value (Each) = '''
            then
               --  A character ('d', L'd', '\n'): what is between its quotes names nothing, and nor does its prefix.
               --  (Until 2026-12-11 each was taken for a name, which nothing knew, so that a character which is cast
               --  to a named type, '#define MARK ((letter_t) 'd')', was no constant, and nothing was said of it.)
               --
               First := 0;
               Each  := Each + 1;

               while      Each <= the_Value'Last
                 and then the_Value (Each) /= '''
               loop
                  Each := Each + (if the_Value (Each) = '\' then 2 else 1);
               end loop;

            elsif      Each <= the_Value'Last
              and then (        the_Value (Each) in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_'
                        or else (         First /= 0                -- The '::' of a name with its scope ('Shape::sides'),
                                 and then the_Value (Each) = ':'))  -- which is of the name.
            then
               if First = 0
               then
                  First := Each;
               end if;

            elsif First /= 0
            then
               --  'signed' or 'unsigned' ahead of '__int128' is one name with it, as the core's scanner has it: the type
               --  of a cast ('#define W_MAX ((unsigned __int128) -1)'). (Until 2026-12-24 the core's preprocessor did not
               --  hand on a cast to an integer of 128 bits.)
               --
               if the_Value (First .. Each - 1) in "signed" | "unsigned"
               then
                  declare
                     Next : Positive := Each;
                  begin
                     while      Next <= the_Value'Last
                       and then the_Value (Next) = ' '
                     loop
                        Next := Next + 1;
                     end loop;

                     if         Next + 7 <= the_Value'Last
                       and then the_Value (Next .. Next + 7) = "__int128"
                       and then (           Next + 8 > the_Value'Last
                                 or else the_Value (Next + 8) not in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_')
                     then
                        Each := Next + 8;
                     end if;
                  end;
               end if;

               declare
                  the_Name : constant unbounded_String := +the_Value (First .. Each - 1);

                  function the_Type_named return c_Type.view
                  --
                  --  The type which the name is, or null. A character of UTF-8 is a type which is made known where
                  --  it is asked for ('utf_8_Type'), so it is asked for: '#define MARK ((char8_t) u8'a')' may be
                  --  the first of the module to name it. A real number which C names by its size is entered by no
                  --  declaration, and is the number of C which 'c_library_Type' gives ('#define HALF ((_Float64) 0.5)').
                  --
                  is (if    Self.swig_type_Map_of_c_type.contains (the_Name)             then Self.swig_type_Map_of_c_type.Element (the_Name)
                      elsif utf_8_Type (Self, Named => to_String (the_Name)) /= null     then Self.demand_c_Type_for (doh_swigType (to_Doh (to_String (the_Name))))
                      elsif c_library_Type (Self, Named => to_String (the_Name)) /= null then c_library_Type (Self, Named => to_String (the_Name))
                      else                                                                    null);
               begin
                  --  A size ('COUNT * sizeof (int)'): its operand names nothing which is a value here, and the type of the
                  --  whole is that which the evaluator gives it. (Until 2026-12-20 such a macro was dropped, with nothing
                  --  said.)
                  --
                  if the_Name = "sizeof"
                  then
                     declare
                        Depth : Natural := 0;
                     begin
                        while Each <= the_Value'Last
                        loop
                           Depth := (case the_Value (Each)
                                     is
                                        when '('    => Depth + 1,
                                        when ')'    => Depth - 1,
                                        when others => Depth);

                           exit when Depth = 0 and the_Value (Each) = ')';
                           Each := Each + 1;
                        end loop;
                     end;

                     if the_Cast = null
                     then
                        the_Cast := model_Type_of (an_unsigned_long);
                     end if;

                  elsif      the_Value (First) not in '0' .. '9'
                    and then not is_a_known_Value (to_String (the_Name))
                    and then to_String (the_Name) not in "true" | "false"     -- A truth value, which is worked out as a number is.
                  then
                     declare
                        the_Type : constant c_Type.view := the_Type_named;
                     begin
                        if         the_Type /= null
                          and then standard_Type_of (the_Type).Kind = a_known_Type
                        then
                           if the_Cast = null
                           then
                              the_Cast := the_Type;
                           end if;
                        else
                           return null;
                        end if;
                     end;
                  end if;
               end;

               First := 0;
            end if;

            Each := Each + 1;
         end loop;

         if the_Cast /= null
         then
            declare
               function its_whole_Type return a_standard_Type
               --
               --  Raises where it is not worked out, for another reason than the size of a class.
               --
               is
               begin
                  return Value_of (Self, the_Value).its_Type;
               exception
                  when Constraint_Error =>
                     if Type_less_its_Sizes (Self, the_Value).Kind = a_known_Type
                     then
                        return Type_less_its_Sizes (Self, the_Value).its_Type;
                     end if;

                     raise;
               end its_whole_Type;

               the_whole_Type : constant a_standard_Type := its_whole_Type;
            begin
               return (if standard_Type_of (the_Cast).its_Type = the_whole_Type then the_Cast
                                                                                else model_Type_of (the_whole_Type));
            end;
         end if;
      end;

      declare
         Unused : constant gmp.discrete.Integer := integer_Value_of (Self, the_Value) with Unreferenced;
      begin
         return Self.fetch_c_Type (+"int");
      end;

   exception
      when Constraint_Error =>
         return null;     -- A name of it is not known.
   end the_Type_of_a_named_Define;



   function literal_Text return String
   --
   --  The value of a character or a string literal is held as C source, with its quotes ('x', "xyzzy", L"wide").
   --  What is wanted here is the text between the quotes, with its escapes as they are written.
   --
   is
      the_Value : constant String := Attribute (the_Node, "value");
      First     :          Natural := the_Value'First;
      Last      :          Natural := the_Value'Last;
   begin
      if         get_Attribute (the_Node, "stringval") = null     -- Which the core gives to a literal alone,
        and then not (         the_Value'Length in 4 .. 6         -- but not to one of several characters ('ab').
                      and then the_Value (First) = '''
                      and then the_Value (Last)  = '''
                      and then (for all Each of the_Value (First + 1 .. Last - 1) => Each not in ''' | '\'))
      then
         return the_Value;
      end if;

      while      Last - First >= 3                         -- A literal may be within brackets: (';').
        and then the_Value (First) = '('
        and then the_Value (Last)  = ')'
      loop
         First := First + 1;
         Last  := Last  - 1;
      end loop;

      if         Last > First
        and then the_Value (Last) in ''' | '"'
      then
         for Each in First .. Last - 1
         loop
            if the_Value (Each) = the_Value (Last)
            then
               declare
                  the_Text : constant String := the_Value (Each + 1 .. Last - 1);
               begin
                  --  A string is given as the text which it stands for, as its source may hold escapes, or be a raw
                  --  string literal. It is written so as to stand between the quotes of an Ada string literal: a
                  --  quote is doubled, and a control character is joined in by its position.
                  --
                  if         the_Value (Last) = '"'
                    and then get_Attribute (the_Node, "stringval") /= null
                    and then Each = First     -- Not a wide string (L"..."), which is left as it is written.
                  then
                     return as_Ada_string_Text (Attribute (the_Node, "stringval"));
                  end if;

                  --  A character literal of several characters ('ab') is an 'int' in C, in which GCC and
                  --  swig place the first character highest.
                  --
                  if         the_Value (Last) = '''
                    and then the_Text'Length in 2 .. 4
                    and then (for all Each of the_Text => Each /= '\')
                  then
                     declare
                        Packed : Long_Long_Integer := 0;
                     begin
                        for Each of the_Text
                        loop
                           Packed := Packed * 256 + Character'Pos (Each);
                        end loop;

                        return ada.Strings.fixed.Trim (Packed'Image, ada.Strings.Left);
                     end;
                  end if;

                  return the_Text;
               end;
            end if;
         end loop;
      end if;

      return the_Value;
   end literal_Text;



   function as_C_literal_Text (the_Text : in String) return String
   --
   --  The text which the core holds of a string literal ('stringval'), written so as to stand between the quotes of a
   --  literal of C again. The core's scanner has made a character of each escape, and the bytes of UTF-8 of a
   --  universal character name: so a quote and a backslash are escaped again, a control character is written as its
   --  octal escape, and any other character is left as it is. But a hexadecimal escape of more than a byte is held
   --  as the universal character name of its number, of eight digits, with its backslash (a local change to the
   --  scanner): that backslash is left as it is.
   --
   is
      Octal  : constant String := "01234567";
      Result : unbounded_String;

      function are_Digits (First, Last : in Positive) return Boolean
      is (         Last <= the_Text'Last
          and then (for all Each of the_Text (First .. Last) => Each in '0' .. '9' | 'a' .. 'f' | 'A' .. 'F'));

      function is_left_as_Written (At_Index : in Positive) return Boolean     -- The backslash there begins the name which the scanner made of a hexadecimal escape.
      is (         At_Index < the_Text'Last
          and then the_Text (At_Index + 1) = 'U'
          and then are_Digits (At_Index + 2, At_Index + 9));
   begin
      for i in the_Text'Range
      loop
         declare
            Each : Character renames the_Text (i);
         begin
            if Each = '"'
            then
               append (Result, '\' & '"');

            elsif Each = '\'
            then
               append (Result, (if is_left_as_Written (i) then "\" else "\\"));

            elsif Each < ' ' or else Each = Character'Val (127)
            then
               append (Result,   '\'
                               & Octal (Character'Pos (Each) / 64       + 1)
                               & Octal (Character'Pos (Each) / 8  mod 8 + 1)
                               & Octal (Character'Pos (Each)      mod 8 + 1));
            else
               append (Result, Each);
            end if;
         end;
      end loop;

      return to_String (Result);
   end as_C_literal_Text;



   function is_a_Character_alone return Boolean
   --
   --  Whether the value is a character and no more ('a', '\n', L'a', and one within brackets), which the core holds
   --  as C source, with its quotes, and gives 'stringval', as it does a string.
   --
   is
      the_Value : constant String  := ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both);
      Last      :          Natural := the_Value'Last;
   begin
      while      Last > the_Value'First
        and then the_Value (Last) = ')'
      loop
         Last := Last - 1;
      end loop;

      return          get_Attribute (the_Node, "stringval") /= null
             and then Last >= the_Value'First
             and then the_Value (Last) = ''';
   end is_a_Character_alone;



   function is_plain_Expression (the_Text : in String) return Boolean
   --
   --  A number whose value could not be worked out is given as it is written, which serves where it is made of
   --  numbers and of the constants of the module alone. Anything else is not an expression of Ada.
   --
   is
      Cursor : Natural := the_Text'First;
   begin
      if the_Text = ""
      then
         return False;
      end if;

      while Cursor <= the_Text'Last
      loop
         if the_Text (Cursor) in 'a' .. 'z' | 'A' .. 'Z' | '_'
         then   -- A name, which must be that of a constant with a value.
            declare
               Last : Natural := Cursor;
            begin
               while      Last < the_Text'Last
                 and then the_Text (Last + 1) in 'a' .. 'z' | 'A' .. 'Z' | '_' | '0' .. '9'
               loop
                  Last := Last + 1;
               end loop;

               if not (for some Each of Self.current_Module.C.new_c_Variables =>          Each.Name   = the_Text (Cursor .. Last)
                                                                                  and then Each.Value /= "")
               then
                  return False;
               end if;

               Cursor := Last + 1;
            end;

         elsif the_Text (Cursor) in '0' .. '9'
         then   -- A number, with whatever letters it holds.
            if         Cursor < the_Text'Last
              and then the_Text (Cursor) = '0'
              and then the_Text (Cursor + 1) in 'x' | 'X' | 'b' | 'B'
            then
               return False;     -- A hexadecimal or binary number is not written so in Ada.
            end if;

            while      Cursor <= the_Text'Last
              and then the_Text (Cursor) in 'a' .. 'z' | 'A' .. 'Z' | '_' | '0' .. '9' | '.' | '#'
            loop
               Cursor := Cursor + 1;
            end loop;

         elsif the_Text (Cursor) in '+' | '-' | '*' | '/' | '(' | ')' | ' ' | '.'
         then
            Cursor := Cursor + 1;

         else
            return False;
         end if;
      end loop;

      return True;
   end is_plain_Expression;



   function Reason_to_leave_out (value_Text : in unbounded_String) return String
   --
   --  Why a constant of this type and value has no counterpart in Ada, or "" where it may have one.
   --
   is
      the_swig_Text : constant String := +DOH_Pointer (the_swigType);
   begin
      if        (         Index (value_Text, "&")  = 1
                 and then Index (value_Text, "::") > 0)
        or else Index (the_swig_Text, "m(") = 1
      then
         return "its value is a pointer to a class member";

      elsif      Index (value_Text, "&") = 1
        and then Index (the_swig_Text, "p.f(") /= 1
      then   -- '%constant Type1* T = &an_Object;', which is no static value in Ada.
         return "its value is the address of an object";

      elsif     C."/=" (SwigType_isreference        (SwigType_typedef_resolve_all (the_swigType)), 0)
        or else C."/=" (SwigType_isrvalue_reference (SwigType_typedef_resolve_all (the_swigType)), 0)
      then   -- '%constant const int& FIVE = 5;'. (Until 2026-12-20 the value was written as that of a pointer, '5', and the spec did not compile.)
         return "it is a reference";

      elsif     the_Type.is_constructed_by_Cpp
        or else the_Type.Name = "std::string"
      then   -- It has no value which Ada can give, and a constant made by a directive has no symbol.
         return "its type is one which C++ constructs";

      elsif the_Type.c_type_Kind in c_Type.c_Class
      then   -- '%constant Type1 T = an_Object;'.
         return "its value is an object";

      else
         return "";
      end if;
   end Reason_to_leave_out;



   function as_written_in_Ada (value_Text : in unbounded_String;   the_Value : in gmp.discrete.Integer) return unbounded_String;
   function is_a_plain_Number (the_Text   : in String) return Boolean;
   procedure make_Real        (value_Text : in out unbounded_String);


   is_of_no_Literal : Boolean := False;     -- The value is worked out, is of an enumeration, and is none which the type of Ada has.


   function is_a_real_Literal (the_Text : in String) return Boolean
   --
   --  Whether the number is written as Ada writes a real one, with a digit on each side of its point: a whole number
   --  is none ('%constant double D = 5;'), nor is one of C which lacks either digit ('.5', '5.', '1.e2').
   --
   is
      Point : constant Natural := ada.Strings.fixed.Index (the_Text, ".");
   begin
      return          Point > the_Text'First
             and then Point < the_Text'Last
             and then the_Text (Point - 1) in '0' .. '9'
             and then the_Text (Point + 1) in '0' .. '9';
   end is_a_real_Literal;


   function names_a_Constant (the_Text : in String) return Boolean
   --
   --  Whether the expression has a name in it, and is not of numbers alone: a letter which begins no name is part of
   --  a number (its exponent, the mark of its base or its suffix).
   --
   is
   begin
      for Each in the_Text'Range
      loop
         if         the_Text (Each) in 'a' .. 'z' | 'A' .. 'Z' | '_'
           and then (        Each = the_Text'First
                     or else the_Text (Each - 1) not in 'a' .. 'z' | 'A' .. 'Z' | '_' | '0' .. '9' | '.')
         then
            return True;
         end if;
      end loop;

      return False;
   end names_a_Constant;


   function is_worked_Out (value_Text : in out unbounded_String) return Boolean
   --
   --  True where the value is an expression which is worked out: 'value_Text' is then the value as Ada writes it, and
   --  it is kept for a later constant whose value names this one.
   --
   --  The expression is worked out as C works it out, which gives its value and its type. A constant which is
   --  declared with a type ('%constant unsigned char X = 300;') has its value converted to that type, as C converts
   --  it. One whose type is taken from its value (a '#define', which the core marks 'typefromvalue') has the value
   --  which C gives it, whatever the core takes its type for: the core types a number with no suffix as an 'int'
   --  ('#define F 0x80000000'), and an expression by one of its operands ('#define SH ((short) 30000 + (short)
   --  30000)', which it takes for a 'short'). Such a constant is of the type which C gives its value ('SH' is an
   --  'int'; until 2026-11-28 it kept the type of the core where that held the value), but where the core takes it
   --  for an 'int', which Ada declares as a number of no type, and where it is a character alone.
   --
   --  The value of a constant of an enumeration is a number of the type which holds the enumeration, as C++ converts it
   --  ('(Hue) 3.7' is 3). One which no literal has is no value of the type of Ada ('is_of_no_Literal'): the wrapper is
   --  to define it.
   --
   is
      use c_Expressions;

      is_typed_by_its_Value : constant Boolean        := get_Attribute (the_Node, "typefromvalue") /= null;
      the_Declared          : constant a_type_Meaning := standard_Type_of (the_Type);
      as_Given              :          a_Value;
      the_Value             :          a_Value;

   begin
      as_Given := Value_of (Self, to_String (value_Text));     -- Which raises where it is not worked out.

      if not is_typed_by_its_Value
      then
         the_Value := (if the_Declared.Kind = a_known_Type then converted (as_Given, the_Declared.its_Type)
                                                           else as_Given);     -- Of a type of which no more is known.

      elsif     the_Declared.Kind /= a_known_Type
        or else the_Declared.its_Type = an_int
        or else the_Declared.its_Type = as_Given.its_Type
        or else (         the_Declared.its_Type = a_char                     -- A character alone, which is a 'char' of Ada as it is
                 and then get_Attribute (the_Node, "stringval") /= null     -- of C++, though C takes it for an 'int'.
                 and then fits (as_Given, a_char))
      then
         the_Value := as_Given;

      else   -- The core takes the constant for one of another type than C gives its value.
         declare
            its_Type : constant c_Type.view := model_Type_of (as_Given.its_Type);
         begin
            if its_Type = null
            then
               return False;
            end if;

            the_Type       := its_Type;
            new_c_Constant := c_variable.new_c_Variable (Name    => the_Name,
                                                         of_Type => the_Type);
            the_Value      := as_Given;
         end;
      end if;

      if the_Type.is_an_Enumeration
      then
         the_Value        := converted (as_Given, underlying_Type_of (the_Base));
         is_of_no_Literal := not the_Base.has_the_Value (the_Value.Whole);
         value_Text       := +Image (the_Value);
         the_Kind         := c_Variable.a_Number;

      elsif is_Integer (the_Value)
      then
         value_Text := as_written_in_Ada (value_Text, the_Value.Whole);
      else
         --  A real number is given as it is written, which C and Ada round alike. An expression is given its value,
         --  as C works it out (each operation in the type of its operands), where Ada would work it out exactly and
         --  round it once, and takes no integer as an operand of a real type ('#define TWICE (EPS * 2)' gave
         --  '(1.0e-6*2)', which did not compile, until 2026-11-25).
         --
         declare
            use swigg.Utility;
            as_Written : unbounded_String := value_Text;
         begin
            strip_c_integer_literal_qualifiers_in (as_Written);
            make_Real (as_Written);

            value_Text := (if         the_Value.its_Type = a_long_double        -- A value which is made a 'long double' is written
                             and then as_Given.its_Type /= a_long_double         -- as one: the digits of a 'double' are not its number.
                           then +Image (the_Value)
                           elsif      is_a_plain_Number (to_String (as_Written))
                             and then is_a_real_Literal (to_String (as_Written))
                           then as_Written
                           elsif is_Real (as_Given) then +Image (as_Given)       -- Which Ada rounds to the type once, as C does.
                           else                          +Image (the_Value));
            the_Kind   := c_Variable.a_Number;
         end;
      end if;

      note_the_Value (Self, plain_Name (the_Node), the_Value);
      return True;

   exception
      when Constraint_Error =>     -- The evaluator raises for whatever it cannot work out.
         return False;
   end is_worked_Out;



   procedure define_in_the_Wrapper (its_Type  : in c_Expressions.a_standard_Type;
                                    the_Value : in String;
                                    by_Macro  : in Boolean)
   --
   --  Has the wrapper define a constant of the type and the value, as an object of C linkage, which Ada imports. The
   --  wrapper is given the standard type by its name, so that its object is of the type which the spec declares,
   --  whatever else the expression were; one of an enumeration is a number of its size. 'by_Macro' says that the wrapper
   --  is to name the macro which the constant is made from, where it knows it.
   --
   is
      use type swig_Module.swig_Module_view;

      the_Symbol : constant unbounded_String := wrapper_Symbol (Self, "ada_constant_" & to_String (the_Name));
      the_Macro  : constant String           := Attribute (the_Node, "name");
      is_a_Name  : constant Boolean          :=          the_Macro /= ""
                                                and then (for all Each of the_Macro => Each in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_');
      Opening    : constant String           :=   (if Self.in_cpp_Mode then "extern ""C"" { extern " else "")     -- 'extern', as a constant of C++ has no linkage else.
                                                & "const " & c_Name_of (its_Type) & " " & to_String (the_Symbol) & " = "
                                                & (if the_Type.is_an_Enumeration then "(" & c_Name_of (its_Type) & ") " else "");
      Closing    : constant String           := (if Self.in_cpp_Mode then "; }" else ";");
   begin
      if Self.current_Module = Self.Module_top'Access     -- That of a module which is imported is in its own wrapper.
      then
         if by_Macro and is_a_Name
         then
            define_a_Constant (Self, the_Symbol,   "#ifdef " & the_Macro             & NL
                                                 & Opening & the_Macro & Closing     & NL
                                                 & "#else"                           & NL
                                                 & Opening & the_Value & Closing     & NL
                                                 & "#endif");
         else
            define_a_Constant (Self, the_Symbol, Opening & the_Value & Closing);
         end if;
      end if;

      new_c_Constant.link_Symbol  := the_Symbol;
      new_c_Constant.from_Wrapper := True;
   end define_in_the_Wrapper;



   function is_a_Literal_of_the_Wrapper return Boolean
   --
   --  True where the value names a literal of an enumeration whose value the compiler alone knows ('%constant Marks first
   --  = One;', of 'enum Marks { One = twice (3) };'). The wrapper has a constant of each such literal, and this one is
   --  imported as that. (Until 2026-12-20 the name was written as the value, which Ada knew only where the literal was
   --  declared in the package of the constant: 'ns::One' was written as it is, and the spec did not compile.)
   --
   is
      the_Text : constant String  := ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both);
      Colons   : constant Natural := ada.Strings.fixed.Index (the_Text, "::", Going => ada.Strings.Backward);
   begin
      if        not the_Type.is_an_Enumeration
        or else not (for all Each of the_Text => Each in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_' | ':')
      then
         return False;
      end if;

      declare
         Declared    : constant Node_Pointer     := Declaration_of (Self, the_Text);
         the_Literal : constant unbounded_String := (if Declared = null then +the_Text ((if Colons = 0 then the_Text'First else Colons + 2) .. the_Text'Last)
                                                                        else literal_Name (Declared));     -- Which the interface file may have given it.
      begin
         if         Declared /= null
           and then Attribute (Declared, "nodeType") /= "enumitem"
         then
            return False;
         end if;

         for Each of the_Base.Literals
         loop
            if         Each.Name = the_Literal
              and then not Each.is_Known
              and then Each.Symbol /= ""
            then
               new_c_Constant.link_Symbol  := Each.Symbol;
               new_c_Constant.from_Wrapper := True;
               return True;
            end if;
         end loop;
      end;

      return False;
   end is_a_Literal_of_the_Wrapper;



   function is_given_by_the_Wrapper return Boolean
   --
   --  True where the value is not worked out for the size of a class alone ('#define SIZE_OF_POINT sizeof (struct
   --  point)', '(sizeof (point_t) + 4)'): the model does not say that size as a constant is made, as the record of
   --  the class is laid out later, and the compiler knows it. The wrapper then defines a constant of that value, as
   --  an object of C linkage, and Ada imports it, as it does a wide string (below). (Until 2026-12-18 such a constant
   --  was left out, with a warning.)
   --
   --  The constant is of the type which C gives the expression, which the evaluator works out with each such size
   --  stood in for, as that type does not depend on a size ('Type_less_its_Sizes'). One which is declared with a
   --  type of numbers, or with an enumeration, is of that type.
   --
   --  The wrapper names the macro where it knows it, and otherwise writes the value, as the core holds it.
   --
   is
      use c_Expressions;

      the_Text       : constant String         := ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both);
      the_Meaning    : constant a_type_Meaning := Type_less_its_Sizes (Self, the_Text);
      the_Declared   : constant a_type_Meaning := standard_Type_of (the_Type);
      in_the_Wrapper :          a_standard_Type;
   begin
      if the_Meaning.Kind /= a_known_Type
      then
         return False;
      end if;

      if get_Attribute (the_Node, "typefromvalue") /= null
      then   -- Of the type which C gives its value.
         declare
            its_Type : constant c_Type.view := model_Type_of (the_Meaning.its_Type);
         begin
            if its_Type = null
            then
               return False;
            end if;

            the_Type       := its_Type;
            new_c_Constant := c_variable.new_c_Variable (Name    => the_Name,
                                                         of_Type => the_Type);
            in_the_Wrapper := the_Meaning.its_Type;
         end;

      elsif the_Declared.Kind = a_known_Type
      then
         in_the_Wrapper := the_Declared.its_Type;

      elsif the_Type.is_an_Enumeration
      then
         in_the_Wrapper := underlying_Type_of (the_Base);

      else
         return False;
      end if;

      define_in_the_Wrapper (in_the_Wrapper, (if the_Type.is_an_Enumeration then "(" & the_Text & ")" else the_Text), by_Macro => True);
      return True;
   end is_given_by_the_Wrapper;



   function names_what_the_Wrapper_knows (the_Text : in String) return Boolean
   --
   --  Whether an expression has a name in it, and each is one which the header or the interface file declares to C++. A
   --  name of a '%constant' is none, nor is one which is not known, as the wrapper may not know it either; and an
   --  expression of numbers alone which is not worked out has no value in C++ (a division by zero).
   --
   is
      Cursor   : Positive := the_Text'First;
      has_Name : Boolean  := False;
   begin
      if (for some Each of the_Text => Each in '"' | ''')     -- What stands within a literal is no name.
      then
         return False;
      end if;

      while Cursor <= the_Text'Last
      loop
         if the_Text (Cursor) in 'a' .. 'z' | 'A' .. 'Z' | '_' | '0' .. '9' | ':'
         then
            declare
               First        : constant Positive := Cursor;
               the_Declared :          Node_Pointer;
            begin
               while      Cursor <= the_Text'Last
                 and then the_Text (Cursor) in 'a' .. 'z' | 'A' .. 'Z' | '_' | '0' .. '9' | ':'
               loop
                  Cursor := Cursor + 1;
               end loop;

               if the_Text (First) not in '0' .. '9' | ':'
               then
                  the_Declared := Declaration_of (Self, the_Text (First .. Cursor - 1));

                  if        the_Declared = null
                    or else Attribute (the_Declared, "nodeType") = "constant"
                  then
                     return False;
                  end if;

                  has_Name := True;
               end if;
            end;
         else
            Cursor := Cursor + 1;
         end if;
      end loop;

      return has_Name;
   end names_what_the_Wrapper_knows;



   function is_evaluated_by_the_Wrapper return Boolean
   --
   --  True where the constant is one of an enumeration or of a number which a directive of an interface to C++ makes, and
   --  whose value is not worked out ('%constant Hue first = the_first_Hue ();', '%constant int k = five ();', or the name
   --  of a variable): the value is an expression of C++, which the wrapper evaluates as the program starts. It names what
   --  the outermost scope knows, so a constant of a namespace or of a class is none, and nor is one of C, whose initial
   --  value must be a constant. (Until 2026-12-20 the expression of an enumeration was written into the spec as it is, and
   --  a number was left out, with a warning.)
   --
   is
      use c_Expressions;

      the_Text     : constant String         := ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both);
      the_Declared : constant a_type_Meaning := standard_Type_of (the_Type);
   begin
      if        not Self.in_cpp_Mode
        or else is_a_named_Define
        or else get_Attribute (the_Node, "typefromvalue") /= null
        or else current_Scope (Self) /= ""
      then
         return False;
      end if;

      if the_Type.is_an_Enumeration
      then
         define_in_the_Wrapper (underlying_Type_of (the_Base), the_Value => "(" & the_Text & ")", by_Macro => False);
         return True;

      elsif      the_Declared.Kind = a_known_Type
        and then names_what_the_Wrapper_knows (the_Text)
      then
         define_in_the_Wrapper (the_Declared.its_Type, the_Text, by_Macro => False);
         return True;
      end if;

      return False;
   end is_evaluated_by_the_Wrapper;



   function is_a_Pointer_to_a_Function return Boolean
   --
   --  Whether the constant is one, through any typedef. One whose type no typedef names ('%constant int (*none) (int) =
   --  0;') is not known to the model yet, so the core is asked.
   --
   is (C."/=" (SwigType_isfunctionpointer (SwigType_typedef_resolve_all (the_swigType)), 0));



   function is_a_Pointer return Boolean
   --
   --  Whether the constant is a pointer which is no string literal: to an object, to a function, or to a 'char' whose
   --  value is an expression ('%constant char* none = NULL;').
   --
   is
      use type c_Type.a_c_type_Kind;
   begin
      return          (        the_Base.c_type_Kind = c_Type.type_Pointer
                      or else is_a_Pointer_to_a_Function)
             and then get_Attribute (the_Node, "stringval") = null;
   end is_a_Pointer;



   procedure bind_the_Pointer (is_Bound : out Boolean)
   --
   --  Gives a constant which is a pointer its value. Ada has no literal for an address, so the text of the value serves for
   --  none. (Until 2026-12-20 it was written as it is, ':= 0', ':= nullptr' or ':= (int *) 4', and the spec did not compile;
   --  and one of a 'char*' was a string of that text, "NULL", with nothing said.)
   --
   --  One which is null ('0', 'NULL', 'nullptr', '(int *) 0') says so, as a constant variable which is null does, and the
   --  source generator writes it as its Ada type has it. The wrapper defines any other, as it does a wide string: one whose
   --  address is known ('(void *) -1'), in C and in C++; and in C++ one which is an expression ('the_list', 'ns::first ()'),
   --  which is evaluated as the program starts. Such an expression names what the outermost scope knows, so one of a
   --  namespace or of a class is not bound, and nor is one of C, whose initial value must be a constant.
   --
   --  A pointer to a function is the access of the function which its value names, or is null.
   --
   is
      use type swig_Module.swig_Module_view;

      the_Text    : constant String  := ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both);
      the_Address :          gmp.discrete.Integer;
      is_Known    :          Boolean := False;     -- The address is worked out.
      is_Another  :          Boolean := False;     -- The value names a constant of the module, which this one is.

      procedure add_to_the_Model
      is
      begin
         enter_the_Constant;
      end add_to_the_Model;

   begin
      is_Bound := True;

      begin
         the_Address                    := Address_of (Self, the_Text, noted_as => plain_Name (the_Node));
         is_Known                       := True;
         new_c_Constant.is_null_Pointer := the_Address = gmp.discrete.to_Integer (0);
      exception
         when Constraint_Error =>     -- The evaluator raises for whatever it cannot work out.
            null;
      end;

      if new_c_Constant.is_null_Pointer
      then
         add_to_the_Model;
         return;

      elsif is_a_Pointer_to_a_Function
      then
         new_c_Constant.Value := +literal_Text;
         add_to_the_Model;
         return;
      end if;

      --  One which names another is that one, whose value the wrapper defines or is a text: the wrapper knows no name of a
      --  '%constant'.
      --
      for Each of Self.current_Module.C.new_c_Variables
      loop
         if Each.Name = the_Text
         then
            if Each.from_Wrapper
            then
               new_c_Constant.link_Symbol  := Each.link_Symbol;
               new_c_Constant.from_Wrapper := True;
               is_Another                  := True;

            elsif      the_Type.is_a_String
              and then Each.my_Type /= null
              and then Each.my_Type.is_a_String
              and then (Each.Value /= "" or else Each.is_empty_String)
            then
               new_c_Constant.Value           := Each.Value;
               new_c_Constant.is_empty_String := Each.is_empty_String;
               is_Another                     := True;
            end if;

            exit when is_Another;
         end if;
      end loop;

      if is_Another
      then
         add_to_the_Model;
         return;
      end if;

      if not (        is_Known
              or else (         Self.in_cpp_Mode
                       and then get_Attribute (the_Node, "typefromvalue") = null
                       and then current_Scope (Self) = ""))
      then
         is_Bound := False;
         return;
      end if;

      declare
         the_Symbol   : constant unbounded_String := wrapper_Symbol (Self, "ada_constant_" & to_String (the_Name));
         the_Value    : constant String           := (if is_Known then Image (the_Address) & "ul" else the_Text);     -- The text may name a '%constant'.
         its_Type     : constant String           := +doh_Item (SwigType_str (the_swigType, null));
         its_own_Type : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (the_swigType)));
         Unused       :          SwigType_Pointer with Unreferenced;
      begin
         Unused := SwigType_add_qualifier (its_own_Type, const_String (-"const"));     -- The pointer itself is constant.

         if Self.current_Module = Self.Module_top'Access     -- That of a module which is imported is in its own wrapper.
         then
            define_a_Constant (Self, the_Symbol,   (if Self.in_cpp_Mode then "extern ""C"" { extern " else "")     -- 'extern', as a constant of C++ has no linkage else.
                                                 & String'(+doh_Item (SwigType_str (its_own_Type, const_String (-to_String (the_Symbol)))))
                                                 & " = (" & its_Type & ") (" & the_Value & ");"
                                                 & (if Self.in_cpp_Mode then " }" else ""));
         end if;

         new_c_Constant.link_Symbol  := the_Symbol;
         new_c_Constant.from_Wrapper := True;
         add_to_the_Model;
      end;
   end bind_the_Pointer;



   function as_written_in_Ada (value_Text : in unbounded_String;   the_Value : in gmp.discrete.Integer) return unbounded_String
   --
   --  The text of an integer value which has been worked out: in the base in which the constant is written, where it
   --  is not negative.
   --
   is
      is_Negative : constant Boolean := the_Value < gmp.discrete.to_Integer (0);
   begin
      --  A truth value and the size of a type are given in terms of Ada by the source generator, and the constant says
      --  which it is: the text of a truth value is kept, and the size is given its number.
      --
      if        value_Text = "true"
        or else value_Text = "false"
      then
         the_Kind := c_Variable.a_Truth;
         return value_Text;

      elsif      Index (value_Text, "sizeof(") = 1
        and then Index (value_Text, ")")       = Length (value_Text)
        and then Self.name_Map_of_c_type.contains (unbounded_Slice (value_Text, 8, Length (value_Text) - 1))
      then
         --  The value is the number, which is written where the type cannot be named from the package of the constant.
         --  (Until 2026-12-18 it was the text, 'sizeof(int)', which was to be written where the type has no type of Ada.)
         --
         the_Kind       := c_Variable.a_Size;
         the_sized_Type := Self.name_Map_of_c_type.Element (unbounded_Slice (value_Text, 8, Length (value_Text) - 1));
         return +Image (the_Value);
      end if;

      the_Kind := c_Variable.a_Number;

      if the_Type.is_a_Truth
      then
         --  A truth value which is worked out is 0 or 1, in whatever base its expression begins ('#define UNEQUAL 0xFF
         --  != 255'). (Until 2026-11-29 it was written in that base, '16#0#', and the source generator, which took any
         --  text but "0" and "false" for true, wrote 1: the constant was true where C has it false.)
         --
         return +Image (the_Value);

      elsif      Length (value_Text) >= 2
        and then Slice (value_Text, 1, 2) in "0x" | "0X"
        and then not is_Negative
      then
         return +hex_Image (the_Value);

      elsif      Length (value_Text) >= 2     -- A single digit is the same in any base.
        and then Element (value_Text, 1) = '0'
        and then not is_Negative
      then
         return +oct_Image (the_Value);

      else
         return +integer_Image (Self, the_Value, of_Type => the_Type);     -- Which may be below zero.
      end if;
   end as_written_in_Ada;



   function is_a_plain_Number (the_Text : in String) return Boolean
   --
   --  Whether the text is a number alone, with a sign or within brackets ('(6.0221367e23)', '-1.5').
   --
   is
      First : Positive := the_Text'First;
      Last  : Natural  := the_Text'Last;
   begin
      loop
         while First <= Last and then the_Text (First) in ' ' | '+' | '-' loop   First := First + 1;   end loop;
         while Last >= First and then the_Text (Last)  =  ' '             loop   Last  := Last  - 1;   end loop;

         exit when not (    First < Last
                        and then the_Text (First) = '('
                        and then the_Text (Last)  = ')');
         First := First + 1;
         Last  := Last  - 1;
      end loop;

      declare
         the_Number : Long_Float with Unreferenced;
      begin
         the_Number := Long_Float'Value (the_Text (First .. Last));
         return True;
      exception
         when Constraint_Error =>
            return False;
      end;
   end is_a_plain_Number;



   procedure make_Real (value_Text : in out unbounded_String)
   --
   --  Makes a real literal of C one of Ada.
   --
   is
      use swigg.Utility;
   begin
      --  The suffix which says that a literal is a 'float' ('4.0f'), of each literal of an expression ('((3.14f)*2.0f)',
      --  of Assimp's 'AI_MATH_TWO_PI_F'; until 2026-11-25 only that of the last was taken off, and the spec did not
      --  compile). A hexadecimal literal, whose digits may be letters, is left as it is.
      --
      declare
         the_Text : constant String := to_String (value_Text);
         Result   : unbounded_String;
         is_Hex   : Boolean         := False;     -- Within a hexadecimal literal.
      begin
         for Each in the_Text'Range
         loop
            if         Each < the_Text'Last
              and then the_Text (Each) = '0'
              and then the_Text (Each + 1) in 'x' | 'X'
              and then (Each = the_Text'First or else the_Text (Each - 1) not in '0' .. '9' | '.')
            then
               is_Hex := True;
            elsif the_Text (Each) not in '0' .. '9' | 'a' .. 'f' | 'A' .. 'F' | 'x' | 'X' | '.'
            then
               is_Hex := False;
            end if;

            if         not is_Hex
              and then the_Text (Each) in 'f' | 'F' | 'l' | 'L'
              and then Each > the_Text'First
              and then the_Text (Each - 1) in '0' .. '9' | '.'
              and then (Each = the_Text'Last or else the_Text (Each + 1) not in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_')
            then
               null;     -- The suffix.
            else
               append (Result, the_Text (Each));
            end if;
         end loop;

         value_Text := Result;
      end;

      replace_Integer_with_Float (value_Text);

      if         Length (value_Text) >= 2
        and then Element (value_Text, Length (value_Text)) = '.'                  -- A real literal of C may end with
        and then Element (value_Text, Length (value_Text) - 1) in '0' .. '9'      -- its point ('12.'), and one of Ada
      then                                                                         -- may not.
         append (value_Text, "0");
      end if;

      declare     -- A real number with an exponent and no point ('10E1') is an integer in Ada.
         the_Text : constant String  := to_String (value_Text);
         Exponent : constant Natural := ada.Strings.fixed.Index (the_Text, ada.Strings.Maps.to_Set ("eE"));
      begin
         if         Exponent > the_Text'First
           and then ada.Strings.fixed.Index (the_Text, ".") = 0
           and then (for all Each of the_Text (the_Text'First .. Exponent - 1) => Each in '0' .. '9')
           and then (for all Each of the_Text (Exponent + 1 .. the_Text'Last)  => Each in '0' .. '9' | '+' | '-')
         then
            value_Text := +(the_Text (the_Text'First .. Exponent - 1) & ".0" & the_Text (Exponent .. the_Text'Last));
         end if;
      end;
   end make_Real;



   function is_beyond_its_Type (value_Text : in unbounded_String) return Boolean
   --
   --  True for a number which the type cannot hold ('#define HUGE_VAL 1.0e10000', which C takes
   --  as infinity), and which is no static value in Ada. One which is beyond the widest real
   --  type has no value, which the handler below takes for the same.
   --
   is
      the_Text : constant String := to_String (value_Text);
   begin
      if         the_Text /= ""
        and then (for all Each of the_Text => Each in '0' .. '9' | '.' | 'e' | 'E' | '+' | '-')
      then
         return abs Long_Long_Float'Value (the_Text) > (if    the_Base.Name = "float"  then Long_Long_Float (interfaces.C.C_float    'Last)
                                                        elsif the_Base.Name = "double" then Long_Long_Float (interfaces.C.double     'Last)
                                                        else                                Long_Long_Float (interfaces.C.long_double'Last));
      else
         return False;
      end if;

   exception
      when Constraint_Error =>
         return True;
   end is_beyond_its_Type;



   procedure make_Character (value_Text : in out unbounded_String)
   --
   --  Gives a character which is written as an escape by its position. One which is two
   --  escapes is a wide character, and the constant is then of that type.
   --
   is
   begin
      if    value_Text = "\a"  then value_Text := +"interfaces.c.char'Val (07)";
      elsif value_Text = "\b"  then value_Text := +"interfaces.c.char'Val (08)";
      elsif value_Text = "\e"  then value_Text := +"interfaces.c.char'Val (27)";
      elsif value_Text = "\f"  then value_Text := +"interfaces.c.char'Val (12)";
      elsif value_Text = "\n"  then value_Text := +"interfaces.c.char'Val (10)";
      elsif value_Text = "\r"  then value_Text := +"interfaces.c.char'Val (13)";
      elsif value_Text = "\t"  then value_Text := +"interfaces.c.char'Val (09)";
      elsif value_Text = "\v"  then value_Text := +"interfaces.c.char'Val (11)";
      elsif value_Text = "\\"  then value_Text := +"interfaces.c.char'Val (92)";
      elsif value_Text = "\'"  then value_Text := +"interfaces.c.char'Val (39)";
      elsif value_Text = "\""" then value_Text := +"interfaces.c.char'Val (34)";
      elsif value_Text = "\?"  then value_Text := +"interfaces.c.char'Val (63)";

      elsif      Length (value_Text) >= 1
        and then Element (value_Text, 1) = '\'
      then
         if         Length (value_Text) >= 5
           and then Slice  (value_Text, 5, 5) = "\"
         then
            the_Type       := Self.swig_type_Map_of_c_type.Element (+"wchar_t");
            new_c_Constant := c_variable.new_c_Variable (Name    => the_Name,
                                                         of_Type => the_Type);

            value_Text := +"interfaces.c.wchar_t'Val (8#" & Slice (value_Text, 2, Length (value_Text) - 4) & "# * 256 + "
                                                   & "8#" & Slice (value_Text, 6, Length (value_Text)    ) & "#)";
         else
            value_Text := +"interfaces.c.char'Val (8#" & Slice (value_Text, 2, Length (value_Text)) & "#)";
         end if;

      else
         the_Kind := c_Variable.a_Character;     -- The character itself, which Ada writes between quotes.
      end if;
   end make_Character;



   function binds_the_Function_which_it_names return Boolean
   --
   --  A constant which is a pointer to a function is the access of a function of the binding ('%constant int
   --  (*ADD) (int, int) = add;' is 'ADD : constant ... := add'Access'), so there must be one. Where the interface
   --  declares that function nowhere else ('%constant int addf (int x, int y);', of a function which is defined in a
   --  '%{ ... %}' block, as upstream's callbacks are), it is bound here, by the profile which the constant gives it:
   --  the core is given a declaration of it, as if the interface had one. True where the constant has the name of
   --  the function: the function itself is then what the constant stands for, as its access is taken in Ada, and
   --  no constant is made beside it, which Ada could not tell from it. (Until 2026-11-28 such a constant was left
   --  out, with a warning that its value names no function of its package.)
   --
   is
      use type C.int;

      the_Value    : constant String := ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both);
      the_Function : Node_Pointer;
      Status       : C.int with Unreferenced;
      Unused       : C.int with Unreferenced;
   begin
      if        SwigType_isfunctionpointer (the_swigType) = 0
        or else Self.getCurrentClass /= null
        or else the_Value = ""
        or else (for some Each of the_Value => not (ada.Characters.handling.is_alphanumeric (Each) or else Each = '_'))     -- No plain name: 'nullptr' is one,
        or else the_Value in "nullptr" | "NULL"                                                                           -- and names none;
        or else the_Value (the_Value'First) in '0' .. '9'                                                                 -- nor does '0', or '0L'.
      then
         return False;
      end if;

      declare
         Declared : constant Node_Pointer := Swig_symbol_clookup (const_String (-the_Value), null);
      begin
         if         Declared /= null
           and then Declared /= the_Node
         then   -- The interface declares the function, here or further on, and its own handler binds it.
            return False;
         end if;
      end;

      declare
         the_Type   : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (DOH_Pointer (the_swigType)));     -- 'p.f(int,int).int',
         Pointer    : constant SwigType_Pointer := SwigType_del_pointer (the_Type) with Unreferenced;            -- then 'f(int,int).int',
         Declarator : constant SwigType_Pointer := SwigType_pop_function (the_Type);                             -- then 'int', and 'f(int,int).'.
      begin
         the_Function := Node_Pointer (DohNewHash);

         DohSetfile (DOH_Pointer (the_Function), DohGetfile (DOH_Pointer (the_Node)));     -- Ahead of its parameters, which are given
         DohSetline (DOH_Pointer (the_Function), DohGetline (DOH_Pointer (the_Node)));     -- its place as they are made.

         set_Attribute (the_Function, "nodeType", "cdecl");
         set_Attribute (the_Function, "kind",     "function");
         set_Attribute (the_Function, "name",     the_Value);
         set_Attribute (the_Function, "sym:name", the_Value);
         set_Attribute (the_Function, "type",     String_Pointer (the_Type));
         set_Attribute (the_Function, "decl",     String_Pointer (Declarator));
         set_Attribute (the_Function, "parms",    String_Pointer (SwigType_function_parms (Declarator, the_Function)));

         declare     -- The parameters have the names which the constant gives them ('x' and 'y' above), which its type has not.
            Each  : Node_Pointer := Node_Pointer (get_Attribute (the_Function, "parms"));
            Named : Node_Pointer := Node_Pointer (get_Attribute (the_Node,     "ada:parms"));
         begin
            while    Each  /= null
              and then Named /= null
            loop
               if Attribute (Named, "name") /= ""
               then
                  set_Attribute (Each, "name", Attribute (Named, "name"));
               end if;

               Each  := next_Sibling (Each);
               Named := next_Sibling (Named);
            end loop;
         end;

         Unused := DohSetattr (DOH_Pointer (the_Function), DOH_Pointer (to_Doh ("parentNode")), DOH_Pointer (parent_Node (the_Node)));     -- By which its module is known.
      end;

      Status := swigMod.Language.item (Self.all).globalfunctionHandler (the_Function);

      Self.current_c_Node := doh_Node (the_Node);     -- The constant is the declaration which is being dealt with again.
      locate (doh_Node (the_Node));

      return the_Value = to_String (the_Name);
   end binds_the_Function_which_it_names;



   function left_Out (Reason : in String) return C.int
   --
   --  Says why the constant is not bound.
   --
   is
   begin
      warn (not_Bound, "Unable to bind the constant '" & the_Name & "', as " & Reason & ".");
      unindent_Log;

      return SWIG_OK;
   end left_Out;

begin
   indent_Log;
   dlog (+"");
   dlog ("'constantWrapper' -   Name: '"
        & the_Name
        & "'    swigType: '"
        & String'(+DOH_Pointer (the_swigType))
        & "'");

   Self.current_c_Node := doh_Node (the_Node);
   locate (doh_Node (the_Node));

   if is_a_named_Define
   then
      the_Type := the_Type_of_a_named_Define;

      if the_Type = null
      then
         dlog ("No constant: its value (" & Attribute (the_Node, "value") & ") holds a name which is not known.");
         unindent_Log;
         return SWIG_OK;
      end if;

   elsif binds_the_Function_which_it_names
   then
      unindent_Log;
      return SWIG_OK;

   else
      the_Type := Self.demand_c_Type_for (doh_swigType (the_swigType));     -- An unknown type is pruned later.
   end if;

   --  The core takes each character literal with a prefix for a 'wchar_t'. One which is given no other type (a
   --  '#define') is of the type which its prefix says: 'u'c'' is a 'char16_t', 'U'c'' a 'char32_t', and 'u8'c'' a
   --  character of UTF-8, which is a 'char' (2026-11-29; it was a 'wchar_t' still). The core writes the literal
   --  with its prefix for this. (Until 2026-11-28 it wrote each as 'L'...'', and such a constant was a 'wchar_t' of
   --  the same position.)
   --
   if         the_Type.Name = "wchar_t"
     and then get_Attribute (the_Node, "typefromvalue") /= null
     and then get_Attribute (the_Node, "stringval")     /= null
   then
      declare
         the_Literal : constant String := ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both);
         its_Type    : constant String := (if    the_Literal'Length > 1 and then the_Literal (the_Literal'First .. the_Literal'First + 1) = "u'"  then "char16_t"
                                           elsif the_Literal'Length > 1 and then the_Literal (the_Literal'First .. the_Literal'First + 1) = "U'"  then "char32_t"
                                           elsif the_Literal'Length > 2 and then the_Literal (the_Literal'First .. the_Literal'First + 2) = "u8'" then "char"
                                           else                                                                                                          "");
      begin
         if         its_Type /= ""
           and then Self.swig_type_Map_of_c_type.contains (+its_Type)
         then
            the_Type := Self.swig_type_Map_of_c_type.Element (+its_Type);
         end if;
      end;
   end if;

   --  The core takes a string of UTF-16 or of UTF-32 for a narrow one, as its scanner drops the prefix. One which is
   --  given no other type (a '#define') is of the type which its prefix says, which the parser notes on the node
   --  ("ada:prefix"): 'u"title"' is a pointer to 'char16_t', and 'U"title"' one to 'char32_t', a wide string which the
   --  wrapper defines (below). (Until 2026-12-18 nothing was noted, and such a constant was a string of 'char' of the
   --  same text, where C has a 'const char16_t*'.)
   --
   if         the_Type.is_a_String
     and then get_Attribute (the_Node, "typefromvalue") /= null
     and then Attribute (the_Node, "ada:prefix") in "u" | "U"
   then
      the_Type := Self.demand_c_Type_for (doh_swigType (to_Doh (if Attribute (the_Node, "ada:prefix") = "u" then "p.q(const).char16_t"
                                                                                                               else "p.q(const).char32_t")));
      is_typed_by_its_Prefix := True;
   end if;

   new_c_Constant      := c_variable.new_c_Variable (Name    => the_Name,
                                                     of_Type => the_Type);
   note_the_Text_of_a_Pointer (the_Node, new_c_Constant);     -- Where it points to the characters of a string literal.
   dlog ("the_Type.Name => '" & the_Type.Name & "'");

   declare
      use swigg.Utility;

      value_Text : unbounded_String := +literal_Text;
      the_Reason : constant String  := Reason_to_leave_out (value_Text);
      is_Numeric : constant Boolean := not (        new_c_Constant.my_Type.qualified_Name = "Character"
                                            or else new_c_Constant.my_Type.is_a_String);     -- A pointer to 'char', or a typedef of it.
   begin
      dlog ("value_Text => '" & value_Text & "'");

      if         C."/=" (SwigType_ismemberpointer (the_swigType), 0)
        and then Self.in_cpp_Mode
      then
         --  A pointer to a class member ('%constant double (Shape::*AREAPT) (void) = &Shape::area;') has no value
         --  which Ada can state. The wrapper defines it, as a constant object of C linkage, which Ada imports as a
         --  constant of the type of 'swig' for it (until 2026-11-24 it was left out, and then it was a variable).
         --
         declare
            the_Symbol : constant unbounded_String := wrapper_Symbol (Self, "swig_ada_" & to_String (the_Name));
            the_Type   : constant SwigType_Pointer := SwigType_Pointer (doh_Copy (doh_Item (the_swigType)));
            Unused     :          SwigType_Pointer with Unreferenced;
         begin
            Unused := SwigType_add_qualifier (the_Type, const_String (-"const"));     -- The pointer itself is constant.

            print_to (DOH_Pointer (Self.f_Ada),   "extern " & String'(+doh_Item (SwigType_str (the_Type, const_String (-to_String (the_Symbol)))))
                                                & " = " & to_String (value_Text) & ";" & NL & NL);     -- 'extern', as a constant has no linkage else.
            new_c_Constant.link_Symbol  := the_Symbol;
            new_c_Constant.from_Wrapper := True;
            enter_the_Constant;
         end;

      elsif      the_Type.wide_string_Element /= ""
        and then get_Attribute (the_Node, "stringval") /= null
      then
         --  A wide string ('#define TITLE L"title"') is a pointer to its characters, which Ada has no literal for. The
         --  wrapper defines the pointer, as a constant object of C linkage, and Ada imports it, as it does a pointer
         --  to a class member (above). (Until 2026-12-18 the text between the quotes was written as the value, which
         --  names nothing: the spec did not compile.)
         --
         --  The wrapper names the macro where it knows it, as it does where it includes the header which defines it:
         --  the string is then the one which the library has. Otherwise it writes the literal, from the text which
         --  the core holds ('as_C_literal_Text').
         --
         declare
            use type swig_Module.swig_Module_view;

            the_Element : constant String           := the_Type.wide_string_Element;
            the_Prefix  : constant String           := (if    the_Element = "char16_t" then "u"
                                                        elsif the_Element = "char32_t" then "U"
                                                        else                                "L");
            the_Symbol  : constant unbounded_String := wrapper_Symbol (Self, "ada_constant_" & to_String (the_Name));
            the_Macro   : constant String           := Attribute (the_Node, "name");
            is_a_Name   : constant Boolean          :=          the_Macro /= ""
                                                       and then (for all Each of the_Macro => Each in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_');
            --  In C the names of the characters of UTF-16 and of UTF-32 are those of a header ('<uchar.h>'), which a
            --  header that has such a string in a macro need not include: where the string alone says the type, the
            --  wrapper takes it from a string of that prefix.
            --
            in_the_Wrapper : constant String        := (if         is_typed_by_its_Prefix
                                                          and then not Self.in_cpp_Mode then "__typeof__ (*" & the_Prefix & """"")"
                                                                                        else the_Element);
            Opening     : constant String           :=   (if Self.in_cpp_Mode then "extern ""C"" { extern " else "")     -- 'extern', as a constant of C++ has no linkage else.
                                                       & "const " & in_the_Wrapper & "* const " & to_String (the_Symbol) & " = ";
            Closing     : constant String           := (if Self.in_cpp_Mode then "; }" else ";");
            the_Literal : constant String           := the_Prefix & '"' & as_C_literal_Text (whole_Attribute (the_Node, "stringval")) & '"';     -- A nul among its characters too.
         begin
            if Self.current_Module = Self.Module_top'Access     -- That of a module which is imported is in its own wrapper.
            then
               if is_a_Name
               then
                  define_a_Constant (Self, the_Symbol,   "#ifdef " & the_Macro               & NL
                                                       & Opening & the_Macro   & Closing     & NL
                                                       & "#else"                             & NL
                                                       & Opening & the_Literal & Closing     & NL
                                                       & "#endif");
               else
                  define_a_Constant (Self, the_Symbol, Opening & the_Literal & Closing);
               end if;
            end if;

            new_c_Constant.link_Symbol  := the_Symbol;
            new_c_Constant.from_Wrapper := True;
            enter_the_Constant;
         end;

      elsif the_Reason /= ""
      then
         return left_Out (the_Reason);

      elsif is_a_Pointer
      then
         declare
            is_Bound : Boolean;
         begin
            bind_the_Pointer (is_Bound);

            if not is_Bound
            then
               return left_Out ("its value (" & ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both) & ") is not one which Ada can state");
            end if;
         end;

      else
         --  A character which is the value of a constant of a type of numbers that is no character ('%constant signed
         --  char A = 'a';', '%constant int I = '\n';') is the number of its position, converted to that type as C
         --  converts it, so it is worked out as it is written, with its quotes. (Until 2026-12-11 the text between
         --  its quotes was worked out, 'a', which names nothing, and the constant was left out, with a warning, where
         --  a constant variable of the same, 'const signed char a = 'a';', was 97.)
         --
         if         is_a_Character_alone
           and then (        the_Type.is_an_Integer
                     or else the_Type.is_a_Truth
                     or else the_Type.is_a_Real
                     or else the_Type.is_an_Enumeration)
         then
            value_Text := +ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both);
         end if;

         if the_Type.is_a_wide_Character
         then
            --  A wide character is given by its position ('#define W L'a'' is 'interfaces.c.wchar_t'Val (97)'), whether
            --  it is a literal, whose character the core holds, or an expression. (Until 2026-11-27 the text between
            --  the quotes of a literal was written as it stands, 'a', which named nothing, or a constant of that name.)
            --  So is one of UTF-16 or of UTF-32, of its own type (above).
            --
            value_Text := +wide_Value (Self, the_Node, of_Type => the_Type);

            if value_Text = ""
            then
               return left_Out (  "its value (" & ada.Strings.fixed.Trim (Attribute (the_Node, "value"), ada.Strings.Both)
                                & ") is not one which Ada can state");
            end if;

         elsif      is_Numeric
           and then not the_Type.is_a_Character            -- A character is given as it is written, or by its position.
           and then is_worked_Out (value_Text)
         then
            if is_of_no_Literal     -- Otherwise the value is as Ada writes it.
            then
               --  Ada refuses it, so the constant is imported, as a constant variable of such a value is. (Until
               --  2026-12-20 it was written as ''Enum_Val (3)', and the spec did not compile.)
               --
               define_in_the_Wrapper (underlying_Type_of (the_Base),
                                      the_Value => "(" & to_String (value_Text)
                                                 & (if c_Expressions."=" (underlying_Type_of (the_Base), c_Expressions.an_unsigned_long_long) then "ULL" else "") & ")",
                                      by_Macro  => False);
               value_Text := null_unbounded_String;
            end if;

         elsif      is_Numeric
           and then not the_Type.is_a_Character
           and then (        is_given_by_the_Wrapper
                     or else is_a_Literal_of_the_Wrapper
                     or else is_evaluated_by_the_Wrapper)
         then
            value_Text := null_unbounded_String;     -- It has no value which Ada states: the constant is imported.

         elsif the_Type.is_an_Enumeration
         then   -- As a number which is not worked out is left out (below). (Until 2026-12-20 it was written as it is, and the spec did not compile.)
            return left_Out ("its value (" & to_String (value_Text) & ") is not one which Ada can state");

         elsif is_Numeric
         then   -- The value is given as it is written, where that can be made an expression of Ada.
            the_Kind := c_Variable.as_Written;
            strip_c_integer_literal_qualifiers_in (value_Text);

            if Index (value_Text, "<=>") /= 0
            then   -- Whose result is no number.
               return left_Out ("its value is a three way comparison");
            end if;

            --  A real number: a 'long double' too. (Until 2026-12-18 one of that type was given as it is written,
            --  so that '#define HUGE_VALL 1e10000L', of <math.h>, was '1e10000', which is an integer to Ada and
            --  beyond the type: the spec did not compile.)
            --
            if the_Base.is_a_Real
            then
               make_Real (value_Text);

               if is_beyond_its_Type (value_Text)
               then
                  return left_Out ("its value (" & to_String (value_Text) & ") is beyond the range of its type");
               end if;

            elsif the_Type.is_a_Character
            then
               --  A character which is no literal, but an expression ('#define C ((char) 200)'), is given by its
               --  position, as a constant of the type is. (Until 2026-11-27 its text was put between quotes.)
               --
               if         get_Attribute (the_Node, "stringval") = null
                 and then to_String (value_Text) = Attribute (the_Node, "value")
                 and then Length (value_Text) > 1
               then
                  begin
                     value_Text := +number_Value (Self, to_String (value_Text), of_Type => the_Type);
                  exception
                     when Constraint_Error =>
                        return left_Out ("its value (" & to_String (value_Text) & ") is not one which Ada can state");
                  end;
               else
                  make_Character (value_Text);
               end if;
            end if;

            --  What is left is given as it is written where it names a constant of the module whose value is given so
            --  too. An expression of numbers alone which is not worked out is one whose value C does not define (a
            --  division by zero, a shift by more than the width of its type, a real number which is beyond its type),
            --  and Ada would refuse it too.
            --
            if         the_Base.is_a_Number
              and then Index (value_Text, "interfaces.c.") = 0
              and then (        not is_plain_Expression (to_String (value_Text))
                        or else (         not names_a_Constant (to_String (value_Text))
                                  and then not is_a_plain_Number (to_String (value_Text))))
            then
               return left_Out ("its value (" & to_String (value_Text) & ") is not one which Ada can state");
            end if;
         end if;

         new_c_Constant.Value           := value_Text;
         new_c_Constant.value_Kind      := the_Kind;
         new_c_Constant.sized_Type      := the_sized_Type;
         new_c_Constant.is_empty_String := value_Text = "" and then not is_Numeric;     -- '#define EMPTY ""'.
         enter_the_Constant;
      end if;
   end;

   --  old ...
   --
   declare
      use type C.int;
   begin
      freshen_current_module_Package (Self, the_Node);

      if         not is_of_a_taken_Name
        and then Self.addSymbol (-the_Name, the_Node, Self.symbol_Scope) = 0
      then
         return SWIG_ERROR;
      end if;
   end;

   declare
      the_swigType : SwigType_Pointer := SwigType_Pointer (get_Attribute (the_Node, "type"));
      is_enum_item : constant Boolean := String' (+node_Type (the_Node)) = "enumitem";

   begin
      if is_Enum_item
      then   -- Adjust the enum type for the Swig_typemap_lookup.
         the_swigType := SwigType_Pointer (get_Attribute (parent_Node (the_Node),
                                                          "enumtype"));           -- We want the same adatype typemap for all the enum items so we use the enum type (parent node).
         set_Attribute (the_Node, "type", String_Pointer (the_swigType));
      end if;
   end;

   --  new ...
   --
   Self.prior_c_Declaration := new_c_Constant.all'Access;

   unindent_Log;
   return SWIG_OK;
end constantWrapper;
