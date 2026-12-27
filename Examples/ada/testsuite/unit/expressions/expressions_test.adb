with
     c_Expressions,
     GMP.discrete,

     ada.Strings.unbounded,
     interfaces.C,

     Checks;


procedure expressions_Test
--
--  Works out a table of C expressions, and checks the type and the value of each against those which a C++ compiler
--  gives it.
--
is
   use c_Expressions,
       GMP,
       ada.Strings.unbounded,
       Checks;

   use type interfaces.C.long_double;

   function "+" (Text : in String) return unbounded_String
     renames to_unbounded_String;


   type Row is
      record
         Expression : unbounded_String;
         its_Type   : a_standard_Type;      -- As G++ gives it ('decltype'), on x86-64.
         Value      : unbounded_String;     -- As G++ prints it: an integer in digits, and a real number with the digits which give it back.
      end record;

   the_Table : constant array (Positive range <>) of Row
     := [
      (+"42",                                            an_int,                +"42"),
      (+"0x1F",                                          an_int,                +"31"),
      (+"0X1f",                                          an_int,                +"31"),
      (+"017",                                           an_int,                +"15"),
      (+"0b1011",                                        an_int,                +"11"),
      (+"10U",                                           an_unsigned_int,       +"10"),
      (+"5L",                                            a_long,                +"5"),
      (+"0x10UL",                                        an_unsigned_long,      +"16"),
      (+"100LL",                                         a_long_long,           +"100"),
      (+"100ull",                                        an_unsigned_long_long, +"100"),
      (+"7uLL",                                          an_unsigned_long_long, +"7"),
      (+"'A'",                                           a_char,                +"65"),
      (+"'\n'",                                          a_char,                +"10"),
      (+"'\0'",                                          a_char,                +"0"),
      (+"'\x41'",                                        a_char,                +"65"),
      (+"'\101'",                                        a_char,                +"65"),
      (+"'\xff'",                                        a_char,                +"-1"),
      (+"'\377' + 1",                                    an_int,                +"0"),
      (+"L'a'",                                          an_int,                +"97"),
      (+"L'\u00e9'",                                     an_int,                +"233"),                 -- A universal character name.
      (+"u'\u20AC'",                                     an_unsigned_short,     +"8364"),                -- A 'char16_t',
      (+"U'\U0001F600'",                                 an_unsigned_int,       +"128512"),              -- and a 'char32_t'.
      (+"L'\u00e9' + 1",                                 an_int,                +"234"),
      (+"('d' << 24) | ('f' << 16) | ('l' << 8) | 't'",  an_int,                +"1684434036"),
      (+"~0 & 0xFF",                                     an_int,                +"255"),
      (+"!5",                                            a_bool,                +"0"),
      (+"!!5",                                           a_bool,                +"1"),
      (+"-(-(3))",                                       an_int,                +"3"),
      (+"(1 + 2) * (3 + 4)",                             an_int,                +"21"),
      (+"((((7))))",                                     an_int,                +"7"),
      (+"1 << 10",                                       an_int,                +"1024"),
      (+"1024 >> 3",                                     an_int,                +"128"),
      (+"7 / 2",                                         an_int,                +"3"),
      (+"-7 / 2",                                        an_int,                +"-3"),
      (+"7 % 3",                                         an_int,                +"1"),
      (+"-7 % 3",                                        an_int,                +"-1"),
      (+"-9 >> 1",                                       an_int,                +"-5"),
      (+"1 - 2 + 3",                                     an_int,                +"2"),
      (+"10 - 4 - 3",                                    an_int,                +"3"),
      (+"100 / 10 / 5",                                  an_int,                +"2"),
      (+"100 / 10 * 5",                                  an_int,                +"50"),
      (+"2 + 3 * 4",                                     an_int,                +"14"),
      (+"1 + 2 << 3",                                    an_int,                +"24"),
      (+"1 << 2 + 3",                                    an_int,                +"32"),
      (+"6 & 3 | 8",                                     an_int,                +"10"),
      (+"5 ^ 3 & 1",                                     an_int,                +"4"),
      (+"1 | 4 ^ 5",                                     an_int,                +"1"),
      (+"2 < 3 + 1",                                     a_bool,                +"1"),
      (+"1 + 1 == 2",                                    a_bool,                +"1"),
      (+"3 == 3 & 1",                                    an_int,                +"1"),
      (+"1 < 2 == 1",                                    a_bool,                +"1"),
      (+"1 || 0 && 0",                                   a_bool,                +"1"),
      (+"0 && 0 || 1",                                   a_bool,                +"1"),
      (+"5 != 2 + 3",                                    a_bool,                +"0"),
      (+"6 >= 2 * 3",                                    a_bool,                +"1"),
      (+"3 <= 2",                                        a_bool,                +"0"),
      (+"4 > 3",                                         a_bool,                +"1"),
      (+"sizeof(int)",                                   an_unsigned_long,      +"4"),
      (+"sizeof(char)",                                  an_unsigned_long,      +"1"),
      (+"sizeof(short) + sizeof(long)",                  an_unsigned_long,      +"10"),
      (+"sizeof(double) * 2",                            an_unsigned_long,      +"16"),
      (+"sizeof (int) * 2",                              an_unsigned_long,      +"8"),
      (+"sizeof (long double)",                          an_unsigned_long,      +"16"),
      (+"sizeof 1.0f",                                   an_unsigned_long,      +"4"),
      (+"1.5f32",                                        a_float,               +"1.5"),
      (+"0.1f32",                                        a_float,               +"0.10000000149011612"),
      (+"2.5F64",                                        a_double,              +"2.5"),
      (+"0.1f32x",                                       a_double,              +"0.10000000000000001"),
      (+"2.5f64x",                                       a_long_double,         +"2.5"),
      (+"1.5f32 + 1",                                    a_float,               +"2.5"),
      (+"1.5f32 + 1.0",                                  a_double,              +"2.5"),
      (+"sizeof (1.0f64x)",                              an_unsigned_long,      +"16"),
      (+"sizeof (1 + 2L)",                               an_unsigned_long,      +"8"),
      (+"sizeof 'a'",                                    an_unsigned_long,      +"1"),
      (+"(unsigned char) 'A'",                           an_unsigned_char,      +"65"),
      (+"int (7) * 2",                                   an_int,                +"14"),
      (+"(unsigned) -1",                                 an_unsigned_int,       +"4294967295"),
      (+"(unsigned) -1 >> 4",                            an_unsigned_int,       +"268435455"),
      (+"(unsigned char) 300",                           an_unsigned_char,      +"44"),
      (+"(signed char) 200",                             a_signed_char,         +"-56"),
      (+"(unsigned short) (65536 + 3)",                  an_unsigned_short,     +"3"),
      (+"(unsigned char) ~0",                            an_unsigned_char,      +"255"),
      (+"(unsigned) !0",                                 an_unsigned_int,       +"1"),
      (+"(bool) 7",                                      a_bool,                +"1"),
      (+"static_cast<unsigned> (-1)",                    an_unsigned_int,       +"4294967295"),
      (+"short (70000) + 1",                             an_int,                +"4465"),
      (+"static_cast<signed char> (100 + 100)",          a_signed_char,         +"-56"),
      (+"-1 / 2u",                                       an_unsigned_int,       +"2147483647"),
      (+"0xFFFFFFFF + 1",                                an_unsigned_int,       +"0"),
      (+"0xFFFFFFFF",                                    an_unsigned_int,       +"4294967295"),
      (+"0x7FFFFFFF",                                    an_int,                +"2147483647"),
      (+"0x80000000",                                    an_unsigned_int,       +"2147483648"),
      (+"0xFFFFFFFFFFFFFFFF",                            an_unsigned_long,      +"18446744073709551615"),
      (+"1 << 31",                                       an_int,                +"-2147483648"),
      (+"~0u",                                           an_unsigned_int,       +"4294967295"),
      (+"-1u",                                           an_unsigned_int,       +"4294967295"),
      (+"(1u - 2) / 2",                                  an_unsigned_int,       +"2147483647"),
      (+"-1 == 0xFFFFFFFF",                              a_bool,                +"1"),
      (+"-1 < 0u",                                       a_bool,                +"0"),
      (+"-1L < 0u",                                      a_bool,                +"1"),
      (+"1u - 2",                                        an_unsigned_int,       +"4294967295"),
      (+"2147483648",                                    a_long,                +"2147483648"),
      (+"4294967296",                                    a_long,                +"4294967296"),
      (+"(long) 1 << 40",                                a_long,                +"1099511627776"),
      (+"1UL << 63",                                     an_unsigned_long,      +"9223372036854775808"),
      (+"-1 >> 1",                                       an_int,                +"-1"),
      (+"-1U >> 1",                                      an_unsigned_int,       +"2147483647"),
      (+"(char) 200",                                    a_char,                +"-56"),
      (+"(char) 200 + 0",                                an_int,                +"-56"),
      (+"(short) 30000 + (short) 30000",                 an_int,                +"60000"),
      (+"2 * (unsigned) - 1",                            an_unsigned_int,       +"4294967294"),
      (+"(unsigned char) 200 + (unsigned char) 100",     an_int,                +"300"),
      (+"(unsigned short) 65535 * (unsigned short) 2",   an_int,                +"131070"),
      (+"1 ? 2 : 3",                                     an_int,                +"2"),
      (+"0 ? 2 : 3",                                     an_int,                +"3"),
      (+"1 ? 2 : 3.0",                                   a_double,              +"2"),
      (+"0 ? 1u : -1",                                   an_unsigned_int,       +"4294967295"),
      (+"1 ? -1 : 1u",                                   an_unsigned_int,       +"4294967295"),
      (+"1 > 0 ? 10 : 20",                               an_int,                +"10"),
      (+"0 ? 1 : 0 ? 2 : 3",                             an_int,                +"3"),
      (+"1 ? true : false",                              a_bool,                +"1"),                   -- Two of one type keep it,
      (+"0 ? 'a' : 'b'",                                 a_char,                +"98"),
      (+"1 ? (short) 5 : (short) 6",                     a_short,               +"5"),
      (+"1 ? 'a' : true",                                an_int,                +"97"),                  -- and two which differ do not.
      (+"(1 ? -1 : 1u / 0) > 0",                         a_bool,                +"1"),                   -- What is passed over has its type,
      (+"(1 ? -1 : 1ul << 99) > 0",                      a_bool,                +"1"),                   -- if no value.
      (+"(1, 2)",                                        an_int,                +"2"),                   -- A comma has its right operand.
      (+"(true, 'a', 5u) + 1",                           an_unsigned_int,       +"6"),
      (+"((1, 2) ? (3, 4) : 5)",                         an_int,                +"4"),
      (+"((void) 0, true)",                              a_bool,                +"1"),
      (+"(unsigned) (1, 2)",                             an_unsigned_int,       +"2"),
      (+"true + true",                                   an_int,                +"2"),
      (+"true && false",                                 a_bool,                +"0"),
      (+"(int) 2.9",                                     an_int,                +"2"),
      (+"(int) -2.9",                                    an_int,                +"-2"),
      (+"(unsigned) 3.99",                               an_unsigned_int,       +"3"),
      (+"(int) ((double) 7 / 2 * 2)",                    an_int,                +"7"),
      (+"(double) 1 / 3",                                a_double,              +"0.33333333333333331"),
      (+"010 * 1.5",                                     a_double,              +"12"),
      (+"(unsigned char) 300 * 1.0",                     a_double,              +"44"),
      (+"(unsigned) -1 * 1.0",                           a_double,              +"4294967295"),
      (+"0.5",                                           a_double,              +"0.5"),
      (+".5",                                            a_double,              +"0.5"),
      (+"5.",                                            a_double,              +"5"),
      (+"1.e2",                                          a_double,              +"100"),
      (+"1e3",                                           a_double,              +"1000"),
      (+"1E-3",                                          a_double,              +"0.001"),
      (+"0x1.8p3",                                       a_double,              +"12"),
      (+"0x10p-2",                                       a_double,              +"4"),
      (+"2.5f",                                          a_float,               +"2.5"),
      (+"1.0f / 7 * 3.0f",                               a_float,               +"0.42857146263122559"),
      (+"1.0f / 7 * 3.0",                                a_double,              +"0.42857144773006439"),
      (+"1.0 / 3",                                       a_double,              +"0.33333333333333331"),
      (+"7 / 2 + 0.25",                                  a_double,              +"3.25"),
      (+"-(2.5 * 2)",                                    a_double,              +"-5"),
      (+"1 - 2 + 3.0",                                   a_double,              +"2"),
      (+"2.0 + 3 * 4",                                   a_double,              +"14"),
      (+"(float) 2.5f",                                  a_float,               +"2.5"),
      (+"static_cast<double> (1e-6)",                    a_double,              +"9.9999999999999995e-07"),
      (+"(float) 1.0 / 7 * 3.0f",                        a_float,               +"0.42857146263122559"),
      (+"float (1.0) / 7 * 3.0f",                        a_float,               +"0.42857146263122559"),
      (+"static_cast<float> (1.0) / 7 * 3.0f",           a_float,               +"0.42857146263122559"),
      (+"(float) (1.0 / 7) * 3.0f",                      a_float,               +"0.42857146263122559"),
      (+"(double) 1.0f / 7 * 3.0f",                      a_double,              +"0.42857142857142855"),
      (+"(int) 2.5 * 2",                                 an_int,                +"4"),
      (+"(unsigned long) 7.9 / 2",                       an_unsigned_long,      +"3"),
      (+"0.1f",                                          a_float,               +"0.10000000149011612"),
      (+"0.1",                                           a_double,              +"0.10000000000000001"),
      (+"0.1f + 0.2f",                                   a_float,               +"0.30000001192092896"),
      (+"0.1 + 0.2",                                     a_double,              +"0.30000000000000004"),
      (+"1.0L / 3",                                      a_long_double,         +"0.333333333333333333342"),
      (+"0.1L",                                          a_long_double,         +"0.100000000000000000001"),
      (+"3 * 0.1L",                                      a_long_double,         +"0.300000000000000000011"),
      (+"1.5 > 1",                                       a_bool,                +"1"),
      (+"2.0 == 2",                                      a_bool,                +"1"),
      (+"1 + 2.5f",                                      a_float,               +"3.5"),
      (+"1 + 2.5",                                       a_double,              +"3.5"),
      (+"10 / 4 * 2.0",                                  a_double,              +"4"),
      (+"10 / 4.0 * 2",                                  a_double,              +"5"),
      (+"16777217 * 1.0f",                               a_float,               +"16777216"),
      (+"16777217.0f",                                   a_float,               +"16777216"),
      (+"123456789 * 1.0f",                              a_float,               +"123456792"),
      (+"(float) 123456789",                             a_float,               +"123456792"),
      (+"9007199254740993 * 1.0",                        a_double,              +"9007199254740992"),
      (+"(float) 0.1 == 0.1",                            a_bool,                +"0"),
      (+"(float) 0.5 == 0.5",                            a_bool,                +"1"),
      (+"1.0f + 1e-10",                                  a_double,              +"1.0000000001"),
      (+"1.0f + 1e-10f",                                 a_float,               +"1"),
      (+"3.0 * (1 / 3)",                                 a_double,              +"0"),
      (+"3.0 * (1.0 / 3)",                               a_double,              +"1"),
      (+"-0.0 + 0",                                      a_double,              +"0"),
      (+"!0.5",                                          a_bool,                +"0"),
      (+"!0.0",                                          a_bool,                +"1"),
      (+"~5",                                            an_int,                +"-6"),
      (+"-5u",                                           an_unsigned_int,       +"4294967291"),
      (+"+'a'",                                          an_int,                +"97"),
      (+"-'a'",                                          an_int,                +"-97"),
      (+"~'a'",                                          an_int,                +"-98"),
      (+"'a' + 'b'",                                     an_int,                +"195"),
      (+"'a' * 2.0",                                     a_double,              +"194"),
      (+"1000000 * 1000000",                             an_int,                +"-727379968"),
      (+"1000000LL * 1000000",                           a_long_long,           +"1000000000000"),
      (+"65536 * 65536",                                 an_int,                +"0"),
      (+"65536u * 65536u",                               an_unsigned_int,       +"0"),
      (+"0x7fffffff + 0x7fffffff",                       an_int,                +"-2"),
      (+"0x7fffffffu + 0x7fffffffu",                     an_unsigned_int,       +"4294967294"),
      (+"1'000'000",                                     an_int,                +"1000000"),
      (+"0b1111'0000",                                   an_int,                +"240"),
      (+"0x1p10",                                        a_double,              +"1024"),
      (+"1.5e+3",                                        a_double,              +"1500"),

      --  The sized integers of Microsoft's compilers, each the type of C of its size (as G++ has them where a header
      --  defines each as that type).
      --
      (+"(__int64) 1 << 40",                             a_long_long,           +"1099511627776"),
      (+"(unsigned __int64) 1 << 63",                    an_unsigned_long_long, +"9223372036854775808"),
      (+"(signed __int64) -1 / 2",                       a_long_long,           +"0"),
      (+"(unsigned __int8) 300",                         an_unsigned_char,      +"44"),
      (+"(signed __int8) 200",                           a_signed_char,         +"-56"),
      (+"(__int16) 70000",                               a_short,               +"4464"),
      (+"(unsigned __int16) -1",                         an_unsigned_short,     +"65535"),
      (+"(unsigned __int32) -1",                         an_unsigned_int,       +"4294967295"),
      (+"static_cast<__int32> (5000000000)",             an_int,                +"705032704"),
      (+"sizeof (__int64) + sizeof (unsigned __int16)",  an_unsigned_long,      +"10"),
      (+"sizeof (__int8) + sizeof (__int32)",            an_unsigned_long,      +"5"),

      --  The integers of 128 bits of GCC and Clang, whose rank is above that of a 'long long', and the typedefs which
      --  the compiler has of them.
      --
      (+"(__int128) 1 << 100",                           an_int128,             +"1267650600228229401496703205376"),
      (+"-((__int128) 1 << 120)",                        an_int128,             +"-1329227995784915872903807060280344576"),
      (+"~(unsigned __int128) 0",                        an_unsigned_int128,    +"340282366920938463463374607431768211455"),
      (+"(__int128) 5 + 3ULL",                           an_int128,             +"8"),
      (+"(unsigned __int128) 1 + (__int128) -2",         an_unsigned_int128,    +"340282366920938463463374607431768211455"),
      (+"(__int128) -1 < 0ULL",                          a_bool,                +"1"),
      (+"(__int128) 1 << 64 >> 1",                       an_int128,             +"9223372036854775808"),
      (+"sizeof (__int128)",                             an_unsigned_long,      +"16"),
      (+"(long long) ((__int128) 1 << 70)",              a_long_long,           +"0"),
      (+"(unsigned __int128) -1 / 3",                    an_unsigned_int128,    +"113427455640312821154458202477256070485"),
      (+"(__int128_t) -7 / 2",                           an_int128,             +"-3"),
      (+"(__uint128_t) 1 << 127",                        an_unsigned_int128,    +"170141183460469231731687303715884105728")
        ];

   No_Values : value_Maps.Map;


   function Value_of (Expression : in String;   Values : in value_Maps.Map := No_Values;
                                                Scope  : in String         := "") return Long_Long_Integer
   is
   begin
      return discrete.Value (c_Expressions.Value_of (Expression, Values, Scope).Whole);
   end Value_of;


   function is_Refused (Expression : in String;   Values : in value_Maps.Map := No_Values) return Boolean
   --
   --  True where the expression cannot be worked out, which is said by an exception.
   --
   is
      Unused : a_Value;
   begin
      Unused := c_Expressions.Value_of (Expression, Values);
      return False;

   exception
      when Constraint_Error =>
         return True;
   end is_Refused;


   function is_as_Expected (the_Value : in a_Value;   Expected : in Row) return Boolean
   --
   --  Whether the value is of the type, and is the number: an integer exactly, a 'float' or a 'double' to the last
   --  bit, and a 'long double' as nearly as its image is read back.
   --
   is
   begin
      if the_Value.its_Type /= Expected.its_Type
      then
         return False;

      elsif Expected.its_Type in an_integer_Type
      then
         return Image (the_Value) = to_String (Expected.Value);

      elsif Expected.its_Type = a_long_double
      then
         declare
            the_Expected : constant interfaces.C.long_double := interfaces.C.long_double'Value (to_String (Expected.Value));
         begin
            return abs (the_Value.Real - the_Expected) <= abs the_Expected * 1.0e-18;
         end;
      else
         return Long_Float (the_Value.Real) = Long_Float'Value (to_String (Expected.Value));
      end if;
   end is_as_Expected;

