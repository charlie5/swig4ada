with
     sized_integers.Binding,
     sized_integers.Meter,
     sized_integers.Sizes,

     sized_integers_win.Binding,
     sized_integers_win.Stamp,

     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  The sized integers of Microsoft's compilers ('__int8', '__int16', '__int32' and '__int64', and each with 'unsigned'
--  or 'signed' before it), which the core's scanner has as types of their own: each is the type of C of its size, a
--  number which a function takes and returns by value, in a module which includes 'windows.i' and in one which does
--  not. (Until 2026-12-18 the module did not know them. One of 64 bits, of which 'windows.i' declares typedefs with
--  their pointers, was a class which is declared and not defined, an address, where the wrapper takes and gives the
--  number: the number which Ada was to give by its address was read as the address. What named another was left
--  out, and a class with a member of one lost its layout. Found by './check_arguments' of the suite.)
--
is
   use sized_integers,
       sized_integers.Binding,
       sized_integers_win,
       sized_integers_win.Binding,
       interfaces,
       Checks;

   use type C.signed_char,
            C.unsigned_char,
            C.short,
            C.unsigned_short,
            C.int,
            C.unsigned,
            swig.long_long,
            swig.unsigned_long_long,
            swig.Pointers.long_long_Pointer,
            swig.Pointers.unsigned_short_Pointer,
            swig.Pointers.signed_char_Pointer;

