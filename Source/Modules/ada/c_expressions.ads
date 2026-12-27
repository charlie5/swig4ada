with
     GMP.discrete,

     ada.Strings.unbounded.Hash,
     ada.Containers.hashed_Maps,
     interfaces.C;


package c_Expressions
--
-- Works out the value of a constant expression of C, with its type: the value of a '#define', of a constant, of
-- an enumeration item, of a default argument, of the length of an array or of the width of a bit-field.
--
-- An expression is made of numbers (decimal, octal, hexadecimal or binary, whole or real, with or without a
-- suffix), of characters within quotes, of the names of values which are already known, of 'sizeof', of casts and
-- of the operators of C. Each operation is worked out in the type in which C works it out, on the machine which
-- generates the binding: its operands are promoted and converted to a common type as C converts them, and the
-- result is of that type, so that an integer wraps at the width of its type ('0xFFFFFFFF + 1' is 0, and '-1 / 2u'
-- is 2147483647). 'Constraint_Error' is raised for an expression which cannot be worked out, and for one whose
-- value C does not define.
--
-- There is one evaluator. (Until 2026-11-27 there were four of the one grammar: one of integers, which had no
-- types; one of real numbers, which read decimal numbers alone; a pass over the text which removed or applied
-- the casts; and one of the module, which rewrote the casts to its own types. Each had its own lookup of a name
-- and its own reader of a number, and a value was wrong where two of them met.)
--
is
   use GMP,
       ada.Strings.unbounded;

   package C renames interfaces.C;


   ---------
   --- Types
   --

   type a_standard_Type is (a_bool,
                            a_char,      a_signed_char,   an_unsigned_char,
                            a_short,     an_unsigned_short,
                            an_int,      an_unsigned_int,
                            a_long,      an_unsigned_long,
                            a_long_long, an_unsigned_long_long,
                            an_int128,   an_unsigned_int128,
                            a_float,     a_double,        a_long_double);
   --
   -- The arithmetic types of C, the integers in the order of their rank and the real types after them. The integers
   -- of 128 bits are those of GCC and Clang ('__int128'), whose rank is above that of a 'long long'.

   subtype an_integer_Type is a_standard_Type range a_bool  .. an_unsigned_int128;
   subtype a_real_Type     is a_standard_Type range a_float .. a_long_double;

   function Bits      (the_Type : in an_integer_Type) return Positive;
   function is_Signed (the_Type : in an_integer_Type) return Boolean;
   --
   -- The width and the sign of an integer type, on the machine which generates the binding. A plain 'char' has the
   -- sign which that machine gives it.

   function Bytes (the_Type : in a_standard_Type) return Positive;
   --
   -- The size of a type, as 'sizeof' gives it.


   type a_type_Kind is (not_a_Type,          -- The name is no type: that of a value, or of a function.
                        an_unknown_Type,     -- A type of which no more is known: a cast to it leaves a value as it is.
                        a_known_Type);       -- One which stands for a standard type.

   type a_type_Meaning is
      record
         Kind     : a_type_Kind     := not_a_Type;
         its_Type : a_standard_Type := an_int;
      end record;
   --
   -- What the name of a type means to the evaluator.

   function standard_Type (type_Name : in String) return a_type_Meaning;
   --
   -- That of a name which C or its library gives a standard type ('float', 'unsigned long', 'size_t', 'uint8_t').

   function string_Number (type_Name : in String) return String;
   --
   -- The type of C which a string of the standard library, or a view of one, names within itself: 'size_t' for its
   -- 'size_type' ('std::string::size_type', 'std::u16string_view::size_type') and 'ptrdiff_t' for its
   -- 'difference_type', as the standard has them. "" for any other name. The strings are those which the standard
   -- names with its own allocator ('string', 'wstring', 'u8string', 'u16string', 'u32string') and the view of each:
   -- of another instance of 'basic_string' the allocator says what the two are, so nothing is said of one.


   ----------
   --- Values
   --

   type a_Value is
      record
         its_Type      : a_standard_Type := an_int;
         Whole         : discrete.Integer;                     -- Where the type is an integer type.
         Real          : C.long_double := 0.0;                 -- Where it is a real type, each of which this holds exactly.
         is_Ordering   : Boolean       := False;               -- The result of '<=>', which may only be compared.
         is_an_Address : Boolean       := False;               -- That of a cast to a pointer, of which no operator is worked out.
         is_Untyped    : Boolean       := False;               -- Something of it is not known, so 'its_Type' may not be that of C.
      end record;

   function is_Integer (the_Value : in a_Value) return Boolean is (the_Value.its_Type in an_integer_Type);
   function is_Real    (the_Value : in a_Value) return Boolean is (the_Value.its_Type in a_real_Type);

   function to_Value (From : in discrete.Integer;    of_Type : in an_integer_Type) return a_Value;
   function to_Value (From : in long_long_Integer;   of_Type : in an_integer_Type) return a_Value;
   function to_Value (From : in C.long_double;       of_Type : in a_real_Type)     return a_Value;
   --
   -- The number as a value of the type, converted to it as C converts it.

   function to_Value (From : in discrete.Integer) return a_Value;
   --
   -- An integer as a value of the first of 'int', 'unsigned', 'long' and 'unsigned long' which holds it, as C types
   -- the literal of an enumeration.

   function converted (the_Value : in a_Value;   To : in a_standard_Type) return a_Value;
   --
   -- The value as one of the type, as C converts it: an integer wraps at the width of the type, a real number
   -- which is made an integer is truncated, and one which is made a 'float' is rounded to it. 'Constraint_Error'
   -- is raised where C does not define the result (a real number which is beyond the type).

   function fits (the_Value : in a_Value;   the_Type : in a_standard_Type) return Boolean;
   --
   -- Whether the type holds the value as it is: whether converting it would leave it the same number.

   function holds (the_Type : in an_integer_Type;   Whole : in discrete.Integer) return Boolean;
   --
   -- Whether the type holds the integer as it is, whatever its size (one which is beyond every type is held by none).

   function Image (the_Value : in a_Value) return String;
   --
   -- An integer in decimal digits, and a real number as 'real_Image' gives it.

   function real_Image (the_Value : in Long_Float) return String;
   --
   -- The value as an Ada literal, of the fewest significant digits (15, 16 or 17) which give it back exactly: a
   -- constant of C's 'double' is so the same number in Ada.

   function real_Image (the_Value : in C.long_double) return String;
   --
   -- Likewise for a 'long double', of 18 to 21 digits.


   package value_Maps is new ada.Containers.hashed_Maps (unbounded_String,
                                                         a_Value,
                                                         ada.Strings.unbounded.Hash,
                                                         "=");
   --
   -- The values which are known, by name: a name is entered with its scope ('geometry::MAX'), and may be entered
   -- without it too.


   --------------
   --- Evaluation
   --

   utf_8_is_Unsigned : Boolean := False;
   --
   -- Whether a character of UTF-8 ('u8'\xE9'') is of a type with no sign, as it is of C++20 ('char8_t') and of C23. Until then
   -- it is a 'char'. The module says so, of the standard which the interface is read as.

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
                      of_a_Pointer   : in Boolean     := False) return a_Value;
   --
   -- The value of the expression, of the type which C gives it, or C++ where the two differ: a character is a 'char'
   -- in C++ and an 'int' in C, and a comparison gives a 'bool' in C++ and an 'int' in C. Their values are the same,
   -- and the size of each is not ('sizeof ('c')' is 1 in C++, and 4 in C).
   --
   -- A real number with no suffix is a 'double', and one with a suffix is what that says.
   --
   -- A name is sought by the key which 'Key_of_Name' gives it, where the user of the evaluator says which declaration the
   -- name stands for ('geometry::Shape::MAX', for the 'Square::MAX' which 'Square' has from its base class): that one's
   -- value is the name's, and where it is not among the known values the name is not known. Where there is no such user,
   -- or it knows no declaration of the name (""), the name is sought within the scope ('geometry::Shape::', with its last
   -- colons), then within each scope which holds that one, and then as it is written.
   --
   -- A cast is an operator, in each of its forms: '(T) x', 'T (x)' and 'static_cast<T> (x)'. What a type is, is
   -- told by 'Type_of' (which may know the typedefs of a module), or by 'standard_Type' where it is null or says
   -- that the name is no type. A cast to a type of which no more is known leaves the value as it is. A name in
   -- brackets which is neither a known value nor a type is taken for such a type where an operand follows it which
   -- begins with no sign ('(mytype) 10'): ahead of a sign it is a value which is not known ('(X) - 1'). A name
   -- which is followed by brackets and is no type is the call of a function, which is not worked out: so is one in
   -- brackets of its own ('(twice) (3)') where 'is_a_Function' says that it is a function, or where 'Value_of_Name' is
   -- given, as 'Type_of' then says of each name which is no type that it is none.
   --
   -- 'Value_of_Name' is asked for a name ahead of the known values, where the user of the evaluator seeks names itself
   -- ('ada_Language.c_expression_Resolver.Value_of_an_Argument'). It may raise, where the name has no value. 'Type_of' is
   -- then asked by the name as it is written, with the mark of the outermost scope where it has one ('::std::uint8_t').
   --
   -- 'sizeof' a type which is no standard type of numbers ('sizeof (colour)', of an enumeration; 'sizeof (ref_t)', of
   -- a typedef of a pointer) is asked of 'Size_of_Type', which gives its size in bytes, or 0 where it does not know
   -- it. The type may be written with 'const' or 'volatile' ahead of it, and with lengths after it ('sizeof (octet
   -- [16])'). A size which an interface file states ('sizeof_point') is taken ahead of it.
   --
   -- 'sizeof' a name which is no type, or an element of what it names ('sizeof (table)', 'sizeof (table [0])'), is asked of
   -- 'Size_of_Object', which gives the size of that object in bytes, or 0 where it does not know it. It is given the text.
   --
   -- With 'of_a_Pointer' the expression is the value of a pointer: 'nullptr' and 'NULL' are 0, and a cast to a pointer
   -- ('(int *) 0', 'static_cast<T *> (nullptr)'), or to a type of which no more is known ('(handle_t) -1'), gives an
   -- address, as the number which it is. No operator is worked out of an address, as C counts in what it points to. Where
   -- the expression is not that of a pointer, such a cast is refused, and so is a known value which is an address.

   function sizeof_Value (expression_Type : in unbounded_String;
                          known_Values    : in value_Maps.Map;
                          Scope           : in String := "") return Natural;
   --
   -- The size, in bytes, of a standard C type, or of an array of one, on the machine which generates the binding.

end c_Expressions;