begin
   numbers_and_operators :
   begin
      for Each of the_Table
      loop
         declare
            the_Expression : constant String := to_String (Each.Expression);
         begin
            check (is_as_Expected (c_Expressions.Value_of (the_Expression, No_Values), Each),
                   the_Expression & " is " & to_String (Each.Value) & ", of " & Each.its_Type'Image);
         exception
            when others =>
               check (False, the_Expression & " is " & to_String (Each.Value) & " (it was refused)");
         end;
      end loop;
   end numbers_and_operators;

   forms_which_a_header_may_have :     -- And which C++ does not take, or takes otherwise.
   begin
      check (Value_of ("unsigned long (1) << 4")                       = 16,   "a cast in the form of a call may be to a type of several words");
      check (Value_of ("(mytype) 10")                                  = 10,   "a cast to a type which is not known leaves the value");
      check (Value_of ("(ns::mytype) (3 + 4)")                         =  7,   "as does one to a type which is named with its scope");
      check (Value_of ("static_cast< mytype >(10)")                    = 10,   "and one which is named");
      check (Value_of ("static_cast< std::pair< int, int > >(2) + 1")  =  3,   "whose type may have brackets of its own");
      check (Value_of ("(4 <=> 2) > 0")                                =  1,   "a three way comparison which is compared is worked out");
      check (Value_of ("4 <=> 2 > 0")                                  =  1,   "before a comparison");
      check (Value_of ("3 <=> 3 == 0")                                 =  1,   "and an equality");
      check (Value_of ("1 << 2 <=> 4 == 0")                            =  1,   "after a shift");
      check (Value_of ("2 + 3 <=> 4 > 0")                              =  1,   "and after a sum");
      check (Value_of ("-1 <=> 1 < 0")                                 =  1,   "of a negative number");
      check (Value_of ("!(0 <=> 1 >= 0)")                              =  1,   "and within brackets");
      check (Value_of ("0 && (1 / 0)")                                 =  0,   "the right of '&&' is not worked out where the left is zero");
      check (Value_of ("1 || (1 / 0)")                                 =  1,   "nor that of '||' where the left is not");
      check (Value_of ("1 ? 2 : (1 / 0)")                              =  2,   "nor the part of a conditional which is not taken");
      check (Value_of ("0 ? UNKNOWN : 7")                              =  7,   "which may name what is not known");
      check (Value_of ("sizeof (1 / 0)")                               =  4,   "nor the operand of 'sizeof'");
   end forms_which_a_header_may_have;

   types_named_from_the_outermost_Scope :     -- '::std::uint8_t', as the headers of some libraries write every name.
   begin
      check (Value_of ("(int) (::std::uint8_t) 300")                   = 44,   "a cast to a type which is named from the outermost scope wraps the value");
      check (Value_of ("static_cast< ::std::uint8_t> (300)")           = 44,   "as does one which is named");
      check (Value_of ("sizeof (::std::int16_t)")                      =  2,   "the size of such a type is known");
      check (Value_of ("(::uint16_t) 70000")                           = 4464, "and so it is with a type of C which is named so");
   end types_named_from_the_outermost_Scope;

   names :
   declare
      the_Values : value_Maps.Map;
   begin
      the_Values.insert (+"COUNT",                 to_Value (12, an_int));
      the_Values.insert (+"A",                     to_Value ( 5, an_int));
      the_Values.insert (+"geometry::MAX",         to_Value (64, an_int));
      the_Values.insert (+"geometry::Shape::MAX",  to_Value (32, an_int));
      the_Values.insert (+"MAX",                   to_Value ( 8, an_int));
      the_Values.insert (+"BIG",                   to_Value (discrete.to_Integer (4_000_000_000), an_unsigned_int));
      the_Values.insert (+"a::k",                  to_Value (1.5, a_double));
      the_Values.insert (+"b::k",                  to_Value (2.5, a_double));

      check (Value_of ("COUNT * 2 + 1", the_Values) = 25,                        "the name of a known value stands for it");
      check (Value_of ("A + A", the_Values) = 10,                                "a name of one letter is a name");
      check (Value_of ("(COUNT > 10) + (COUNT % 5)", the_Values) = 3,            "a name may be within brackets");
      check (Value_of ("MAX", the_Values, Scope => "geometry::") = 64,           "a name is sought within its scope first");
      check (Value_of ("MAX", the_Values, Scope => "geometry::Shape::") = 32,    "the innermost first");
      check (Value_of ("COUNT", the_Values, Scope => "geometry::Shape::") = 12,  "then in each scope which holds it, and as it is written");
      check (Value_of ("MAX", the_Values, Scope => "geometry::Other::") = 64,    "one which its own scope has not is found in the scope which holds that");
      check (Value_of ("MAX", the_Values) = 8,                                   "a name with no scope is its own");
      check (Value_of ("::MAX", the_Values, Scope => "geometry::") = 64,         "one from the outermost scope is sought as any other");
      check (Value_of ("geometry::MAX * 2", the_Values) = 128,                   "a name which is given with its scope is sought as it is written");
      check (is_Refused ("Shape::COUNT + 1", the_Values),                        "and not by its last part, which another scope may have");
      check (is_Refused ("Square::MAX", the_Values),                             "though the last part has a value of its own");
      check (Value_of ("(COUNT) - 1", the_Values) = 11,                          "a known value in brackets ahead of a sign is no cast");
      check (Value_of ("(geometry::MAX) - 1", the_Values) = 63,                  "nor one which is given with its scope");
      check (Value_of ("BIG + BIG", the_Values) = 3_705_032_704,                 "a known value has its type, in which it wraps");
      check (c_Expressions.Value_of ("BIG / 2.0", the_Values).Real = 2.0e9,      "and is converted to a real number");
      check (c_Expressions.Value_of ("k * 2", the_Values, "a::").Real = 3.0,     "a real value of one name in two scopes is that of the scope which asks");
      check (c_Expressions.Value_of ("k * 2", the_Values, "b::").Real = 5.0,     "in each of them");
      check (c_Expressions.Value_of ("(k) - 1.0", the_Values, "a::").Real = 0.5, "a known real value in brackets ahead of a sign is no cast");
   end names;

   declarations_which_the_User_seeks :
   declare
      the_Values : value_Maps.Map;

      function Key_of_Name (the_Name : in String) return String
      --
      --  As of 'struct Square : geometry::Shape { ... };', where 'Square' has 'HIDDEN', of which no value is known.
      --
      is (if    the_Name in "Square::MAX" | "MAX" then "geometry::Shape::MAX"
          elsif the_Name = "HIDDEN"               then "Square::HIDDEN"
          else                                         "");

      function Sought (Expression : in String) return Long_Long_Integer
      is (discrete.Value (Value_of (Expression, the_Values, Scope => "Square::", Key_of_Name => Key_of_Name'Access).Whole));

      function has_no_Value (Expression : in String) return Boolean
      is
         Unused : Long_Long_Integer;
      begin
         Unused := Sought (Expression);
         return False;
      exception
         when Constraint_Error =>
            return True;
      end has_no_Value;

   begin
      the_Values.insert (+"geometry::Shape::MAX",  to_Value (32, an_int));
      the_Values.insert (+"MAX",                   to_Value ( 8, an_int));
      the_Values.insert (+"HIDDEN",                to_Value ( 9, an_int));
      the_Values.insert (+"Square::SIDES",         to_Value ( 4, an_int));

      check (Sought ("Square::MAX + 1") = 33,                         "a name has the value of the declaration which it stands for");
      check (Sought ("MAX") = 32,                                     "ahead of one which is known as the name is written");
      check (Sought ("(MAX) - 1") = 31,                               "and is a value in brackets too");
      check (Sought ("SIDES") = 4,                                    "one of which no declaration is known is sought within the scope");
      check (Sought ("sizeof (char [Square::MAX])") = 32,             "the length of an array is sought likewise");
      check (has_no_Value ("HIDDEN"),                                 "a declaration whose value is not known hides another of its name");
      check (Sought ("0 && HIDDEN") = 0,                              "which is no fault where it is not evaluated");
   end declarations_which_the_User_seeks;

   types_of_a_module :
   declare
      function Type_of (type_Name : in String) return a_type_Meaning
      is (if    type_Name = "real"   then (a_known_Type,    a_float)              -- A typedef of 'float', as a module knows it.
          elsif type_Name = "byte_t" then (a_known_Type,    an_unsigned_char)
          elsif type_Name = "Mode"   then (an_unknown_Type, an_int)               -- An enumeration.
          else                            (not_a_Type,      an_int));

      function Value_of (Expression : in String) return a_Value
      is (c_Expressions.Value_of (Expression, No_Values, "", Type_of'Access));

      One   : Float := 1.0;     -- Variables, so that each value is worked out at run time, as C works it out.
      Three : Float := 3.0;
      Seven : Float := 7.0;

      a_Tenth      : Long_Float               := 0.1;     -- The 'double' nearest a tenth,
      a_long_Tenth : interfaces.C.long_double := 0.1;     -- and the 'long double', which is another number.
   begin
      --  A real number is of the type which its suffix says, which the core leaves on it. (Until 2026-11-28 the
      --  suffix of a 'long double' was taken off, and the evaluator was told to read each real number of such a
      --  value as one.)
      --
      check (    Value_of ("0.1") .its_Type = a_double
             and Value_of ("0.1L").its_Type = a_long_double
             and Value_of ("0.1f").its_Type = a_float,                              "a real number is of the type which its suffix says");
      check (Value_of ("0.1 + 1.0L").its_Type = a_long_double,                      "a 'double' and a 'long double' are added in 'long double'");
      check (Value_of ("0.1 + 1.0L").Real = interfaces.C.long_double (a_Tenth) + 1.0,
             "and the 'double' is the number which a 'double' holds");
      check (Value_of ("0.1L + 0.1").Real = a_long_Tenth + interfaces.C.long_double (a_Tenth),
             "whichever comes first");
      check (Value_of ("0.1L + 0.1L").Real = a_long_Tenth + a_long_Tenth,           "where two of 'long double' are themselves");
      check (Value_of ("0.1 + 1.0L").Real /= Value_of ("0.1L + 1.0L").Real,         "which is another sum");

      check (Value_of ("(real) 1.0 / 7 * 3.0f").Real = interfaces.C.long_double (One / Seven * Three),
             "a cast to a typedef of float which the module knows makes a float");
      check (Value_of ("real (1.0) / 7 * 3.0f").its_Type = a_float,                 "in the form of a call too");
      check (discrete.Value (Value_of ("(byte_t) 301").Whole) = 45,                 "a cast to a typedef of an integer type wraps at its width");
      check (discrete.Value (Value_of ("byte_t (300) + 1").Whole) = 45,             "in the form of a call too");
      check (discrete.Value (Value_of ("static_cast<byte_t> (-1)").Whole) = 255,    "and where it is named");
      check (discrete.Value (Value_of ("Mode (3)").Whole) = 3,                      "a cast to a type of which no more is known leaves the value");
      check (discrete.Value (Value_of ("(Mode) -1").Whole) = -1,                    "ahead of a sign too, as it is known to be a type");
      check (discrete.Value (Value_of ("sizeof (real)").Whole) = 4,                 "a type which the module knows has its size");
      check (Long_Float (Value_of ("(ai_real) 1e-6").Real) = 1.0e-6,                "a name in brackets ahead of a number is a cast to a type which is not known");
   end types_of_a_module;

   wide_characters :     -- However the source holds them, and as the core hands them on.
   declare
      E_acute : constant String := Character'Val (16#C3#) & Character'Val (16#A9#);                                                      -- U+00E9, as UTF-8 has it.
      Euro    : constant String := Character'Val (16#E2#) & Character'Val (16#82#) & Character'Val (16#AC#);                             -- U+20AC.
      Face    : constant String := Character'Val (16#F0#) & Character'Val (16#9F#) & Character'Val (16#98#) & Character'Val (16#80#);    -- U+1F600.
   begin
      --  (Until 2026-12-11 a wide character of several bytes was refused, and so was a universal character name which
      --  the core had handed on: a '#define' which cast one was no constant.)
      --
      check (Value_of ("L'" & E_acute & "'")       = 233,                         "a wide character which UTF-8 holds in two bytes is one character");
      check (Value_of ("u'" & Euro & "'")          = 8364,                        "as is one which it holds in three");
      check (Value_of ("U'" & Face & "'")          = 128512,                      "and one which it holds in four");
      check (Value_of ("L'\303\251'")              = 233,                         "whose bytes may be escapes, as the core writes them");
      check (Value_of ("u'\\u20AC'")               = 8364,                        "a universal character name whose backslash the core has escaped is the name");
      check (Value_of ("U'\\U0001F600'")           = 128512,                      "of eight digits too");
      check (Value_of ("(char16_t) u'\\u20AC' + 1") = 8365,                       "within an expression");
      check (Value_of ("L'\\'")                    = 92,                          "an escaped backslash alone is a backslash still");
      check (Value_of ("L' '")                     = 32,                          "and a space is a space");
      check (is_Refused ("L'ab'"),                                                "a wide character of two characters is refused");
      check (is_Refused ("L'\\u20'"),                                             "as is an escaped backslash with more after it which is no name");
      check (is_Refused ("L'" & Character'Val (16#C3#) & "a'"),                   "and bytes which are no one character of UTF-8");
   end wide_characters;

   refusals :
   begin
      check (is_Refused ("UNKNOWN + 1"),                                          "a name which is not known is refused");
      check (is_Refused ("sizeof (UNKNOWN + 1)"),                                 "the size of an operand which holds one is refused, and is not that of an 'int'");
      check (is_Refused ("sizeof (-UNKNOWN)"),                                    "as is that of one with a sign");
      check (is_Refused ("sizeof (1 ? 2 : UNKNOWN)"),                             "of a choice of which one is not known");
      check (is_Refused ("sizeof ((point) 1)"),                                   "and of a cast to a type which is not known");
      check (not is_Refused ("sizeof ((short) UNKNOWN)"),                         "but not that of a cast to one which is");
      check (is_Refused ("alignof (point)"),                                      "the alignment of a type which is not known is refused");
      check (Value_of ("alignof (double) + alignof(char)") = 9,                   "that of a number is its size");
      check (Value_of ("alignof (point *)") = 8,                                  "and that of a pointer, whatever it points to");
      check (not is_Refused ("0 && UNKNOWN"),                                     "nor what C does not evaluate");
      check (is_Refused ("sizeof (!UNKNOWN)"),                                    "the size of a truth of one is refused in C++, where a class may define the operator");
      check (is_Refused ("sizeof (UNKNOWN == 1)"),                                "and so is that of a comparison");
      check (discrete.Value (c_Expressions.Value_of ("sizeof (!UNKNOWN)", No_Values, is_Cpp => False).Whole) = 4,
                                                                                  "in C each is an 'int': a truth");
      check (discrete.Value (c_Expressions.Value_of ("sizeof (UNKNOWN == 1) + sizeof (UNKNOWN && 1)", No_Values, is_Cpp => False).Whole) = 8,
                                                                                  "and a comparison and an 'and'");
      check (is_Refused ("x"),                                                    "as is a lone letter, which is a name and no character");
      check (is_Refused ("4 <=> 2"),                                              "a three way comparison which is not compared is refused");
      check (is_Refused ("(4 <=> 2) + 1"),                                        "as is one which is given to another operator");
      check (is_Refused ("factorial (5)"),                                        "the call of a function is no cast, and is refused");
      check (is_Refused ("pow (2.0, 3)"),                                         "with any arguments");
      check (is_Refused ("(X) - 1"),                                              "a name in brackets ahead of a sign, which is not known, is no cast");
      check (is_Refused ("1 / 0"),                                                "a division by zero is refused");
      check (is_Refused ("5 % 0"),                                                "as is its remainder");
      check (is_Refused ("1.0 / 0"),                                              "and that of a real number");
      check (is_Refused ("1 << 32"),                                              "a shift by the width of its type is refused");
      check (is_Refused ("1 << 100000000"),                                       "or by far more");
      check (is_Refused ("1 << -1"),                                              "or by less than nothing");
      check (is_Refused ("1e308 * 10"),                                           "a real number which is beyond its type is refused");
      check (is_Refused ("1.0e10000"),                                            "as is a literal which is");
      check (is_Refused ("3.0e38f * 10"),                                         "in float too");
      check (is_Refused ("(int) 1e10"),                                           "and a cast of a real number to an integer type which does not hold it");
      check (is_Refused ("(1.0 + 2"),                                             "a bracket which is not closed is refused");
      check (is_Refused ("089"),                                                  "as is an octal number with a digit beyond its base");
      check (is_Refused ("1.5 % 2"),                                              "and a remainder of a real number");
      check (is_Refused ("(char *) 0"),                                           "and a cast to a pointer");
      check (is_Refused (""),                                                     "and nothing at all");
   end refusals;

   conversions :
   declare
      function "+" (Value : in Long_Long_Integer) return discrete.Integer
        renames discrete.to_Integer;
   begin
      check (Image (converted (to_Value (+4294967295, an_unsigned_int), an_int))    = "-1",                    "an integer wraps into a signed type");
      check (Image (converted (to_Value (+(-1), an_int), an_unsigned_long_long))    = "18446744073709551615",  "and into an unsigned one");
      check (Image (converted (to_Value (+65535, an_int), a_short))                 = "-1",                    "of any width");
      check (Image (converted (to_Value (+300, an_int), an_unsigned_char))          = "44",                    "of a byte");
      check (Image (converted (to_Value (+5, an_int), a_bool))                      = "1",                     "any value but zero is true");
      check (Image (converted (to_Value (2.9, a_double), an_int))                   = "2",                     "a real number is truncated");
      check (Image (converted (to_Value (-2.9, a_double), an_int))                  = "-2",                    "towards zero");
      check (converted (to_Value (+7, an_int), a_double).Real                       = 7.0,                     "an integer is made a real number");
      check (fits (to_Value (+60000, an_int), an_unsigned_short),                                              "a type holds a value which is within it");
      check (not fits (to_Value (+60000, an_int), a_short),                                                    "and not one which is beyond it");
      check (not fits (to_Value (+(-1), an_int), an_unsigned_int),                                             "nor does an unsigned type hold a negative one");
      check (holds (an_int, +2147483647) and then not holds (an_int, +2147483648),                             "a type holds an integer which is within it, and none beyond it");
      check (holds (an_unsigned_int, +4294967295) and then not holds (an_unsigned_int, +(-1)),                 "an unsigned one holds none below zero");
      check (         holds (an_unsigned_long, discrete."*" (+4294967296, +2147483648))
             and then not holds (a_long, discrete."*" (+4294967296, +2147483648)),                             "one beyond 63 bits is held by the unsigned type alone");
      check (not holds (an_unsigned_long_long, discrete."*" (+4294967296, +4294967296)),                       "and one beyond 64 by none");
      check (Image (to_Value (+3)) = "3" and then to_Value (+3).its_Type = an_int,                             "a literal of an enumeration is an int where that holds it");
      check (to_Value (+4294967295).its_Type = an_unsigned_int,                                                "and of the first type which does otherwise");
      check (standard_Type ("unsigned long int").its_Type = an_unsigned_long,                                  "a type of C is known by its words");
      check (standard_Type ("long unsigned").its_Type = an_unsigned_long,                                      "in any order");
      check (standard_Type ("long double").its_Type = a_long_double,                                           "a real one too");
      check (standard_Type ("uint8_t").its_Type = an_unsigned_char,                                            "and by the names of its library");
      check (standard_Type ("char8_t").its_Type = an_unsigned_char,                                            "a character of UTF-8 is one with no sign");
      check (Image (c_Expressions.Value_of ("(char8_t) 200 + 100", No_Values)) = "300",                        "so a cast to one keeps a value beyond 127");
      check (         standard_Type ("std::string::size_type").its_Type = an_unsigned_long
             and then standard_Type ("std::u16string_view::difference_type").its_Type = a_long,                "the two numbers which a string names within itself are those of the library");
      check (         string_Number ("std::wstring::size_type") = "size_t"
             and then string_Number ("std::string_view::difference_type") = "ptrdiff_t",                       "each by the name of the number which it is");
      check (         string_Number ("std::string::value_type") = ""
             and then string_Number ("std::string") = ""
             and then string_Number ("std::vector::size_type") = ""
             and then string_Number ("lib::string::size_type") = ""
             and then string_Number ("std::string::size_type::rest") = "",                                     "and no other name is one");
      check (Image (c_Expressions.Value_of ("sizeof (std::string::size_type)", No_Values)) = "8",              "so the size of one is that of the number");
      check (Image (c_Expressions.Value_of ("static_cast<std::wstring::size_type> (-1) >> 63", No_Values)) = "1",
                                                                                                               "and a cast to one gives a number with no sign");
      check (standard_Type ("Shape").Kind = not_a_Type,                                                        "any other name is no standard type");
   end conversions;

   names_which_the_User_seeks :     -- As those of the arguments of a template are sought, among the symbols of the core.
   declare
      function Value_of_Name (the_Name : in String;   is_Found : out Boolean) return a_Value
      is
      begin
         is_Found := the_Name in "SIX" | "ns::SIX" | "::SIX" | "Num<(3)>::value" | "Pair<(int,(4))>::In<(5)>::both";

         return to_Value ((if    the_Name = "SIX"             then discrete.to_Integer (6)
                           elsif the_Name = "ns::SIX"         then discrete.to_Integer (60)
                           elsif the_Name = "::SIX"           then discrete.to_Integer (600)
                           elsif the_Name = "Num<(3)>::value" then discrete.to_Integer (3)
                                                              else discrete.to_Integer (9)), an_int);
      end Value_of_Name;

      function Type_of (type_Name : in String) return a_type_Meaning
      is (if    type_Name = "::Byte" then (a_known_Type, an_unsigned_char)
          elsif type_Name = "Byte"   then (a_known_Type, a_short)
                                     else (not_a_Type,   an_int));

      function Sought (Expression : in String) return String
      is (Image (c_Expressions.Value_of (Expression, No_Values, Type_of => Type_of'Access, Value_of_Name => Value_of_Name'Access)));

      function has_no_Value (Expression : in String) return Boolean
      is
      begin
         return Sought (Expression) = "";

      exception
         when Constraint_Error =>
            return True;
      end has_no_Value;

   begin
      check (Sought ("SIX + ns::SIX + ::SIX") = "666",                              "a name is asked for with its scope, and with the mark of the outermost");
      check (Sought ("Num<(3)>::value * 2") = "6",                                  "an instance of a template is the scope of a name");
      check (Sought ("1 + Pair<(int,(4))>::In<(5)>::both") = "10",                  "and so is one within another");
      check (Sought ("SIX < 7 && 7 > SIX") = "1",                                   "where a comparison is none");
      check (Sought ("(Byte) 300") = "300" and Sought ("(::Byte) 300") = "44",      "a type is asked for as it is written");
      check (has_no_Value ("SEVEN + 1"),                                            "a name which is not found has no value");
      check (has_no_Value ("(1 ? -1 : sizeof (point)) > 0"),                        "nor what depends on the type of a part which is not known");
      check (has_no_Value ("1 + twice (3)"),                                        "nor has the call of a function");
   end names_which_the_User_seeks;

   pointers :     -- The value of a pointer, which is an address: of one which is not asked for, a cast to a pointer is refused.
   declare
      function Type_of (type_Name : in String) return a_type_Meaning
      is (if type_Name = "handle_t" then (an_unknown_Type, an_int) else (not_a_Type, an_int));

      Values : value_Maps.Map;

      function Address (Expression : in String) return String
      is (Image (c_Expressions.Value_of (Expression, Values, "", Type_of'Access, of_a_Pointer => True)));

      function has_None (Expression : in String) return Boolean
      is
      begin
         return Address (Expression) = "";

      exception
         when Constraint_Error =>
            return True;
      end has_None;

   begin
      Values.include (+"ENDED", c_Expressions.Value_of ("(void *) -1", No_Values, of_a_Pointer => True));

      check (Address ("0") = "0" and Address ("0L") = "0" and Address ("(0)") = "0",     "0 is the null pointer, with a suffix and in brackets");
      check (Address ("nullptr") = "0" and Address ("NULL") = "0",                       "so are 'nullptr' and 'NULL'");
      check (Address ("(int *) 0") = "0" and Address ("((void*)0)") = "0",               "and 0 which is cast to a pointer");
      check (Address ("(const struct node *const) 0") = "0",                             "of a type of several words");
      check (Address ("(Pair<int, (T)> **) nullptr") = "0",                              "or of an instance of a template");
      check (Address ("static_cast<int *> (nullptr)") = "0",                             "by a cast which is named too");
      check (Address ("(int *) 0x10") = "16",                                            "a number which is cast to a pointer is that address");
      check (Address ("(void *) -1") = "18446744073709551615",                           "which has no sign");
      check (Address ("(handle_t) -1") = "18446744073709551615",                         "nor has that of a cast to a type which may be a pointer");
      check (Address ("(char *) (int *) 4") = "4",                                       "a pointer may be cast to another");
      check (Address ("ENDED") = Address ("(int *) ENDED"),                              "and a constant which is an address is named");

      check (has_None ("(int *) 4 + 1") and has_None ("1 + (int *) 4"),                  "no sum is worked out of an address, as C counts in what it points to");
      check (has_None ("(int *) 4 == 0") and has_None ("!(int *) 4"),                    "nor any other operator");
      check (has_None ("1 ? (int *) 4 : 0"),                                             "nor a conditional");
      check (has_None ("(long) (int *) 4"),                                              "nor a cast to a number");
      check (has_None ("the_list") and has_None ("first ()"),                            "a variable and a call are not worked out");
      check (has_None ("(int *) 1.5"),                                                   "and a real number is no address");

      check (is_Refused ("(int *) 0") and is_Refused ("nullptr"),                        "where a number is sought, a pointer is refused");
      check (is_Refused ("ENDED", Values) and is_Refused ("ENDED + 1", Values),          "and so is a constant which is an address");
   end pointers;

   images :
   declare
      One   : Long_Float := 1.0;     -- Variables, so that each value is worked out at run time, as C works it out.
      Three : Long_Float := 3.0;
      Tenth : Long_Float := 0.1;

      Third : constant interfaces.C.long_double := c_Expressions.Value_of ("1.0L / 3", No_Values).Real;
   begin
      check (real_Image (Long_Float'(0.5)) = "5.00000000000000E-01",                "a value which 15 digits give back has 15");
      check (Long_Float'Value (real_Image (One / Three)) = One / Three,             "a third is given with the digits which give it back");
      check (real_Image (One / Three)'Length > real_Image (Long_Float'(0.5))'Length, "which are more than 15");
      check (Long_Float'Value (real_Image (Tenth * Three)) = Tenth * Three,         "as is three tenths, worked out, which is not 0.3");
      check (interfaces.C.long_double'Value (real_Image (Third)) = Third,           "a long double is given with the digits which give it back");
      check (real_Image (Third)'Length > real_Image (One / Three)'Length,           "which are more than those of a double");
      check (Image (c_Expressions.Value_of ("7 / 2", No_Values)) = "3",             "an integer is given in digits");
   end images;


   characters_of_UTF_8 :
   begin
      check (        c_Expressions.Value_of ("u8'\xE9'", No_Values).its_Type = a_char
             and then Image (c_Expressions.Value_of ("u8'\xE9'", No_Values)) = "-23",   "a character of UTF-8 is a 'char', which has a sign");

      utf_8_is_Unsigned := True;
      check (        c_Expressions.Value_of ("u8'\xE9'", No_Values).its_Type = an_unsigned_char
             and then Image (c_Expressions.Value_of ("u8'\xE9'", No_Values)) = "233",   "and in C++20 and C23 it is of a type with none");
      check (Image (c_Expressions.Value_of ("u8'\xE9' + 1", No_Values)) = "234",        "so it is within an expression");
      check (Image (c_Expressions.Value_of ("'\xE9'",      No_Values)) = "-23",         "and a plain one is as it was");
      utf_8_is_Unsigned := False;
   end characters_of_UTF_8;

   finish;
end expressions_Test;
