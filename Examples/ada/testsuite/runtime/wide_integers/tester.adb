with
     wide_integers.Binding,
     wide_integers.Wide,
     wide_integers.int128_Holder,
     wide_integers.uint128_Holder,

     ada_Functions,

     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  The integers of 128 bits of GCC and Clang ('__int128' and 'unsigned __int128', with 'signed __int128' and the
--  typedefs which the compiler has of them, '__int128_t' and '__uint128_t'): each is a number of its own to Ada
--  ('swig.int128' and 'swig.unsigned_int128', of 'interfaces.Integer_128' and 'Unsigned_128'), which a function takes
--  and returns by value, and which a structure holds where C++ has it. (Until 2026-12-23 each was a type which is not
--  known: what was declared with one was left out, and a structure with a member of one was made by C++ alone.)
--
is
   use wide_integers,
       wide_integers.Binding,
       interfaces.C,
       Checks;

   use type swig.int128,
            swig.unsigned_int128,
            swig.unsigned_long_long,
            swig.pointers.c_int128_Pointers.Pointer,
            swig.pointers.c_unsigned_int128_Pointers.Pointer;

   Big  : constant swig.int128          := 2 ** 100;
   Top  : constant swig.unsigned_int128 := swig.unsigned_int128'Last;

begin
   --  By value, of each spelling.
   --
   check (next_wide  (Big) = Big + 1,                                      "an '__int128' is taken and returned by value");
   check (next_wide  (-Big) = -Big + 1,                                    "and one below zero");
   check (next_uwide (Top) = 0,                                            "an 'unsigned __int128' wraps as C++ has it");
   check (next_uwide (2 ** 127) = 2 ** 127 + 1,                            "and holds what is beyond an '__int128'");
   check (negated    (Big) = -Big,                                         "'signed __int128' is an '__int128'");
   check (halved     (-Big) = -(2 ** 99),                                  "so is '__int128_t', which the compiler has of itself");
   check (shifted    (1, 127) = 2 ** 127,                                  "and '__uint128_t' is an 'unsigned __int128'");

   --  Each half where C++ has it.
   --
   check (high_of (16#0123_4567_89AB_CDEF_FEDC_BA98_7654_3210#) = 16#0123_4567_89AB_CDEF#,
                                                                           "the high half of a number is where C++ reads it");
   check (low_of  (16#0123_4567_89AB_CDEF_FEDC_BA98_7654_3210#) = 16#FEDC_BA98_7654_3210#,
                                                                           "and the low half");
   check (made_of (16#0123_4567_89AB_CDEF#, 16#FEDC_BA98_7654_3210#) = 16#0123_4567_89AB_CDEF_FEDC_BA98_7654_3210#,
                                                                           "and a result is given as C++ made it");
   check (sum_of (1, Big, 2.0, 2 ** 64, char'Val (3), -(2 ** 90)) = Big + 2 ** 64 - 2 ** 90 + 6,
                                                                           "each argument is in its place among others, the last on the stack");

   --  By reference, by pointer and as an array.
   --
   declare
      a_Number  : aliased swig.int128                    := -Big;
      the_Row   : aliased swig.int128_Array (0 .. 2)     := [Big, 2, -3];
      the_Wides : aliased swig.unsigned_int128_Array (0 .. 2) := [1, 2, 3];
   begin
      check (same (a_Number'unchecked_Access).all = -Big,                  "a constant reference is a pointer");
      doubled (a_Number'unchecked_Access);
      check (a_Number = -(2 ** 101),                                       "C++ writes through a pointer to one");
      check (total (the_Row (0)'unchecked_Access) = Big - 1,               "an array of them is read as C++ reads it");

      element_at (the_Wides (0)'unchecked_Access, 2).all := Top;
      check (the_Wides (2) = Top,                                          "and a reference which is returned is a pointer to the element");
   end;

   --  Typedefs.
   --
   check (next_typed (wide_t (-5)) = -4,                                   "a typedef of one is a subtype of it");
   check (typed_max = uwide_t'Last,                                        "and of 'unsigned __int128' too");

   --  A structure.
   --
   declare
      the_Wide : aliased Wide.Item := made_wide;
   begin
      check (Wide.Item'Object_Size / 8 = Integer (size_of_wide)
             and Wide.Item'Alignment   = Integer (align_of_wide)
             and the_Wide.ubig'Position = Integer (place_of_ubig)
             and align_of_wide = 16,                                       "a structure with members of them is laid out as C++ lays it out");
      check (    the_Wide.tag   = 'w'
             and the_Wide.big   = -(2 ** 100)
             and the_Wide.s     = 7
             and the_Wide.ubig  = 2 ** 127
             and the_Wide.typed = 42,                                      "and a result of it holds what C++ gave");

      the_Wide.big  := 2 ** 110;
      the_Wide.ubig := 5;
      check (wide_sum (the_Wide'unchecked_Access) = character'Pos ('w') + 2 ** 110 + 7 + 5 + 42,
                                                                           "and C++ reads its members where Ada wrote them");
   end;

   --  A pointer to a function.
   --
   check (applied (ada_Functions.tripled'Access, Big) = 3 * Big,          "a function of Ada which C++ calls takes and returns one");

   --  A variable and constants.
   --
   check (wide_count = 40,                                                 "a variable of one is C++'s");
   wide_count := -Big;
   check (wide_count = -Big,                                               "and is written");
   check (wide_limit = 2 ** 100 + 5,                                       "a constant of one which is beyond 64 bits is worked out");
   check (wide_least = -(2 ** 120),                                        "and one below zero");
   check (wide_mask  = Top,                                                "and one of 'unsigned __int128'");
   check (anonymous_enum_1'Enum_Rep (wide_bytes) = 16,                     "the size of one is worked out");

   check (    WIDE_ONE      = 1
          and WIDE_MAX      = swig.unsigned_int128'Last
          and WIDE_SHIFTED  = 2 ** 100
          and WIDE_NEGATIVE = -5
          and WIDE_HIGHEST  = 2 ** 127,                                    "a macro which casts to one is a constant of its type");
   check (macros_are_cxx_s (WIDE_ONE, WIDE_MAX, WIDE_SHIFTED, WIDE_NEGATIVE, WIDE_HIGHEST) = 1,
                                                                           "and each is the value which C++ gives the macro");

   --  Overloads.
   --
   check (    which (swig.long_long'(1))        = 1
          and which (swig.int128'(1))           = 2
          and which (swig.unsigned_int128'(1))  = 3,                       "an overload of each is bound, and Ada tells them apart");

   --  A template instance of each, whose static member is imported by its symbol.
   --
   check (int128_Holder.count + uint128_Holder.count = held_count
          and held_count = 10,                                             "the static member of a template instance of one is C++'s");

   finish;
end Tester;
