with
     platform_macros.Binding,
     platform_macros.Carded,
     platform_macros.Modelled,
     platform_macros.Halved,
     platform_macros.Bounded,
     platform_macros.Flagged,

     swig,
     interfaces.C,

     Checks;


procedure Tester
--
--  A header which lays out its types by the macros by which GCC tells the data of the platform, generated with
--  '-platform-macros': the tool then has each macro stand for what the compiler has it stand for.
--
is
   use platform_macros,
       platform_macros.Binding,
       interfaces.C,
       Checks;
begin
   types_which_a_Macro_chooses :
   declare
      the_Carded   : aliased Carded.Item   := (tag => 'c', value => 4_000_000_000, after => nul);
      the_Modelled : aliased Modelled.Item := (tag => 'm', wide  => 0,             after => nul);
      the_Halved   : aliased Halved.Item;
   begin
      --  Until 2026-12-18 the tool defined none of these macros, and could not be asked to: 'Card32' was an 'unsigned
      --  long', 'wide' a 'short', and 'high' came first, where the compiler has an 'unsigned', a 'long' and 'low'. Each
      --  record failed its check of layout in the wrapper.
      --
      check (Carded.Item'Object_Size / 8 = Integer (size_of_carded),         "a structure whose type '__SIZEOF_LONG__' chooses has the size of C++");

      the_Carded.after := char'Val (5);

      check (carded_value (the_Carded'unchecked_Access) = 4_000_000_005,     "and C++ reads its members where Ada wrote them");
      check (Modelled.Item'Object_Size / 8 = Integer (size_of_modelled),     "one whose member '__LP64__' chooses has the size of C++");

      the_Modelled.wide  := 30_000;
      the_Modelled.after := char'Val (7);

      check (modelled_wide (the_Modelled'unchecked_Access) = 30_007,         "and its members are where C++ has them");

      the_Halved.low  := 1;
      the_Halved.high := 2;

      check (halved_whole (the_Halved'unchecked_Access) = 16#0002_0001#,     "members which '__BYTE_ORDER__' orders are in the order of the platform");
   end types_which_a_Macro_chooses;

   what_each_Macro_stands_for :
   begin
      --  Each constant is what the tool has the macro stand for, and each function what the compiler has.
      --
      check (TOLD_BITS = bits_of_char,                                       "'__CHAR_BIT__' is the bits of a character");
      check (         TOLD_SHORT     = size_of_short
             and then TOLD_INT       = size_of_int
             and then TOLD_LONG      = size_of_long
             and then TOLD_LONG_LONG = size_of_long_long,                    "the size of each integer is that of the compiler");
      check (         TOLD_POINTER = size_of_pointer
             and then TOLD_SIZE    = size_of_size
             and then TOLD_WIDE    = size_of_wide,                           "and so of an address, of a size and of a wide character");
      check (         TOLD_FLOAT       = size_of_float
             and then TOLD_DOUBLE      = size_of_double
             and then TOLD_LONG_DOUBLE = size_of_long_double,                "and of each real number");
      check (         TOLD_INT_WIDTH = size_of_int * bits_of_char
             and then TOLD_INT_MAX   = int_max
             and then TOLD_LONG_MAX  = long_max,                             "the width and the limits of the integers are those of the compiler");
      check (         TOLD_ORDER = byte_order
             and then TOLD_ORDER in TOLD_LITTLE | TOLD_BIG
             and then TOLD_LITTLE = 1234
             and then TOLD_BIG    = 4321,                                    "the order of the bytes is that of the compiler");
      check (         PROCESSOR_IS_NAMED = compiled_processor_is_named
             and then PROCESSOR_IS_OF_64 = compiled_processor_is_of_64,               "the processor is that which the compiler names");
      check (         SYSTEM_IS_LINUX   = compiled_system_is_linux
             and then SYSTEM_IS_UNIX    = compiled_system_is_unix
             and then SYSTEM_IS_WINDOWS = compiled_system_is_windows,                 "and the system");
   end what_each_Macro_stands_for;

   types_which_a_Macro_names :
   begin
      check (         own_size'Size   = size_t'Size
             and then sized (4)       = 4 + own_size'Size / 8,               "a type which is named by '__SIZE_TYPE__' is the type of a size");
      check (         own_int64'Size  = 64
             and then own_uint16'Size = 16
             and then widened (3)     = 3 * 2 ** 40,                         "and so are those of the numbers of a stated width");
   end types_which_a_Macro_names;

   what_is_not_defined :
   begin
      check (COMPILER_IS_TOLD = 0,                                           "the macros of the compiler itself are not defined");
      check (TOLD_AS_GIVEN = 77,                                             "a macro which the command line defines is left as it was given");
   end what_is_not_defined;

   --  The limits by the names of '<limits.h>' and '<stdint.h>'. (Until 2026-12-18 the tool had none of them: the
   --  header of this case was an '#error' which ended the run.)
   --
   the_Limits_of_the_two_Headers :
   declare
      use type swig.long_long,
               swig.unsigned_long_long;

      the_Bounded : aliased Bounded.Item := (tag => 'l', word => 2_000_000_000, span => 5_000_000_000, after => nul);
   begin
      check (Bounded.Item'Object_Size / 8 = Integer (size_of_bounded),       "a structure whose types 'INT_MAX' and 'UINTPTR_MAX' choose has the size of C++");

      the_Bounded.after := char'Val (7);

      check (bounded_sum (the_Bounded'unchecked_Access) = 7_000_000_007,     "and C++ reads its members where Ada wrote them");
      check (         TOLD_LIMIT_BITS      = bits_of_char
             and then TOLD_LIMIT_INT       = limit_int
             and then TOLD_LIMIT_INT_LEAST = limit_int_least
             and then TOLD_LIMIT_UINT      = limit_uint,                     "the limits of '<limits.h>' are those of the compiler");
      check (         TOLD_LIMIT_LONG_LEAST = limit_long_least
             and then TOLD_LIMIT_ULLONG     = limit_ullong,                  "and so are those of the longer integers");
      check (         swig.long_long (TOLD_LIMIT_INT64_LEAST)            = limit_int64_least
             and then swig.unsigned_long_long (TOLD_LIMIT_SIZE)          = limit_size
             and then swig.unsigned_long_long (TOLD_LIMIT_ADDRESS)       = limit_address,
                                                                             "as are those of '<stdint.h>'");
   end the_Limits_of_the_two_Headers;

   whether_the_Implementation_is_hosted :
   begin
      --  '__STDC_HOSTED__', of the standard, by which the compiler's own <stdint.h> chooses between that of the C
      --  library and a file of its own. (Until 2026-12-18 the tool did not define it.)
      --
      check (         SYSTEM_IS_HOSTED = compiled_system_is_hosted
             and then HOSTED_IS_TOLD   = compiled_hosted_is_told
             and then HOSTED_IS_TOLD   = 1,                                  "whether the implementation is a hosted one is told as the compiler tells it");
   end whether_the_Implementation_is_hosted;

   a_Limit_which_a_Header_defines_itself :
   begin
      --  A header's own definition of a limit which the tool has defined for the platform takes the place of the
      --  tool's, with no warning: the case has no file of expected warnings. (Until 2026-12-18 each gave warning 207.)
      --
      check (         swig.long_long (TOLD_OWN_INT64) = limit_int64
             and then TOLD_OWN_UINT                   = limit_uint,          "a limit which a header defines itself is that header's, and the compiler's");
   end a_Limit_which_a_Header_defines_itself;


   the_Macros_which_make_a_Constant :
   declare
      use type swig.long_long,
               swig.unsigned_long_long;

      the_Flagged : Flagged.Item;
   begin
      --  'UINT64_C (1)', of <stdint.h>, and GCC's own '__UINT64_C' make a constant of a type of a fixed width. Until
      --  2026-12-23 the tool had none of them: the literal was not worked out (warning 863), and the enumeration was
      --  bound as an 'int', where the compiler has it of 64 bits.
      --
      check (         swig.unsigned_long_long (Wide_flags'Enum_Rep (WIDE_HIGH)) = wide_high
             and then Wide_flags'Size                                        = 64,
                                                                             "a literal which 'UINT64_C' gives is worked out, and its enumeration is of 64 bits");
      check (         Flagged.Item'Size / 8      = size_of_flagged
             and then the_Flagged.depth'Position = place_of_depth,           "a structure which holds it has the size and the places of the compiler's");
      check (         swig.long_long          (TOLD_INT8_C)     = compiled_int8_c
             and then swig.unsigned_long_long (TOLD_UINT32_C)   = compiled_uint32_c
             and then swig.long_long          (TOLD_INT64_C)    = compiled_int64_c
             and then swig.unsigned_long_long (TOLD_UINTMAX_C)  = compiled_uintmax_c
             and then swig.unsigned_long_long (TOLD_GCC_UINT64) = compiled_gcc_uint64,
                                                                             "each of the macros which make a constant gives what the compiler has");
   end the_Macros_which_make_a_Constant;

   finish;
end Tester;