begin
   by_Value :
   begin
      check (next_int8      (-128)                          = -127,                         "a function takes an '__int8' by value and returns one");
      check (next_int16     (-32_768)                       = -32_767,                      "an '__int16'");
      check (next_int32     (C.int'First)                   = C.int'First + 1,              "an '__int32'");
      check (next_int64_too (-5_000_000_001)                = -5_000_000_000,               "an '__int64', beyond 32 bits");
      check (next_int64_too (swig.long_long'Last - 1)       = swig.long_long'Last,          "to its last value");

      check (next_uint8     (254)                           = 255,                          "an 'unsigned __int8'");
      check (next_uint16    (65_534)                        = 65_535,                       "an 'unsigned __int16'");
      check (next_uint32    (4_294_967_294)                 = 4_294_967_295,                "an 'unsigned __int32'");
      check (next_uint64    (swig.unsigned_long_long'Last - 1) = swig.unsigned_long_long'Last,   "an 'unsigned __int64', to its last value");

      check (next_sint8     (-2)                            = -1,                           "a 'signed __int8'");
      check (next_sint64    (-5_000_000_001)                = -5_000_000_000,               "a 'signed __int64'");

      check (sum_of_all (-100, -30_000, -2_000_000_000, 5_000_000_000,
                         200, 60_000, 4_000_000_000, 10_000_000_000)
             = 17_000_030_100,                                                              "one of each, in one call");
   end by_Value;


   by_Reference :
   declare
      Wide   : aliased swig.long_long   := -5_000_000_000;
      Word   : aliased C.unsigned_short := 65_000;
      Small  : aliased C.signed_char    := -100;
      Three  : aliased swig.long_long_Array := [5_000_000_000, -1, 2];
      Counts : aliased swig.unsigned_Array  := [7, 4_000_000_000, 12];
   begin
      check (same_int64  (Wide 'unchecked_Access) = Wide'unchecked_Access,                  "a constant reference to an '__int64' is a pointer to the object of the caller");
      check (same_int64  (Wide 'unchecked_Access).all = -5_000_000_000,                     "which is read through");
      check (same_uint16 (Word 'unchecked_Access) = Word'unchecked_Access,                  "one to an 'unsigned __int16'");
      check (same_sint8  (Small'unchecked_Access).all = -100,                               "one to a 'signed __int8'");

      doubled (Wide'unchecked_Access);
      check (Wide = -10_000_000_000,                                                        "a function writes through a pointer to an '__int64'");

      check (sum_of    (Three  (0)'unchecked_Access)    = 5_000_000_001,                    "an array of '__int64'");
      check (widest_of (Counts (0)'unchecked_Access, 3) = 4_000_000_000,                    "an array of 'unsigned __int32', by a pointer");
   end by_Reference;


   of_Typedefs :
   declare
      An_Octet : aliased octet_t := 201;
   begin
      check (later       (5_000_000_000, 255) = 5_000_000_255,                              "typedefs of an '__int64' and of an 'unsigned __int8'");
      check (first_octet (An_Octet'unchecked_Access) = 201,                                 "a typedef of a pointer to one");
      check (long_of     (5_000_000_000, 7_000_000_000) = -2_000_000_000,                   "with typedefs of the module which is imported");
      check (stamp_t'Size = 64 and octet_t'Size = 8,                                        "each typedef is of the size of its integer");
   end of_Typedefs;


   of_Members :
   declare
      the_Sizes : aliased Sizes.Item := (a => -100,
                                         b => 5_000_000_000,
                                         c => 60_000,
                                         d => 4_000_000_000,
                                         e => -30_000,
                                         f => 10_000_000_000,
                                         g => [1, 2, 250],
                                         h => -2_000_000_000,
                                         i => -5);
   begin
      check (sizes_sum (the_Sizes'unchecked_Access) = 17_000_030_148,                       "each member of a structure is where C++ has it");
      check (Sizes.Item'Size = 56 * 8,                                                      "and the structure is of its size");
   end of_Members;


   of_Constants :
   begin
      check (far_off  = 5_000_000_000,                                                      "a constant of '__int64'");
      check (top_bit  = 2 ** 63,                                                            "one whose value casts to an 'unsigned __int64'");
      check (low_part = 4_464,                                                              "a cast to an '__int16' cuts its value");
      check (cut_off  = 44,                                                                 "and one to an 'unsigned __int8'");

      check (anonymous_enum_1'Enum_Rep (size_of_wide)  = 8,                                 "the size of an '__int64'");
      check (anonymous_enum_1'Enum_Rep (size_of_small) = 1,                                 "of an 'unsigned __int8'");
      check (anonymous_enum_1'Enum_Rep (size_of_both)  = 6,                                 "and of an '__int16' and an 'unsigned __int32' together");

      check (plus                     = 5_000_000_007,                                      "default arguments of '__int64' and of 'unsigned __int8'");
      check (plus (-1)                = 6,                                                  "the first given");
      check (plus (-1, 200)           = 199,                                                "and both");

      --  A macro whose value casts to one. (Until 2026-12-18 each was left out, with nothing said.)
      --
      check (WIDE_MASK   = 15 * 2 ** 60,                                                    "a macro whose value casts to an 'unsigned __int64' is a constant of it");
      check (WIDE_ONE    = 1 and WIDE_BELOW = -5_000_000_000,                               "one to an '__int64', with 'signed' and without");
      check (SMALL_BELOW = -3 and SHORT_TOP = 65_535,                                       "to a 'signed __int8' and to an 'unsigned __int16'");
      check (MID_CUT     = 705_032_704,                                                     "and a cast to an '__int32' cuts its value");
      check (Boolean (macros_are (WIDE_MASK, WIDE_ONE, WIDE_BELOW, SMALL_BELOW, SHORT_TOP, MID_CUT)),
                                                                                            "C++ has each as Ada has it, and of the type which Ada has it of");
   end of_Constants;


   of_a_Variable_and_a_Class :
   declare
      the_Meter : aliased Meter.Item := Meter.construct;
   begin
      check (tally = 40,                                                                    "a variable of '__int64' is read");
      tally := -5_000_000_000;
      check (next_int64_too (tally) = -4_999_999_999,                                       "and written");

      check (the_Meter.base = 1_000_000_000_000,                                            "a member which the constructor sets");
      check (Meter.wide (the_Meter'Access, 5_000_000_000, 250) = 1_005_000_000_250,         "a virtual function which takes an '__int64' and an 'unsigned __int8'");
      check (measured   (the_Meter'unchecked_Access, -1)       = 1_000_000_000_199,         "and is called by C++");
      check (Meter.scale (30_000) = 60_000,                                                 "a static member function of 'unsigned __int16'");
   end of_a_Variable_and_a_Class;


   with_the_Library_of_Windows :
   declare
      use type sized_integers_win.LONG64,
               sized_integers_win.DWORD64;

      A_Long    : aliased LONG64  := -5_000_000_000;
      A_Mask    : aliased DWORD64 := 2 ** 63;
      the_Stamp : aliased Stamp.Item := (kind   => -3,
                                         time   => 5_000_000_000,
                                         mask   => 7,
                                         offset => -1_000_000_000_000);
   begin
      check (next_long64    (-5_000_000_001) = -5_000_000_000,                              "'LONG64' of 'windows.i', a typedef of '__int64', by value");
      check (next_int64     (-5_000_000_001) = -5_000_000_000,                              "'INT64', a typedef of 'signed __int64'");
      check (next_dword64   (2 ** 63)        = 2 ** 63 + 1,                                 "'DWORD64', a typedef of 'unsigned __int64'");
      check (next_longlong  (LONGLONG'Last - 1)  = LONGLONG'Last,                           "'LONGLONG', to its last value");
      check (next_ulonglong (ULONGLONG'Last - 1) = ULONGLONG'Last,                          "'ULONGLONG', to its last value");

      check (through (A_Long'unchecked_Access) = -5_000_000_000,                            "'PLONG64', the pointer which is declared with its typedef");
      halved (A_Mask'unchecked_Access);
      check (A_Mask = 2 ** 62,                                                              "'PDWORD64', which is written through");
      check (spread (-1, 2) = 1,                                                            "one of each, in one call");

      check (stamp_sum (the_Stamp'unchecked_Access) = -994_999_999_996,                     "a structure of them has each member where C++ has it");
      check (Stamp.Item'Size = 32 * 8,                                                      "and is of its size");
      check (LONG64'Size = 64 and DWORD64'Size = 64 and INT64'Size = 64,                    "each typedef is a number of 64 bits, and no address");

      check (long_ago  = -5_000_000_000,                                                    "a constant of 'LONG64'");
      check (high_mask = 16#FF00_0000_0000_0000#,                                           "one of 'DWORD64', whose value casts to it");
   end with_the_Library_of_Windows;


   Checks.finish;
end Tester;
