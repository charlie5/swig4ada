with
     wide_integers_c.Binding,
     wide_integers_c.wc_wide,

     ada_Functions,

     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  The integers of 128 bits of GCC and Clang in C ('__int128' and 'unsigned __int128', with the typedefs which the
--  compiler has of them): each is a number of its own to Ada ('swig.int128' and 'swig.unsigned_int128'), which a
--  function takes and returns by value, and which a structure holds where C has it. (Until 2026-12-23 each was a type
--  which is not known: what was declared with one was left out, and a structure with a member of one was made by C
--  alone.)
--
is
   use wide_integers_c,
       wide_integers_c.Binding,
       interfaces.C,
       Checks;

   use type swig.int128,
            swig.unsigned_int128,
            swig.unsigned_long_long;

   Big  : constant swig.int128          := 2 ** 100;
   Top  : constant swig.unsigned_int128 := swig.unsigned_int128'Last;

begin
   check (wc_next    (Big) = Big + 1,                                      "an '__int128' is taken and returned by value");
   check (wc_next    (-Big) = -Big + 1,                                    "and one below zero");
   check (wc_unext   (Top) = 0,                                            "an 'unsigned __int128' wraps as C has it");
   check (wc_halved  (-Big) = -(2 ** 99),                                  "'__int128_t', which the compiler has of itself, is an '__int128'");
   check (wc_shifted (1, 127) = 2 ** 127,                                  "and '__uint128_t' is an 'unsigned __int128'");

   check (    wc_high_of (16#0123_4567_89AB_CDEF_FEDC_BA98_7654_3210#) = 16#0123_4567_89AB_CDEF#
          and wc_low_of  (16#0123_4567_89AB_CDEF_FEDC_BA98_7654_3210#) = 16#FEDC_BA98_7654_3210#,
                                                                           "each half of a number is where C reads it");
   check (wc_sum_of (1, Big, 2.0, 2 ** 64, char'Val (3), -(2 ** 90)) = Big + 2 ** 64 - 2 ** 90 + 6,
                                                                           "each argument is in its place among others, the last on the stack");

   declare
      a_Number : aliased swig.int128                := -Big;
      the_Row  : aliased swig.int128_Array (0 .. 2) := [Big, 2, -3];
   begin
      wc_doubled (a_Number'unchecked_Access);
      check (a_Number = -(2 ** 101),                                       "C writes through a pointer to one");
      check (wc_total (the_Row (0)'unchecked_Access) = Big - 1,            "and reads an array of them");
   end;

   check (wc_next_typed (wc_wide_t (-5)) = -4,                             "a typedef of one is a subtype of it");

   declare
      the_Wide : aliased wc_wide.Item := wc_made;
   begin
      check (    wc_wide.Item'Object_Size / 8 = Integer (wc_size_of)
             and wc_wide.Item'Alignment   = Integer (wc_align_of)
             and the_Wide.ubig'Position   = Integer (wc_place_of)
             and wc_align_of = 16,                                         "a structure with members of them is laid out as C lays it out");
      check (    the_Wide.tag   = 'w'
             and the_Wide.big   = -(2 ** 100)
             and the_Wide.s     = 7
             and the_Wide.ubig  = 2 ** 127
             and the_Wide.typed = 42,                                      "and a result of it holds what C gave");

      the_Wide.big  := 2 ** 110;
      the_Wide.ubig := 5;
      check (wc_wide_sum (the_Wide'unchecked_Access) = character'Pos ('w') + 2 ** 110 + 7 + 5 + 42,
                                                                           "and C reads its members where Ada wrote them");
   end;

   check (wc_applied (ada_Functions.tripled'Access, Big) = 3 * Big,        "a function of Ada which C calls takes and returns one");

   check (wc_count = 40,                                                   "a variable of one is C's");
   check (wc_limit = 2 ** 100 + 5,                                         "a constant of one which is beyond 64 bits is worked out");
   check (anonymous_enum_1'Enum_Rep (wc_bytes) = 16,                       "the size of one is worked out");

   check (    WC_ONE      = 1
          and WC_MAX      = swig.unsigned_int128'Last
          and WC_FAR      = 2 ** 100
          and WC_NEGATIVE = -5
          and WC_HIGHEST  = 2 ** 127,                                      "a macro which casts to one is a constant of its type");
   check (wc_macros_are_c_s (WC_ONE, WC_MAX, WC_FAR, WC_NEGATIVE, WC_HIGHEST) = 1,
                                                                           "and each is the value which C gives the macro");

   finish;
end Tester;
