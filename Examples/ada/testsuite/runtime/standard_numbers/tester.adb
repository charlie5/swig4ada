with
     standard_numbers.Binding,
     standard_numbers.counter,
     standard_numbers.outer_record,
     standard_numbers.byte_record,
     standard_numbers.null_arg,
     standard_numbers.null_record,
     standard_numbers.Packet,
     standard_numbers.Gauge,
     standard_numbers.Dial,
     standard_numbers.Passage,

     Tallies,

     swig.Pointers,
     swig.std_Strings,
     interfaces.C,
     system,

     Checks;


procedure Tester
--
--  The numbers of the C library as a header of C++ names them, in the namespace 'std' ('std::size_t', 'std::int32_t'),
--  and the integers of the size of an address. Each is the number itself, which a function takes and returns by
--  value. (Until 2026-12-11 the core knew no such type, and the function of the wrapper took a pointer to it where
--  Ada gave the number, so that the function read through the number as an address; 'intptr_t' and 'uintptr_t'
--  were so by their names of C too. A typedef of one was a structure which is declared and not defined, and so was
--  the type from then on: a member of it had no size, and a constant of it no value. Found by a tester of this
--  suite, whose helper took a 'std::size_t'.)
--
is
   use standard_numbers,
       standard_numbers.Binding,
       interfaces,
       Checks;

   use type C.int,
            C.size_t,
            C.ptrdiff_t,
            C.long,
            swig.intptr_t,
            swig.uintptr_t,
            swig.size_t_Array;

