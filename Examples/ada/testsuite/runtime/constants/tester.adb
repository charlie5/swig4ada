with
     constants.Binding,
     constants.Limits,
     constants.Packet,
     constants.Sprocket,
     constants.Ahead_holder,
     constants.Sized_holder,
     constants.Grown_holder,
     constants.Top_holder,
     constants.Far_user,
     constants.Far_seer,
     constants.Tagless_holder,
     constants.Octave_holder,
     constants.Nl_holder,
     constants.Ce_holder,
     constants.Iv_point,
     constants.Iv_counter,
     constants.Xc_point,
     constants.Ca_point,
     constants.Ca_holder,
     constants.Vn_holder,
     constants.Pointers,

     Seers,

     swig,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Constants made by '#define' and by 'const', and enumerations:
--  plain, anonymous, used as flags, scoped, of one byte and nested in a class.
--
is
   use constants,
       constants.Binding,
       interfaces.C,
       Checks;

   use type swig.bool,
            swig.unsigned_long_Long,
            Limits.Kind;

   True : constant swig.bool := swig.bool'Val (1);

   --  What must be no constant of the binding. Were one of these names declared by it, the two declarations would hide
   --  each other here, and this would not compile.
   --
   package not_Bound
   is
      UNDO_NOTHING : constant Boolean := Standard.True;     -- A cast to a pointer.
      UNDO_ALWAYS  : constant Boolean := Standard.True;
      AS_A_LEVEL   : constant Boolean := Standard.True;     -- A cast to an enumeration.
      level_of     : constant Boolean := Standard.True;     -- The name of a function,
      Level_type   : constant Boolean := Standard.True;     -- of a type,
      level_inline : constant Boolean := Standard.True;     -- and a reserved word.
   end not_Bound;

   use not_Bound;

