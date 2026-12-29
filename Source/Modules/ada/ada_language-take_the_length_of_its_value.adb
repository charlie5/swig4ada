separate (ada_Language)


procedure take_the_Length_of_its_Value (Self : access Item;   the_Node : in Node_Pointer;   the_Variable : in c_Variable.view)
--
--  Gives a variable which is an array whose first length is not written, and which has a value, the length of that
--  value, as C gives it ('int primes [] = {2, 3, 5};' is of three, 'char name [] = "abc";' of four, with its nul, and
--  'int grid [][2] = {1, 2, 3};' of two rows): the variable is imported by its symbol, and the object which that
--  names is of that length. (Until 2026-12-29 such a variable had no bounds, as one which a header declares with no
--  length and defines elsewhere must have, 'extern int primes [];': each element was read and written rightly, and
--  its ''Length', its ''Last' and a loop over it were not those of the array. A constant which is given its value
--  has had the length of that value since 2026-11-26, by 'array_Aggregate'.)
--
--  The items of the value are counted, and none is worked out: the variable is not given its value, so it does not
--  matter what an element is, only that it is one. And nothing is guessed. The length is taken only where each item
--  is seen to be one element, or one row, and the variable is otherwise left with no bounds, as it was:
--
--  - A string is the whole of an array of characters of one dimension, with its nul ('char name [] = "abc";', and
--    one of wide characters, a character of UTF-16 beyond 65,535 being two).
--
--  - Of an array of one dimension of numbers, characters, enumerations or pointers, each item is one element,
--    whatever it is written as, in braces of its own or not. Of an array of anything else (a structure, a class),
--    each item in braces is one, and an item which is not may be one member of an element ('struct point pts [] =
--    {1, 2, 3, 4};' is of two), so the value is not counted.
--
--  - Of an array of more dimensions, each item in braces is a row, and so is a string in an array of characters of
--    two ('char names [][4] = {"ab", "cd"};'); where no item is either, the items fill the rows in order, as C has
--    it. A value which mixes the two is not counted.
--
--  - A name which the core does not know, where it is not within brackets, may be a macro of a header which the tool
--    is not shown, and may stand for several elements or for none ('int codes [] = { STANDARD_CODES };'): a value
--    with one is not counted. 'NULL' is taken for the one null pointer which the standard has it be.
--
--  - Nor is one with a designator ('[5] = 1'), an argument list of a template, whose commas part no elements, or a
--    raw string.
--
--  The value may be that of a declaration which follows the one that the handler is given ('extern int primes [];' of
--  a header, and 'int primes [] = {2, 3, 5};' after it): the core takes the second for the first again, and hands it
--  on to nothing.
--
is
   use type C.int;

   not_Counted : exception;     -- The value is one whose items are not seen to be an element each.

   the_Shape  : constant array_Shape    := Shape_of (the_Variable);
   Dimensions : constant Natural        := Natural (the_Shape.Bounds.Length);
   the_Scope  : constant Symtab_Pointer := Symtab_Pointer (get_Attribute (the_Node, "sym:symtab"));


   function Declaration_with_the_Value return Node_Pointer
   --
   --  The declaration of the variable which has its value: the one which the handler is given, or the first of those
   --  which the core has taken for that one again, where it is of the type of the first, as that is written. Null
   --  where none has a value.
   --
   is
      function whole_Type (of_the_Node : in Node_Pointer) return String     -- With its declarator, which the core has put into
      is (Attribute (of_the_Node, "decl") & Attribute (of_the_Node, "type"));     -- the type of the one which it hands on alone.

      Each : Node_Pointer := the_Node;
   begin
      while Each /= null
      loop
         if         (        get_Attribute (Each, "value")     /= null
                     or else get_Attribute (Each, "stringval") /= null)
           and then Attribute (Each, "nodeType") = "cdecl"
           and then whole_Type (Each) = whole_Type (the_Node)
         then
            return Each;
         end if;

         Each := Node_Pointer (get_Attribute (Each, "csym:nextSibling"));
      end loop;

      return null;
   end Declaration_with_the_Value;

   the_Valued : constant Node_Pointer := Declaration_with_the_Value;


   type item_Counts is     -- Of the items of a value in braces, by what each begins as.
      record
         Plain  : Natural := 0;     -- An expression.
         Braced : Natural := 0;     -- Braces of its own.
         Texts  : Natural := 0;     -- A string literal.
      end record;


   function is_a_Word_of_the_Language (the_Name : in String) return Boolean
   --
   --  A name which stands for one value or for a part of one expression whatever a header says: the words of C and
   --  of C++ which an expression may hold, and the null pointer of the standard.
   --
   is (the_Name in   "sizeof" | "alignof"  | "_Alignof" | "__alignof__" | "true"    | "false"    | "nullptr"  | "NULL"
                   | "int"    | "short"    | "long"     | "signed"      | "unsigned" | "char"    | "float"    | "double"
                   | "bool"   | "_Bool"    | "void"     | "wchar_t"     | "char8_t"  | "char16_t" | "char32_t"
                   | "const"  | "volatile" | "struct"   | "union"       | "enum"     | "class"   | "typename"
                   | "not"    | "and"      | "or"       | "xor"         | "compl"    | "bitand"  | "bitor"    | "not_eq");


   function is_Known (the_Name : in String) return Boolean     -- To the core, from the scope of the variable.
   is (        is_a_Word_of_the_Language (the_Name)
       or else Swig_symbol_clookup (const_String (-the_Name), the_Scope) /= null);


   function Items_of (the_Value : in String) return item_Counts
   --
   --  The items of a value in braces, counted by what each begins as. Raises 'not_Counted' where the value is not in
   --  braces, or holds what may not be one element for each item (see above).
   --
   is
      Text : constant String := ada.Strings.fixed.Trim (the_Value, ada.Strings.Both);

      Result : item_Counts;
      Each   : Positive;
      Depth  : Natural := 0;     -- Of the brackets and of the braces within those of the value.

      type item_State is (None, Plain, Braced, Closed, Texts);     -- 'Closed': an item in braces, past its last brace.
      Item : item_State := None;

      Before       : Character := ' ';       -- The last character which is neither a blank nor a part of a comment.
      is_Selected  : Boolean   := False;     -- A point or an arrow is ahead of what is now read, which is then a member.

      function is_at (Mark : in String) return Boolean
      is (         Each + Mark'Length - 1 <= Text'Last - 1
          and then Text (Each .. Each + Mark'Length - 1) = Mark);

      function is_of_a_Name (the_Character : in Character) return Boolean
      is (the_Character in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_');

      procedure end_the_Item
      is
      begin
         case Item
         is
            when None             =>   raise not_Counted;     -- Nothing between two commas.
            when Plain            =>   Result.Plain  := Result.Plain  + 1;
            when Braced | Closed  =>   Result.Braced := Result.Braced + 1;
            when Texts            =>   Result.Texts  := Result.Texts  + 1;
         end case;

         Item := None;
      end end_the_Item;

      procedure pass_the_Literal     -- A string or a character, from its first quote to past its last.
      is
         Quote : constant Character := Text (Each);
      begin
         loop
            Each := Each + 1;

            if Each > Text'Last - 1
            then
               raise not_Counted;     -- It is not closed.
            end if;

            if Text (Each) = '\'
            then
               Each := Each + 1;     -- What an escape names ends no literal.

            elsif Text (Each) = Quote
            then
               Each := Each + 1;
               return;
            end if;
         end loop;
      end pass_the_Literal;

      procedure pass_the_Number     -- With its suffix, its exponent and the quotes which part its digits ('1'000', '0x1p-3').
      is
      begin
         while      Each <= Text'Last - 1
           and then (        is_of_a_Name (Text (Each))
                     or else Text (Each) in '.' | '''
                     or else (         Text (Each) in '+' | '-'
                              and then Text (Each - 1) in 'e' | 'E' | 'p' | 'P'))
         loop
            Each := Each + 1;
         end loop;
      end pass_the_Number;

      procedure pass_the_Name     -- With the scopes which it is named within ('lib::Size'), and held against what the core knows.
      is
         First : constant Positive := Each;
      begin
         while      Each <= Text'Last - 1
           and then (        is_of_a_Name (Text (Each))
                     or else (is_at ("::") and then Each + 2 <= Text'Last - 1 and then is_of_a_Name (Text (Each + 2))))
         loop
            Each := Each + (if Text (Each) = ':' then 2 else 1);
         end loop;

         if         Each <= Text'Last - 1
           and then Text (Each) in '"' | '''
         then   -- The prefix of a literal ('L"abc"', 'u8'a''). A raw string ends otherwise than at its first quote.
            if         Text (Each) = '"'
              and then Text (Each - 1) = 'R'
            then
               raise not_Counted;
            end if;

         elsif      Depth = 0
           and then not is_Selected     -- No member of what is ahead of it ('limits.low', 'held->low').
           and then not is_Known (Text (First .. Each - 1))
         then
            raise not_Counted;     -- It may be a macro which the tool is not shown, for several elements or for none.
         end if;
      end pass_the_Name;

   begin
      if        Text'Length < 2
        or else Text (Text'First) /= '{'
        or else Text (Text'Last)  /= '}'
      then
         raise not_Counted;
      end if;

      Each := Text'First + 1;

      while Each <= Text'Last - 1
      loop
         if is_at ("/*") or else is_at ("//")
         then   -- A comment, which the core keeps within braces, as it does the marks of a place about what a macro gives.
            declare
               Ending : constant String  := (if is_at ("/*") then "*/" else [1 => ascii.LF]);
               Last   : constant Natural := ada.Strings.fixed.Index (Text, Ending, From => Each + 2);
            begin
               Each := (if Last = 0 then Text'Last else Last + Ending'Length);
            end;

         elsif Text (Each) in ' ' | ascii.HT | ascii.LF | ascii.CR | ascii.VT | ascii.FF
         then
            Each := Each + 1;

         else
            declare
               Here     : constant Character := Text (Each);
               is_First : constant Boolean   := Item = None and then Here /= ',';     -- Of its item.
               Selects  :          Boolean   := False;                                -- It is a point or an arrow.
            begin
               if is_First
               then
                  if Here = '['
                  then
                     raise not_Counted;     -- A designator ('[5] = 1'), which says which element it is.
                  end if;

                  Item := (if    Here = '{' then Braced
                           elsif Here = '"' then Texts
                                            else Plain);

               elsif      Item = Closed
                 and then Here /= ','
               then
                  raise not_Counted;     -- Something follows the braces of an item, which is then none that is known.
               end if;

               case Here
               is
                  when '"' | ''' =>
                     pass_the_Literal;

                  when '(' | '[' | '{' =>
                     Depth := Depth + 1;
                     Each  := Each  + 1;

                  when ')' | ']' | '}' =>
                     if Depth = 0
                     then
                        raise not_Counted;
                     end if;

                     Depth := Depth - 1;
                     Each  := Each  + 1;

                     if         Depth = 0
                       and then Item = Braced
                     then
                        Item := Closed;
                     end if;

                  when ',' =>
                     if Depth = 0
                     then
                        end_the_Item;
                     end if;

                     Each := Each + 1;

                  when '<' =>
                     if         Self.in_cpp_Mode
                       and then Depth = 0
                       and then Before /= '<'
                       and then not is_at ("<<")
                       and then not is_at ("<=")
                     then
                        raise not_Counted;     -- It may open the arguments of a template, whose commas part no elements.
                     end if;

                     Each := Each + 1;

                  when '0' .. '9' =>
                     pass_the_Number;

                  when '.' =>
                     if         Each < Text'Last - 1
                       and then Text (Each + 1) in '0' .. '9'
                     then
                        pass_the_Number;     -- '.5'.
                     else
                        Selects := True;
                        Each    := Each + 1;
                     end if;

                  when '-' =>
                     Selects := is_at ("->");
                     Each    := Each + (if Selects then 2 else 1);

                  when 'a' .. 'z' | 'A' .. 'Z' | '_' =>
                     declare
                        First : constant Positive := Each;
                     begin
                        pass_the_Name;

                        if         is_First
                          and then Each <= Text'Last - 1
                          and then Text (Each) = '"'
                          and then (for all Letter of Text (First .. Each - 1) => Letter in 'L' | 'u' | 'U' | '8')
                        then
                           Item := Texts;     -- A string with a prefix.
                        end if;
                     end;

                  when others =>
                     Each := Each + 1;
               end case;

               Before      := Here;
               is_Selected := Selects;
            end;
         end if;
      end loop;

      if Depth /= 0
      then
         raise not_Counted;
      end if;

      if Item /= None     -- C allows a comma after the last item.
      then
         end_the_Item;
      end if;

      return Result;
   end Items_of;


   function Element_less_its_Dimensions return SwigType_Pointer     -- As the core has it, less its typedefs.
   is
      the_Type : constant SwigType_Pointer := SwigType_typedef_resolve_all (SwigType_Pointer (get_Attribute (the_Node, "type")));
      Unused   :          SwigType_Pointer;
   begin
      loop
         while SwigType_isqualifier (the_Type) /= 0
         loop
            Unused := SwigType_del_qualifier (the_Type);
         end loop;

         exit when SwigType_isarray (the_Type) = 0;

         Unused := SwigType_del_array (the_Type);
      end loop;

      return the_Type;
   end Element_less_its_Dimensions;


   function is_of_narrow_Characters return Boolean     -- 'char', with a sign or with none, and a character of UTF-8.
   is (        the_Shape.Element.is_a_Character
       or else the_Shape.Element.is_a_Character_of_UTF_8
       or else to_String (the_Shape.Element.less_its_Typedefs.Name) in "signed char" | "unsigned char");

   function is_of_Characters return Boolean
   is (        is_of_narrow_Characters
       or else the_Shape.Element.is_a_wide_Character);

   function is_of_single_Values return Boolean     -- Each element is one value, which braces of its own do not part.
   is
   begin
      if        is_of_Characters
        or else the_Shape.Element.is_an_Integer
        or else the_Shape.Element.is_a_Real
        or else the_Shape.Element.is_a_Truth
        or else the_Shape.Element.is_an_Enumeration
        or else the_Shape.Element.is_a_String
      then
         return True;
      end if;

      declare
         its_Type : constant SwigType_Pointer := Element_less_its_Dimensions;
      begin
         return        SwigType_ispointer       (its_Type) /= 0     -- To a function too.
                or else SwigType_ismemberpointer (its_Type) /= 0;
      end;
   end is_of_single_Values;


   function Length_of_the_String return Positive     -- With the nul which ends it.
   is
      the_Text : constant String := whole_Attribute (the_Valued, "stringval");     -- A nul among its characters too.
   begin
      if Dimensions /= 1
      then
         raise not_Counted;

      elsif is_of_narrow_Characters
      then
         return the_Text'Length + 1;

      elsif the_Shape.Element.is_a_wide_Character
      then
         declare
            is_UTF_16     : constant Boolean             := to_String (the_Shape.Element.less_its_Typedefs.Name) = "char16_t";
            the_Positions : constant character_Positions := (if is_UTF_16 then in_UTF_16 (Positions_of (the_Text))
                                                                           else            Positions_of (the_Text));
         begin
            return the_Positions'Length + 1;
         end;
      else
         raise not_Counted;
      end if;
   end Length_of_the_String;


   function Length_of_the_Items return Positive
   is
      the_Items : constant item_Counts := Items_of (Attribute (the_Valued, "value"));
      Total     : constant Natural     := the_Items.Plain + the_Items.Braced + the_Items.Texts;
   begin
      if Total = 0
      then
         raise not_Counted;     -- Empty braces, which give an array no length.
      end if;

      if Dimensions = 1
      then
         if is_of_single_Values
         then
            if         is_of_Characters
              and then the_Items.Texts > 0
            then
               raise not_Counted;     -- A string in braces is the whole of the array ('char name [] = {"abc"};').
            end if;

            return Total;

         elsif the_Items.Braced = Total
         then
            return Total;     -- Each a whole element.
         else
            raise not_Counted;
         end if;
      end if;

      if        the_Items.Braced = Total
        or else (         Dimensions = 2          -- A string is a row of characters.
                 and then is_of_Characters
                 and then the_Items.Plain = 0)
      then
         return Total;

      elsif      the_Items.Braced = 0
        and then the_Items.Texts  = 0
        and then is_of_single_Values
      then   -- The braces of each row are left out, and the items fill the rows in order.
         declare
            in_a_Row : Positive := 1;
         begin
            for Dimension in 2 .. Dimensions
            loop
               in_a_Row := in_a_Row * (the_Shape.Bounds.Element (Dimension) + 1);     -- Raises where a length is not known.
            end loop;

            return (Total + in_a_Row - 1) / in_a_Row;
         end;
      else
         raise not_Counted;
      end if;
   end Length_of_the_Items;

begin
   if        the_Shape.Element = null
     or else the_Shape.Bounds.first_Element /= -1     -- Its length is written,
     or else the_Variable.length_is_not_Known         -- or is written and not worked out.
     or else the_Valued = null
   then
      return;
   end if;

   for Dimension in 2 .. Dimensions
   loop
      if the_Shape.Bounds.Element (Dimension) < 0
      then
         return;
      end if;
   end loop;

   declare
      Length : constant Positive := (if get_Attribute (the_Valued, "stringval") /= null then Length_of_the_String
                                                                                        else Length_of_the_Items);
   begin
      if the_Variable.array_Bounds.is_Empty     -- It is declared by a typedef of an array, which gives its first dimension
      then                                      -- no length: it has the bounds of that type, with the length of its value.
         the_Variable.array_Bounds := the_Shape.own_Bounds;
      end if;

      the_Variable.array_Bounds.replace_Element (1, Length - 1);
   end;

exception
   when not_Counted | Constraint_Error =>
      null;     -- It has no bounds, as it had.
end take_the_Length_of_its_Value;
