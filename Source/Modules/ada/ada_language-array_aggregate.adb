separate (ada_Language)


function array_Aggregate (Self : access Item;   the_Node : in Node_Pointer;   the_Variable : in c_Variable.view) return String
--
--  The value of an array of constants as an Ada aggregate ('(1, 2, 3)', and '((1, 2, 3), (4, 5, 6))' of two
--  dimensions; later on 2026-11-26), where it is an array of numbers or characters and each element is worked out
--  as the constant of its type would be, or an array of characters of one dimension whose value is a string
--  ('const char name [8] = "FIX.a.a";', its characters and the nul which ends it); otherwise "". An array whose
--  first length is not given ('const int arr1 [] = {1, 2, 3};') takes the length of its value, and the elements
--  which the value does not give are zero, as in C. A value which leaves out the braces of a dimension within fills
--  its rows in order, as in C (later on 2026-11-27). An element of another type is not worked out.
--
--  An array of truth values, and one of an enumeration, are given their values too, and so are one whose value
--  is empty braces ('const int none [2] = {};', each element of which is zero) and one whose value is the empty
--  string ('const char empty [] = "";', which is its nul alone). (Until 2026-11-28 each was left out, with a
--  warning.) An element of an enumeration is written by its number, of a type which the Ada model names later:
--  'the_enumeration_Marker' stands for that type and the attribute which gives a value of it by its number, and
--  the source generator puts them in its place. An element which the value does not give is zero, which an
--  enumeration must then have a literal for.
--
--  A constant which a typedef of an array declares ('typedef double triple [3];  const triple origin = {1, 2, 3};',
--  and a typedef of a 'std::array', which the model has as its array) has no bounds of its own: they are those of
--  its type, and of the arrays which the elements of that are in turn, and the value is of that type. (Until
--  2026-12-11 such a constant was left out, with a warning.)
--
--  Where that typedef gives no length ('typedef int nums_t [];  static const nums_t numbers = {1, 2, 3};'), the constant
--  takes the length of its value, as one which is written as the array itself does, and is then declared with its bounds
--  ('nums_t (0 .. 2)'). (Until 2026-12-19 it was left out, with a warning, and a member of a class was imported with no
--  bounds.) One whose typedef has a length which is not worked out is left out still, as its value need not fill it.
--
--  An array of wide characters ('const wchar_t marks [3] = {L'a', L'b', L'c'};', and one of 'char16_t' or of
--  'char32_t') is given its value too, each element by its position, as a constant of the type is ('wide_Value').
--  (Until later on 2026-12-11 it was left out, with a warning.)
--
--  A 'std::array' is a structure whose one member is its array, so its value may have a pair of braces for the
--  structure and another for the array ('const std::array<int, 2> limits = {{10, 20}};'), and either pair may be
--  left out, as those of any aggregate within another may: 'braced_Aggregate' reads the braces of a dimension as
--  those of the structure where the dimension is of such an instance. (Until later on 2026-12-11 the braces of
--  each dimension were read as those of an array of C, and a constant which was written with both pairs was left
--  out, with a warning.) A number may be in braces of its own too ('{{10}, {20}}' of two numbers), as C allows.
--
is
   use type c_Type.a_c_type_Kind;

   function as_plain_Text (the_Text : in String) return String
   --
   --  The text of a value with a blank in the place of each comment ('{1, /* two */ 2}'), which the core keeps within braces, as it
   --  does the marks of a place ('/*@SWIG:ops.def,1,include@*/') about what a macro or an '#include' gives, and of each end of a
   --  line. What stands within quotes is as it was. (Until 2026-12-20 an array with a comment among its elements was left out,
   --  with a warning, and so was one whose first element stands on the line after its brace.)
   --
   is
      Result : unbounded_String;
      Each   : Natural   := the_Text'First;
      Quote  : Character := ' ';     -- That of the string or of the character which is being read, if any.

      function is_at (Mark : in String) return Boolean
      is (         Each + Mark'Length - 1 <= the_Text'Last
          and then the_Text (Each .. Each + Mark'Length - 1) = Mark);
   begin
      while Each <= the_Text'Last
      loop
         if         Quote = ' '
           and then (is_at ("/*") or else is_at ("//"))
         then
            declare
               Ending : constant String  := (if is_at ("/*") then "*/" else (1 => ascii.LF));
               Last   : constant Natural := ada.Strings.fixed.Index (the_Text, Ending, From => Each + 1);
            begin
               append (Result, ' ');
               Each := (if Last = 0 then the_Text'Last + 1 else Last + Ending'Length);
            end;

         else
            append (Result, (if         Quote = ' '
                               and then the_Text (Each) in ascii.LF | ascii.CR | ascii.HT then ' '
                                                                                          else the_Text (Each)));
            if         Quote /= ' '
              and then the_Text (Each) = '\'
              and then Each < the_Text'Last
            then   -- What an escape names ends no string.
               Each := Each + 1;
               append (Result, the_Text (Each));

            elsif Quote = the_Text (Each)
            then
               Quote := ' ';

            elsif      Quote = ' '
              and then the_Text (Each) in '"' | '''
            then
               Quote := the_Text (Each);
            end if;

            Each := Each + 1;
         end if;
      end loop;

      return to_String (Result);
   end as_plain_Text;


   value_Text    : constant String  := as_plain_Text (Attribute (the_Node, "value"));
   is_by_Typedef : constant Boolean := the_Variable.array_Bounds.is_Empty;

   the_Bounds    : c_Variable.array_Bounds_Vectors.Vector := the_Variable.array_Bounds;     -- Of each dimension: -1 where the length is not given.
   own_Bounds    : c_Variable.array_Bounds_Vectors.Vector;                                  -- Those of a typedef which gives no length to its first.


   function element_of_the_Array return c_Type.view
   --
   --  The type of an element, or null where the variable is no array whose shape is known. The bounds of an array
   --  which a typedef declares are gathered, and so are those of the arrays which the elements of an array are in
   --  turn ('const std::array<triple, 2> pair', where 'triple' is a typedef of an array of three).
   --
   is
      the_Type : c_Type.view := the_Variable.my_Type;
   begin
      if the_Type = null
      then
         return null;
      end if;

      if not is_by_Typedef
      then
         if the_Type.c_type_Kind /= c_Type.array_Type
         then
            return null;
         end if;

         the_Type := the_Type.element_Type;     -- Of the array whose bounds the variable has.
      end if;

      loop
         the_Type := the_Type.ultimate_base_Type;
         exit when the_Type.c_type_Kind /= c_Type.array_Type;

         for Each of the_Type.array_Dimensions_upper_Bound
         loop
            if         Each < 0                                      -- A typedef of an array of no given length, which the
              and then (        not the_Bounds.is_Empty              -- value gives to the first dimension of all alone.
                        or else the_Type.length_is_not_Known)
            then
               return null;
            end if;

            the_Bounds.append (Each);
         end loop;

         if own_Bounds.is_Empty
         then
            own_Bounds := the_Bounds;
         end if;

         the_Type := the_Type.element_Type;
      end loop;

      return (if the_Bounds.is_Empty then null
                                     else the_Type);
   end element_of_the_Array;


   procedure set_the_Bound (Dimension : in Positive;   To : in Integer)
   --
   --  Gives a dimension whose length is not given the length of its value, which the variable is then written with.
   --
   is
   begin
      the_Bounds.replace_Element (Dimension, To);

      if is_by_Typedef     -- The bounds of its type, of which the first was not given.
      then
         own_Bounds.replace_Element (Dimension, To);
         the_Variable.array_Bounds := own_Bounds;

      elsif Dimension <= Natural (the_Variable.array_Bounds.Length)
      then
         the_Variable.array_Bounds.replace_Element (Dimension, To);
      end if;
   end set_the_Bound;


   the_Element : constant c_Type.view := element_of_the_Array;
   Bound       : constant Integer     := (if the_Bounds.is_Empty then -1 else the_Bounds.First_Element);     -- -1 where the length is not given.
   Elements    : unbounded_String;
   Count       : Natural := 0;

   procedure add (Element : in String)
   is
   begin
      append (Elements, (if Count = 0 then "" else ", ") & Element);
      Count := Count + 1;
   end add;

   function element_Value (Text : in String) return String
   is
      Name : constant String := to_String (the_Element.Name);
   begin
      if        the_Element.is_an_Integer
        or else Name in "signed char" | "unsigned char" | "char" | "bool"
        or else the_Element.is_a_Real
      then
         return number_Value (Self, Text, of_Type => the_Element);     -- Of the type of the element, as C converts it.

      elsif the_Element.is_a_wide_Character
      then
         declare
            its_Value : constant String := wide_Value (Self, the_Text => Text, of_Type => the_Element);     -- By its position.
         begin
            if its_Value = ""
            then
               raise Constraint_Error;     -- A character which Ada cannot state.
            end if;

            return its_Value;
         end;

      elsif the_Element.c_type_Kind = c_Type.Enum
      then
         declare
            its_Number : constant String := enum_Value (Self, the_Element, Text);
         begin
            if its_Number = ""
            then
               raise Constraint_Error;     -- A number which no literal of the enumeration has is no value of its Ada type.
            end if;

            return the_enumeration_Marker & " (" & its_Number & ")";
         end;
      else
         raise Constraint_Error;
      end if;
   end element_Value;


   Dimensions : constant Natural := Natural (the_Bounds.Length);


   function structures_among_the_Dimensions return dimension_Flags
   --
   --  Whether each dimension is that of a 'std::array', a structure which holds the array, as the type which the
   --  constant is declared with has it; none is, where that type has other dimensions than the model has.
   --
   is
      As_declared : constant dimension_Flags := (if Self.in_cpp_Mode
                                                 then standard_array_Dimensions (Self, SwigType_Pointer (get_Attribute (the_Node, "type")),
                                                                                       Symtab_Pointer   (get_Attribute (the_Node, "sym:symtab")))
                                                 else [1 .. 0 => False]);
   begin
      return (if As_declared'Length = Dimensions then As_declared
                                                 else [1 .. Dimensions => False]);
   end structures_among_the_Dimensions;

   is_of_a_Structure : constant dimension_Flags := structures_among_the_Dimensions;


   function zero_of (Dimension : in Positive) return String
   --
   --  The value of an element of the dimension which the value does not give, which is zero, as in C: a number, a nul,
   --  or, for a dimension within which there is another, a whole row of zeros.
   --
   is
   begin
      if Dimension < Dimensions
      then
         return "(others => " & zero_of (Dimension + 1) & ")";

      elsif to_String (the_Element.Name) = "char"
      then
         return "interfaces.c.nul";

      elsif the_Element.is_a_wide_Character
      then
         return element_Value ("0");     -- The character of position zero, which is no number in Ada.

      elsif the_Element.is_a_Real
      then
         return "0.0";

      elsif the_Element.c_type_Kind = c_Type.Enum
      then
         return element_Value ("0");     -- Which raises where the enumeration has no literal of zero.
      else
         return "0";
      end if;
   end zero_of;

   function closed (Elements : in String;   Count : in Natural;   Bound : in Integer;   Dimension : in Positive) return String
   --
   --  The aggregate of the elements which are given, of a dimension whose upper bound is 'Bound', with zeros for those
   --  which are not.
   --
   is
   begin
      if Count = 0     -- Empty braces, of an array whose length is given.
      then
         return "(others => " & zero_of (Dimension) & ")";

      elsif Count < Bound + 1
      then
         return "(" & Elements & ", others => " & zero_of (Dimension) & ")";

      elsif Count = 1
      then
         return "(0 => " & Elements & ")";     -- Ada names the element of an aggregate of one.
      else
         return "(" & Elements & ")";
      end if;
   end closed;

   function items_of (Text : in String) return String_Vector
   --
   --  The items of a value in braces ('{1, {2, 3}, 4}' gives '1', '{2, 3}' and '4'), each trimmed, and none for
   --  empty braces. Raises where it is not in braces, or holds a string or an empty item.
   --
   is
      Trimmed  : constant String := ada.Strings.fixed.Trim (Text, ada.Strings.Both);
      Items    : String_Vector;
      Depth      : Natural  := 0;     -- Of brackets and of braces.
      in_Quote   : Boolean  := False;
      is_Escaped : Boolean  := False;     -- The character follows a backslash which escapes it.
      First      : Positive;

      procedure add_Item (Item_Text : in String)
      is
         Item : constant String := ada.Strings.fixed.Trim (Item_Text, ada.Strings.Both);
      begin
         if Item = ""
         then
            raise Constraint_Error;
         end if;

         Items.append (Item);
      end add_Item;

   begin
      if        Trimmed'Length < 2
        or else Trimmed (Trimmed'First) /= '{'
        or else Trimmed (Trimmed'Last)  /= '}'
      then
         raise Constraint_Error;
      end if;

      First := Trimmed'First + 1;

      for Place in Trimmed'First + 1 .. Trimmed'Last - 1
      loop
         if in_Quote
         then
            --  A backslash escapes the character after it, which may be a backslash or a quote. (Until 2026-11-28
            --  a quote which followed a backslash was taken for one which is escaped, so that the quote which ends
            --  '\\' did not end it, and an array which held that character was left out.)
            --
            if    is_Escaped            then   is_Escaped := False;
            elsif Trimmed (Place) = '\' then   is_Escaped := True;
            elsif Trimmed (Place) = ''' then   in_Quote   := False;
            end if;
         else
            case Trimmed (Place)
            is
               when '''       =>   in_Quote := True;
               when '(' | '{' =>   Depth    := Depth + 1;
               when ')' | '}' =>   Depth    := Depth - 1;
               when '"'       =>   raise Constraint_Error;
               when ','       =>
                  if Depth = 0
                  then
                     add_Item (Trimmed (First .. Place - 1));
                     First := Place + 1;
                  end if;
               when others    =>   null;
            end case;
         end if;
      end loop;

      if ada.Strings.fixed.Trim (Trimmed (First .. Trimmed'Last - 1), ada.Strings.Both) /= ""     -- C allows a comma after
      then                                                                                         -- the last element.
         add_Item (Trimmed (First .. Trimmed'Last - 1));
      end if;

      return Items;
   end items_of;


   function level_Aggregate  (Text : in String;   Dimension : in Positive) return String;
   function braced_Aggregate (Text : in String;   Dimension : in Positive) return String;


   function braced_Element (Text : in String) return String
   --
   --  The value of an element which is written in braces of its own, as C allows of a number ('{10}', and in C++
   --  '{}', which is zero). Raises where the braces hold more than one value.
   --
   is
      Items : constant String_Vector := items_of (Text);
   begin
      if Items.is_Empty
      then
         return zero_of (Dimensions);
      end if;

      declare
         First : constant String := Items.first_Element;
      begin
         if        Natural (Items.Length) > 1
           or else First (First'First) = '{'
         then
            raise Constraint_Error;
         end if;

         return element_Value (First);
      end;
   end braced_Element;


   function filled (Items : in String_Vector;   Cursor : in out Positive;   Dimension : in Positive) return String
   --
   --  The aggregate of a dimension, from the items of the value in braces which begin at 'Cursor', which is moved past
   --  those which it takes. An item of a dimension within which is in braces is a whole row of it; one which is not
   --  begins a row whose braces are left out, as C allows ('{1, 2, 3, 4}' of '[2][2]', and '{{1, 2}, 3, 4}'), which
   --  takes as many items as fill it (C17 6.7.9, 20). It takes as many as fill the dimension, or those which are left.
   --  The upper bound of the first dimension is set from the value, where it is not given. A row which is a
   --  'std::array' may have the braces of its structure ('braced_Aggregate'), and leaves them out with those of its
   --  array.
   --
   is
      Bound    : Integer := the_Bounds.Element (Dimension);
      Elements : unbounded_String;
      Count    : Natural := 0;
   begin
      if         Bound = -1
        and then Dimension > 1
      then
         raise Constraint_Error;     -- Which C does not allow.
      end if;

      while      Cursor <= Items.last_Index
        and then (Bound = -1 or else Count <= Bound)
      loop
         declare
            Item : constant String := Items.Element (Cursor);
         begin
            append (Elements, (if Count = 0 then "" else ", "));

            if Item (Item'First) = '{'
            then
               append (Elements, (if Dimension = Dimensions then braced_Element   (Item)
                                                            else braced_Aggregate (Item, Dimension + 1)));
               Cursor := Cursor + 1;

            elsif Dimension < Dimensions
            then
               append (Elements, filled (Items, Cursor, Dimension + 1));     -- Its braces are left out.
            else
               append (Elements, element_Value (Item));
               Cursor := Cursor + 1;
            end if;
         end;

         Count := Count + 1;
      end loop;

      if Bound = -1
      then
         if Count = 0
         then
            raise Constraint_Error;     -- An array of no length and no element, which C++ does not allow.
         end if;

         Bound := Count - 1;
         set_the_Bound (Dimension, Bound);
      end if;

      return closed (to_String (Elements), Count, Bound, Dimension);
   end filled;


   function level_Aggregate (Text : in String;   Dimension : in Positive) return String
   --
   --  The aggregate of the value in braces of one dimension ('{1, 2, 3}', or '{{1, 2, 3}, {4, 5, 6}}' and
   --  '{1, 2, 3, 4, 5, 6}' of the first of two). Raises where it cannot be worked out, or the value has more items
   --  than the dimension takes.
   --
   is
      Items  : constant String_Vector := items_of (Text);
      Cursor : Positive               := 1;
      Result : constant String        := filled (Items, Cursor, Dimension);
   begin
      if Cursor <= Items.last_Index
      then
         raise Constraint_Error;     -- More than the dimension takes.
      end if;

      return Result;
   end level_Aggregate;


   function braced_Aggregate (Text : in String;   Dimension : in Positive) return String
   --
   --  The aggregate of the value in braces of one dimension, whose braces are those of a structure where the
   --  dimension is of a 'std::array': the structure has one member, the array, so what its braces hold is the
   --  array in braces of its own and nothing more ('{{1, 2, 3}}'), or the elements of the array, whose braces are
   --  left out ('{1, 2, 3}'), or nothing ('{}', each element of which is zero). An item in braces which comes
   --  first is the array, be its elements of several dimensions, and never the first of them: '{{1, 2, 3}}' of two
   --  rows of three is the array with its first row alone, as C++ has it. Raises as 'level_Aggregate' does, and
   --  where the braces hold more than the array.
   --
   is
   begin
      if not is_of_a_Structure (Dimension)
      then
         return level_Aggregate (Text, Dimension);
      end if;

      declare
         Items : constant String_Vector := items_of (Text);
      begin
         if Items.is_Empty
         then
            return level_Aggregate (Text, Dimension);
         end if;

         declare
            First : constant String := Items.first_Element;
         begin
            if First (First'First) /= '{'
            then
               return level_Aggregate (Text, Dimension);     -- The braces of the array are left out.
            end if;

            if Natural (Items.Length) > 1
            then
               raise Constraint_Error;     -- More than the one member of the structure, which C++ does not allow.
            end if;

            return level_Aggregate (First, Dimension);
         end;
      end;
   end braced_Aggregate;

begin
   if the_Element = null
   then
      return "";
   end if;

   if         get_Attribute (the_Node, "stringval") /= null
     and then to_String (the_Element.Name) = "char"
     and then Dimensions = 1
   then
      for Each of String'(Attribute (the_Node, "stringval"))
      loop
         add (character_Value (Natural'Image (Character'Pos (Each))));
      end loop;

      if        Bound = -1             -- An array of no given length holds the nul, be it all that it holds ('char s [] = "";').
        or else Count /= Bound + 1     -- C leaves out the nul where the string fills the array ('char s [3] = "abc";').
      then
         add ("interfaces.c.nul");
      end if;

   elsif      get_Attribute (the_Node, "stringval") /= null
     and then the_Element.is_a_wide_Character
     and then Dimensions = 1
   then
      --  A wide string ('const wchar_t name [] = L"abc";', and one of 'char16_t' or of 'char32_t') is its characters
      --  and its nul too, each given by its position, as an element of an array of wide characters is. (Until
      --  2026-12-18 such an array was left out, with a warning.)
      --
      --  The core holds the text of the literal as UTF-8: the bytes of a character which the source holds so, and of
      --  a universal character name. A hexadecimal escape of more than a byte it holds as the universal character
      --  name of its number, of eight digits, with its backslash (a local change to the scanner). A byte which
      --  begins no character of UTF-8 is an escape of that number. A character beyond the 65,536 of UTF-16 is the
      --  two of its surrogate pair there; in a 'wchar_t' it is one which Ada cannot state, and the array is left out.
      --
      declare
         the_Text  : constant String  := Attribute (the_Node, "stringval");
         is_UTF_16 : constant Boolean := to_String (the_Element.less_its_Typedefs.Name) = "char16_t";
         Index     :          Natural := the_Text'First;

         procedure add_Position (Position : in Long_Long_Integer)
         is
            its_Value : constant String := wide_Value (Self, the_Text => ada.Strings.fixed.Trim (Position'Image, ada.Strings.Left),
                                                             of_Type  => the_Element);
         begin
            if its_Value = ""
            then
               raise Constraint_Error;     -- A character which Ada cannot state.
            end if;

            add (its_Value);
         end add_Position;

      begin
         while Index <= the_Text'Last
         loop
            declare
               Lead     : constant Natural   := Character'Pos (the_Text (Index));
               Bytes    : constant Natural   := (if    Lead >= 16#F0# then 4
                                                 elsif Lead >= 16#E0# then 3
                                                 elsif Lead >= 16#C0# then 2
                                                 else                      1);
               Length   :          Positive          := 1;
               Position :          Long_Long_Integer := Long_Long_Integer (Lead);
            begin
               if         the_Text (Index) = '\'
                 and then Index + 9 <= the_Text'Last
                 and then the_Text (Index + 1) = 'U'
                 and then (for all Each of the_Text (Index + 2 .. Index + 9) => Each in '0' .. '9' | 'a' .. 'f' | 'A' .. 'F')
               then
                  Position := Long_Long_Integer'Value ("16#" & the_Text (Index + 2 .. Index + 9) & "#");
                  Length   := 10;

               elsif      Bytes > 1
                 and then Index + Bytes - 1 <= the_Text'Last
                 and then (for all Each of the_Text (Index + 1 .. Index + Bytes - 1) => Character'Pos (Each) in 16#80# .. 16#BF#)
               then
                  Position := Long_Long_Integer (Lead - (case Bytes is
                                                            when 2      => 16#C0#,
                                                            when 3      => 16#E0#,
                                                            when others => 16#F0#));

                  for Each of the_Text (Index + 1 .. Index + Bytes - 1)
                  loop
                     Position := Position * 64 + (Character'Pos (Each) - 16#80#);
                  end loop;

                  Length := Bytes;
               end if;

               if         is_UTF_16
                 and then Position > 16#FFFF#
               then
                  add_Position (16#D800# + (Position - 16#1_0000#) /   16#400#);
                  add_Position (16#DC00# + (Position - 16#1_0000#) mod 16#400#);
               else
                  add_Position (Position);
               end if;

               Index := Index + Length;
            end;
         end loop;

         if        Bound = -1             -- As for a narrow string, above.
           or else Count /= Bound + 1
         then
            add_Position (0);
         end if;
      end;
   else
      return braced_Aggregate (value_Text, Dimension => 1);
   end if;

   if Count = 0
   then
      return "";

   elsif Bound = -1
   then
      set_the_Bound (1, Count - 1);

   elsif Count > Bound + 1
   then
      return "";
   end if;

   return closed (to_String (Elements), Count, Bound => the_Bounds.First_Element, Dimension => 1);

exception
   when others =>
      return "";
end array_Aggregate;