begin
   named_in_the_Namespace :
   begin
      check (next_size_t    (C.size_t'Last - 1)                     = C.size_t'Last,              "a function takes a 'std::size_t' by value and returns one");
      check (sum_size_t     (4_000_000_000, 5_000_000_000)          = 9_000_000_000,              "two of them, the second constant");

      check (next_ptrdiff_t (-5_000_000_001)                        = -5_000_000_000,             "a 'std::ptrdiff_t'");
      check (sum_ptrdiff_t  (C.ptrdiff_t'First, C.ptrdiff_t'Last)   = -1,                         "two of them");

      check (next_int8_t    (-128)                                  = -127,                       "a 'std::int8_t'");
      check (sum_int8_t     (100, -120)                             = -20,                        "two of them");

      check (next_int16_t   (-32_768)                               = -32_767,                    "a 'std::int16_t'");
      check (sum_int16_t    (30_000, -31_000)                       = -1_000,                     "two of them");

      check (next_int32_t   (Integer_32'First)                      = Integer_32'First + 1,       "a 'std::int32_t'");
      check (sum_int32_t    (2_000_000_000, -2_000_000_001)         = -1,                         "two of them");

      check (next_int64_t   (Integer_64'First)                      = Integer_64'First + 1,       "a 'std::int64_t'");
      check (sum_int64_t    (Integer_64'Last, Integer_64'First)     = -1,                         "two of them");

      check (next_uint8_t   (254)                                   = 255,                        "a 'std::uint8_t'");
      check (sum_uint8_t    (200, 55)                               = 255,                        "two of them");

      check (next_uint16_t  (65_534)                                = 65_535,                     "a 'std::uint16_t'");
      check (sum_uint16_t   (65_000, 535)                           = 65_535,                     "two of them");

      check (next_uint32_t  (16#FFFF_FFFE#)                         = 16#FFFF_FFFF#,              "a 'std::uint32_t'");
      check (sum_uint32_t   (4_000_000_000, 294_967_295)            = 16#FFFF_FFFF#,              "two of them");

      check (next_uint64_t  (16#FFFF_FFFF_FFFF_FFFE#)               = 16#FFFF_FFFF_FFFF_FFFF#,    "a 'std::uint64_t'");
      check (sum_uint64_t   (2 ** 63, 2 ** 63 - 1)                  = 16#FFFF_FFFF_FFFF_FFFF#,    "two of them");

      check (next_intptr_t  (swig.intptr_t'Last - 1)                = swig.intptr_t'Last,         "a 'std::intptr_t'");
      check (sum_intptr_t   (swig.intptr_t'First, swig.intptr_t'Last) = -1,                       "two of them");

      check (next_uintptr_t (swig.uintptr_t'Last - 1)               = swig.uintptr_t'Last,        "a 'std::uintptr_t'");
      check (sum_uintptr_t  (2 ** 63, 2 ** 63 - 1)                  = swig.uintptr_t'Last,        "two of them");
   end named_in_the_Namespace;

   of_the_Size_of_an_Address :
   declare
      the_Pair  : aliased swig.int_Array := [42, 77];
      the_First : constant swig.intptr_t := address_of (the_Pair (0)'unchecked_Access);
   begin
      check (read_at (the_First) = 42,                              "an 'intptr_t' is taken and returned by value, and holds an address whole");
      check (read_at (moved_by (the_First, by => C.int'Size / 8)) = 77,
                                                                    "two of them");
      check (masked (16#FFFF_0000_FFFF_0000#, by => 16#0000_FFFF_FFFF_0000#) = 16#0000_0000_FFFF_0000#,
                                                                    "and two of 'uintptr_t'");
   end of_the_Size_of_an_Address;

   named_otherwise :
   begin
      check (rounded (13) = 16,                                     "a 'size_t' which is named from the outermost scope");
      check (a_day_after (1_000_000) = 1_086_400,                   "a type which a file of the library declares, named in 'std'");
   end named_otherwise;

   through_a_Typedef :
   begin
      check (         count_t 'Last = C.size_t'Last
             and then level_t 'Last = Integer_32'Last
             and then depth_t 'Last = Integer_32'Last
             and then port_t  'Last = Unsigned_16'Last
             and then handle_t'Last = swig.intptr_t'Last,           "a typedef of one is the number, and so is a typedef of that");

      check (doubled (21) = 42,                                     "a function takes and returns one by value");
      check (deeper (-5, by => -3) = -8,                            "one of a typedef of a typedef, beside one of the typedef");
      check (padded (5) = 8,                                        "one which a namespace has by a using declaration");
      check (next_port (65_534) = 65_535,                           "one of a typedef of a namespace");
      check (offset (1_000, by => -1_001) = -1,                     "and one of an address, beside a 'std::ptrdiff_t'");
   end through_a_Typedef;

   in_other_Forms :
   begin
      check (         clamped (25)             = 10
             and then clamped (25, most => 20) = 20
             and then clamped (3)              = 3,                 "one which is constant, and one with a default");
      check (         bits (Integer_16'(1)) = 16
             and then bits (Integer_64'(1)) = 64,                   "two forms which differ in the type alone are told apart");
   end in_other_Forms;

   by_an_Address :
   declare
      use type swig.Pointers.int32_t_Pointer;

      the_Count  : aliased C.size_t          := 41;
      the_Low    : aliased Integer_32        := -7;
      the_High   : aliased Integer_32        := 7;
      the_Values : aliased swig.size_t_Array := [5_000_000_000, 20, 22];
   begin
      bump (the_Count'unchecked_Access);
      check (the_Count = 42,                                        "C++ writes a 'std::size_t' of the caller through a reference");
      check (read (the_Count'unchecked_Access) = 42,                "and reads one through a constant reference");
      check (larger (the_Low'unchecked_Access, the_High'unchecked_Access) = the_High'unchecked_Access,
                                                                    "a pointer to a 'std::int32_t' is taken and returned");
      check (held.all = -5_000_000_000,                             "a reference to a 'std::int64_t' is returned");
      check (total (the_Values (0)'unchecked_Access, count => 3) = 5_000_000_042,
                                                                    "an array of 'std::size_t' is read, with its length by value");
   end by_an_Address;

   given_to_Cpp :
   begin
      check (sized (Tallies.tripled'Access, 14) = 42,               "C++ calls a function of Ada with a 'std::size_t', by value");
   end given_to_Cpp;

   constants :
   begin
      check (most_pages = 4_096,                                    "a constant 'std::size_t' has its value");
      check (far_above  = 5_000_000_000,                            "one of 'std::int64_t'");
      check (far_below  = -5_000_000_000,                           "one which is below zero, and is written by its position");
      check (just_before = -1,                                      "as is one of 'std::intptr_t'");
      check (top_bit    = 128,                                      "and one of 'std::uint8_t'");
   end constants;

   of_a_Class :
   declare
      the_Counter : aliased counter.Item := counter.construct (from => 40, by => 3);
      the_Other   : aliased counter.Item := counter.construct (from => 9);
   begin
      check (         the_Counter.count = 40
             and then the_Counter.step  = 3
             and then the_Counter.mark  = 0,                        "a constructor takes them by value, and the members are in their places");
      check (         the_Other.count = 9
             and then the_Other.step  = 1,                          "one with a default");

      check (counter.add (the_Counter'Access, more => 2) = 42,      "a member function takes and returns a 'std::size_t'");
      check (counter.ahead (the_Counter'Access, steps => 2) = 48,   "a constant one takes a 'std::uint8_t'");

      counter.mark_at (the_Counter, -77);
      check (the_Counter.mark = -77,                                "one takes a 'std::intptr_t'");

      check (counter.packed (16#ABCD#, 16#1234#) = 16#ABCD_1234#,   "a static one takes two of 'std::uint16_t'");

      check (counter.scaled (the_Counter'Access, by => 2) = 84,     "a virtual one is called through the vtable");
      check (counter.placed (the_Counter'Access, from => -5_000_000_000, the_at => 12) = -4_999_999_988,
                                                                    "a second, which takes a 'std::int64_t' and an 'intptr_t'");
      check (counter.through (the_Counter'Access, by => 3) = 126,   "and C++ calls the first itself");

      counter.destruct_0 (the_Counter);
      counter.destruct_0 (the_Other);
   end of_a_Class;

   of_a_Type_of_Ada :
   declare
      the_Tally : aliased Tallies.Item := (counter.construct (from => 5) with Calls => 0);
   begin
      check (         counter.through (the_Tally'Access, by => 4) = 9
             and then the_Tally.Calls = 1,                          "C++ calls an override of Ada with a 'std::size_t', by value");
      check (         counter.along (the_Tally'Access, from => -5_000_000_000, the_at => 12) = -5_000_000_012
             and then the_Tally.Calls = 2,                          "and one with a 'std::int64_t' and an 'intptr_t'");

      counter.destruct_0 (counter.Item (the_Tally));
   end of_a_Type_of_Ada;

   named_from_the_outermost_Scope :     -- '::std::size_t', as the headers of some libraries write every name.
   declare
      use type swig.Pointers.int32_t_Pointer;

      the_Count  : aliased C.size_t          := 40;
      the_Low    : aliased Integer_32        := -7;
      the_High   : aliased Integer_32        := 7;
      the_Values : aliased swig.size_t_Array := [5_000_000_000, 20, 22];
      the_Record : aliased outer_record.Item;
   begin
      check (outer_next_size_t    (C.size_t'Last - 1)                  = C.size_t'Last,             "a function takes a '::std::size_t' by value and returns one");
      check (outer_sum_size_t     (4_000_000_000, 5_000_000_000)       = 9_000_000_000,             "two of them, the second constant");
      check (outer_next_ptrdiff_t (-5_000_000_001)                     = -5_000_000_000,            "a '::std::ptrdiff_t'");
      check (outer_sum_int8_t     (100, -120)                          = -20,                       "a '::std::int8_t'");
      check (outer_next_int16_t   (-32_768)                            = -32_767,                   "a '::std::int16_t'");
      check (outer_sum_int32_t    (2_000_000_000, -2_000_000_001)      = -1,                        "a '::std::int32_t'");
      check (outer_next_int64_t   (Integer_64'First)                   = Integer_64'First + 1,      "a '::std::int64_t'");
      check (outer_sum_uint8_t    (200, 55)                            = 255,                       "a '::std::uint8_t'");
      check (outer_next_uint16_t  (65_534)                             = 65_535,                    "a '::std::uint16_t'");
      check (outer_sum_uint32_t   (4_000_000_000, 294_967_295)         = 16#FFFF_FFFF#,             "a '::std::uint32_t'");
      check (outer_next_uint64_t  (16#FFFF_FFFF_FFFF_FFFE#)            = 16#FFFF_FFFF_FFFF_FFFF#,   "a '::std::uint64_t'");
      check (outer_sum_intptr_t   (swig.intptr_t'First, swig.intptr_t'Last) = -1,                   "a '::std::intptr_t'");
      check (outer_next_uintptr_t (swig.uintptr_t'Last - 1)            = swig.uintptr_t'Last,       "and a '::std::uintptr_t'");

      outer_bump (the_Count'unchecked_Access);
      check (the_Count = 42,                                        "C++ writes one of the caller through a reference");
      check (outer_read (the_Count'unchecked_Access) = 42,          "and reads one through a constant reference");
      check (outer_larger (the_Low'unchecked_Access, the_High'unchecked_Access) = the_High'unchecked_Access,
                                                                    "a pointer to one is taken and returned");
      check (outer_total (the_Values (0)'unchecked_Access, count => 3) = 5_000_000_042,
                                                                    "an array of them is read, with its length by value");
      check (         outer_clamped (25)             = 10
             and then outer_clamped (25, most => 20) = 20,          "one which is constant, and one with a default");

      check (         outer_port_t 'Last = Unsigned_16'Last
             and then outer_count_t'Last = C.size_t'Last
             and then outer_plain_t'Last = C.size_t'Last
             and then outer_door_t 'Last = Unsigned_16'Last,        "a typedef of one is the number, and so is one of '::size_t', and a typedef of that");
      check (outer_next_port (65_534) = 65_535,                     "a function takes and returns one by value");
      check (outer_doubled (5_000_000_000) = 10_000_000_000,        "one of a '::std::size_t'");
      check (outer_halved (10_000_000_000) = 5_000_000_000,         "one of a '::size_t'");
      check (outer_next_door (65_533) = 65_535,                     "and one of a typedef of the typedef");

      check (         outer_small'Size = 8 * size_of_outer_small
             and then outer_small'Size = 8,                         "an enumeration over a '::std::uint8_t' is of one byte");
      check (         outer_wide'Size = 8 * size_of_outer_wide
             and then outer_wide'Size = 64,                         "and one over a '::std::uint64_t' of eight");
      check (other_small (small_low) = small_high,                  "the first is taken and returned");
      check (         other_wide (wide_low)  = wide_high
             and then other_wide (wide_high) = wide_low,            "and the second at its width");

      check (outer_pages = 4_096,                                   "a constant '::std::size_t' has its value");
      check (outer_below = -5_000_000_000,                          "one of '::std::int64_t', below zero");
      check (outer_twice = 8_192,                                   "one which is worked out from another");
      check (outer_cast = value_of_outer_cast and outer_cast = 44,  "a cast to a '::std::uint8_t' wraps the value, which is 44 and not 300");
      check (outer_static = value_of_outer_static,                  "so does one which is named");
      check (outer_size = 2,                                        "the size of a '::std::int16_t' is two");
      check (outer_port = 8_080,                                    "a constant of a typedef of one has its value");

      outer_fill (the_Record'unchecked_Access);
      check (         the_Record.count = 5_000_000_000
             and then the_Record.flag  = 200
             and then the_Record.level = -7
             and then the_Record.marks = [1, 2, 3]
             and then the_Record.small = small_high
             and then the_Record.port  = 443,                       "the members of a structure are in their places");
      check (the_Record.link.all = 5_000_000_000,                   "one which is a pointer to a '::std::size_t' points to it");
      check (outer_linked (the_Record'unchecked_Access) = 5_000_000_000,
                                                                    "which C++ reads");
      check (outer_record.Item'Size = 8 * size_of_outer_record,     "and the record is of the size of its structure");
   end named_from_the_outermost_Scope;

   --  The byte of C++17 is an 'unsigned char'. (Until 2026-12-18 it was a type which is not known.)
   --
   the_Byte_of_cpp17 :
   declare
      use type C.unsigned_char,
               swig.unsigned_char_Array;

      the_Bytes  : aliased swig.unsigned_char_Array := [10, 20, 30, 40];
      the_Low    : aliased C.unsigned_char        := 7;
      the_High   : aliased C.unsigned_char        := 250;
      the_Record : aliased byte_record.Item       := (first => 200,
                                                      rest  => [1, 2, 3],
                                                      count => 4,
                                                      held  => the_High'unchecked_Access);
   begin
      check (byte_bumped (254) = 255,                               "a 'std::byte' is taken and returned by value, as an 'unsigned char'");
      check (         byte_first (the_Record'unchecked_Access) = 200
             and then byte_rest  (the_Record'unchecked_Access) = 6
             and then byte_held  (the_Record'unchecked_Access) = 250,
                                                                    "a member of one, an array of them and a pointer to one are where C++ has them");
      check (byte_record.Item'Size = 8 * size_of_byte_record,       "and the record is of the size of its structure");
      check (byte_sum (the_Bytes (0)'unchecked_Access, 4) = 100,    "a pointer to constant bytes is taken");

      byte_fill (the_Bytes (0)'unchecked_Access, 4, 9);
      check (the_Bytes = [9, 9, 9, 9],                              "and C++ writes through a pointer to bytes");
      check (byte_widest (the_Low'unchecked_Access, the_High'unchecked_Access).all = 250,
                                                                    "a reference to a constant byte is taken and returned");
      check (octet_halved (200) = 100,                              "and a typedef of the byte is the number too");
   end the_Byte_of_cpp17;

   --  The type of the null pointer is an address. (Until 2026-12-18 it was a type which is not known.)
   --
   the_Type_of_the_null_Pointer :
   declare
      use type system.Address;

      the_Arg    : aliased null_arg   .Item := null_arg.construct (system.null_Address);
      the_Record : aliased null_record.Item := (tag     => 'n',
                                                nothing => system.null_Address,
                                                count   => 5);
   begin
      check (the_Arg.kind = 1,                                      "a constructor which takes a 'std::nullptr_t' is bound, and is the one which is called");
      check (         null_taken (system.null_Address) = 7
             and then null_taken (the_Record'Address)  = 7,         "C++ is given the null pointer, whatever address Ada gives");
      check (null_given = system.null_Address,                      "and one which is returned is the null address");
      check (         null_record.Item'Size = 8 * size_of_null_record
             and then null_count (the_Record'unchecked_Access) = 5, "and a record with a member of one is of the size of its structure");
   end the_Type_of_the_null_Pointer;

   --  A name which a 'using' declaration brings into a namespace is the type which it names in 'std'. (Until
   --  2026-12-18 the wrapper of this did not compile, and what was declared with the string, the byte or the type of
   --  the null pointer was left out, with a warning.)
   --
   names_which_a_using_Declaration_brings_in :
   declare
      use swig.std_Strings;
      use type interfaces.Unsigned_8,
               interfaces.Integer_64,
               interfaces.C.unsigned_char,
               swig.Pointers.uint8_t_Pointer;

      the_Greeting : aliased std_String;
      the_Bytes    : aliased swig.uint8_t_Array := [1, 2, 3];
      the_Packet   : aliased Packet.Item;
   begin
      check (low_bits (16#a5#) = 16#05#,                            "a byte which a namespace has by a using declaration is taken and returned by value");
      check (of_null (system.null_Address) = 7,                     "and so is the type of the null pointer");

      greeting (Result => the_Greeting'unchecked_Access);
      check (         to_Ada (the_Greeting) = "hello"
             and then length_of (the_Greeting'unchecked_Access) = 5,
                                                                    "a string which a namespace has so is returned and taken");
      destruct (the_Greeting);

      check (         next_octet (41) = 42
             and then twice_over (21) = 42,                         "a typedef of a number which is brought in, and a number of 64 bits");
      check (skipped (the_Bytes (0)'unchecked_Access, 2) = the_Bytes (2)'unchecked_Access,
                                                                    "and a pointer to one");

      label_packet (the_Packet'unchecked_Access);
      check (         Packet.Item'Size = 8 * size_of_packet
             and then the_Packet.stamp = 99
             and then the_Packet.hops  = 3
             and then to_Ada (the_Packet.label) = "pkt"
             and then to_Ada (Packet.name (the_Packet).all) = "pkt",
                                                                    "a class with a member of each is laid out as C++ has it");
   end names_which_a_using_Declaration_brings_in;


   --  The real numbers which C names by their size ('_Float32', '_Float64', '_Float32x' and '_Float64x'), each of
   --  which is the number of C that it is laid out and passed as. (Until 2026-12-18 they were types which are not
   --  known, and what named one was left out.)
   --
   real_numbers_which_are_named_by_their_Size:
   declare
      use type C.c_float,
               C.double,
               C.long_double,
               C.char,
               swig.double_Array;

      the_Values : aliased swig.double_Array := [1.5, 2.5, 3.0];
      the_Real   : aliased C.c_float         := 5.0;
      the_Gauge  : aliased Gauge.Item;
      the_Dial   : aliased Dial.Item         := Dial.construct (start => 1.5);
   begin
      check (         half_of_32  (3.0) = 1.5
             and then half_of_64  (5.0) = 2.5
             and then half_of_32x (7.0) = 3.5
             and then half_of_64x (9.0) = 4.5,                      "a real number which C names by its size is taken and returned by value");
      check (broadened (0.25) = 0.25,                               "and so is a typedef and an alias of one");
      check (sum_of_reals (the_Values (0)'unchecked_Access, 3) = 7.0,
                                                                    "a pointer to one is that of the number which it is laid out as");

      halve_a_real (the_Real'unchecked_Access);
      check (         the_Real = 2.5
             and then one_more_real (the_Values (1)'unchecked_Access) = 3.5,
                                                                    "and so is a reference");

      fill_gauge (the_Gauge'unchecked_Access);
      check (         Gauge.Item'Size = 8 * size_of_gauge
             and then the_Gauge.tag    = 'g'
             and then the_Gauge.level  = 1.5
             and then the_Gauge.mark   = 'm'
             and then the_Gauge.extent = 2.5
             and then the_Gauge.note   = 'n'
             and then the_Gauge.reach  = 3.5
             and then the_Gauge.span   = 4.5
             and then the_Gauge.row    = [1.0, 2.0, 3.0],           "a structure with a member of each is laid out as C++ has it");

      the_Gauge.reach   := 10.0;
      the_Gauge.row (2) := 30.0;
      check (sum_of_gauge (the_Gauge'unchecked_Access) = 1.5 + 2.5 + 10.0 + 4.5 + 1.0 + 2.0 + 30.0,
                                                                    "and C++ reads what Ada wrote to it");

      check (         the_Dial.level = 1.5
             and then the_Dial.raised (the_Values (1)'unchecked_Access) = 4.0
             and then the_Dial.eased (by => 2.0) = 3.5
             and then the_Dial.eased  = 2.0
             and then Dial.twice_as_far (21.0) = 42.0,              "a constructor, a virtual function, a default argument and a static function take them");

      check (         Dial.half = 0.5
             and then a_tenth   = tenth_as_compiled,                "a constant of one has its value");
      check (         A_HALF  = half_as_compiled
             and then A_THIRD = third_as_compiled,                  "and so has a macro which casts to one");
   end real_numbers_which_are_named_by_their_Size;


   --  The two numbers which a string of the standard library, or a view of one, names within itself
   --  ('std::string::size_type', 'std::wstring_view::difference_type') are 'std::size_t' and 'std::ptrdiff_t', as the
   --  standard has them. (Until 2026-12-27 each was a type which nothing defines: a function which named one was left
   --  out, and an alias of one was an address, in which the functions of Glib's 'ustring' took and returned their
   --  counts, whose class lost its layout for a member of one, and whose 'npos' was imported by a symbol with the tag
   --  of a string, which no object has.)
   --
   numbers_which_a_String_names_within_itself :
   declare
      use swig.std_Strings;
      use type Reach,
               C.char;

      the_Text    : aliased std_String;
      a_Place     : aliased C.size_t          := 37;
      the_Values  : aliased swig.size_t_Array := [5_000_000_000, 20, 22];
      the_Passage : aliased Passage.Item      := Passage.construct (length => 30);
      the_Clip    : aliased Tallies.Clip      := (Passage.construct (length => 30) with Calls => 0);
   begin
      greeting (Result => the_Text'unchecked_Access);
      check (counted_in (the_Text'unchecked_Access) = 5,            "a function returns a 'std::string::size_type', which is the number itself");
      destruct (the_Text);

      check (         apart (from => 5_000_000_000, to => 20) = -4_999_999_980
             and then apart (from => 20, to => 5_000_000_000) =  4_999_999_980,
                                                                    "two of them are taken by value, and a 'std::string::difference_type' is returned, below zero too");
      check (         wide_next (C.size_t'Last - 1) = C.size_t'Last
             and then next_16   (5_000_000_000)     = 5_000_000_016
             and then back_32   (-5_000_000_000)    = -5_000_000_032,
                                                                    "so are those of a string of wide characters, of UTF-16 and of UTF-32");
      check (         view_next (C.size_t'Last - 2) = C.size_t'Last
             and then wide_back (C.ptrdiff_t'First + 3) = C.ptrdiff_t'First,
                                                                    "and those of a view, and of a view of wide characters");
      check (outer_next (C.size_t'Last - 4) = C.size_t'Last,        "one which is named from the outermost scope");

      check (         place_t'Last  = C.size_t'Last
             and then gap_t  'First = C.ptrdiff_t'First
             and then standard_numbers.size_type'Last        = C.size_t'Last
             and then standard_numbers.difference_type'First = C.ptrdiff_t'First,
                                                                    "a typedef and an alias of one, and those which a class has as its own, are the number");
      check (         after (C.size_t'Last - 1) = C.size_t'Last
             and then wider (-2_500_000_000)    = -5_000_000_000,   "a function takes and returns each by value");

      advance (a_Place'unchecked_Access);
      check (a_Place = 42,                                          "C++ writes one of the caller through a reference");
      check (place_at (a_Place'unchecked_Access) = 42,              "and reads one through a pointer to a constant");
      check (places (the_Values (0)'unchecked_Access, count => 3) = 5_000_000_042,
                                                                    "an array of them is read");
      check (placed_by (Tallies.two_on'Access, place => 5_000_000_040) = 5_000_000_042,
                                                                    "C++ calls a function of Ada with one, by value");

      check (         Reach'Size = 8 * size_of_reach
             and then Reach'Size = 64,                              "an enumeration over one is of eight bytes");
      check (         other_reach (near_by) = far_off
             and then other_reach (far_off) = near_by,              "and is taken and returned at its width");

      check (the_limit = 4_096,                                     "a constant of one has its value");
      check (         the_greatest = greatest_as_compiled
             and then the_greatest = C.size_t'Last,                 "a cast to one of a value below zero gives its greatest");
      check (         the_width = width_as_compiled
             and then the_width = 8,                                "the size of one is that of a 'std::size_t'");
      check (         top_bit_of_it = top_bit_as_compiled
             and then top_bit_of_it = 1,                            "and a cast to one within the value of a constant gives a number with no sign");

      check (         the_place = place_as_compiled
             and then the_place = 77,                               "a variable of one is read by its symbol, which has no tag of a string");
      the_place := 5_000_000_000;
      check (place_as_compiled = 5_000_000_000,                     "and C++ reads what Ada wrote to it");

      check (         Passage.npos = npos_as_compiled
             and then Passage.npos = C.size_t'Last,                 "a constant static member of the alias of a class has its value, the greatest");
      check (         Passage.made = made_as_compiled
             and then Passage.made = 2,                             "and one which is no constant is read by its symbol, which has no tag either");
      Passage.made := 5_000_000_000;
      check (made_as_compiled = 5_000_000_000,                      "and written by it");

      check (         Passage.Item'Object_Size = 8 * size_of_passage
             and then the_Passage.length = 30
             and then the_Passage.mark   = 't'
             and then the_Passage.shift  = 0,                       "a class with members of both is laid out as C++ has it, and its constructor takes one");

      fill_passage (the_Passage'unchecked_Access);
      check (         the_Passage.length = 5_000_000_000
             and then the_Passage.mark   = 'm'
             and then the_Passage.shift  = -5_000_000_000,          "Ada reads what C++ wrote to them");

      check (the_Passage.size = 5_000_000_000,                      "a member function returns one");
      check (         the_Passage.found ('m', from => 7) = 7
             and then the_Passage.found ('m')            = 0
             and then the_Passage.found ('x')            = Passage.npos,
                                                                    "one takes one, with a default, and returns the greatest for what is not found");
      the_Passage.resize (count => 12);
      check (the_Passage.size = 12,                                 "one takes one by value");
      check (         the_Passage.moved (by => -5_000_000_000) = -10_000_000_000
             and then the_Passage.shift = -10_000_000_000,          "and one takes and returns a difference");

      check (         the_Passage.clipped (most => 9)  = 9
             and then the_Passage.through (most => 40) = 12,        "a virtual function of one is called through the vtable, and by C++ itself");
      check (         the_Clip.through (most => 12) = 42
             and then the_Clip.Calls = 1,                           "and C++ calls an override of Ada with one, by value");

      Passage.destruct_0 (the_Passage);
      Passage.destruct_0 (Passage.Item (the_Clip));
   end numbers_which_a_String_names_within_itself;

   finish;
end Tester;
