with
     Logger,

     ada.Strings.fixed,
     ada.Long_Float_Text_IO,
     ada.Text_IO,
     System;


package body c_Expressions
is
   use Logger,
       GMP.discrete,
       ada.Strings;

   use type C.long_double;

   function "+" (Self : in String) return unbounded_String
     renames to_unbounded_String;

   subtype Real is C.long_double;     -- The widest real type, in which a value of any of them is held.



   ---------
   --- Types
   --

   Target : constant String := Standard'Target_Name;     -- Such as 'x86_64-pc-linux-gnu', or 'i686-pc-linux-gnu'.

   plain_char_is_Signed : constant Boolean :=        ada.Strings.fixed.Index (Target, "x86_64") = Target'First
                                             or else ada.Strings.fixed.Index (Target, "86-")    = Target'First + 2;
   --
   --  A plain 'char' is signed on x86, and is not on the other machines which GNAT is built for (ARM, AArch64,
   --  PowerPC, RISC-V, S/390): 'interfaces.C' does not say.


   function Bits (the_Type : in an_integer_Type) return Positive
   is (case the_Type
       is
          when a_bool | a_char | a_signed_char | an_unsigned_char => C.char'Size,
          when a_short     | an_unsigned_short                    => C.short'Size,
          when an_int      | an_unsigned_int                      => C.int'Size,
          when a_long      | an_unsigned_long                     => C.long'Size,
          when a_long_long | an_unsigned_long_long                => long_long_Integer'Size,
          when an_int128   | an_unsigned_int128                   => 128);


   function is_Signed (the_Type : in an_integer_Type) return Boolean
   is (case the_Type
       is
          when a_char                                                       => plain_char_is_Signed,
          when a_signed_char | a_short | an_int | a_long | a_long_long
             | an_int128                                                    => True,
          when a_bool | an_unsigned_char | an_unsigned_short
             | an_unsigned_int | an_unsigned_long | an_unsigned_long_long
             | an_unsigned_int128                                           => False);


   function Bytes (the_Type : in a_standard_Type) return Positive
   is (case the_Type
       is
          when an_integer_Type => Bits (the_Type) / C.char'Size,
          when a_float         => C.C_float    'Size / C.char'Size,
          when a_double        => C.double     'Size / C.char'Size,
          when a_long_double   => C.long_double'Size / C.char'Size);


   function promoted (the_Type : in a_standard_Type) return a_standard_Type
   --
   --  The type which C makes of an operand of the type before it is used: one which is narrower than an 'int', all
   --  of whose values an 'int' holds, is made an 'int'.
   --
   is (if the_Type in a_bool .. an_unsigned_short then an_int else the_Type);


   function common_Type (Left, Right : in a_standard_Type) return a_standard_Type
   --
   --  The type in which C works out an operation of two operands of these types (its 'usual arithmetic
   --  conversions').
   --
   is
      L : constant a_standard_Type := promoted (Left);
      R : constant a_standard_Type := promoted (Right);
   begin
      if        L in a_real_Type
        or else R in a_real_Type
        or else is_Signed (L) = is_Signed (R)
      then
         return a_standard_Type'Max (L, R);     -- The real type, the wider of two, or the integer type of the higher rank.
      end if;

      declare
         the_Signed   : constant a_standard_Type := (if is_Signed (L) then L else R);
         the_Unsigned : constant a_standard_Type := (if is_Signed (L) then R else L);
      begin
         if the_Unsigned > the_Signed     -- Of the same rank or a higher one.
         then
            return the_Unsigned;

         elsif Bits (the_Signed) > Bits (the_Unsigned)     -- Which then holds every value of the other.
         then
            return the_Signed;
         else
            return a_standard_Type'Succ (the_Signed);     -- The unsigned type of its rank.
         end if;
      end;
   end common_Type;


   function string_Number (type_Name : in String) return String
   is
      Name   : constant String  := ada.Strings.fixed.Trim (type_Name, Both);
      Prefix : constant String  := "std::";
      Within : constant Natural := (if         Name'Length > Prefix'Length
                                      and then Name (Name'First .. Name'First + Prefix'Length - 1) = Prefix
                                    then ada.Strings.fixed.Index (Name, "::", From => Name'First + Prefix'Length)
                                    else 0);
   begin
      if        Within = 0
        or else Name (Name'First + Prefix'Length .. Within - 1) not in   "string"      | "wstring"      | "u8string"      | "u16string"      | "u32string"
                                                                       | "string_view" | "wstring_view" | "u8string_view" | "u16string_view" | "u32string_view"
      then
         return "";
      end if;

      return (if    Name (Within + 2 .. Name'Last) = "size_type"       then "size_t"
              elsif Name (Within + 2 .. Name'Last) = "difference_type" then "ptrdiff_t"
              else                                                          "");
   end string_Number;


   function standard_Type (type_Name : in String) return a_type_Meaning
   is
      Name : constant String := ada.Strings.fixed.Trim (type_Name, Both);

      function Known (the_Type : in a_standard_Type) return a_type_Meaning
      is (Kind => a_known_Type, its_Type => the_Type);

      Longs       : Natural := 0;     -- The words of the name, where it is made of the words of C's own types.
      is_Unsigned : Boolean := False;
      is_Short    : Boolean := False;
      is_Char     : Boolean := False;
      is_Double   : Boolean := False;
      has_a_Sign  : Boolean := False;
      Sized       : Natural := 0;     -- The bits of a sized integer of Microsoft's compilers ('__int64'), which the core has as a type of its own,
                                      -- or of the integer of 128 bits of GCC ('__int128').
      First       : Natural := Name'First;
   begin
      if    Name in "bool" | "_Bool"                                              then   return Known (a_bool);
      elsif Name in "float" | "_Float32"                                          then   return Known (a_float);
      elsif Name in "_Float64" | "_Float32x"                                      then   return Known (a_double);     -- As the module has each ('c_library_Type').
      elsif Name = "_Float64x"                                                    then   return Known (a_long_double);
      elsif Name in "wchar_t" | "int32_t" | "std::int32_t"                        then   return Known (an_int);
      elsif Name in "char8_t" | "uint8_t" | "std::uint8_t"                        then   return Known (an_unsigned_char);
      elsif Name in "int8_t"  | "std::int8_t"                                     then   return Known (a_signed_char);
      elsif Name in "int16_t" | "std::int16_t"                                    then   return Known (a_short);
      elsif Name in "char16_t" | "uint16_t" | "std::uint16_t"                     then   return Known (an_unsigned_short);
      elsif Name in "char32_t" | "uint32_t" | "std::uint32_t"                     then   return Known (an_unsigned_int);
      elsif Name in "int64_t"  | "std::int64_t"  | "intptr_t"  | "std::intptr_t"  then   return Known (a_long);
      elsif Name in "ptrdiff_t" | "std::ptrdiff_t" | "ssize_t" | "intmax_t"       then   return Known (a_long);
      elsif Name in "uint64_t" | "std::uint64_t" | "uintptr_t" | "std::uintptr_t" then   return Known (an_unsigned_long);
      elsif Name in "size_t"   | "std::size_t"   | "uintmax_t"                    then   return Known (an_unsigned_long);
      elsif string_Number (Name) = "size_t"                                       then   return Known (an_unsigned_long);     -- 'std::string::size_type', as the module has it ('c_library_Type').
      elsif string_Number (Name) = "ptrdiff_t"                                    then   return Known (a_long);
      elsif Name = "__int128_t"                                                   then   return Known (an_int128);     -- The typedefs of GCC of its own.
      elsif Name = "__uint128_t"                                                  then   return Known (an_unsigned_int128);
      end if;

      --  A name of several words, in any order ('unsigned long int', 'long unsigned', 'long double').
      --
      if Name = ""
      then
         return (Kind => not_a_Type, its_Type => an_int);
      end if;

      while First <= Name'Last
      loop
         declare
            Space : constant Natural := ada.Strings.fixed.Index (Name (First .. Name'Last), " ");
            Last  : constant Natural := (if Space = 0 then Name'Last else Space - 1);
            Word  : constant String  := Name (First .. Last);
         begin
            if    Word = ""         then   null;
            elsif Word = "long"     then   Longs       := Longs + 1;
            elsif Word = "unsigned" then   is_Unsigned := True;
            elsif Word = "signed"   then   has_a_Sign  := True;
            elsif Word = "short"    then   is_Short    := True;
            elsif Word = "char"     then   is_Char     := True;
            elsif Word = "double"   then   is_Double   := True;
            elsif Word = "int"      then   null;
            elsif Word = "__int8"   then   Sized       := 8;
            elsif Word = "__int16"  then   Sized       := 16;
            elsif Word = "__int32"  then   Sized       := 32;
            elsif Word = "__int64"  then   Sized       := 64;
            elsif Word = "__int128" then   Sized       := 128;
            else
               return (Kind => not_a_Type, its_Type => an_int);
            end if;

            First := Last + 2;
         end;
      end loop;

      --  A sized integer is the type of C of its size, as the module and the library have it ('c_library_Type',
      --  'ada.swg'): '__int8' is a 'signed char', and '__int64' a 'long long'.
      --
      if    Sized = 8                 then   return Known (if is_Unsigned then an_unsigned_char      else a_signed_char);
      elsif Sized = 16                then   return Known (if is_Unsigned then an_unsigned_short     else a_short);
      elsif Sized = 32                then   return Known (if is_Unsigned then an_unsigned_int       else an_int);
      elsif Sized = 64                then   return Known (if is_Unsigned then an_unsigned_long_long else a_long_long);
      elsif Sized = 128               then   return Known (if is_Unsigned then an_unsigned_int128    else an_int128);
      end if;

      if    is_Double                 then   return Known (if Longs > 0 then a_long_double else a_double);
      elsif is_Char and is_Unsigned   then   return Known (an_unsigned_char);
      elsif is_Char and has_a_Sign    then   return Known (a_signed_char);
      elsif is_Char                   then   return Known (a_char);
      elsif is_Short                  then   return Known (if is_Unsigned then an_unsigned_short     else a_short);
      elsif Longs >= 2                then   return Known (if is_Unsigned then an_unsigned_long_long else a_long_long);
      elsif Longs  = 1                then   return Known (if is_Unsigned then an_unsigned_long      else a_long);
      else                                   return Known (if is_Unsigned then an_unsigned_int       else an_int);
      end if;
   end standard_Type;



   ----------
   --- Values
   --

   function Zero return discrete.Integer is (to_Integer (0));
   function One  return discrete.Integer is (to_Integer (1));

   function Power_of_two (Exponent : in Natural) return discrete.Integer
   is (to_Integer (2) ** long_long_Integer (Exponent));


   function wrapped (Whole : in discrete.Integer;   the_Type : in an_integer_Type) return discrete.Integer
   --
   --  The integer as one of the type: modulo the width of the type, and into its range.
   --
   is
   begin
      if the_Type = a_bool
      then
         return (if Whole = Zero then Zero else One);
      end if;

      declare
         Modulus : constant discrete.Integer := Power_of_two (Bits (the_Type));
         Result  : constant discrete.Integer := Whole - div (Whole, Modulus, Round => Down) * Modulus;     -- From 0, below the modulus.
      begin
         if         is_Signed (the_Type)
           and then not (Result < Power_of_two (Bits (the_Type) - 1))
         then
            return Result - Modulus;
         else
            return Result;
         end if;
      end;
   end wrapped;


   function as_Real (Whole : in discrete.Integer) return Real
   is (Real'Value (Image (Whole)));


   function rounded (the_Real : in Real;   the_Type : in a_real_Type) return Real
   --
   --  The number as one of the type, to which it is rounded once. Raises where the type does not hold it.
   --
   is
   begin
      if not (the_Real = the_Real)
      then
         raise Constraint_Error with "A value is not a number.";
      end if;

      case the_Type
      is
         when a_float =>
            if abs the_Real > Real (Float'Last)
            then
               raise Constraint_Error with "A value is beyond the range of a 'float'.";
            end if;

            return Real (Float (the_Real));

         when a_double =>
            if abs the_Real > Real (Long_Float'Last)
            then
               raise Constraint_Error with "A value is beyond the range of a 'double'.";
            end if;

            return Real (Long_Float (the_Real));

         when a_long_double =>
            if abs the_Real > Real'Last
            then
               raise Constraint_Error with "A value is beyond the range of a 'long double'.";
            end if;

            return the_Real;
      end case;
   end rounded;


   function to_Value (From : in discrete.Integer;   of_Type : in an_integer_Type) return a_Value
   is (its_Type => of_Type,   Whole => wrapped (From, of_Type),   Real => 0.0,   others => False);


   function to_Value (From : in long_long_Integer;   of_Type : in an_integer_Type) return a_Value
   is (to_Value (to_Integer (From), of_Type));


   function to_Value (From : in C.long_double;   of_Type : in a_real_Type) return a_Value
   is (its_Type => of_Type,   Whole => Zero,   Real => rounded (From, of_Type),   others => False);


   function holds (the_Type : in an_integer_Type;   Whole : in discrete.Integer) return Boolean
   is (wrapped (Whole, the_Type) = Whole);


   function to_Value (From : in discrete.Integer) return a_Value
   is
   begin
      for Each in an_integer_Type range an_int .. an_unsigned_long
      loop
         if holds (Each, From)
         then
            return to_Value (From, Each);
         end if;
      end loop;

      raise Constraint_Error with "An integer is beyond the range of every type.";
   end to_Value;


   function converted (the_Value : in a_Value;   To : in a_standard_Type) return a_Value
   is
   begin
      if the_Value.is_Ordering
      then
         raise Constraint_Error with "An ordering is only compared.";

      elsif the_Value.is_an_Address
      then
         raise Constraint_Error with "An address is no number.";
      end if;

      if the_Value.its_Type in an_integer_Type
      then
         if To in an_integer_Type
         then
            return to_Value (the_Value.Whole, To);
         else
            return to_Value (as_Real (the_Value.Whole), To);
         end if;
      end if;

      if To in a_real_Type
      then
         return to_Value (the_Value.Real, To);

      elsif To = a_bool
      then
         return to_Value ((if the_Value.Real = 0.0 then Zero else One), a_bool);
      end if;

      --  A real number is truncated, and C defines the result where the type holds it.
      --
      declare
         Truncated : constant Real := Real'Truncation (the_Value.Real);
         Half      : constant Real := 2.0 ** 63;
         the_Whole : discrete.Integer;
      begin
         if not (abs Truncated < 2.0 ** 64)
         then
            raise Constraint_Error with "A real number is beyond the range of an integer type.";
         end if;

         if abs Truncated < Half
         then
            the_Whole := to_Integer (long_long_Integer (Truncated));
         else
            the_Whole := to_Integer (long_long_Integer (abs Truncated - Half)) + Power_of_two (63);

            if Truncated < 0.0
            then
               the_Whole := -the_Whole;
            end if;
         end if;

         if not holds (To, the_Whole)
         then
            raise Constraint_Error with "A real number is beyond the range of an integer type.";
         end if;

         return to_Value (the_Whole, To);
      end;
   end converted;


   function fits (the_Value : in a_Value;   the_Type : in a_standard_Type) return Boolean
   is
   begin
      if        the_Value.is_Ordering
        or else the_Value.is_an_Address
      then
         return False;

      elsif the_Value.its_Type in an_integer_Type
      then
         return          the_Type in a_real_Type
                or else (the_Type /= a_bool and then holds (the_Type, the_Value.Whole))
                or else (the_Type  = a_bool and then (the_Value.Whole = Zero or else the_Value.Whole = One));
      else
         return          the_Type in a_real_Type
                and then rounded (the_Value.Real, the_Type) = the_Value.Real;
      end if;

   exception
      when Constraint_Error =>
         return False;
   end fits;


   function real_Image (the_Value : in Long_Float) return String
   is
      Buffer : String (1 .. 40);
   begin
      for Significant in 15 .. 17
      loop
         ada.Long_Float_Text_IO.put (Buffer, the_Value, Aft => Significant - 1, Exp => 3);

         declare
            the_Image : constant String := ada.Strings.fixed.Trim (Buffer, Both);
         begin
            if        Significant = 17                      -- Which always gives it back.
              or else Long_Float'Value (the_Image) = the_Value
            then
               return the_Image;
            end if;
         end;
      end loop;

      raise Program_Error;     -- Not reached.
   end real_Image;


   package long_double_IO is new ada.Text_IO.Float_IO (C.long_double);

   function real_Image (the_Value : in C.long_double) return String
   is
      Buffer : String (1 .. 48);
   begin
      for Significant in 18 .. 21
      loop
         long_double_IO.put (Buffer, the_Value, Aft => Significant - 1, Exp => 3);

         declare
            the_Image : constant String := ada.Strings.fixed.Trim (Buffer, Both);
         begin
            if        Significant = 21
              or else C.long_double'Value (the_Image) = the_Value
            then
               return the_Image;
            end if;
         end;
      end loop;

      raise Program_Error;     -- Not reached.
   end real_Image;


   function Image (the_Value : in a_Value) return String
   is (case the_Value.its_Type
       is
          when an_integer_Type    => Image (the_Value.Whole),
          when a_float | a_double => real_Image (Long_Float (the_Value.Real)),
          when a_long_double      => real_Image (the_Value.Real));



   ------------------------------
   --- sizeof_Value
   --

   function sizeof_Value (expression_Type : in unbounded_String;
                          known_Values    : in value_Maps.Map;
                          Scope           : in String := "") return Natural
   is
      the_type_Text    : unbounded_String := expression_Type;
      array_Multiplier : Positive         := 1;

      procedure replace_All (the_Text : in out unbounded_String;   Pattern : in String;   By : in String)
      is
         Place : Natural := Index (the_Text, Pattern);
      begin
         while Place /= 0
         loop
            replace_Slice (the_Text, Place, Place + Pattern'Length - 1, By);
            Place := (if Place + By'Length > Length (the_Text) then 0
                      else Index (the_Text, Pattern, From => Place + By'Length));
         end loop;
      end replace_All;

   begin
      replace_All (the_type_Text,  "&", "");    -- Strip references, since they have no impact on size.

      --  Calculate array_Multiplier.
      --
      while Tail (the_type_Text, 1) = "]"
      loop
         delete (the_type_Text,  Length (the_type_Text), Length (the_type_Text));

         declare
            Start           : constant Positive         := Index           (the_type_Text,  "[",        going => Backward);
            array_size_Text : constant unbounded_String := unbounded_Slice (the_type_Text,  Start + 1,  Length (the_type_Text));
            array_Size      : constant Natural          := Natural (Value (converted (Value_of (to_String (array_size_Text), known_Values, Scope),
                                                                                      a_long).Whole));
         begin
            array_Multiplier := array_Multiplier * array_Size;

            delete (the_type_Text,  Start,  Length (the_type_Text));
         end;
      end loop;

      if Tail (the_type_Text, 1) = "*"
      then
         return system.Address'Size / system.storage_Unit * array_Multiplier;
      end if;

      declare
         new_expression_Type :          unbounded_String := expression_Type;
         space_Index         : constant Natural          := Index (new_expression_Type, " ");
         the_Standard        : constant a_type_Meaning     := standard_Type (to_String (Trim (the_type_Text, Both)));
      begin
         if space_Index > 0
         then
            replace_Element (new_expression_Type, space_Index, '_');
         end if;

         if known_Values.contains ("sizeof_" & new_expression_Type)
         then
            return Natural (Value (known_Values.Element ("sizeof_" & new_expression_Type).Whole));

         elsif the_Standard.Kind = a_known_Type
         then
            return Bytes (the_Standard.its_Type) * array_Multiplier;
         else
            --  The size is not known (that of a class, say, or of a structure which is declared and not defined), so the
            --  expression is refused, as whatever is not worked out is. An interface file may state the size. (Until
            --  2026-11-28 an exception of its own was raised here, which nothing handled: 'enum { N = sizeof (struct
            --  hidden) };' ended the run.)
            --
            dlog (+"The size of '" & new_expression_Type & "' is not known. An interface file may state it: '%constant int sizeof_"
                  & new_expression_Type & " = <n>;'.");

            raise Constraint_Error with "The size of '" & to_String (new_expression_Type) & "' is not known.";
         end if;
      end;
   end sizeof_Value;



   --------------
   --- Evaluation
   --

   function Value_of (the_Expression : in String;
                      known_Values   : in value_Maps.Map;
                      Scope          : in String      := "";
                      Type_of        : access function (type_Name : in String) return a_type_Meaning := null;
                      is_Cpp         : in Boolean     := True;
                      Size_of_Type   : access function (type_Name : in String) return Natural := null;
                      Size_of_Object : access function (the_Name : in String) return Natural := null;
                      Value_of_Name  : access function (the_Name : in String;   is_Found : out Boolean) return a_Value := null;
                      is_a_Function  : access function (the_Name : in String) return Boolean := null;
                      Key_of_Name    : access function (the_Name : in String) return String  := null;
                      of_a_Pointer   : in Boolean     := False) return a_Value
   is
      Text  : constant String  := the_Expression;
      Place :          Natural := Text'First;

      Quiet : Natural := 0;
      --
      --  Above 0 within an operand which C does not evaluate (that of '&&', '||' or '?:' which the other decides):
      --  it is read, for its type and its end, and what cannot be worked out in it is no fault.

      Nothing : constant a_Value := to_Value (Zero, an_int);     -- The value of what is not evaluated.


      function Untyped (the_Value : in a_Value;   is_So : in Boolean := True) return a_Value
      --
      --  The value, whose type is not known to be the one which it has here, where 'is_So'.
      --
      is
      begin
         return Result : a_Value := the_Value
         do
            Result.is_Untyped := is_So;
         end return;
      end Untyped;


      is_Strict : constant Boolean := Value_of_Name /= null;
      --
      --  Whether an operand which is not evaluated must be of a type which is known, as the type of the whole expression
      --  depends on it ('(1 ? -1 : sizeof (point)) > 0' holds, as a size has no sign): what is worked out for a user who
      --  seeks the names says which instance of a template is named, and may not be wrong.


      function refused (Why : in String) return a_Value
      --
      --  What cannot be worked out: raises, unless within an operand which is not evaluated.
      --
      is
      begin
         if Quiet = 0 or else is_Strict
         then
            raise Constraint_Error with "'" & Text & "': " & Why & ".";
         end if;

         return Untyped (Nothing);
      end refused;


      function refused (Why : in String;   of_Type : in a_standard_Type) return a_Value
      --
      --  Likewise, where the type of what has no value is known.
      --
      is
      begin
         if Quiet = 0
         then
            return refused (Why);
         end if;

         return converted (Nothing, of_Type);
      end refused;


      procedure fail (Why : in String)
        with No_Return
      --
      --  What cannot be read as an expression at all.
      --
      is
      begin
         raise Constraint_Error with "'" & Text & "': " & Why & ".";
      end fail;


      function is_name_Start (the_Character : in Character) return Boolean
      is (the_Character in 'a' .. 'z' | 'A' .. 'Z' | '_');

      function is_name_Character (the_Character : in Character) return Boolean
      is (the_Character in 'a' .. 'z' | 'A' .. 'Z' | '0' .. '9' | '_');

      function digit_Value (the_Character : in Character) return Natural
      is (case the_Character
          is
             when '0' .. '9' => Character'Pos (the_Character) - Character'Pos ('0'),
             when 'a' .. 'f' => Character'Pos (the_Character) - Character'Pos ('a') + 10,
             when 'A' .. 'F' => Character'Pos (the_Character) - Character'Pos ('A') + 10,
             when others     => Natural'Last);


      procedure skip_Spaces
      is
      begin
         while Place <= Text'Last and then Text (Place) = ' '
         loop
            Place := Place + 1;
         end loop;
      end skip_Spaces;


      function next_is (the_Token : in String) return Boolean
      --
      --  Whether the token is next, after any spaces.
      --
      is
      begin
         skip_Spaces;
         return          Place + the_Token'Length - 1 <= Text'Last
                and then Text (Place .. Place + the_Token'Length - 1) = the_Token;
      end next_is;


      function next_Character return Character
      is
      begin
         skip_Spaces;
         return (if Place > Text'Last then ASCII.NUL else Text (Place));
      end next_Character;


      function Character_after (the_Place : in Natural) return Character
      --
      --  The first character after the place which is no space, or a nul.
      --
      is
         Next : Natural := the_Place + 1;
      begin
         while Next <= Text'Last and then Text (Next) = ' '
         loop
            Next := Next + 1;
         end loop;

         return (if Next > Text'Last then ASCII.NUL else Text (Next));
      end Character_after;


      function Meaning_of (type_Name : in String) return a_type_Meaning
      --
      --  What the name of a type means: as its user says, or as C says. A name which is written from the outermost
      --  scope ('::std::uint8_t') means what it does with no such mark. (Until 2026-12-11 it was sought with the mark
      --  among the names of C, which has none so, and a cast to such a type left its value as it was: '(int)
      --  (::std::uint8_t) 300' was 300, where C++ has 44.)
      --
      is
         Written  : constant String := ada.Strings.fixed.Trim (type_Name, Both);
         Name     : constant String := (if         Written'Length > 2
                                          and then Written (Written'First .. Written'First + 1) = "::"
                                        then Written (Written'First + 2 .. Written'Last)
                                        else Written);
         Standard : constant a_type_Meaning := standard_Type (Name);
         By_user  : constant a_type_Meaning := (if    Type_of       = null then (not_a_Type, an_int)
                                                elsif Value_of_Name = null then Type_of (Name)
                                                                           else Type_of (Written));
      begin
         return (if By_user.Kind /= not_a_Type then By_user else Standard);
      end Meaning_of;


      function Known (the_Name : in String;   is_Found : out Boolean) return a_Value
      --
      --  The value which is known by the name: that of the declaration which the user says it stands for, or else within
      --  the scope, within each scope which holds that one, and as it is written. (Until 2026-12-20 it was then sought by
      --  its last part alone, so that 'Third::wide', which 'Third' has from its base class, was the 'wide' of the first
      --  class that had one.)
      --
      is
         Written : constant String  := (if         the_Name'Length > 2
                                          and then the_Name (the_Name'First .. the_Name'First + 1) = "::"
                                        then the_Name (the_Name'First + 2 .. the_Name'Last)
                                        else the_Name);

         function Sought (Name : in String;   is_Found : out Boolean) return a_Value
         is
            Within : unbounded_String := +Scope;
         begin
            loop
               if known_Values.contains (Within & Name)
               then
                  is_Found := True;
                  return known_Values.Element (Within & Name);
               end if;

               exit when Length (Within) = 0;

               declare     -- The scope which holds this one: 'a::b::' is within 'a::'.
                  Outer : constant Natural := (if Length (Within) <= 2 then 0
                                               else Index (Within, "::", From => Length (Within) - 2, Going => Backward));
               begin
                  Within := (if Outer = 0 then null_unbounded_String else unbounded_Slice (Within, 1, Outer + 1));
               end;
            end loop;

            is_Found := False;
            return Nothing;
         end Sought;

      begin
         if Value_of_Name /= null
         then
            declare
               the_Value : constant a_Value := Value_of_Name (the_Name, is_Found);
            begin
               if is_Found
               then
                  return the_Value;
               end if;
            end;
         end if;

         if Key_of_Name /= null
         then
            declare
               the_Key : constant unbounded_String := +Key_of_Name (the_Name);
            begin
               if Length (the_Key) /= 0
               then
                  is_Found := known_Values.contains (the_Key);
                  return (if is_Found then known_Values.Element (the_Key) else Nothing);
               end if;
            end;
         end if;

         return Sought (Written, is_Found);
      end Known;


      function is_Known (the_Name : in String) return Boolean
      is
         is_Found : Boolean;
         Unused   : constant a_Value := Known (the_Name, is_Found) with Unreferenced;
      begin
         return is_Found;
      end is_Known;


      function as_an_Address (the_Value : in a_Value) return a_Value
      --
      --  The address which a number is made by a cast to a pointer, or an address as it is.
      --
      is
      begin
         if the_Value.is_an_Address
         then
            return the_Value;

         elsif not is_Integer (the_Value)
         then
            return refused ("a real number is no address");
         end if;

         return Result : a_Value := converted (the_Value, an_unsigned_long)
         do
            Result.is_an_Address := True;
         end return;
      end as_an_Address;


      function names_a_Pointer (type_Text : in String) return Boolean
      --
      --  Whether the text between the brackets of a cast is the type of a pointer ('int *', 'struct node *const', 'T<U> **').
      --  It ends with a '*', which no expression does.
      --
      is
         the_Text : constant String := ada.Strings.fixed.Trim (type_Text, Both);
      begin
         if         the_Text'Length > 5
           and then the_Text (the_Text'Last - 4 .. the_Text'Last) = "const"
           and then not is_name_Character (the_Text (the_Text'Last - 5))
         then
            return names_a_Pointer (the_Text (the_Text'First .. the_Text'Last - 5));
         end if;

         return the_Text /= "" and then the_Text (the_Text'Last) = '*';
      end names_a_Pointer;


      function cast (the_Value : in a_Value;   To : in a_type_Meaning) return a_Value
      --
      --  A cast to a type of which no more is known leaves the value as it is, and says that its type is not that. Where
      --  the value of a pointer is sought, that type may be one ('(handle_t) -1'), and the value is taken to be an address.
      --
      is
      begin
         if the_Value.is_Ordering
         then
            return refused ("an ordering is only compared");

         elsif To.Kind /= a_known_Type
         then
            return Untyped (if of_a_Pointer then as_an_Address (the_Value) else the_Value);
         end if;

         return Untyped (converted (the_Value, To.its_Type), is_So => False);

      exception
         when Constraint_Error =>
            return refused ("a cast is of a value which the type does not hold");
      end cast;


      -------------
      --- Operators
      --

      function as_Truth (the_Truth : in Boolean) return a_Value
      is (to_Value ((if the_Truth then One else Zero), (if is_Cpp then a_bool else an_int)));


      function is_Zero (the_Value : in a_Value) return Boolean
      is (if is_Integer (the_Value) then the_Value.Whole = Zero else the_Value.Real = 0.0);


      function worked_Out (Operator : in Character;   Left, Right : in Real;   the_Type : in a_real_Type) return Real
      --
      --  An operation of two real numbers, in the type in which C works it out (on a machine whose 'FLT_EVAL_METHOD'
      --  is 0, as x86-64 and AArch64 are).
      --
      is
      begin
         case the_Type
         is
            when a_float =>
               declare
                  L : constant Float := Float (Left);
                  R : constant Float := Float (Right);
               begin
                  return Real (Float'(case Operator is when '+' => L + R, when '-' => L - R, when '*' => L * R, when others => L / R));
               end;

            when a_double =>
               declare
                  L : constant Long_Float := Long_Float (Left);
                  R : constant Long_Float := Long_Float (Right);
               begin
                  return Real (Long_Float'(case Operator is when '+' => L + R, when '-' => L - R, when '*' => L * R, when others => L / R));
               end;

            when a_long_double =>
               return (case Operator is when '+' => Left + Right, when '-' => Left - Right, when '*' => Left * Right, when others => Left / Right);
         end case;
      end worked_Out;


      function applied (Operator : in String;   Left, Right : in a_Value) return a_Value
      --
      --  The operator of two operands, each of which is converted to the type in which C works the operation out.
      --
      is
         is_a_Comparison : constant Boolean := Operator in "<" | ">" | "<=" | ">=" | "==" | "!=";
      begin
         if Left.is_Untyped or else Right.is_Untyped
         then   -- What is not known may be of a class of C++, whose operators give what they like. A truth value of C is an 'int'.
            return Untyped (applied (Operator, Untyped (Left,  is_So => False),
                                               Untyped (Right, is_So => False)),
                            is_So =>        is_Cpp
                                    or else not (is_a_Comparison or else Operator in "&&" | "||"));
         end if;

         --  The three way comparison of C++20 ('4 <=> 2') is an ordering, of which -1, 0 and 1 stand for less, equal and
         --  greater, and which C++ allows only to be compared ('(4 <=> 2) > 0', which is so 1 > 0).
         --
         if        (Left.is_Ordering or else Right.is_Ordering)
           and then not is_a_Comparison
         then
            return refused ("an ordering is only compared");

         elsif     Left .is_an_Address
           or else Right.is_an_Address
         then
            return refused ("no operator is worked out of an address");
         end if;

         if Operator in "<<" | ">>"
         then
            if not (is_Integer (Left) and then is_Integer (Right))
            then
               return refused ("a shift is of integers");
            end if;

            declare
               the_Type : constant a_standard_Type := promoted (Left.its_Type);     -- That of the left operand alone.
               the_Left : constant discrete.Integer := wrapped (Left.Whole, the_Type);
            begin
               if        Right.Whole < Zero
                 or else not (Right.Whole < to_Integer (long_long_Integer (Bits (the_Type))))
               then
                  return refused ("a shift is by a count which C does not define", the_Type);
               end if;

               declare
                  the_Power : constant discrete.Integer := Power_of_two (Natural (Value (Right.Whole)));
               begin
                  return to_Value ((if Operator = "<<" then the_Left * the_Power
                                                       else div (the_Left, the_Power, Round => Down)),     -- Which rounds down, where
                                   the_Type);                                                              -- '/' rounds towards zero.
               end;
            end;
         end if;

         if Operator in "&&" | "||"
         then
            return as_Truth (if Operator = "&&" then not is_Zero (Left) and then not is_Zero (Right)
                                                else not is_Zero (Left) or else  not is_Zero (Right));
         end if;

         declare
            the_Type : constant a_standard_Type := common_Type (Left.its_Type, Right.its_Type);
            L        : constant a_Value         := (if Left .is_Ordering then Left  else converted (Left,  the_Type));
            R        : constant a_Value         := (if Right.is_Ordering then Right else converted (Right, the_Type));
         begin
            if is_a_Comparison or else Operator = "<=>"
            then
               declare
                  is_Less  : constant Boolean := (if the_Type in a_real_Type then L.Real < R.Real else L.Whole < R.Whole);
                  is_Equal : constant Boolean := (if the_Type in a_real_Type then L.Real = R.Real else L.Whole = R.Whole);
               begin
                  if    Operator = "<=>" then return (its_Type      => an_int,
                                                      Whole         => to_Integer (if is_Less then -1 elsif is_Equal then 0 else 1),
                                                      Real          => 0.0,
                                                      is_Ordering   => True,
                                                      others        => False);
                  elsif Operator = "<"   then return as_Truth (is_Less);
                  elsif Operator = "<="  then return as_Truth (is_Less or else is_Equal);
                  elsif Operator = ">"   then return as_Truth (not is_Less and then not is_Equal);
                  elsif Operator = ">="  then return as_Truth (not is_Less);
                  elsif Operator = "=="  then return as_Truth (is_Equal);
                  else                        return as_Truth (not is_Equal);
                  end if;
               end;
            end if;

            if the_Type in a_real_Type
            then
               if Operator not in "+" | "-" | "*" | "/"
               then
                  return refused ("'" & Operator & "' is of integers");

               elsif Operator = "/" and then R.Real = 0.0
               then
                  return refused ("a division is by zero", the_Type);
               end if;

               return to_Value (worked_Out (Operator (Operator'First), L.Real, R.Real, the_Type), the_Type);
            end if;

            if Operator in "/" | "%" and then R.Whole = Zero
            then
               return refused ("a division is by zero", the_Type);
            end if;

            return to_Value ((if    Operator = "*" then L.Whole * R.Whole
                              elsif Operator = "/" then L.Whole / R.Whole                           -- Which rounds towards zero,
                              elsif Operator = "%" then L.Whole - (L.Whole / R.Whole) * R.Whole     -- as does its remainder.
                              elsif Operator = "+" then L.Whole + R.Whole
                              elsif Operator = "-" then L.Whole - R.Whole
                              elsif Operator = "&" then L.Whole and R.Whole
                              elsif Operator = "^" then L.Whole xor R.Whole
                              else                      L.Whole or  R.Whole),
                             the_Type);
         end;

      exception
         when Constraint_Error =>
            if Quiet = 0 or else is_Strict
            then
               raise;
            end if;

            return Untyped (Nothing);
      end applied;


      ------------
      --- Operands
      --

      function Conditional return a_Value;
      function Unary       return a_Value;


      function Number return a_Value
      --
      --  A literal: a whole number which is decimal, octal ('017'), hexadecimal ('0x1F') or binary ('0b101'), or a real
      --  one with a fraction or an exponent ('.5', '5.', '1e-6', '0x1.8p3'), with its suffix. A quote may separate its
      --  digits ('1'000'000', of C++14).
      --
      is
         First   : constant Positive := Place;
         Base    :          Positive := 10;
         is_Real :          Boolean  := False;
         Digits_only : unbounded_String;     -- The digits, less the mark of their base and any quotes.

         procedure take_Digits (of_Base : in Positive)
         is
         begin
            while      Place <= Text'Last
              and then (        digit_Value (Text (Place)) < of_Base
                        or else (         Text (Place) = '''
                                 and then Place < Text'Last
                                 and then Place > First
                                 and then digit_Value (Text (Place - 1)) < of_Base
                                 and then digit_Value (Text (Place + 1)) < of_Base))
            loop
               if Text (Place) /= '''
               then
                  append (Digits_only, Text (Place));
               end if;

               Place := Place + 1;
            end loop;
         end take_Digits;

         Fraction_from : Natural := 0;     -- The place in 'Digits_only' of the first digit after the point.
         Exponent      : Integer := 0;
      begin
         if         Place < Text'Last
           and then Text (Place) = '0'
           and then Text (Place + 1) in 'x' | 'X'
         then
            Base  := 16;
            Place := Place + 2;

         elsif      Place < Text'Last
           and then Text (Place) = '0'
           and then Text (Place + 1) in 'b' | 'B'
         then
            Base  := 2;
            Place := Place + 2;
         end if;

         take_Digits (Base);     -- One which is octal is read as decimal, and its digits are looked at below.

         if         Place <= Text'Last
           and then Text (Place) = '.'
           and then Base in 10 | 16
         then
            is_Real       := True;
            Place         := Place + 1;
            Fraction_from := Length (Digits_only) + 1;
            take_Digits (Base);
         end if;

         if Length (Digits_only) = 0
         then
            fail ("a number has no digits");
         end if;

         if         Place <= Text'Last
           and then (        (Base = 10 and then Text (Place) in 'e' | 'E')
                     or else (Base = 16 and then Text (Place) in 'p' | 'P'))
         then
            declare
               Sign  : Integer  := 1;
               Start : Positive;
            begin
               is_Real := True;
               Place   := Place + 1;

               if Place <= Text'Last and then Text (Place) in '+' | '-'
               then
                  Sign  := (if Text (Place) = '-' then -1 else 1);
                  Place := Place + 1;
               end if;

               Start := Place;

               while Place <= Text'Last and then Text (Place) in '0' .. '9'
               loop
                  Place := Place + 1;
               end loop;

               if Place = Start or else Place - Start > 6
               then
                  fail ("a number has an exponent which is not read");
               end if;

               Exponent := Sign * Integer'Value (Text (Start .. Place - 1));
            end;

         elsif is_Real and then Base = 16
         then
            fail ("a hexadecimal real number has no exponent");
         end if;

         if is_Real
         then
            declare
               the_Type : a_real_Type := a_double;     -- Unless its suffix says another.
               the_Real : Real;
            begin
               if    Place <= Text'Last and then Text (Place) in 'f' | 'F' then   the_Type := a_float;         Place := Place + 1;
               elsif Place <= Text'Last and then Text (Place) in 'l' | 'L' then   the_Type := a_long_double;   Place := Place + 1;
               end if;

               if the_Type = a_float
               then   -- The suffix may state a size ('0.5f32', '1.0f64x').
                  declare
                     From  : constant Positive := Place;
                     Sized :          a_type_Meaning;
                  begin
                     while         Place <= Text'Last
                       and then (   Text (Place) in '0' .. '9'
                                 or Text (Place)  = 'x')
                     loop
                        Place := Place + 1;
                     end loop;

                     if Place > From
                     then
                        Sized := standard_Type ("_Float" & Text (From .. Place - 1));

                        if Sized.Kind /= a_known_Type
                        then
                           fail ("a number has the suffix of a type which is not followed");
                        end if;

                        the_Type := Sized.its_Type;
                     end if;
                  end;
               end if;

               if Place <= Text'Last and then (is_name_Character (Text (Place)) or else Text (Place) = '.')
               then
                  fail ("a number is not one of C");
               end if;

               begin
                  if Base = 16
                  then   -- Its digits are a whole number, scaled by a power of two.
                     declare
                        Mantissa : discrete.Integer := Zero;
                        Scale    : constant Integer := Exponent - (if Fraction_from = 0 then 0
                                                                   else 4 * (Length (Digits_only) - Fraction_from + 1));
                     begin
                        for Each of to_String (Digits_only)
                        loop
                           Mantissa := Mantissa * to_Integer (16) + to_Integer (long_long_Integer (digit_Value (Each)));
                        end loop;

                        the_Real := Real'Scaling (as_Real (Mantissa), Scale);
                     end;
                  else
                     declare     -- As Ada writes it, which reads it with one rounding, to the type of the literal.
                        the_Digits  : constant String := to_String (Digits_only);
                        the_Whole   : constant String := (if Fraction_from = 0 then the_Digits else the_Digits (1 .. Fraction_from - 1));
                        the_Part    : constant String := (if Fraction_from = 0 then ""         else the_Digits (Fraction_from .. the_Digits'Last));
                        the_Literal : constant String :=   (if the_Whole = "" then "0" else the_Whole)
                                                         & "."
                                                         & (if the_Part  = "" then "0" else the_Part)
                                                         & "E" & ada.Strings.fixed.Trim (Exponent'Image, Left);
                     begin
                        the_Real := (case the_Type
                                     is
                                        when a_float       => Real (Float     'Value (the_Literal)),
                                        when a_double      => Real (Long_Float'Value (the_Literal)),
                                        when a_long_double => Real'Value (the_Literal));
                     end;
                  end if;

                  return to_Value (the_Real, the_Type);

               exception
                  when Constraint_Error =>
                     fail ("a number is beyond the range of its type");
               end;
            end;
         end if;

         --  A whole number. One which begins with a zero and has more digits is octal.
         --
         declare
            the_Digits  : constant String := to_String (Digits_only);
            is_Octal    : constant Boolean := Base = 10 and then the_Digits'Length > 1 and then the_Digits (1) = '0';
            the_Base    : constant Positive := (if is_Octal then 8 else Base);
            the_Whole   : discrete.Integer := Zero;
            is_Unsigned : Boolean := False;
            Longs       : Natural := 0;
         begin
            for Each of the_Digits
            loop
               if digit_Value (Each) >= the_Base
               then
                  fail ("a number has a digit which is beyond its base");
               end if;

               the_Whole := the_Whole * to_Integer (long_long_Integer (the_Base)) + to_Integer (long_long_Integer (digit_Value (Each)));
            end loop;

            while Place <= Text'Last and then Text (Place) in 'u' | 'U' | 'l' | 'L' | 'z' | 'Z'
            loop
               if    Text (Place) in 'u' | 'U' then   is_Unsigned := True;
               elsif Text (Place) in 'z' | 'Z' then   Longs := Natural'Max (Longs, 1);     -- That of a 'size_t', of C++23.
               else                                   Longs := Longs + 1;
               end if;

               Place := Place + 1;
            end loop;

            if Place <= Text'Last and then (is_name_Character (Text (Place)) or else Text (Place) = '.')
            then
               fail ("a number is not one of C");
            end if;

            --  It is of the first type which holds it, of those which its suffix and its base allow: a decimal
            --  number with no 'u' is of a signed type alone.
            --
            for Each in an_integer_Type range an_int .. an_unsigned_long_long
            loop
               if         holds (Each, the_Whole)
                 and then (if is_Unsigned then not is_Signed (Each))
                 and then (is_Signed (Each) or else is_Unsigned or else the_Base /= 10)
                 and then (case Longs is when 0 => True, when 1 => Each >= a_long, when others => Each >= a_long_long)
               then
                  return to_Value (the_Whole, Each);
               end if;
            end loop;

            if holds (an_unsigned_long_long, the_Whole)     -- A decimal number which only that type holds, as GCC takes it.
            then
               return to_Value (the_Whole, an_unsigned_long_long);
            end if;

            fail ("a number is beyond the range of every type");
         end;
      end Number;


      function a_Character return a_Value
      --
      --  A character within quotes ('A', '\n', '\x41', L'a'), which is the number of its position. One of several
      --  characters ('ab') is an 'int', in which GCC places the first highest.
      --
      --  A wide character (one with the prefix 'L', 'u' or 'U') is one character however the source holds it: by a
      --  universal character name ('u'\u20ac''), or as the bytes which UTF-8 has for it, of which there may be
      --  four. (Until 2026-12-11 one of several bytes was refused.) The core hands on a universal character name
      --  which is within an expression with its backslash escaped ('u'\\u20ac'', of '#define EURO ((char16_t)
      --  u'\u20ac')'), as it leaves the name as it is written and then escapes what it holds: that is the name too,
      --  a wide character being no more than one. (Until 2026-12-11 it was taken for a backslash and five characters
      --  more, and refused, so that such a '#define' was no constant.)
      --
      is
         the_Type : an_integer_Type := a_char;
         is_Wide  : Boolean := False;
         Count    : Natural := 0;
         Packed   : discrete.Integer := Zero;
         Position : discrete.Integer;
         Units    : array (1 .. 4) of long_long_Integer := [others => 0];     -- The first of its characters, as they are held.

         function escapes_a_universal_Name return Boolean
         --
         --  Whether an escaped backslash is next, and after it a universal character name less its own, which ends
         --  the literal ('\\u20ac'', '\\U0001F600'').
         --
         is
            Digit_Count : constant Natural := (if         Place + 2 <= Text'Last
                                                 and then Text (Place .. Place + 1) = "\\"
                                               then (case Text (Place + 2) is
                                                        when 'u'    => 4,
                                                        when 'U'    => 8,
                                                        when others => 0)
                                               else 0);
         begin
            return          Digit_Count /= 0
                   and then Place + 3 + Digit_Count <= Text'Last
                   and then (for all Each of Text (Place + 3 .. Place + 2 + Digit_Count) => digit_Value (Each) < 16)
                   and then Text (Place + 3 + Digit_Count) = ''';
         end escapes_a_universal_Name;

         function of_UTF_8 return long_long_Integer
         --
         --  The position of the one character which the bytes are in UTF-8, or -1 where they are not one.
         --
         is
            Lead   : constant long_long_Integer := Units (1);
            Result :          long_long_Integer := (case Count is
                                                       when 2      => Lead - 16#C0#,
                                                       when 3      => Lead - 16#E0#,
                                                       when others => Lead - 16#F0#);
         begin
            if        Lead not in 16#C0# .. 16#F7#
              or else Count /= (if Lead >= 16#F0# then 4 elsif Lead >= 16#E0# then 3 else 2)
              or else (for some Each of Units (2 .. Count) => Each not in 16#80# .. 16#BF#)
            then
               return -1;
            end if;

            for Each of Units (2 .. Count)
            loop
               Result := Result * 64 + (Each - 16#80#);
            end loop;

            return Result;
         end of_UTF_8;

      begin
         if    next_is ("u8'") then   Place := Place + 2;                                      -- Its prefix says its type.
                                      the_Type := (if utf_8_is_Unsigned then an_unsigned_char
                                                                        else a_char);
         elsif next_is ("L'")  then   Place := Place + 1;   the_Type := an_int;                is_Wide := True;     -- A 'wchar_t'.
         elsif next_is ("u'")  then   Place := Place + 1;   the_Type := an_unsigned_short;     is_Wide := True;
         elsif next_is ("U'")  then   Place := Place + 1;   the_Type := an_unsigned_int;       is_Wide := True;
         end if;

         Place := Place + 1;     -- The quote.

         if         is_Wide
           and then escapes_a_universal_Name
         then
            Place := Place + 1;     -- Past the backslash which escapes that of the name.
         end if;

         loop
            if Place > Text'Last
            then
               fail ("a character has no closing quote");
            end if;

            exit when Text (Place) = ''';

            if Text (Place) = '\'
            then
               Place := Place + 1;

               if Place > Text'Last
               then
                  fail ("a character has no closing quote");
               end if;

               case Text (Place)
               is
                  when 'a' => Position := to_Integer (7);    Place := Place + 1;
                  when 'b' => Position := to_Integer (8);    Place := Place + 1;
                  when 't' => Position := to_Integer (9);    Place := Place + 1;
                  when 'n' => Position := to_Integer (10);   Place := Place + 1;
                  when 'v' => Position := to_Integer (11);   Place := Place + 1;
                  when 'f' => Position := to_Integer (12);   Place := Place + 1;
                  when 'r' => Position := to_Integer (13);   Place := Place + 1;
                  when 'e' => Position := to_Integer (27);   Place := Place + 1;

                  when '0' .. '7' =>     -- Up to three octal digits.
                     Position := Zero;

                     for Each in 1 .. 3
                     loop
                        exit when Place > Text'Last or else Text (Place) not in '0' .. '7';
                        Position := Position * to_Integer (8) + to_Integer (long_long_Integer (digit_Value (Text (Place))));
                        Place    := Place + 1;
                     end loop;

                  when 'x' | 'u' | 'U' =>     -- Hexadecimal digits.
                     Position := Zero;
                     Place    := Place + 1;

                     while Place <= Text'Last and then digit_Value (Text (Place)) < 16
                     loop
                        Position := Position * to_Integer (16) + to_Integer (long_long_Integer (digit_Value (Text (Place))));
                        Place    := Place + 1;
                     end loop;

                  when others =>     -- A quote, a backslash, or the like.
                     Position := to_Integer (Character'Pos (Text (Place)));
                     Place    := Place + 1;
               end case;
            else
               Position := to_Integer (Character'Pos (Text (Place)));
               Place    := Place + 1;
            end if;

            Count  := Count + 1;
            Packed := Packed * to_Integer (256) + wrapped (Position, an_unsigned_char);

            if Count <= Units'Last
            then
               Units (Count) := discrete.Value (wrapped (Position, an_unsigned_char));
            end if;
         end loop;

         Place := Place + 1;     -- The closing quote.

         if Count = 0
         then
            fail ("a character has nothing between its quotes");

         elsif Count = 1
         then   -- A plain one has the sign which a 'char' has, and in C is that number as an 'int'.
            return (if is_Cpp or else the_Type /= a_char then to_Value (Position, the_Type)
                                                         else converted (to_Value (Position, a_char), an_int));

         elsif Count <= 4 and then the_Type = a_char
         then
            return to_Value (Packed, an_int);

         elsif      Count <= 4
           and then is_Wide
           and then of_UTF_8 >= 0
         then
            return to_Value (of_UTF_8, the_Type);
         end if;

         fail ("a character is of more characters than are worked out");
      end a_Character;


      function Bracketed (is_Argument : in Boolean := False) return a_Value
      --
      --  An expression within brackets, of which the opening one is next. A comma may stand there, whose value is that of
      --  its right operand, of its own type ('((void) 0, true)', by which a template asks whether the left one is valid);
      --  the left one must be worked out too, as it may name what is not. (Until 2026-12-19 none was read.)
      --
      --  In the brackets which follow the name of a type ('Point (1, 2)') a comma parts two arguments, and gives no value.
      --
      is
      begin
         Place := Place + 1;

         return Result : a_Value := Conditional
         do
            while         next_Character = ','
                  and then not is_Argument
            loop
               Place  := Place + 1;
               Result := Conditional;
            end loop;

            if next_Character /= ')'
            then
               fail ("a bracket is not closed");
            end if;

            Place := Place + 1;
         end return;
      end Bracketed;


      function closing_Bracket (Open : in Positive;   Opens, Closes : in Character) return Natural
      --
      --  The place of the bracket which closes the one at 'Open', or 0.
      --
      is
         Depth : Natural := 0;
      begin
         for Each in Open .. Text'Last
         loop
            if    Text (Each) = Opens  then   Depth := Depth + 1;
            elsif Text (Each) = Closes then   Depth := Depth - 1;
            end if;

            if Depth = 0
            then
               return Each;
            end if;
         end loop;

         return 0;
      end closing_Bracket;


      function Size_of return a_Value
      --
      --  'sizeof', of a type in brackets or of an operand, whose type it is the size of: a 'size_t'. The operand is
      --  not evaluated. One whose type is not known is refused. (Until 2026-12-20 what is not known was taken for an 'int',
      --  so that 'sizeof (a_pointer + 1)' and 'sizeof (Point (p))' were 4, with nothing said.)
      --
      is
         function Size_of_Operand return a_Value
         is
            the_Operand : a_Value;
         begin
            Quiet       := Quiet + 1;
            the_Operand := Unary;
            Quiet       := Quiet - 1;

            if the_Operand.is_Untyped
            then
               return refused ("the type of an operand of 'sizeof' is not known", an_unsigned_long);
            end if;

            return to_Value (long_long_Integer (Bytes (the_Operand.its_Type)), an_unsigned_long);
         end Size_of_Operand;

         function Size_as_the_User_knows (the_Type : in String) return Natural
         --
         --  The size of a type which is written by a name, with 'const' or 'volatile' ahead of it or not, and with
         --  lengths after it or not ('octet [16]', 'const span'): that of the name, as C has it or as the user of the
         --  evaluator does, times the lengths. 0 where it is not known, or the type is written otherwise (a pointer
         --  is known by its star, below). (Until 2026-12-18 the size of a standard type and of an array of one were
         --  known, and no more: 'sizeof (colour)', of an enumeration, 'sizeof (ref_t)', of a typedef of a pointer,
         --  and 'sizeof (octet [16])' were not worked out.)
         --
         is
            the_Text : unbounded_String := +ada.Strings.fixed.Trim (the_Type, Both);
            Lengths  : Natural          := 1;

            procedure take_off (the_Word : in String)
            is
            begin
               if         Length (the_Text) > the_Word'Length
                 and then Slice (the_Text, 1, the_Word'Length) = the_Word
                 and then Element (the_Text, the_Word'Length + 1) = ' '
               then
                  the_Text := Trim (unbounded_Slice (the_Text, the_Word'Length + 1, Length (the_Text)), Both);
               end if;
            end take_off;

         begin
            while      Length (the_Text) > 0
              and then Element (the_Text, Length (the_Text)) = ']'
            loop
               declare
                  Start : constant Natural := Index (the_Text, "[", Going => Backward);
               begin
                  if        Start = 0
                    or else Start = Length (the_Text) - 1     -- No length: '[]'.
                  then
                     return 0;
                  end if;

                  Lengths  := Lengths * Natural (Value (converted (Value_of (Slice (the_Text, Start + 1, Length (the_Text) - 1),
                                                                             known_Values, Scope, Type_of, is_Cpp, Size_of_Type, Size_of_Object, Value_of_Name,
                                                                             is_a_Function, Key_of_Name),
                                                                   a_long).Whole));
                  the_Text := Trim (unbounded_Slice (the_Text, 1, Start - 1), Both);
               end;
            end loop;

            take_off ("const");
            take_off ("volatile");
            take_off ("const");

            if        Length (the_Text) = 0
              or else (for some Each of to_String (the_Text) => not (is_name_Character (Each) or else Each in ':' | ' '))
            then
               return 0;
            end if;

            declare
               the_Name    : constant String         := to_String (the_Text);
               the_Meaning : constant a_type_Meaning := Meaning_of (the_Name);
            begin
               return Lengths * (if    the_Meaning.Kind = a_known_Type then Bytes (the_Meaning.its_Type)
                                 elsif Size_of_Type = null             then 0
                                 else                                       Size_of_Type (the_Name));
            end;
         end Size_as_the_User_knows;



         function Size_of_Strings (the_Operand : in String) return Natural
         --
         --  The size of a string literal, or of several which stand side by side, which C makes one ('"security." "bpf."', as
         --  macros put them together), in brackets or not: their characters and the nul which ends them. 0 where the operand
         --  is another, or has an escape whose length is not plain (a universal character name).
         --
         is
            First : Natural := the_Operand'First;
            Last  : Natural := the_Operand'Last;
            Each  : Natural;
            Count : Natural := 1;     -- The nul.

            function is_octal (At_Place : in Natural) return Boolean is (At_Place <= Last and then the_Operand (At_Place) in '0' .. '7');
            function is_hex   (At_Place : in Natural) return Boolean is (At_Place <= Last and then the_Operand (At_Place) in '0' .. '9' | 'a' .. 'f' | 'A' .. 'F');
         begin
            while          First < Last
                  and then the_Operand (First) = '('
                  and then the_Operand (Last)  = ')'
            loop
               First := First + 1;
               Last  := Last  - 1;
            end loop;

            while First < Last and then the_Operand (First) = ' '
            loop
               First := First + 1;
            end loop;

            if         First >= Last
              or else the_Operand (First) /= '"'
            then
               return 0;
            end if;

            Each := First;

            while Each <= Last
            loop
               if the_Operand (Each) = ' '
               then
                  Each := Each + 1;

               elsif the_Operand (Each) /= '"'
               then
                  return 0;

               else
                  Each := Each + 1;

                  while          Each <= Last
                        and then the_Operand (Each) /= '"'
                  loop
                     if the_Operand (Each) = '\'
                     then
                        Each := Each + 1;

                        if Each > Last
                        then
                           return 0;

                        elsif is_octal (Each)
                        then
                           Each := Each + (if    is_octal (Each + 1) and then is_octal (Each + 2) then 3
                                           elsif is_octal (Each + 1)                              then 2
                                                                                                  else 1);
                        elsif      the_Operand (Each) = 'x'
                          and then is_hex (Each + 1)
                        then
                           Each := Each + 2;

                           while is_hex (Each)
                           loop
                              Each := Each + 1;
                           end loop;

                        elsif the_Operand (Each) in 'a' | 'b' | 'f' | 'n' | 'r' | 't' | 'v' | 'e' | '\' | ''' | '"' | '?'
                        then
                           Each := Each + 1;

                        else
                           return 0;
                        end if;

                     else
                        Each := Each + 1;     -- A byte, as each of a character of UTF-8 is.
                     end if;

                     Count := Count + 1;
                  end loop;

                  if Each > Last     -- It is not closed.
                  then
                     return 0;
                  end if;

                  Each := Each + 1;
               end if;
            end loop;

            return Count;
         end Size_of_Strings;

      begin
         if next_Character /= '('
         then
            return Size_of_Operand;
         end if;

         declare
            Open     : constant Positive := Place;
            Close    : constant Natural  := closing_Bracket (Open, '(', ')');
            the_Type : constant String   := (if Close = 0 then "" else ada.Strings.fixed.Trim (Text (Open + 1 .. Close - 1), Both));
            Space    : constant Natural  := ada.Strings.fixed.Index (the_Type, " ");
            the_Key  :          unbounded_String := +the_Type;     -- As 'sizeof_Value' seeks the size which an interface file states.
         begin
            if Close = 0
            then
               fail ("a bracket is not closed");
            end if;

            if Space /= 0
            then
               replace_Element (the_Key, Space - the_Type'First + 1, '_');
            end if;

            if Size_of_Strings (the_Type) /= 0
            then   -- A string, with the nul which ends it.
               Place := Close + 1;
               return to_Value (long_long_Integer (Size_of_Strings (the_Type)), an_unsigned_long);

            elsif      the_Type /= ""
              and then the_Type (the_Type'Last) = '*'
            then   -- A pointer, of whatever the type is, which need not be known ('sizeof (T *)').
               Place := Close + 1;
               return to_Value (long_long_Integer (system.Address'Size / system.storage_Unit), an_unsigned_long);

            elsif      Size_of_Object /= null
              and then Meaning_of (the_Type).Kind = not_a_Type
              and then Size_of_Object (the_Type) /= 0
            then   -- What a name stands for which is no type, or an element of it ('sizeof (table [0])').
               Place := Close + 1;
               return to_Value (long_long_Integer (Size_of_Object (the_Type)), an_unsigned_long);

            elsif Meaning_of (the_Type).Kind = a_known_Type
            then
               Place := Close + 1;
               return to_Value (long_long_Integer (Bytes (Meaning_of (the_Type).its_Type)), an_unsigned_long);

            elsif      the_Type /= ""
              and then not known_Values.contains ("sizeof_" & the_Key)     -- Which is taken ahead of what the user knows.
              and then Size_as_the_User_knows (the_Type) /= 0
            then   -- A type of the user's (an enumeration, a typedef of a pointer or of an array), or an array of one.
               Place := Close + 1;
               return to_Value (long_long_Integer (Size_as_the_User_knows (the_Type)), an_unsigned_long);

            elsif      the_Type /= ""
              and then (        known_Values.contains ("sizeof_" & the_Key)
                        or else the_Type (the_Type'Last) = ']'
                        or else (         the_Type (the_Type'First) not in '0' .. '9'     -- A number is an operand ('sizeof (1L)').
                                 and then (for all Each of the_Type => is_name_Character (Each) or else Each in ':' | ' ')
                                 and then not is_Known (the_Type)))
            then   -- A type whose size is stated, an array, or a type which is not known, of which 'sizeof_Value'
               Place := Close + 1;     -- says what an interface file may state.
               return to_Value (long_long_Integer (sizeof_Value (+the_Type, known_Values, Scope)), an_unsigned_long);
            end if;
         end;

         return Size_of_Operand;     -- An operand in brackets ('sizeof (x + 1)').
      end Size_of;


      function Alignment_of return a_Value
      --
      --  'alignof', of a number of C or of a pointer, each of which is aligned to its size where an address is of eight
      --  bytes: a 'size_t'. That of any other type is refused, as its size does not say it. (Until 2026-12-20 each was:
      --  'char pad [alignof (double)]' had a length which is not known.)
      --
      is
         is_Open  : constant Boolean  := next_Character = '(';     -- Which passes over the blanks ahead of the bracket.
         Open     : constant Positive := Place;
         Close    : constant Natural  := (if is_Open   then closing_Bracket (Open, '(', ')') else 0);
         the_Type : constant String   := (if Close = 0 then "" else ada.Strings.fixed.Trim (Text (Open + 1 .. Close - 1), Both));
      begin
         if Close = 0
         then
            fail ("'alignof' has no type");
         end if;

         Place := Close + 1;

         if         system.Address'Size = 64
           and then the_Type /= ""
         then
            if the_Type (the_Type'Last) = '*'
            then
               return to_Value (long_long_Integer (system.Address'Size / system.storage_Unit), an_unsigned_long);

            elsif Meaning_of (the_Type).Kind = a_known_Type
            then
               return to_Value (long_long_Integer (Bytes (Meaning_of (the_Type).its_Type)), an_unsigned_long);
            end if;
         end if;

         return refused ("the alignment of '" & the_Type & "' is not known", an_unsigned_long);
      end Alignment_of;


      function Named return a_Value
      --
      --  What begins with a name: a known value, 'true' or 'false', 'sizeof', or a cast which is named
      --  ('static_cast<T> (x)') or is in the form of a call ('float (x)', 'unsigned long (x)').
      --
      is
         First : constant Positive := Place;

         function after_the_Arguments_of_a_Scope return Natural
         --
         --  The place after the arguments of an instance of a template which are next, as the core writes them, where
         --  the instance is the scope of a name ('Num<(3)>::value'), or 0.
         --
         is
            Close : constant Natural := (if         Place < Text'Last
                                           and then Text (Place .. Place + 1) = "<("
                                         then closing_Bracket (Place + 1, '(', ')')
                                         else 0);
         begin
            return (if         Close /= 0
                      and then Close + 4 <= Text'Last
                      and then Text (Close + 1 .. Close + 3) = ">::"
                      and then is_name_Start (Text (Close + 4))
                    then Close + 2
                    else 0);
         end after_the_Arguments_of_a_Scope;


         procedure take_Name
         is
         begin
            loop
               while      Place <= Text'Last
                 and then (        is_name_Character (Text (Place))
                           or else (         Text (Place) = ':'
                                    and then Place < Text'Last
                                    and then Text (Place + 1) = ':'
                                    and then Place + 1 < Text'Last
                                    and then is_name_Start (Text (Place + 2))))
               loop
                  Place := Place + (if Text (Place) = ':' then 2 else 1);
               end loop;

               exit when after_the_Arguments_of_a_Scope = 0;
               Place := after_the_Arguments_of_a_Scope;
            end loop;
         end take_Name;

      begin
         if next_is ("::")
         then
            Place := Place + 2;
         end if;

         take_Name;

         --  A type of more than one word ('unsigned long (x)', 'long double (x)').
         --
         while      Place <= Text'Last
           and then Text (Place) = ' '
           and then standard_Type (Text (First .. Place - 1)).Kind = a_known_Type
         loop
            declare
               Before : constant Positive := Place;
            begin
               skip_Spaces;

               declare
                  Next : constant Positive := Place;
               begin
                  take_Name;

                  if        Place = Next
                    or else standard_Type (Text (First .. Place - 1)).Kind /= a_known_Type
                  then
                     Place := Before;
                     exit;
                  end if;
               end;
            end;
         end loop;

         declare
            the_Name : constant String := Text (First .. Place - 1);
         begin
            if the_Name = ""
            then
               fail ("a name is expected");

            elsif the_Name in "true" | "false"
            then
               return to_Value ((if the_Name = "true" then One else Zero), a_bool);

            elsif      of_a_Pointer
              and then the_Name in "nullptr" | "NULL" | "__null"
            then
               return to_Value (Zero, an_int);

            elsif the_Name = "sizeof"
            then
               return Size_of;

            elsif the_Name in "alignof" | "_Alignof" | "__alignof__" | "__alignof"     -- The last two are of GNU C.
            then
               return Alignment_of;

            elsif the_Name in "static_cast" | "reinterpret_cast" | "const_cast" | "dynamic_cast"
            then
               if next_Character /= '<'
               then
                  fail ("a cast has no type");
               end if;

               declare
                  Open  : constant Positive := Place;
                  Close : constant Natural  := closing_Bracket (Open, '<', '>');
               begin
                  if Close = 0
                  then
                     fail ("a cast has no type");
                  end if;

                  Place := Close + 1;

                  if next_Character /= '('
                  then
                     fail ("a cast has no operand");
                  end if;

                  declare
                     the_Type    : constant String  := ada.Strings.fixed.Trim (Text (Open + 1 .. Close - 1), Both);
                     the_Meaning : constant a_type_Meaning := Meaning_of (the_Type);
                     the_Operand : constant a_Value := Bracketed;
                  begin
                     if         of_a_Pointer
                       and then names_a_Pointer (the_Type)
                     then
                        return as_an_Address (the_Operand);

                     elsif (for some Each of the_Type => Each in '*' | '&')
                     then
                        return refused ("a cast is to a pointer or a reference");
                     end if;

                     return cast (the_Operand, (if the_Meaning.Kind = not_a_Type then (an_unknown_Type, an_int) else the_Meaning));
                  end;
               end;
            end if;

            --  A cast in the form of a call, where the name is a type. Any other name which is followed by a bracket
            --  is the call of a function, which is not worked out.
            --
            if next_Character = '('
            then
               if         Meaning_of (the_Name).Kind /= not_a_Type
                 and then not is_Known (the_Name)
               then
                  return cast (Bracketed (is_Argument => True), Meaning_of (the_Name));
               end if;

               fail ("'" & the_Name & "' is called, which is not worked out");
            end if;

            declare
               is_Found  : Boolean;
               the_Value : constant a_Value := Known (the_Name, is_Found);
            begin
               if is_Found
               then
                  return the_Value;
               end if;

               return refused ("'" & the_Name & "' is not known");
            end;
         end;
      end Named;


      function is_a_Cast (Close : out Natural;   the_Meaning : out a_type_Meaning) return Boolean
      --
      --  Whether the bracket which is next opens a cast ('(float) 1.0', '(ai_real) 1e-6', '(unsigned long) -1'): a
      --  name in brackets which is a type and has an operand after it, or which is neither a type nor a known value
      --  and has an operand after it that begins with no sign.
      --
      --  A function may stand in brackets too, so that no macro of its name is called ('(max) (2, 3)'). (Until 2026-12-20
      --  '(twice) (3)' was taken for such a cast, and was 3.)
      --
      is
         function has_Arguments (After : in Positive) return Boolean
         --
         --  Whether the brackets which follow the place hold a comma, as those of a call do.
         --
         is
            Open  : constant Positive := ada.Strings.fixed.Index (Text (After + 1 .. Text'Last), "(");
            Close : constant Natural  := closing_Bracket (Open, '(', ')');
            Depth :          Natural  := 0;
         begin
            for Each in Open + 1 .. Close - 1
            loop
               case Text (Each)
               is
                  when '('    => Depth := Depth + 1;
                  when ')'    => Depth := Depth - 1;
                  when others => null;
               end case;

               if Depth = 0 and Text (Each) = ','
               then
                  return True;
               end if;
            end loop;

            return False;
         end has_Arguments;

         Open : constant Positive := Place;
      begin
         the_Meaning := (not_a_Type, an_int);

         if of_a_Pointer
         then
            Close := closing_Bracket (Open, '(', ')');

            if         Close /= 0
              and then names_a_Pointer (Text (Open + 1 .. Close - 1))
            then
               the_Meaning := (an_unknown_Type, an_int);
               return True;
            end if;
         end if;

         Close := ada.Strings.fixed.Index (Text (Open .. Text'Last), ")");

         if Close = 0
         then
            return False;
         end if;

         declare
            the_Name : constant String    := ada.Strings.fixed.Trim (Text (Open + 1 .. Close - 1), Both);
            After    : constant Character := Character_after (Close);
         begin
            if        the_Name = ""
              or else not (is_name_Start (the_Name (the_Name'First)) or else the_Name (the_Name'First) = ':')
              or else not (for all Each of the_Name => is_name_Character (Each) or else Each in ' ' | ':')
              or else the_Name in "true" | "false" | "sizeof" | "alignof" | "_Alignof" | "__alignof__" | "__alignof"
              or else is_Known (the_Name)
            then
               return False;
            end if;

            the_Meaning := Meaning_of (the_Name);

            if the_Meaning.Kind /= not_a_Type
            then
               return is_name_Character (After) or else After in '.' | '(' | ''' | '-' | '+' | '~' | '!' | ':';
            end if;

            if        Value_of_Name /= null
              or else (         After = '('
                       and then (        (is_a_Function /= null and then is_a_Function (the_Name))
                                 or else has_Arguments (Close)))
            then
               return False;
            end if;

            the_Meaning := (an_unknown_Type, an_int);

            return          (is_name_Character (After) or else After in '.' | '(' | ''')
                   and then (for all Each of the_Name => Each /= ' ');
         end;
      end is_a_Cast;


      function Unary return a_Value
      is
      begin
         case next_Character
         is
            when '-' | '+' | '~' | '!' =>
               declare
                  Operator : constant Character := Text (Place);
               begin
                  Place := Place + 1;

                  declare
                     the_Operand : constant a_Value := Unary;
                  begin
                     if the_Operand.is_Ordering
                     then
                        return refused ("an ordering is only compared");

                     elsif the_Operand.is_an_Address
                     then
                        return refused ("no operator is worked out of an address");

                     elsif Operator = '!'
                     then
                        return Untyped (as_Truth (is_Zero (the_Operand)),
                                        is_So => is_Cpp and then the_Operand.is_Untyped);     -- As 'applied' has it.

                     elsif is_Real (the_Operand)
                     then
                        if Operator = '~'
                        then
                           return refused ("'~' is of an integer");
                        end if;

                        return Untyped (to_Value ((if Operator = '-' then -the_Operand.Real else the_Operand.Real), the_Operand.its_Type),
                                        the_Operand.is_Untyped);
                     end if;

                     declare
                        the_Type  : constant a_standard_Type  := promoted (the_Operand.its_Type);
                        the_Whole : constant discrete.Integer := wrapped (the_Operand.Whole, the_Type);
                     begin
                        return Untyped (to_Value ((if    Operator = '-' then -the_Whole
                                                   elsif Operator = '~' then not the_Whole
                                                   else                      the_Whole),
                                                  the_Type),
                                        the_Operand.is_Untyped);
                     end;
                  end;
               end;

            when '(' =>
               declare
                  Close       : Natural;
                  the_Meaning : a_type_Meaning;
               begin
                  if is_a_Cast (Close, the_Meaning)
                  then
                     Place := Close + 1;
                     return cast (Unary, the_Meaning);
                  end if;
               end;

               return Bracketed;

            when '0' .. '9' | '.' =>
               return Number;

            when ''' =>
               return a_Character;

            when 'a' .. 'z' | 'A' .. 'Z' | '_' | ':' =>
               if        next_is ("L'")
                 or else next_is ("u'")
                 or else next_is ("U'")
                 or else next_is ("u8'")
               then
                  return a_Character;
               end if;

               return Named;

            when others =>
               fail ("it is not an expression which is worked out");
         end case;
      end Unary;


      type Operators is array (Positive range <>) of unbounded_String;     -- Those of one level of precedence, the longer first.

      function next_Operator (of_Level : in Operators) return String
      --
      --  The operator of the level which is next, or "": one which is no part of a longer operator ('<' of '<<' or
      --  '<=', '&' of '&&').
      --
      is
      begin
         skip_Spaces;

         for Each of of_Level
         loop
            declare
               the_Operator : constant String := to_String (Each);
               After        : constant Natural := Place + the_Operator'Length;
            begin
               if         next_is (the_Operator)
                 and then not (         After <= Text'Last
                               and then (        (the_Operator in "<" | ">" and then Text (After) in '<' | '>' | '=')
                                         or else (the_Operator = "<="       and then Text (After) = '>')
                                         or else (the_Operator in "&" | "|" and then Text (After) = Text (Place))))
               then
                  return the_Operator;
               end if;
            end;
         end loop;

         return "";
      end next_Operator;


      generic
         the_Level : in Operators;
         with function Operand return a_Value;
      function Level return a_Value;
      --
      --  The operators of one level of precedence, which are applied from the left.

      function Level return a_Value
      is
         Result : a_Value := Operand;
      begin
         loop
            declare
               Operator : constant String := next_Operator (the_Level);
            begin
               exit when Operator = "";

               Place  := Place + Operator'Length;
               Result := applied (Operator, Result, Operand);
            end;
         end loop;

         return Result;
      end Level;

      function Product    is new Level ([+"*", +"/", +"%"],             Unary);
      function Sum        is new Level ([+"+", +"-"],                   Product);
      function Shift      is new Level ([+"<<", +">>"],                 Sum);
      function Three_way  is new Level ([1 => +"<=>"],                  Shift);
      function Relation   is new Level ([+"<=", +">=", +"<", +">"],     Three_way);
      function Equality   is new Level ([+"==", +"!="],                 Relation);
      function Bit_and    is new Level ([1 => +"&"],                    Equality);
      function Bit_xor    is new Level ([1 => +"^"],                    Bit_and);
      function Bit_or     is new Level ([1 => +"|"],                    Bit_xor);


      function Logical_and return a_Value
      --
      --  '&&', whose right operand C does not evaluate where the left is zero.
      --
      is
         Result : a_Value := Bit_or;
      begin
         while next_is ("&&")
         loop
            Place := Place + 2;

            declare
               is_Decided : constant Boolean := is_Zero (Result);
               the_Right  : a_Value;
            begin
               if is_Decided then   Quiet := Quiet + 1;   end if;
               the_Right := Bit_or;
               if is_Decided then   Quiet := Quiet - 1;   end if;

               Result := (if is_Decided then as_Truth (False) else applied ("&&", Result, the_Right));
            end;
         end loop;

         return Result;
      end Logical_and;


      function Logical_or return a_Value
      is
         Result : a_Value := Logical_and;
      begin
         while next_is ("||")
         loop
            Place := Place + 2;

            declare
               is_Decided : constant Boolean := not is_Zero (Result);
               the_Right  : a_Value;
            begin
               if is_Decided then   Quiet := Quiet + 1;   end if;
               the_Right := Logical_and;
               if is_Decided then   Quiet := Quiet - 1;   end if;

               Result := (if is_Decided then as_Truth (True) else applied ("||", Result, the_Right));
            end;
         end loop;

         return Result;
      end Logical_or;


      function Conditional return a_Value
      --
      --  'a ? b : c', of which C evaluates one of the two, and whose type is that which the two have in common. Two of
      --  one type keep it in C++ ('x ? true : false' is a 'bool'), where C has an 'int'.
      --
      is
         the_Condition : constant a_Value := Logical_or;
      begin
         if next_Character /= '?'
         then
            return the_Condition;
         end if;

         Place := Place + 1;

         declare
            is_True : constant Boolean := not is_Zero (the_Condition);
            the_Yes : a_Value;
            the_No  : a_Value;
         begin
            if not is_True then   Quiet := Quiet + 1;   end if;
            the_Yes := Conditional;
            if not is_True then   Quiet := Quiet - 1;   end if;

            if next_Character /= ':'
            then
               fail ("a conditional has no ':'");
            end if;

            Place := Place + 1;

            if is_True then   Quiet := Quiet + 1;   end if;
            the_No := Conditional;
            if is_True then   Quiet := Quiet - 1;   end if;

            if the_Yes.is_Ordering or else the_No.is_Ordering
            then
               return refused ("an ordering is only compared");

            elsif the_Yes.is_an_Address or else the_No.is_an_Address
            then
               return refused ("no operator is worked out of an address");
            end if;

            return Untyped (converted ((if is_True then the_Yes else the_No),
                                       (if         is_Cpp
                                          and then the_Yes.its_Type = the_No.its_Type
                                        then the_Yes.its_Type
                                        else common_Type (the_Yes.its_Type, the_No.its_Type))),
                            the_Yes.is_Untyped or else the_No.is_Untyped);
         end;
      end Conditional;


      the_Result : constant a_Value := Conditional;

   begin
      if next_Character /= ASCII.NUL
      then
         fail ("it is not an expression which is worked out");
      end if;

      if the_Result.is_Ordering
      then   -- An ordering which is not compared ('a <=> b', in brackets or not), which is no number in C++.
         fail ("an ordering has no value which is a number");

      elsif      the_Result.is_an_Address
        and then not of_a_Pointer
      then   -- A constant which is one is named where a number is sought.
         fail ("an address is no number");
      end if;

      return the_Result;
   end Value_of;

end c_Expressions;