begin
   defined_constants :
   begin
      check (COUNT = 12,                                            "an integer");
      check (SCALE = 2.5,                                           "a real number");
      check (String'(Strings.Value (NAME)) = "constants",           "a string");
      check (LETTER = 'x',                                          "a character");
      check (the_FLAGS = 19 and SHIFTED = 64,                       "expressions of bits");
      check (NEGATIVE = -7,                                         "a negative number");
      check (DERIVED = 25,                                          "an expression of another constant");
      check (limit = 100,                                           "a 'const int', which has no symbol in C++");
      check (epsilon = 0.25,                                        "a 'const double'");
   end defined_constants;

   plain_enumerations :
   declare
      the_Level : aliased Level := Low;
   begin
      check (level_number (Low) = -1 and level_number (Top) = 11,   "literals with a negative value, and one which follows a value");
      check (raise_level (Middle) = High,                           "an enumeration is passed and returned");

      set_level (the_Level'unchecked_Access, High);
      check (the_Level = High,                                      "and set through a pointer");

      top_level (the_Level'unchecked_Access);
      check (the_Level = Top,                                       "and through a reference");

      check (anonymous_five'Enum_Rep = 5,                           "an enumeration with no name");
   end plain_enumerations;

   flags :
   begin
      check (can (the_All, Write) = True,                           "a literal whose value is an expression of the others");
      check (can (Read,    Write) /= True,                          "literals used as flags");
   end flags;

   scoped_enumerations :
   begin
      check (mode_number (Automatic) = 7,                           "a literal of an 'enum class' is passed");
      check (next_mode (Off) = On,                                  "and returned");
   end scoped_enumerations;

   small_enumerations :
   declare
      the_Packet : aliased Packet.Item;
   begin
      check (small_number (Huge) = 200,                             "an enumeration of one byte is passed");

      packet_fill (the_Packet'unchecked_Access);
      check (the_Packet.first = Huge and the_Packet.second = Tiny,  "members of an enumeration of one byte");
      check (the_Packet.length = 5,                                 "and the member which follows them");

      the_Packet.second := Huge;
      check (packet_sum (the_Packet'unchecked_Access) = 405,        "C++ reads what Ada wrote to one");
   end small_enumerations;

   sized_enumerations :
   declare
      use type Sized_holder.Inner;

      the_Holder : aliased Sized_holder.Item;
      the_Ahead  : aliased Ahead_holder.Item;
   begin
      --  (Until 2026-12-11 an enumeration whose underlying type is named otherwise than by the words of C was of the
      --  size of an 'int'.)
      --
      check (    bits_of_By_uint8 = By_uint8'Object_Size   and bits_of_By_plain8 = By_plain8'Object_Size
             and bits_of_By_int8  = By_int8'Object_Size    and By_uint8'Object_Size = 8,
                                                                    "an enumeration of a number of the C library of one byte is of its size");
      check (    bits_of_By_int16 = By_int16'Object_Size   and bits_of_By_uint16 = By_uint16'Object_Size
             and By_int16'Object_Size = 16,                         "one of two bytes");
      check (bits_of_By_uint32 = By_uint32'Object_Size and By_uint32'Object_Size = 32,
                                                                    "one of four, which is the size of an 'int'");
      check (    bits_of_By_int64 = By_int64'Object_Size   and bits_of_By_uint64 = By_uint64'Object_Size
             and bits_of_By_size  = By_size'Object_Size    and By_size'Object_Size = 64,
                                                                    "one of eight, and one of 'std::size_t'");
      check (    bits_of_By_char16 = By_char16'Object_Size and bits_of_By_char32 = By_char32'Object_Size
             and bits_of_By_wide   = By_wide'Object_Size   and By_char16'Object_Size = 16,
                                                                    "an enumeration of a wide character type");
      check (    bits_of_By_word = By_word'Object_Size     and bits_of_By_octet = By_octet'Object_Size
             and bits_of_By_tiny = By_tiny'Object_Size     and By_word'Object_Size = 16,
                                                                    "one of a typedef of such a name, of an alias and of a typedef of a namespace");
      check (    bits_of_By_old8    = By_old8'Object_Size  and bits_of_By_ahead = By_ahead'Object_Size
             and bits_of_By_typedef = By_typedef'Object_Size,       "one which is not scoped, one which is declared ahead and one which a typedef names");
      check (bits_of_Within = Within'Object_Size and bits_of_Inner = Sized_holder.Inner'Object_Size,
                                                                    "one of a namespace and one of a class");

      sized_fill (the_Holder'unchecked_Access);
      check (    the_Holder.a = u8_high  and the_Holder.b = p8_high and the_Holder.c = i8_low
             and the_Holder.d = i16_low  and the_Holder.e = u16_high,
                                                                    "members of one and of two bytes are read as C++ wrote them");
      check (    the_Holder.f = u32_high and the_Holder.g = i64_high and the_Holder.h = u64_high
             and the_Holder.i = size_high,                          "those of four and of eight");
      check (the_Holder.j = c16_high and the_Holder.k = c32_high and the_Holder.l = wide_high,
                                                                    "those of a wide character type");
      check (    the_Holder.m = word_high and the_Holder.n = octet_high and the_Holder.o = tiny_low
             and the_Holder.p = old_high  and the_Holder.q = ahead_high and the_Holder.r = typed_high,
                                                                    "those of a typedef, and of the other forms");
      check (the_Holder.s = within_low and the_Holder.t = Sized_holder.inner_high and the_Holder.after = 'z',
                                                                    "one of a namespace, one of the class, and the member which follows them all");

      the_Holder := (a => u8_low,    b => p8_low,    c => i8_high,   d => i16_high,   e => u16_low,
                     f => u32_low,   g => i64_low,   h => u64_low,   i => size_low,   j => c16_low,
                     k => c32_low,   l => wide_low,  m => word_low,  n => octet_low,  o => tiny_high,
                     p => old_low,   q => ahead_low, r => typed_low, s => within_high,
                     t => Sized_holder.inner_low,    after => 'y');
      check (Boolean (sized_is_low (the_Holder'unchecked_Access)),   "and C++ reads what Ada wrote to each");

      ahead_fill (the_Ahead'unchecked_Access);
      check (the_Ahead.held = ahead_high and the_Ahead.after = 'k',  "a member of one which is used before it is defined");

      check (a_sized_variable = u8_high and sized_variable_is = 200, "a variable of one byte is read");
      a_sized_variable := u8_low;
      check (sized_variable_is = 1,                                  "and written");
      check (    sized_row (0) = u8_low and sized_row (1) = u8_high and sized_row (2) = u8_low
             and sized_row_sum = 202,                                "an array of them is read");
      check (sized_pair (0) = i16_low and sized_pair (1) = i16_high, "and one of two bytes each");
      check (sized_other (u8_low) = u8_high and sized_other (u8_high) = u8_low,
                                                                    "one is passed and returned");
      check (sized_negated (i16_low) = i16_high and sized_negated (i16_high) = i16_low,
                                                                    "and so is one of two bytes with a sign");
   end sized_enumerations;

   wide_enumerations :
   declare
      use type Far_user.Reach;

      the_Holder : aliased Grown_holder.Item;
      the_User   : aliased Far_user.Item := Far_user.construct (Far_user.reach_high);
      the_Plain  : aliased Far_seer.Item := Far_seer.construct;
      the_Seer   : aliased Seers.Item    := (Far_seer.construct with Calls => 0);
   begin
      --  (Until 2026-12-11 the wrapper took and returned every enumeration as an 'int': 'i64_high' reached C++ as
      --  705032704, and what was returned for it was no literal.)
      --
      check (far_number (i64_high) = 5_000_000_000 and far_number (i64_low) = -1,
                                                                    "C++ is given a literal of eight bytes which is beyond an 'int', and one below zero");
      check (far_of (5_000_000_000) = i64_high and far_of (-1) = i64_low,
                                                                    "and returns each");
      check (far_other (i64_low) = i64_high and far_other (i64_high) = i64_low,
                                                                    "one is passed and returned");
      check (    far_other_u (u64_low)      = u64_high  and far_other_u (u64_high)      = u64_low
             and far_other_size (size_low)  = size_high and far_other_size (size_high)  = size_low
             and far_number_u (u64_high)    = 5_000_000_000,
                                                                    "one with no sign, and one of 'std::size_t'");
      check (far_other_old (old64_low) = old64_high and far_other_old (old64_high) = old64_low,
                                                                    "one which is not scoped, where it is written with its keyword");
      check (    far_other_named (named_low) = named_high and far_other_named (named_high) = named_low
             and far_other_typed (i64_low)   = i64_high   and far_other_typed (i64_high)   = i64_low,
                                                                    "one which a typedef names, and one through a typedef");
      check (far_other_distant (distant_low) = distant_high and far_other_distant (distant_high) = distant_low,
                                                                    "one of a namespace");
      check (    far_ahead_number (ahead64_high) = 5_000_000_000   and far_ahead_of (5_000_000_000)  = ahead64_high
             and far_other_ahead (ahead64_high)  = ahead64_low     and far_other_ahead (ahead64_low) = ahead64_high,
                                                                    "one which a function takes ahead of its definition");
      check (far_default = i64_high and far_default (i64_low) = i64_low,
                                                                    "one which has a default");
      check (far_sum (i64_high, 7, i64_low) = 5_000_000_006,        "and two among other parameters");

      check (Far_user.get (the_User) = Far_user.reach_high and the_User.held = Far_user.reach_high,
                                                                    "a constructor takes one of its class");
      Far_user.set (the_User, Far_user.reach_low);
      check (the_User.held = Far_user.reach_low and Far_user.get (the_User) = Far_user.reach_low,
                                                                    "a member function takes one, and one returns it");
      check (    Far_user.other (Far_user.reach_low)  = Far_user.reach_high
             and Far_user.other (Far_user.reach_high) = Far_user.reach_low,
                                                                    "and so does a static one");

      check (    bits_of_By_old64   = By_old64'Object_Size     and bits_of_By_named64 = By_named64'Object_Size
             and bits_of_By_ahead64 = By_ahead64'Object_Size   and bits_of_Distant    = Distant'Object_Size
             and bits_of_Reach      = Far_user.Reach'Object_Size
             and By_ahead64'Object_Size = 64,                       "each is of the size which the compiler gives it");

      --  (Until 2026-12-11 one which names no underlying type was of four bytes to the tool, whatever its literals:
      --  the record of 'Grown_holder' did not pass the check of its layout, and 'grown_high' was cut as 'i64_high' was.)
      --
      check (    bits_of_Grown        = Grown'Object_Size          and bits_of_Grown_signed = Grown_signed'Object_Size
             and bits_of_Grown_mixed  = Grown_mixed'Object_Size    and bits_of_Grown_named  = Grown_named'Object_Size
             and Grown'Object_Size    = 64,
                                                                    "one which names no underlying type is of eight bytes where an 'int' does not hold its literals");
      check (bits_of_Stays = Stays'Object_Size and Stays'Object_Size = 32,
                                                                    "and of four where an 'unsigned' holds them");
      check (    grown_number (grown_high) = 5_000_000_000
             and grown_other (grown_low)   = grown_high and grown_other (grown_high) = grown_low,
                                                                    "such a one is passed and returned");
      check (grown_other_signed (signed_low) = signed_high and grown_other_signed (signed_high) = signed_low,
                                                                    "one with a literal below what an 'int' holds");
      check (    grown_mixed_number (mixed_high) = 4_000_000_000 and grown_mixed_number (mixed_low) = -1
             and grown_other_mixed (mixed_low)   = mixed_high    and grown_other_mixed (mixed_high) = mixed_low,
                                                                    "one which has a sign and a literal beyond an 'int'");
      check (grown_other_named (gnamed_low) = gnamed_high and grown_other_named (gnamed_high) = gnamed_low,
                                                                    "one which a typedef names");
      check (stays_other (stays_low) = stays_high and stays_other (stays_high) = stays_low,
                                                                    "and one of four bytes with no sign");

      grown_fill (the_Holder'unchecked_Access);
      check (    the_Holder.before = 'p' and the_Holder.a = grown_high and the_Holder.between = 'q'
             and the_Holder.b = mixed_high and the_Holder.c = stays_high and the_Holder.d = signed_low
             and the_Holder.after = 'r',                            "Ada reads the members of a structure which holds them");

      the_Holder := (before => 's',   a => grown_low,   between => 't',   b => mixed_low,   c => stays_low,
                     d      => signed_high,             after   => 'u');
      check (Boolean (grown_is_low (the_Holder'unchecked_Access)),   "and C++ reads what Ada wrote to each");

      check (    Far_seer.seen (the_Plain'Access, i64_high)       = i64_high
             and far_seen      (the_Plain'unchecked_Access, i64_low) = i64_low,
                                                                    "a virtual function takes and returns one");
      check (         far_seen (the_Seer'unchecked_Access, i64_high) = i64_low
             and then far_seen (the_Seer'unchecked_Access, i64_low)  = i64_high
             and then the_Seer.Calls = 2,                           "C++ calls an override of Ada with one");
      check (         far_seen_u (the_Seer'unchecked_Access, u64_high) = u64_low
             and then far_seen_u (the_Seer'unchecked_Access, u64_low)  = u64_high
             and then the_Seer.Calls = 4,                           "and with one which has no sign");
      check (    far_called (Seers.other_far'Access, i64_high) = i64_low
             and far_called (Seers.other_far'Access, i64_low)  = i64_high,
                                                                    "and a function of Ada");

      Far_seer.destruct_0 (the_Plain);
      Far_seer.destruct_0 (Far_seer.Item (the_Seer));
   end wide_enumerations;

   literals_beyond_63_bits :
   declare
      the_Holder : aliased Top_holder.Item;
   begin
      --  (Until 2026-12-11 the value of a literal was kept in a number of 64 bits with a sign: 'top_high' was
      --  8776627963145224192 in the spec, which is its value less its top bit, and 'bit_63' was 0.)
      --
      check (top_number (top_high) = 18_000_000_000_000_000_000 and top_number (top_low) = 1,
                                                                    "C++ is given a literal of an enumeration whose value is beyond 63 bits");
      check (top_of (18_000_000_000_000_000_000) = top_high and top_of (1) = top_low,
                                                                    "and returns it");
      check (    next_number (next_a)    = 9_223_372_036_854_775_807   and next_number (next_b) = 9_223_372_036_854_775_808
             and next_number (next_c)    = 9_223_372_036_854_775_809
             and next_number (next_last) = 18_446_744_073_709_551_615,
                                                                    "those which follow one have the next values, across 63 bits");
      check (bits_number (bit_63) = 2 ** 63 and bits_number (bit_62) = 2 ** 62 and bits_of (2 ** 63) = bit_63,
                                                                    "a bit which is shifted to the top");
      check (bits_number (bit_hex) = 2 ** 63 + 1 and bits_number (bit_every) = swig.unsigned_long_Long'Last,
                                                                    "one in hexadecimal, and every bit");
      check (    gtop_number (gtop_high) = 18_000_000_000_000_000_000 and gtop_of (18_000_000_000_000_000_000) = gtop_high
             and bits_of_Grown_top = Grown_top'Object_Size            and bits_of_By_top64 = By_top64'Object_Size,
                                                                    "one of an enumeration which names no underlying type");
      check (    least_number (least)     = swig.long_Long'First   and least_number (least_high) = swig.long_Long'Last
             and least_number (least_mid) = -1,                     "the least and the greatest of one with a sign");
      check (    mixed64_number (mixed64_big)   = 18_000_000_000_000_000_000   and mixed64_number (mixed64_mid) = 2 ** 63
             and mixed64_number (mixed64_small) = 5                            and mixed64_again = mixed64_big
             and By_mixed64'Pos (mixed64_big)   = 2,                "literals which are out of order, and one which repeats another");
      check (a_top_constant = top_high and top_row (0) = top_low and top_row (1) = top_high,
                                                                    "a constant of one, and an array of them");
      check (a_top_variable = bit_63,                               "a variable");
      check (top_default = top_high and top_default (top_low) = top_low,
                                                                    "and a default");

      top_fill (the_Holder'unchecked_Access);
      check (    the_Holder.before = 'v' and the_Holder.a = top_high and the_Holder.b = bit_63
             and the_Holder.c = gtop_high and the_Holder.after = 'w',
                                                                    "Ada reads the members of a structure which holds them");

      the_Holder := (before => 'x',   a => top_low,   b => bit_every,   c => gtop_low,   after => 'y');
      check (Boolean (top_is_low (the_Holder'unchecked_Access)),    "and C++ reads what Ada wrote to each");
   end literals_beyond_63_bits;

   nested :
   begin
      check (Limits.clamp (100) = 64,                               "a static function of a class");
      check (Limits.kind_of (100) = Limits.Hard,                    "which returns an enumeration of the class");
      check (kind_number (Limits.Hard) = 3,                         "whose literal has a value of its own");
   end nested;

   written_constants :
   begin
      check (String'(Strings.Value (QUOTED)) = "a ""quoted"" word",                   "a string which holds quotes");
      check (String'(Strings.Value (QUOTED)) = Strings.Value (quoted_text),           "is the string which C++ has");

      check (String'(Strings.Value (TABBED)) = "one" & Character'Val (9) & "two",     "a string which holds an escape");
      check (String'(Strings.Value (TABBED)) = Strings.Value (tabbed_text),           "is the string which C++ has");

      check (BINARY = 10,                                           "a binary number");
      check (PACKED = 16#6162#,                                     "an expression of characters and shifts");
      check (LETTER_SUM = 67,                                       "a character which is added to");
      check (COMPARED = True,                                       "a comparison");
      check (REMAINDER = 2,                                         "a remainder");

      check (IN_ORDER    = 9  and c_in_order    = 9,                "operators of one level are applied from the left, as C applies them");
      check (SUM_SHIFTED = 24 and c_sum_shifted = 24,               "a sum is made before it is shifted");
      check (AND_THEN_OR = 10 and c_and_then_or = 10,               "'and' binds more tightly than 'or'");
      check (TWICE_MINUS = 5  and c_twice_minus = 5,                "a sign is applied to a sign");

      check (OCTAL       = 493 and c_octal     = 493,               "a number which begins with a zero is octal");
      check (OCTAL_SUM   = 9   and c_octal_sum = 9,                 "within an expression too");
      check (Octals'Enum_Rep (Eighth) = 8 and octal_mark = 8,       "and as the value of an enumeration");
      check (Octals'Enum_Rep (Ninth) = 9 and Octals'Enum_Rep (Sixteenth) = 16,   "whose next literal follows it");
   end written_constants;

   real_constants :
   begin
      check (CAST_SEVENTH   = c_cast_seventh,                       "an expression of 'float' with a cast is the 'float' which C++ has");
      check (DOUBLE_SEVENTH = c_double_seventh,                     "and one of 'double' the 'double'");
      check (real_more      = c_real_more,                          "a constant of a typedef of 'float' which names another");
      check (float_seventh  = c_float_seventh,                      "a 'float' worked out in 'float'");
      check (interfaces.C.C_float (DOUBLE_SEVENTH) /= c_cast_seventh,
             "which is not the 'double' rounded once");
   end real_constants;

   integer_casts :
   begin
      check (CAST_TRUNCATED = 4 and CAST_TRUNCATED = c_cast_truncated,                      "a real number cast to an integer is truncated");
      check (CAST_ALL_ONES = 4294967295 and CAST_ALL_ONES = c_cast_all_ones,                "-1 cast to 'unsigned' is the largest");
      check (int (CAST_BYTE) = 44 and int (CAST_BYTE) = c_cast_byte,                       "a cast to 'unsigned char' is modulo its size");
      check (int (CAST_SIGNED_BYTE) = -56 and int (CAST_SIGNED_BYTE) = c_cast_signed_byte, "and one to 'signed char' within its range");
      check (named_all_ones = 4294967295 and named_all_ones = c_named_all_ones,            "a cast which is named");
      check (int (call_short) = 4465 and int (call_short) = c_call_short,                 "and one in the form of a call");
      check (call_unsigned = 4294967295 and call_unsigned = c_call_unsigned,               "of a type of two words");
      check (int (call_byte) = 44 and int (call_byte) = c_call_byte,                      "a cast to a typedef of an integer type");
      check (byte_sum = 46 and byte_sum = c_cast_byte_sum,                                "in brackets too");

      --  A '#define' of a cast is of the type of the cast, where its operand has a sign ('Size is that of no named number).
      --
      check (CAST_ALL_ONES'Size    = interfaces.C.unsigned'Size,                         "a '#define' of a cast is of its type");
      check (CAST_SHORT_MINUS = -1 and CAST_SHORT_MINUS = c_cast_short_minus
             and CAST_SHORT_MINUS'Size = interfaces.C.short'Size,                         "and with a minus");
      check (CAST_LONG_NOT = -1    and CAST_LONG_NOT = c_cast_long_not
             and CAST_LONG_NOT'Size    = interfaces.C.long'Size,                          "and with a complement");
      check (CAST_NOT_ZERO = 1     and CAST_NOT_ZERO = c_cast_not_zero
             and CAST_NOT_ZERO'Size    = interfaces.C.unsigned'Size,                      "and with a negation");
   end integer_casts;

   elided_braces :
   declare
      function "+" (Index : in interfaces.C.size_t) return int is (int (Index));

      Flat  : constant Boolean := (for all i in flat_grid'Range (1)  => (for all j in flat_grid'Range (2)  =>
                                    flat_grid  (i, j) = c_flat_grid  (+i, +j)));
      Mixed : constant Boolean := (for all i in mixed_grid'Range (1) => (for all j in mixed_grid'Range (2) =>
                                    mixed_grid (i, j) = c_mixed_grid (+i, +j)));
      Open  : constant Boolean := (for all i in open_grid'Range (1)  => (for all j in open_grid'Range (2)  =>
                                    open_grid  (i, j) = c_open_grid  (+i, +j)));
      Real  : constant Boolean := (for all i in real_grid'Range (1)  => (for all j in real_grid'Range (2)  =>
                                    real_grid  (i, j) = c_real_grid  (+i, +j)));
      Cube  : constant Boolean := (for all i in flat_cube'Range (1)  => (for all j in flat_cube'Range (2)  =>
                                    (for all k in flat_cube'Range (3) => flat_cube (i, j, k) = c_flat_cube (+i, +j, +k))));
   begin
      check (Flat  and flat_grid (1, 0) = 3,                        "an array whose value leaves out the braces of its rows");
      check (Mixed and mixed_grid (0, 2) = 0,                       "and one whose value has the braces of some rows");
      check (Open  and open_grid'Length (1) = 2,                    "one whose first length is taken from the value");
      check (Cube  and flat_cube (1, 0, 0) = 5,                     "one of three dimensions");
      check (Real  and real_grid (1, 1) = 0.0,                      "and one of real numbers");
   end elided_braces;

   characters_which_are_escaped :
   begin
      --  A backslash escapes the character after it, a backslash among them. (Until 2026-11-28 the quote which ends
      --  '\\' was taken for one which is escaped, and an array which held that character was left out.)
      --
      check (slashes (0) = c_slashes (0) and slashes (0) = char'Val (92),   "an array of characters which begins with a backslash is given its value");
      check (slashes (1) = 'a' and slashes'Length = 2,              "with the character after it");
      check ((for all i in the_quoted'Range => the_quoted (i) = c_quoted (int (i))),   "and so is one which has a quote after a backslash, each of them escaped");
      check (the_quoted (1) = char'Val (92) and the_quoted (2) = char'Val (39) and the_quoted (3) = 'c',   "each in its place");

      --  C tells 'QUOTED' from 'quoted', and Ada does not. (Until 2026-11-28 both were declared, and the spec did not
      --  compile.)
      --
      check (String'(interfaces.C.Strings.Value (QUOTED)) = "a ""quoted"" word",   "of two constants whose names differ only in case, the first keeps its name");
      check (the_quoted'Length = 4,                                 "and the second is prefixed");
   end characters_which_are_escaped;

   further_Arrays :
   begin
      --  (Until 2026-11-28 each of these was left out, with a warning.)
      --
      check ((for all i in switches'Range => switches (i) = c_switches (int (i))) and Boolean (switches (0)) and not Boolean (switches (1)),
                                                                     "an array of truth values is given its value");
      check ((for all i in levels'Range => levels (i) = c_levels (int (i))),   "and so is an array of an enumeration");
      check (levels (0) = High and levels (1) = Low and levels (2) = Middle,   "whose element which the value does not give is that of zero");
      check ((for all i in ladder'Range (1) => (for all j in ladder'Range (2) => ladder (i, j) = c_ladder (int (i), int (j)))),
                                                                     "one of two dimensions");
      check (lowest = Low and lowest = c_lowest,                     "a constant of a literal which is below zero is given its value");
      check (nothing (0) = 0 and nothing (1) = 0 and nothing'Length = 2,   "an array whose value is empty braces is all zero");

      --  Until 2026-11-28 an array was taken for one of constants where the text of its type had the qualifier after
      --  a bracket: this one has it through a typedef, was bound as a variable to be imported, and has no symbol.
      --
      check ((for all i in steps'Range => steps (i) = c_steps (int (i))) and steps'Length = 3,   "an array whose elements are constant through a typedef is a constant, with its value");
      check (no_reals (0) = 0.0 and no_reals (1) = 0.0,              "of real numbers too");
      check (no_text'Length = 1 and no_text (0) = nul,               "an array whose value is the empty string is its nul");
      check (blank'Length = 3 and (for all Each of blank => Each = nul),   "and one of a given length is all nul");
   end further_Arrays;

   enumerations_whose_names_differ_only_in_Case :
   begin
      --  (Until 2026-11-28 both were declared by the one name of Ada, and the spec did not compile.)
      --
      check (shade'Pos (dim) = 1 and Shade_2'Enum_Rep (Bright) = 5,   "of two enumerations whose names differ only in case, the later is suffixed");
      check (brighter (dim) = Bright and brighter (dark) = Light,   "and each is passed and returned as itself");
   end enumerations_whose_names_differ_only_in_Case;

   character_enumerations :
   begin
      check (mark_number (Comma) = 44 and mark_number (Capital) = 65,   "an enumeration whose values are characters");
      check (mark_number (Newline) = 10,                            "one of which is an escape");
      check (mark_number (After) = 66,                              "a literal which follows a character");
      check (mark_number (Escaped) = 68,                            "and one which is an expression of a character");
      check (mark_of (',') = Comma and mark_of ('B') = After,       "C++ returns the literal of a character");
   end character_enumerations;

   the_kinds_of_Value :
   begin
      --  The value of a constant says what it is, and is written as that is. A truth value which is worked out is 0 or
      --  1: until 2026-11-29 one whose expression began with a number in another base was written in that base
      --  ('16#0#'), and whatever was not written "0" or "false" was taken for true, so 'UNEQUAL_OF_HEX' was true.
      --
      check (UNEQUAL_OF_HEX = c_unequal_of_hex and UNEQUAL_OF_HEX /= True,   "a truth value which is false, of an expression which begins in hexadecimal");
      check (EQUAL_OF_HEX   = c_equal_of_hex   and EQUAL_OF_HEX    = True,   "and one which is true");
      check (LESS_OF_OCTAL  = c_less_of_octal  and LESS_OF_OCTAL  /= True,   "and one which begins in octal");
      check (PLAIN_LETTER = 'q' and TAB_LETTER = interfaces.C.char'Val (9),  "a character itself, and one which is given by its position");
      check (int_size = interfaces.C.int'Size / interfaces.C.char'Size,      "the size of a type");
   end the_kinds_of_Value;

   numbers_which_hold_the_name_of_a_Macro :
   begin
      --  A number is one token to the preprocessor. (Until 2026-11-29 the core, as upstream's does, took the letters
      --  after the digits of a number for an identifier, and replaced one which is the name of a macro: 'UL' was
      --  4242, the mask was 3, and the thousand 17, each with no warning.)
      --
      check (UL = 42 and UL = c_ul,                                   "a number whose suffix is the name of its own macro");
      check (MASK_AB = 16#AB# and MASK_AB = c_mask_ab,                "a hexadecimal number whose digits are the name of a macro");
      check (THOUSAND = 1000.0 and THOUSAND = c_thousand,             "a real number whose exponent is the name of one");
      check (SEVEN_UL = 7 and SEVEN_UL = c_seven_ul,                  "and a number which is joined to its suffix by a macro");
   end numbers_which_hold_the_name_of_a_Macro;

   a_constexpr_which_follows_its_Type :
   begin
      --  'inline int constexpr one_more (int number)' and 'static int constexpr after_its_type = 7;': the specifiers
      --  of a declaration may come in any order. (Until 2026-11-29 the parser of the core took a 'constexpr' after the
      --  type for a syntax error, which ended the reading of the header: 'ImathMatrix.h' of Imath has a function so.)
      --
      check (one_more (41) = 42,                                      "a function whose 'constexpr' follows its type is bound");
      check (after_its_type = 7,                                      "and a constant which is written so has its value");
   end a_constexpr_which_follows_its_Type;

   defines_of_Names :
   declare
      use type constants.Level;
   begin
      --  'USUAL_LEVEL' is '#define USUAL_LEVEL Middle', a macro which names a literal of an enumeration. (Until
      --  2026-12-05 the preprocessor of the core dropped each macro which holds a name, with no warning, so none of
      --  these five was a constant. Found by 'CURLVERSION_NOW' of libcurl.)
      --
      check (USUAL_LEVEL = Middle and level_number (USUAL_LEVEL) = 0, "a macro which names a literal of an enumeration is a constant of that enumeration");
      check (HIGHEST_LEVEL = Top,                                     "and so is one which names it within brackets");
      check (READ_AND_WRITE = 3,                                      "an expression of two literals is a number");
      check (ABOVE_THE_TOP = 12,                                      "and so is one of a literal and a number");
      check (TWICE_THE_FIVE = 10,                                     "and one of a literal of an enumeration which has no name");
   end defines_of_Names;

   conditionals_of_the_Preprocessor :
   begin
      --  Each is a macro which a conditional defines as 1 where it holds, and as 0 otherwise. (Until 2026-12-05 the
      --  core worked '1 + 2 * 3 == 8' out as true, and a comparison with a negative number which another follows as
      --  false. Found by libpng, whose header tests the limits of the integer types so.)
      --
      check (THE_SUM_IS_SEVEN = 1 and THE_SUM_IS_EIGHT = 0,           "a conditional does a product ahead of a sum, and both ahead of a comparison");
      check (BOTH_WITH_A_SIGN = 1 and TWO_IS_ITS_NEGATIVE = 0,        "and a comparison with a negative number ahead of the 'and' which follows it");
      check (THE_REST_HOLDS = 1,                                      "and a difference from the left, a sum ahead of a shift, and a 'not' ahead of a comparison");

      --  Each of these is a conditional of numbers which are signed or unsigned, and is held against the compiler,
      --  which reads the same header: 'as_the_compiler_has' gives what each macro is to it. (Until 2026-12-05 the core
      --  worked in a signed 'long' alone, and seven of the eight were otherwise than the compiler has them: all but
      --  'MINUS_ONE_IS_BELOW' were 0, and that was 1. libpng's '#if ~0U > 0xffffU' was false so, and the constant
      --  which it guards was no constant of the binding.)
      --
      check (AN_UNSIGNED_IS_BEYOND = 1 and AN_UNSIGNED_IS_BEYOND = as_the_compiler_has (0),
                                                                      "an unsigned number is beyond the greatest signed one, as the compiler has it");
      check (MINUS_ONE_IS_BELOW = 0 and MINUS_ONE_IS_BELOW = as_the_compiler_has (1),
                                                                      "a negative number which is compared with an unsigned one is unsigned");
      check (A_SHIFT_KEEPS_ITS_SIGN = 1 and A_SHIFT_KEEPS_ITS_SIGN = as_the_compiler_has (2),
                                                                      "a shift is of the sign of what is shifted");
      check (EVERY_BIT_IS_MANY = 1 and EVERY_BIT_IS_MANY = as_the_compiler_has (3),
                                                                      "the complement of an unsigned zero is the greatest number");
      check (AN_UNSIGNED_WRAPS = 1 and AN_UNSIGNED_WRAPS = as_the_compiler_has (4),
                                                                      "an unsigned difference wraps, and a number in hexadecimal which is beyond the signed ones is unsigned");
      check (A_QUOTIENT_HAS_ITS_SIGN = 1 and A_QUOTIENT_HAS_ITS_SIGN = as_the_compiler_has (5),
                                                                      "a quotient and a remainder are unsigned or signed as their operands are");
      check (MORE_THAN_AN_INT_HOLDS = 1 and MORE_THAN_AN_INT_HOLDS = as_the_compiler_has (6),
                                                                      "a value which is beyond an 'int' holds");
      check (A_SHIFT_AFTER_A_LESS = 1 and A_SHIFT_AFTER_A_LESS = as_the_compiler_has (7),
                                                                      "and a shift to the right may follow a comparison");

      --  Each of these is a conditional with the conditional operator. (Until 2026-12-18 the core refused each, with
      --  warning 202, and took it for false: the first, the second, the fourth and the fifth were 0, which the
      --  compiler has as 1. Found by <features.h> of the C library.)
      --
      check (A_CHOICE_BY_A_MACRO = 1 and A_CHOICE_BY_A_MACRO = as_the_compiler_has (8),
                                                                      "a conditional with '?:' is worked out, as the compiler has it");
      check (A_CHOICE_AFTER_A_CHOICE = 1 and A_CHOICE_AFTER_A_CHOICE = as_the_compiler_has (9),
                                                                      "the third operand of one may be another");
      check (A_SUM_IS_NO_CONDITION = 0 and A_SUM_IS_NO_CONDITION = as_the_compiler_has (10),
                                                                      "its condition is all that stands ahead of the '?'");
      check (A_CHOICE_IS_UNSIGNED = 1 and A_CHOICE_IS_UNSIGNED = as_the_compiler_has (11),
                                                                      "its value is unsigned where either operand is");
      check (ONE_OPERAND_IS_WORKED_OUT = 1 and ONE_OPERAND_IS_WORKED_OUT = as_the_compiler_has (12),
                                                                      "and the operand which is not chosen is not worked out");
   end conditionals_of_the_Preprocessor;

   casts_to_named_Types :
   declare
      use type swig.unsigned_long_Long;

      subtype Widest is swig.unsigned_long_Long;

      the_Flag : constant flag_t := FLAG_ON;
   begin
      --  Each is a macro which casts a number to a typedef, and is held against the compiler, which reads the same
      --  header. (Until 2026-12-05 none of them was a constant: the core's preprocessor keeps out a macro which holds a
      --  name. Found by 'XML_TRUE' of expat and 'PNG_SIZE_MAX' of libpng.)
      --
      check (Widest (FLAG_ON) = the_cast_of_the_compiler (0) and flag_given (the_Flag) = 1,
                                                                      "a macro which casts a number to a typedef is a constant of that typedef, which a function takes");
      check (FLAG_WRAPPED = 44 and Widest (FLAG_WRAPPED) = the_cast_of_the_compiler (1),
                                                                      "with the value which the cast gives: one to a type of a byte wraps");
      check (Widest (TALLY_MOST) = the_cast_of_the_compiler (2) and TALLY_MOST = 4_294_967_295,
                                                                      "a negative number which is cast to an unsigned type is the greatest of it");
      check (Widest (SIZE_MOST) = the_cast_of_the_compiler (3) and Widest (SIZE_SHIFTED) = the_cast_of_the_compiler (4),
                                                                      "and so is one to 'size_t', which a shift is then worked out in");
      check (Widest (TALLY_AND_ONE) = the_cast_of_the_compiler (5) and TALLY_AND_ONE = 2,
                                                                      "a cast of another such macro is worked out");
      check (FLAG_AND_ONE = 256 and Widest (FLAG_AND_ONE) = the_cast_of_the_compiler (6),
                                                                      "and an expression which begins with a cast is of the type which C gives the whole of it");
      check (SHARE_HALF = 0.5 and double (SHARE_HALF) = the_share_of_the_compiler,
                                                                      "a cast to a typedef of a real number is a real constant");

      --  'UNDO_NOTHING' and 'UNDO_ALWAYS' are casts to a pointer to a function, and 'AS_A_LEVEL' to an enumeration.
      --
      check (UNDO_NOTHING and UNDO_ALWAYS and AS_A_LEVEL,             "a macro which casts to a pointer, or to an enumeration, is no constant");
      check (level_of and Level_type and level_inline,                "nor is one which names a function, a type or a reserved word");
      check (undone (null) = 0,                                       "and a function which takes such a pointer is bound");
   end casts_to_named_Types;

   --  'Stroke' has the literals 'J' and 'j', 'M' and 'm', 'Q' and 'q', 'w' and 'W'. (Until 2026-12-06 each pair
   --  had one name in Ada, and the spec did not compile. Found by the operators of a page, of PoDoFo.)
   --
   check (         stroke_number (J)     = 1
          and then stroke_number (the_j) = 2
          and then stroke_number (M)     = 3
          and then stroke_number (the_m) = 4
          and then stroke_number (the_W) = 7
          and then stroke_after  (Q)     = the_q,            "literals of one enumeration which differ by case alone are told apart");

   --  'Part' has a literal 'Sprocket', and 'Sprocket' is a structure which is declared ahead of it, with a package.
   --  (Until 2026-12-06 the literal kept its name, and hid the package: neither spec compiled.)
   --
   declare
      a_Sprocket : constant Sprocket.Item := (teeth => 12);
   begin
      check (part_number (the_Sprocket) = 1 and a_Sprocket.teeth = 12,
                                                             "a literal gives way to the package of a class which is declared ahead of it");
   end;

   pointers_and_references_to_an_Enumeration_with_no_Tag :
   declare
      use constants.Pointers;
      use type Tagless_holder.Choice;

      the_List    : aliased Tagless_array               := [tagless_mid, tagless_high, tagless_low];
      the_Others  : aliased Tagless_array               := [tagless_high, tagless_mid];
      the_Lists   : aliased Tagless_Pointer_Array       := [the_List (0)'unchecked_Access, the_Others (0)'unchecked_Access];
      One         : aliased Tagless                     := tagless_low;
      the_Nears   : aliased Near_array                  := [near_high, near_low];
      More        : aliased Near                        := near_high;
      the_Choices : aliased Tagless_holder.Choice_array := [Tagless_holder.choice_first, Tagless_holder.choice_last];
      the_Holder  : aliased Tagless_holder.Item         := Tagless_holder.construct;
      the_Weigher : aliased Seers.Weigher               := (Tagless_holder.construct with Calls => 0);
   begin
      --  'Tagless' is a typedef of an enumeration which has no tag, 'Near' is one of a namespace and 'Choice' one of a
      --  class. (Until 2026-12-17 the wrapper cast each pointer and reference to a constant one to a type which it
      --  wrote with the keyword, '(enum Tagless const *)', which C++ refuses of the name of a typedef, and did not
      --  compile.)
      --
      check (tagless_sum (the_List (0)'unchecked_Access, 3) = 5 + 9 + 2,
                                                             "C++ reads a list of an enumeration with no tag, by a pointer to a constant one");
      check (tagless_number (One'unchecked_Access) = 2,      "and one by a reference to a constant");

      tagless_set (One'unchecked_Access, tagless_mid);
      check (One = tagless_mid,                              "C++ writes one through a pointer");

      tagless_raise (One'unchecked_Access);
      check (One = tagless_high,                             "and through a reference");

      check (C_Tagless_Pointers.Value (tagless_all, 3) = [tagless_low, tagless_mid, tagless_high],
                                                             "a function returns a pointer to a constant list of them");
      check (tagless_same (One'unchecked_Access).all = tagless_high,
                                                             "and a reference to a constant one");
      check (tagless_twice (One'unchecked_Access, One'unchecked_Access) = 9 + 9,
                                                             "one is taken through a typedef of it");
      check (tagless_second (the_Lists (0)'unchecked_Access) = 9,
                                                             "a pointer to pointers to them is followed");
      check (near_sum (the_Nears (0)'unchecked_Access, 2, More'unchecked_Access) = 7 + 1 + 7,
                                                             "one of a namespace is taken by a pointer and by a reference");

      check (the_Holder.chosen = Tagless_holder.choice_last, "a class has a member of one which it declares");
      check (the_Holder.taken (the_Choices (0)'unchecked_Access, the_Choices (0)'unchecked_Access, One'unchecked_Access) = 11 + 3 + 9,
                                                             "a member function takes pointers and a reference to them");
      check (the_Holder.same (the_Choices (1)'unchecked_Access).all = Tagless_holder.choice_last,
                                                             "and returns a reference to one");
      check (Tagless_holder.counted (the_Choices (0)'unchecked_Access, 2) = 3 + 11,
                                                             "a static one takes an array of them");
      check (         Tagless_holder.weighed (the_Holder'Access, the_Choices (0)'unchecked_Access, More'unchecked_Access) = 3 * 7
             and then tagless_weighed (the_Holder'unchecked_Access, the_Choices (1)'unchecked_Access)                     = 11 * 7,
                                                             "a virtual function takes them");
      check (         tagless_weighed (the_Weigher'unchecked_Access, the_Choices (1)'unchecked_Access) = 11 + 7
             and then the_Weigher.Calls = 1,                 "C++ calls an override of Ada with them");
      check (tagless_visit (Seers.weigh'Access, the_List (0)'unchecked_Access, 3) = (5 + 9 + 2) * 3,
                                                             "and a function of Ada");

      Tagless_holder.destruct_0 (the_Holder);
      Tagless_holder.destruct_0 (Tagless_holder.Item (the_Weigher));
   end pointers_and_references_to_an_Enumeration_with_no_Tag;

   an_Enumeration_with_no_Tag_and_several_Names :
   declare
      use constants.Pointers;
      use type Octave_holder.Pedal;

      One        : aliased Octave                  := octave_low;
      Other      : aliased Octave_too              := octave_high;
      the_Chord  : aliased Chord                   := chord_major;
      a_Chord    : aliased Chord_too               := chord_minor;
      the_Pedal  : aliased Octave_holder.Pedal_too := Octave_holder.pedal_loud;
      the_Holder : aliased Octave_holder.Item      := Octave_holder.construct;
   begin
      --  'typedef enum { ... } Octave, Octave_too, *Octave_at;' is named after the first name which declares the
      --  enumeration itself, and each other name is a typedef of that one. (Until 2026-12-18 each further name was
      --  a typedef of a name which nothing declares, and the wrapper of 'octave_both' did not compile.)
      --
      check (octave_both (One'unchecked_Access, Other'unchecked_Access, One'unchecked_Access) = 252,
                                                             "a second name of an enumeration with no tag is the enumeration: a pointer and a reference to one are taken");
      check (         octave_raised (octave_low) = octave_high
             and then octave_raised (Other)      = octave_low,
                                                             "one is taken and returned by its second name");
      check (chord_both (the_Chord'unchecked_Access, a_Chord'unchecked_Access) = 83,
                                                             "one of a namespace, whose first name is a pointer, is named after the name which declares it");
      check (         the_Holder.pedal  = Octave_holder.pedal_soft
             and then the_Holder.other  = Octave_holder.pedal_loud
             and then the_Holder.octave = octave_high,       "a class has members of one which it declares, by either name");
      check (Octave_holder.pressed (the_Holder, the_Pedal'unchecked_Access, a_Chord'unchecked_Access) = 4 + 6 + 6 + 3 + 5,
                                                             "and a member function takes a pointer and a reference to them");

      Octave_holder.destruct_0 (the_Holder);
   end an_Enumeration_with_no_Tag_and_several_Names;

   --  A number whose digits a single quote separates. (Until 2026-12-18 the quote was taken for the start of a
   --  character constant, which has no end: an error which ended the run.)
   --
   separated_Digits :
   declare
      use type swig.unsigned_long_long;
   begin
      check (SEPARATED_MILLION = 1_000_000 and SEPARATED_HEX = 16#7fff_ffff# and SEPARATED_SUM = 3000,
                                                             "a '#define' of a number with separators of its digits, of a hexadecimal one, and of an expression of them");
      check (    separated_pi   = 16#243f_6a88_85a3_08d3#
             and separated_pi   = separated_given
             and separated_bits = 2#1010_1010#
             and separated_real = 1234.5,                    "constants of such numbers have the values which C++ gives them");
      check (    SEPARATED_MARK  = '''
             and separated_quote = '''
             and separated_digit = '1',                      "a character constant, of a single quote and of a digit, is still one");
      check (    Separated'Enum_Rep (separated_low)  = 10
             and Separated'Enum_Rep (separated_tick) = Character'Pos ('0')
             and Separated'Enum_Rep (separated_high) = 20_000
             and separated_number (separated_high)   = 20_000,
                                                             "the literals of an enumeration, of numbers with separators and of a character");
      check (    separated_scaled          = 10_000 + Character'Pos ('1')
             and separated_scaled (5)      = 5      + Character'Pos ('1')
             and separated_scaled (5, 'a') = 5      + Character'Pos ('a'),
                                                             "and the default arguments of a function");
   end separated_Digits;

   --  A macro which is defined again: its later definition holds, and its constant is that of its last definition.
   --  (Until 2026-12-18 one which was defined again with no '#undef' was an error which ended the run, and the
   --  constant of one which was undefined and defined again was that of its first definition.)
   --
   defined_Again :
   begin
      check (AGAIN_LIMIT = 20 and now_limit = 20,          "a macro which is undefined and defined again has the constant of its last definition");
      check (AGAIN_PLAIN = 2  and now_plain = 2,           "as has one which is defined again with no '#undef', which is a warning");
      check (    String'(interfaces.C.Strings.Value (AGAIN_TEXT)) = "second"
             and String'(interfaces.C.Strings.Value (AGAIN_TEXT)) = interfaces.C.Strings.Value (now_text),
                                                             "and one whose value is a string");
      check (AGAIN_SCALED = 21 and now_scaled = 21,        "a macro with parameters is expanded as its later definition");
      check (AGAIN_THRICE = 3  and now_thrice = 3,         "the third definition of three holds, which is on two lines");
      check (AGAIN_SAME   = 5  and now_same   = 5,         "a macro which is defined the same again is one constant");
      check (    AGAIN_NAMED = again_second
             and Again'Enum_Rep (AGAIN_NAMED) = now_named, "one whose value is a name has the name of its last definition");
      check (again_later = 1,                                "and a conditional is worked out with the later definitions");
   end defined_Again;

   --  A constant has the value which its macro has for a program which includes the header: that which the macros of
   --  the end of the header give it. (Until 2026-12-18 it was worked out where its definition stands: 'LATE_NEXT'
   --  was 2, and 'EVERY_FLAG', 'LATE_TEXT' and 'LATE_AREA' were no constants.)
   --
   named_before_defined :
   begin
      check (LATE_NEXT = 6 and now_next = 6,               "a constant which names a macro that is defined again has the value which a program has");
      check (LATE_CHAIN = 6 and now_chain = 6,             "as has one which names that constant");
      check (EVERY_FLAG = 3 and now_flags = 3,             "a constant which names macros that are defined after it is a constant");
      check (    String'(interfaces.C.Strings.Value (LATE_TEXT)) = "late"
             and String'(interfaces.C.Strings.Value (LATE_TEXT)) = interfaces.C.Strings.Value (now_late),
                                                             "and one which names a string that is defined after it");
      check (LATE_AREA = 9 and now_area = 9,               "and one which calls a macro that is defined after it");
      check (KEPT_MASK = 16 and then_mask = 16,            "a constant which names a macro that is taken away after it is as its place gave it");
      check (KEPT_VOLUME = 8 and then_volume = 8,          "and so is one which calls a macro that is taken away");
   end named_before_defined;

   defines_of_Names_with_a_Scope :
   begin
      --  '#define SCOPED_FAVOURITE Scoped_hue::Navy'. (Until 2026-12-18 the preprocessor of the core handed on a
      --  macro of names with no '::' alone: none of these ten was a constant, and nothing was said.)
      --
      check (         scoped_hue_number (SCOPED_FAVOURITE) = scoped_as_C_has (0)
             and then scoped_hue_number (SCOPED_FAVOURITE) = 2,       "a macro which names a literal through its enumeration is a constant of that enumeration");
      check (scoped_hue_number (SCOPED_BRACKETED) = scoped_as_C_has (1),
                                                                      "and so is one which names it within brackets");
      check (         scoped_sheen_number (SCOPED_SHINE) = scoped_as_C_has (2)
             and then scoped_sheen_number (SCOPED_SHINE) = 1,         "one which names a literal through its namespace is of the enumeration of that namespace");
      check (         scoped_coat_number (SCOPED_COVER) = scoped_as_C_has (3)
             and then scoped_coat_number (SCOPED_COVER) = 9,          "and through its namespace and its enumeration");
      check (         scoped_kind_number (SCOPED_KIND) = scoped_as_C_has (4)
             and then scoped_kind_number (SCOPED_KIND) = 1,           "one which names a literal through its class is of the enumeration of that class");
      check (scoped_edge_number (SCOPED_EDGE) = scoped_as_C_has (5),  "and through its class and its enumeration");
      check (         SCOPED_MOST'Enum_Rep = 12
             and then scoped_as_C_has (6) = 12,                       "a literal of an enumeration of a class which has no name is of that enumeration");
      check (         SCOPED_SUM = 8
             and then scoped_as_C_has (7) = 8,                        "an expression of constants which are named through their scopes is a number");
      check (         SCOPED_NEXT = 2
             and then scoped_as_C_has (8) = 2,                        "and so is one of a literal which is named so");
      check (         SCOPED_THROUGH = 1
             and then scoped_as_C_has (9) = 1,                        "and a literal which is named through an enumeration that is no scope");
   end defines_of_Names_with_a_Scope;

   guards_of_the_Preprocessor :
   begin
      --  The second operand of a '&&' whose first is zero, and of a '||' whose first is not, is not worked out: a
      --  division by zero within it is no error. (Until 2026-12-18 the core worked both operands out, refused each
      --  of these with warning 202, and took it for false: the first and the third were 0, which the compiler has
      --  as 1.)
      --
      check (A_GUARD_BY_OR = 1 and A_GUARD_BY_OR = guards_as_the_compiler_has (0),
                                                                      "a '||' whose first operand holds guards a division by zero");
      check (A_GUARD_BY_AND = 0 and A_GUARD_BY_AND = guards_as_the_compiler_has (1),
                                                                      "and so does a '&&' whose first does not");
      check (A_GUARD_AMONG_OTHERS = 1 and A_GUARD_AMONG_OTHERS = guards_as_the_compiler_has (2),
                                                                      "among other operators, and after a conditional");
   end guards_of_the_Preprocessor;

   shifts_beyond_the_Bits :
   begin
      --  A shift by a count which is not within the bits of the value is done as the preprocessor of GCC does it: a
      --  negative count is a shift the other way. (Until 2026-12-18 the core took such a count for one beyond the
      --  bits, and each of these was 0, which the compiler has as 1.)
      --
      check (A_SHIFT_THE_OTHER_WAY = 1 and A_SHIFT_THE_OTHER_WAY = shifts_as_the_compiler_has (0),
                                                                      "a shift by a negative count is a shift the other way, as the compiler has it");
      check (A_SHIFT_BEYOND_THE_BITS = 1 and A_SHIFT_BEYOND_THE_BITS = shifts_as_the_compiler_has (1),
                                                                      "and one beyond the bits leaves nothing of the value but its sign");
   end shifts_beyond_the_Bits;

   characters_of_the_Preprocessor :
   begin
      --  A conditional with a character constant. (Until 2026-12-18 the core refused each, with warning 202, and took
      --  it for false: each of these was 0, which the compiler has as 1 here.) Whether a 'char' and a 'wchar_t' have
      --  a sign is of the machine, so the second and the fourth are held against the compiler alone.
      --
      check (A_CHARACTER_IS_A_NUMBER = 1 and A_CHARACTER_IS_A_NUMBER = characters_as_the_compiler_has (0),
                                                                      "a character of a conditional is its number, as the compiler has it");
      check (A_CHARACTER_HAS_A_SIGN = characters_as_the_compiler_has (1),
                                                                      "one whose byte is beyond 127 is negative where the compiler has it so");
      check (A_PREFIX_GIVES_THE_TYPE = 1 and A_PREFIX_GIVES_THE_TYPE = characters_as_the_compiler_has (2),
                                                                      "one with a prefix is the number of its character, and is unsigned after 'u' and 'U'");
      check (A_WIDE_CHARACTER_HAS_A_SIGN = characters_as_the_compiler_has (3),
                                                                      "and a wide one has a sign where the compiler has it so");
   end characters_of_the_Preprocessor;

   escapes_of_all_their_Bits :
   begin
      --  A hexadecimal escape of a wide character whose number has its highest bit set is kept whole. (Until
      --  2026-12-18 the scanner of the core kept its last byte alone: the conditional was 0, which the compiler has
      --  as 1, and 'A_WIDE_EDGE' was bound as the character of position 0. It is left out now, with a warning which
      --  the case expects, as Ada has no character of that position.)
      --
      check (AN_ESCAPE_OF_ALL_ITS_BITS = 1 and AN_ESCAPE_OF_ALL_ITS_BITS = escapes_as_the_compiler_has (0),
                                                                      "a hexadecimal escape whose highest bit is set is kept whole, as the compiler has it");
      check (escapes_as_the_compiler_has (1) = 1,                     "and the compiler has the constant of one as that number");
   end escapes_of_all_their_Bits;

   commas_of_the_Preprocessor :
   begin
      --  A conditional with the comma operator has the value of what follows the comma. (Until 2026-12-18 the core
      --  refused each, with warning 202, and took it for false: the first was 0, which the compiler has as 1.)
      --
      check (A_COMMA_GIVES_WHAT_FOLLOWS = 1 and A_COMMA_GIVES_WHAT_FOLLOWS = commas_as_the_compiler_has (0),
                                                                      "a comma of a conditional gives what follows it, as the compiler has it");
      check (A_COMMA_WITH_NO_BRACKETS = 0 and A_COMMA_WITH_NO_BRACKETS = commas_as_the_compiler_has (1),
                                                                      "and so does one with no brackets");
   end commas_of_the_Preprocessor;

   constants_of_Arrays_of_no_Length :
   begin
      --  A constant of a typedef of an array of no length, held against what C++ has of it. (Until 2026-12-19 each was
      --  left out, and the member of a class was imported with no bounds which are known.)
      --
      check (    nl_plain 'Length = nl_count (0)
             and nl_steps 'Length = nl_count (1)
             and nl_inline'Length = nl_count (2)
             and (for all i in nl_plain 'Range => double (nl_plain  (i)) = nl_item (0, int (i)))
             and (for all i in nl_steps 'Range => double (nl_steps  (i)) = nl_item (1, int (i)))
             and (for all i in nl_inline'Range => double (nl_inline (i)) = nl_item (2, int (i))),
                                                                      "a constant of a typedef of an array of no length takes the length of its value, be it 'const' or 'constexpr'");
      check (    nl_halves'Length = nl_count (3)
             and (for all i in nl_halves'Range => nl_halves (i) = nl_item (3, int (i))),
                                                                      "and so does one of an alias");
      check (    nl_shorts'Length = nl_count (4)
             and (for all i in nl_shorts'Range => double (nl_shorts (i)) = nl_item (4, int (i))),
                                                                      "and one of a namespace");
      check (    Nl_holder.table'Length = nl_count (5)
             and Nl_holder.other'Length = nl_count (6)
             and (for all i in Nl_holder.table'Range => double (Nl_holder.table (i)) = nl_item (5, int (i)))
             and (for all i in Nl_holder.other'Range => double (Nl_holder.other (i)) = nl_item (6, int (i))),
                                                                      "and a constant member of a class, of a typedef of its own or of another");
   end constants_of_Arrays_of_no_Length;

   arrays_whose_Typedef_is_of_Constants :
   begin
      --  An array whose typedef has its elements constant, held against what C++ has of it. (Until 2026-12-19 the first
      --  five were imported by symbols which no object has, so that this did not link.)
      --
      check (    (for all i in ce_two'Range => double (ce_two (i)) = ce_item (0, int (i)))
             and (for all i in ce_rows'Range => (for all j in ce_rows (i)'Range => double (ce_rows (i) (j)) = ce_item (2, int (i * 3 + j))))
             and (for all i in ce_reals'Range => ce_reals (i) = ce_item (3, int (i))),
                                                                      "an array whose typedef has its elements constant has its value, and so has one of such rows");
      check (    ce_three'Length = ce_three_count
             and (for all i in ce_three'Range => double (ce_three (i)) = ce_item (1, int (i))),
                                                                      "and one whose typedef gives no length");
      check ((for all i in ce_shorts'Range => double (ce_shorts (i)) = ce_item (5, int (i))),
                                                                      "and one of a namespace");
      check ((for all i in ce_shared'Range => double (ce_shared (i)) = ce_item (4, int (i))),
                                                                      "one which is 'extern' is read by its symbol");
      check (    (for all i in Ce_holder.table 'Range => double (Ce_holder.table  (i)) = ce_item (6, int (i)))
             and (for all i in Ce_holder.within'Range => double (Ce_holder.within (i)) = ce_item (7, int (i))),
                                                                      "a member of a class which has its value there is given it");
      check ((for all i in Ce_holder.declared'Range => double (Ce_holder.declared (i)) = ce_item (8, int (i))),
                                                                      "and one which is declared alone is read by its symbol");
   end arrays_whose_Typedef_is_of_Constants;

   constants_which_are_inline :
   declare
      use type swig.void_ptr;

      function Sum (the_Point : in Iv_point.Item) return int is (100 * the_Point.x + the_Point.y);
   begin
      --  A constant which is 'inline', and whose value is not worked out, is imported by its symbol. (Until 2026-12-19
      --  each was left out, with warning 861.)
      --
      check (    Sum (iv_origin) = 102 and Sum (iv_origin) = iv_sum (0)
             and Sum (iv_unit)   = 304 and Sum (iv_unit)   = iv_sum (1)
             and Sum (iv_braced) = 506 and Sum (iv_braced) = iv_sum (2),
                                                                      "a constant structure which is 'inline' is read by its symbol, be it 'constexpr', or with no equals sign");
      check (    Sum (iv_corners (0)) = iv_sum (3)
             and Sum (iv_corners (1)) = iv_sum (4)
             and Sum (iv_ends    (0)) = iv_sum (5)
             and Sum (iv_ends    (1)) = iv_sum (6),
                                                                      "and so is an array of them, and one of a typedef");
      check (    interfaces.C.Strings.Value (iv_words (0)) = String'("one")
             and interfaces.C.Strings.Value (iv_words (1)) = String'("two"),
                                                                      "and one of pointers to text");
      check (Sum (iv_within) = iv_sum (7),                            "and one of a namespace");
      check (    iv_place (0) = iv_origin 'Address
             and iv_place (1) = iv_corners'Address,                   "each is the object which C++ has");

      iv_tally := iv_tally + 2;
      check (    Sum (iv_shared) = iv_sum (8)
             and iv_tallied      = 42
             and iv_place (2)    = iv_tally'Address,                  "and those of an 'extern ""C""' have their symbols too, a variable among them");
      check (iv_next (1) = 2 and iv_sum (9) = 1920 and iv_sum (10) = 2122,
                                                                      "what follows an 'inline' function is not taken for 'inline'");
   end constants_which_are_inline;

   constants_in_the_Braces_of_an_extern_C :
   begin
      --  The braces of an 'extern "C"' give a constant no symbol. (Until 2026-12-19 the first five of these were imported
      --  by names which no object has, so that this did not link.)
      --
      check (    (for all i in xc_sizes'Range => xc_sizes (i) = xc_item (0, int (i)))
             and (for all i in xc_ends 'Range => xc_ends  (i) = xc_item (4, int (i))),
                                                                      "an array of constants in the braces of an 'extern ""C""' has its value, and one of a typedef");
      check (    (for all i in xc_steps'Range => xc_steps (i) = xc_item (1, int (i)))
             and xc_limit = xc_item (2, 0),                           "and so has what is 'constexpr' there");
      check (    xc_name'Length = 4
             and (for all i in xc_name'Range => char'Pos (xc_name (i)) = xc_item (3, int (i))),
                                                                      "and a text");
      check (xc_next = 9 and xc_next = xc_item (5, 0),                "and a number which the wrapper gives");
      check (    (for all i in xc_ticks'Range => xc_ticks (i) = xc_item (6, int (i)))
             and xc_far.x = xc_item (7, 0) and xc_far.y = xc_item (7, 1)
             and (for all i in xc_fars 'Range => xc_fars (i) = xc_item (8, int (i))),
                                                                      "one which is volatile, or 'extern' itself, is read by its symbol");
      xc_tally := xc_tally + 1;
      check (    xc_item (9, 0) = 17
             and xc_alone.x = xc_item (10, 0) and xc_alone.y = xc_item (10, 1),
                                                                      "and so are a variable, and a constant which is 'extern ""C""' with no braces");
      check (xc_item (11, 0) = 10 and xc_item (11, 1) = 11,           "and a structure, which is left out, is one of the header alone");
   end constants_in_the_Braces_of_an_extern_C;

   variables_which_are_auto :
   declare
      use type constants.Ca_tint;
   begin
      check (ca_limit = 5 and ca_limit = ca_item (0) and ca_ratio = 2.5 and ca_item (1) = 25,
                                                                      "a number which is 'const auto', or 'auto const', has its value");
      check (    String'(interfaces.C.Strings.Value (ca_name)) = "auto"
             and ca_item (3) = interfaces.C.char'Pos (ca_letter),     "and so have a text, and a character which is 'constexpr' too");
      check (ca_shade = constants.ca_blue and ca_item (4) = 1,                  "and a literal of an enumeration");
      check (ca_next = 6 and ca_next = ca_item (5) and ca_depth = 11 and ca_depth = ca_item (6),
                                                                      "and an expression, and one of a namespace");
      check (    Ca_holder.ca_least = 1 and Ca_holder.ca_most = 10
             and ca_item (7) = 110,                                   "and a static member");
      check (    ca_near.x = 8 and ca_near.y = 9
             and ca_first.all = 4 and ca_call (21) = 42,              "one which has the type of a structure, an array or a function is that, or a pointer to it");
      ca_base := 70;
      check (ca_seen.all = 70 and ca_item (9) = 70,                   "a reference is to what it names");
      ca_second.all := 40;
      ca_copy       := 50;
      check (    ca_item (10) = 40 and ca_sizes (0) = 40
             and ca_item (11) = 50,                                   "one which is 'auto' alone is a variable of its own type, and a copy of a constant is no constant");
      check (ca_after = 12 and ca_after = ca_item (13),               "and what follows one whose type is not deduced is read");
   end variables_which_are_auto;

   constants_which_are_volatile :
   declare
      use type constants.Vn_tint,
               swig.void_ptr;
   begin
      check (    vn_ticks = 5 and vn_place (0) = vn_ticks'Address
             and vn_ratio = 2.5 and vn_place (1) = vn_ratio'Address,  "a number which is volatile is read from the object itself");
      check (    int (vn_reg) = 6 and vn_place (2) = vn_reg'Address
             and vn_fixed     = 7 and vn_place (3) = vn_fixed'Address
             and vn_shared    = 8 and vn_place (4) = vn_shared'Address,
                                                                      "and so is one of a typedef, one which is 'constexpr', and one which is 'inline'");
      check (    interfaces.C.char'Pos (vn_letter) = 118 and vn_place (5) = vn_letter'Address
             and vn_shade = constants.vn_blue            and vn_place (6) = vn_shade'Address,
                                                                      "and a character, and a literal of an enumeration");
      check (    String'(interfaces.C.Strings.Value (vn_name)) = "volatile"
             and vn_place (7) = vn_name'Address,                      "and a text");
      check (vn_depth = 9 and vn_place (8) = vn_depth'Address,        "and one of a namespace");
      check (    Vn_holder.vn_most = 10 and vn_place (9)  = Vn_holder.vn_most'Address
             and Boolean (Vn_holder.vn_is_on)
                                        and vn_place (10) = Vn_holder.vn_is_on'Address
             and Vn_holder.vn_steps (1) = 12
                                        and vn_place (11) = Vn_holder.vn_steps'Address,
                                                                      "and static members");
      vn_held_int := 15;
      check (    vn_size_of_short = 2 and vn_place (12) = vn_size_of_short'Address
             and vn_held_int = 15     and vn_place (13) = vn_held_int'Address,
                                                                      "and an instance of a variable template, one which is no constant too");
      check (vn_own = 13 and vn_next = 6,                             "one which is 'static' has its value, and one which names another has it from C++");
   end constants_which_are_volatile;

   finish;
end Tester;
