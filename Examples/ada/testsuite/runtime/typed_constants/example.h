/* Constants whose values depend on the types in which C works them out, and on the type which each is declared with.
   Beside each is a function which returns its value as the compiler has it. */

#define INTEGER_OF(NAME)   inline long long   integer_of_##NAME () { return (long long)   (NAME); }
#define REAL_OF(NAME)      inline double      real_of_##NAME    () { return (double)      (NAME); }
#define LONG_REAL_OF(NAME) inline long double long_real_of_##NAME () { return (long double) (NAME); }


/* A '#define' has the value which C gives its expression, each operation of which is worked out in the type of its
   operands. */

#define UNSIGNED_DIVISION     (-1 / 2u)                           /* -1 is made unsigned: 2147483647. */
#define WRAPPED_SUM           (0xFFFFFFFF + 1)                    /* Which wraps: 0. */
#define HALF_OF_A_DIFFERENCE  ((1u - 2) / 2)                      /* 2147483647. */
#define ALL_ONES_IS_MINUS_ONE (-1 == 0xFFFFFFFF)                  /* Which it is, as an unsigned. */
#define CAST_WITHIN           ((int) ((double) 7 / 2 * 2))        /* The division is real: 7. */
#define A_THIRD               ((double) 1 / 3)                    /* A real number, which a cast makes of an integer. */
#define OCTAL_BY_A_REAL       (010 * 1.5)                         /* 12.0. */
#define BYTE_BY_A_REAL        ((unsigned char) 300 * 1.0)         /* 44.0. */
#define UNSIGNED_BY_A_REAL    ((unsigned) -1 * 1.0)               /* 4294967295.0. */
#define SUM_OF_SHORTS         ((short) 30000 + (short) 30000)     /* Each is made an 'int': 60000. */
#define TWICE_AN_UNSIGNED     (2 * (unsigned) -1)                 /* 4294967294. */
#define GUARDED               (0 && (1 / 0))                      /* Whose right is not worked out. */
#define HALF                  .5                                  /* Real numbers which Ada writes otherwise. */
#define FIVE                  5.
#define A_HUNDRED             1.e2
#define TWELVE                0x1.8p3

INTEGER_OF (UNSIGNED_DIVISION)       INTEGER_OF (WRAPPED_SUM)          INTEGER_OF (HALF_OF_A_DIFFERENCE)
INTEGER_OF (ALL_ONES_IS_MINUS_ONE)   INTEGER_OF (CAST_WITHIN)          INTEGER_OF (SUM_OF_SHORTS)
INTEGER_OF (TWICE_AN_UNSIGNED)       INTEGER_OF (GUARDED)
REAL_OF    (A_THIRD)                 REAL_OF    (OCTAL_BY_A_REAL)      REAL_OF    (BYTE_BY_A_REAL)
REAL_OF    (UNSIGNED_BY_A_REAL)      REAL_OF    (HALF)                 REAL_OF    (FIVE)
REAL_OF    (A_HUNDRED)               REAL_OF    (TWELVE)


/* A constant which is declared with a type has its value converted to that type. */

const int                all_ones_as_an_int    = 0xFFFFFFFF;      /* -1. */
const int                the_top_bit           = 1 << 31;         /* The least 'int'. */
const unsigned long      all_ones_widened      = ~0u;             /* 4294967295. */
const long               minus_one_unsigned    = -1u;             /* 4294967295. */
const unsigned long long all_ones_of_64        = -1;              /* 18446744073709551615. */
const short              all_ones_as_a_short   = 0xFFFF;          /* -1. */
const unsigned char      three_hundred         = 300;             /* 44. */
const bool               five_is_true          = 5;               /* true. */
const int                truncated             = 2.9;             /* 2. */
const int                chosen                = sizeof (long) == 8 ? 64 : 32;     /* A conditional. */
const float              three_tenths          = 0.1 * 3;         /* Worked out in 'double', and rounded to 'float'. */
const float              a_tenth               = 0.1f;
const float              three_tenths_of_float = a_tenth * 3;     /* Worked out in 'float'. */
const long double        a_long_third          = 1.0L / 3;        /* Worked out in 'long double'. */
const double             a_third_rounded       = 1.0L / 3;        /* And rounded to 'double'. */

INTEGER_OF (all_ones_as_an_int)      INTEGER_OF (the_top_bit)          INTEGER_OF (minus_one_unsigned)
INTEGER_OF (all_ones_as_a_short)     INTEGER_OF (three_hundred)        INTEGER_OF (five_is_true)
INTEGER_OF (truncated)               INTEGER_OF (chosen)
REAL_OF    (three_tenths)            REAL_OF    (three_tenths_of_float) REAL_OF   (a_third_rounded)
LONG_REAL_OF (a_long_third)

inline unsigned long      value_of_all_ones_widened () { return all_ones_widened; }
inline unsigned long long value_of_all_ones_of_64   () { return all_ones_of_64; }


/* A name is sought in the scope of the constant which names it: two constants of one name, in two namespaces. */

namespace first  { const double scale = 1.5; }
namespace second { const double scale = 2.5; }
namespace first  { const double twice_the_first  = scale * 2; }     /* 3.0. */
namespace second { const double twice_the_second = scale * 2; }     /* 5.0. */

inline double real_of_twice_the_first  () { return first ::twice_the_first; }
inline double real_of_twice_the_second () { return second::twice_the_second; }


/* A static member which is a constant is known to a later value of its class. */

struct Limits
{
   static const     int    count = 3;
   static constexpr double below = (count) - 2.5;     /* A name in brackets ahead of a sign is no cast: 0.5. */
   static const     int    fewer = count - 1;         /* 2. */
   enum { most = count * 2 };                         /* 6. */
   int items [count];                                 /* Of 3. */
};

inline double real_of_below    () { return Limits::below; }
inline int    integer_of_fewer () { return Limits::fewer; }
inline int    integer_of_most  () { return Limits::most; }
inline int    length_of_items  () { return (int) (sizeof (Limits::items) / sizeof (int)); }


/* A literal of an enumeration has the value which C gives it, in the type of the enumeration. */

enum Masks : unsigned { no_bits = 0, all_bits = ~0u, low_bits = 0xFFFF };

inline unsigned value_of_all_bits ()            { return all_bits; }
inline bool     is_all_bits       (Masks m)     { return m == all_bits; }
inline Masks    the_low_bits      ()            { return low_bits; }


/* A default argument is converted to the type of its parameter. */

inline int       byte_of   (unsigned char c = 300)                   { return c; }       /* 44. */
inline double    scaled    (double d = (Limits::count) - 1.0)        { return d; }       /* 2.0. */
inline long long widened   (long long w = ~0u)                       { return w; }       /* 4294967295. */
inline int       narrowed  (short s = 0xFFFF)                        { return s; }       /* -1. */


/* A null pointer is written as the Ada type which its pointer is bound as has it, as a default argument and as a
   constant alike: a 'void*' and a pointer of three levels are addresses in Ada, whose null is not that of an access
   type. A default which is a literal of an enumeration is written by its number, of the type of its parameter. */

typedef int (*Operation) (int);

enum Speed { Slow = 2, Fast = 5 };

void *    const  no_address   = nullptr;
int ***   const  no_depth     = nullptr;
int *     const  no_number    = nullptr;
const Operation  no_operation = nullptr;

inline bool  is_no_address   (void*       p  = 0)        { return p  == nullptr; }
inline bool  is_no_depth     (int***      p  = nullptr)  { return p  == nullptr; }
inline bool  is_no_number    (int*        p  = 0)        { return p  == nullptr; }
inline bool  is_no_text      (const char* s  = 0)        { return s  == nullptr; }
inline bool  is_no_operation (Operation   op = nullptr)  { return op == nullptr; }
inline int   speed_of        (Speed       s  = Fast)     { return (int) s; }


/* Two constants of one name, each in a namespace of its own, are both of the one package in Ada, where each is
   named with its namespace. A wide character is given by its position. */

namespace metric   { const double unit = 2.5;   const int count = 3; }
namespace imperial { const double unit = 0.5;   const int count = 4; }

#define WIDE_LETTER   L'a'
#define WIDE_NEWLINE  L'\n'
#define WIDE_ACCENT   L'\u00e9'
#define WIDE_EURO     L'\u20ac'

inline double  unit_of_metric   ()   { return metric::unit; }
inline double  unit_of_imperial ()   { return imperial::unit; }
inline int     both_counts    ()   { return metric::count * 10 + imperial::count; }
inline int     code_of_letter ()   { return (int) WIDE_LETTER; }
inline int     code_of_accent ()   { return (int) WIDE_ACCENT; }
inline int     code_of_euro   ()   { return (int) WIDE_EURO; }

/* A wide character which is a variable has no symbol in C++, and is given by its position as a '#define' of one is:
   a literal, an expression, one beyond a 'char', and a static member of a class. */

const wchar_t wide_mark   = L'b';
const wchar_t wide_next   = L'b' + 1;
const wchar_t wide_sharp  = L'\u00df';

struct Signs { static const wchar_t separator = L'/';   int used; };

inline int     code_of_mark      ()   { return (int) wide_mark; }
inline int     code_of_next      ()   { return (int) wide_next; }
inline int     code_of_sharp     ()   { return (int) wide_sharp; }
inline int     code_of_separator ()   { return (int) Signs::separator; }


/* A 'long double' whose value has a 'double' in it: each number is of the type which its suffix says, and a 'double'
   is rounded as one before it is made a 'long double'. */

const long double        a_mixed_sum           = 0.1 + 1.0L;      /* A 'double' and a 'long double'. */
const long double        a_double_tenth        = 0.1;             /* A 'double', which is made a 'long double'. */
const long double        a_long_tenth          = 0.1L;            /* A 'long double' itself, which is another number. */
const long double        two_tenths            = 0.1L + 0.1;
const long double        a_float_tenth         = 0.1f;            /* A 'float', which is made one. */
#define MIXED_DEFINE     (0.1 + 1.0L)
#define LONG_DEFINE      0.1L

LONG_REAL_OF (a_mixed_sum)     LONG_REAL_OF (a_double_tenth)   LONG_REAL_OF (a_long_tenth)   LONG_REAL_OF (two_tenths)
LONG_REAL_OF (a_float_tenth)   LONG_REAL_OF (MIXED_DEFINE)     LONG_REAL_OF (LONG_DEFINE)


/* A '#define' is of the type which C gives its value: two shorts are added as ints, and a short which is negated is
   an int. */

#define TEN_OF_SHORTS    ((short) 5 + (short) 5)
#define A_SHORT_NEGATED  (-(short) 5)
#define A_SHORT_ITSELF   ((short) 5)

INTEGER_OF (TEN_OF_SHORTS)   INTEGER_OF (A_SHORT_NEGATED)   INTEGER_OF (A_SHORT_ITSELF)

inline int size_of_a_short_itself ()   { return sizeof (A_SHORT_ITSELF); }


/* Literals of an enumeration whose values the compiler alone knows: each has its value from the wrapper, and the
   enumeration is an integer type. */

constexpr int twice (int x) { return 2 * x; }

enum Marks                { Low_mark = twice (3), Mid_mark, High_mark = 20, Top_mark };     /* 6, 7, 20 and 21. */
enum class Grade : short  { Poor = twice (-2), Fair, Good = 5 };                            /* -4, -3 and 5. */

template <int N> struct Pool { enum { PER_BLOCK = 4096 / N, HALF_BLOCK = twice (PER_BLOCK) / 4 };  int held; };

struct Graded { Marks mark;  Grade grade;  int after;  Graded () : mark (Mid_mark), grade (Grade::Fair), after (5) {} };

inline int    number_of_mark  (Marks m)     { return (int) m; }
inline Marks  mark_after      (Marks m)     { return (Marks) (m + 1); }
inline int    number_of_grade (Grade g)     { return (int) g; }
inline Grade  best_grade      ()            { return Grade::Good; }
inline int    per_block_of_8  ()            { return Pool<8>::PER_BLOCK; }
inline int    half_of_8       ()            { return Pool<8>::HALF_BLOCK; }
inline int    size_of_graded  ()            { return sizeof (Graded); }
inline int    after_of_graded (Graded* g)   { return g->after; }


/* A number below zero of a type of a fixed width, or of the size of an address: Ada has its sign for an operator of
   its type, which a spec does not see of a type that 'Interfaces' or 'swig' declares, so each is written by its
   position. A constant, one of a typedef and of a typedef of a namespace, a static member, a '#define' with a cast,
   an element of an array and a default argument. */

#include <cstdint>

typedef int32_t   level_t;
typedef level_t   depth_t;                                             /* A typedef of a typedef. */
typedef intptr_t  offset_t;

namespace ages { typedef int64_t stamp_t; }

const int8_t         a_byte_below      = -3;
const int8_t         the_least_byte    = -128;
const int8_t         a_byte_wrapped    = 200;                          /* -56. */
const int16_t        a_short_below     = -(3 + 4);
const int32_t        a_difference      = 4 - 9;
const int64_t        far_below         = -5000000000LL;
const int64_t        the_least_of_64   = -9223372036854775807LL - 1;
const intptr_t       an_address_before = -8;
const std::int64_t   below_in_std      = -6;
const std::intptr_t  before_in_std     = -9;
const uint64_t       not_below         = -1;                           /* All ones, which is no number below zero. */
const int32_t        not_below_either  = 7;
const level_t        a_level_below     = -2;
const depth_t        a_depth_below     = -20;
const offset_t       an_offset_behind  = -16;

namespace ages { const stamp_t never = -1;   const int16_t the_least_short = -32768; }

#define A_CAST_BELOW       ((int32_t) -7)
#define A_WIDE_CAST_BELOW  ((int64_t) -70000000000LL)

static const int64_t   each_below    [2]     = { -1, -2 };
static const int16_t   a_grid_below  [2][2]  = { { -1, 2 }, { 3, -4 } };
static const intptr_t  steps_around  [3]     = { -1, 0, 1 };
static const depth_t   depths_around [2]     = { -5, 5 };

struct Floors
{
   static const     int32_t        none    = -1;
   static constexpr int64_t        deepest = -4000000000LL;
   static const     ages::stamp_t  unset   = -2;
   int8_t                          kept;

   Floors () : kept (10) {}
   virtual ~Floors () {}

   int32_t          shifted (int32_t by = -1)  const   { return kept + by; }
   virtual int64_t  placed  (int64_t at = -7)  const   { return kept + at; }
};

inline int16_t  lowered (int16_t n = -2)                                              { return n; }
inline int64_t  sunk    (int64_t n = -5000000000LL, level_t m = -3, intptr_t p = -1)  { return n + m + p; }

namespace ages { inline stamp_t earlier (stamp_t than = -100)   { return than - 1; } }

INTEGER_OF (a_byte_below)        INTEGER_OF (the_least_byte)      INTEGER_OF (a_byte_wrapped)
INTEGER_OF (a_short_below)       INTEGER_OF (a_difference)        INTEGER_OF (far_below)
INTEGER_OF (the_least_of_64)     INTEGER_OF (an_address_before)   INTEGER_OF (below_in_std)
INTEGER_OF (before_in_std)       INTEGER_OF (not_below_either)    INTEGER_OF (a_level_below)
INTEGER_OF (a_depth_below)       INTEGER_OF (an_offset_behind)    INTEGER_OF (A_CAST_BELOW)
INTEGER_OF (A_WIDE_CAST_BELOW)

inline unsigned long long  value_of_not_below         ()               { return not_below; }
inline long long           integer_of_never           ()               { return ages::never; }
inline long long           integer_of_the_least_short ()               { return ages::the_least_short; }
inline long long           integer_of_none            ()               { return Floors::none; }
inline long long           integer_of_deepest         ()               { return Floors::deepest; }
inline long long           integer_of_unset           ()               { return Floors::unset; }
inline long long           one_of_each_below          (int i)          { return each_below    [i]; }
inline long long           one_of_a_grid_below        (int i, int j)   { return a_grid_below  [i][j]; }
inline long long           one_of_steps_around        (int i)          { return steps_around  [i]; }
inline long long           one_of_depths_around       (int i)          { return depths_around [i]; }

inline long long           lowered_by_default ()                       { return lowered (); }
inline long long           sunk_by_default    ()                       { return sunk (); }
inline long long           earlier_by_default ()                       { return ages::earlier (); }
inline long long           shifted_by_default (const Floors* floors)   { return floors->shifted (); }
inline long long           placed_by_default  (const Floors* floors)   { return floors->placed (); }


/* Constants of a typedef of a character type, or of 'bool': each is a constant of the type which its typedef names at
   last, and has the value which one of that type has. (Until 2026-12-11 the tool asked the name of the type of a
   constant, and a typedef of 'char', 'wchar_t', 'char16_t', 'char32_t' or 'bool' was none of those: such a constant
   was left out, a static member was imported by a symbol which C++ gives it only where it is defined outside its
   class, a '#define' with a cast to one was no constant, and a '%constant' was written with its character bare, in a
   spec which did not compile.) */

#define POSITION_OF(NAME)   inline long long   position_of_##NAME () { return (long long) (unsigned char) (NAME); }

typedef char        letter_t;
typedef letter_t    initial_t;          /* A typedef of the typedef. */
typedef wchar_t     wide_letter_t;
typedef char16_t    unit_letter_t;
typedef char32_t    point_letter_t;
typedef bool        flag_t;

const     letter_t        a_letter          = 'a';
constexpr letter_t        a_fixed_letter    = 'b';
const     letter_t        a_numbered_letter = 67;                /* 'C'. */
const     letter_t        a_high_letter     = '\xE9';            /* Whose position is beyond 127: below zero, where 'char' has a sign. */
const     initial_t       an_initial        = 'i';
const     wide_letter_t   a_wide_letter     = L'w';
const     unit_letter_t   a_unit_letter     = u'€';
const     point_letter_t  a_point_letter    = U'\U0001F600';
const     flag_t          a_flag            = true;
const     flag_t          no_flag           = false;

namespace letters { const letter_t a_spaced_letter = 's'; }

struct Lettering
{
   static const     letter_t        held  = 'h';
   static constexpr wide_letter_t   broad = L'W';
   static const     flag_t          set   = true;

   int                              kept;
};

#define A_CAST_LETTER    ((letter_t) 'd')
#define A_CAST_INITIAL   ((initial_t) 'e')

POSITION_OF (a_letter)           POSITION_OF (a_fixed_letter)     POSITION_OF (a_numbered_letter)
POSITION_OF (a_high_letter)      POSITION_OF (an_initial)         POSITION_OF (A_CAST_LETTER)
POSITION_OF (A_CAST_INITIAL)
INTEGER_OF  (a_wide_letter)      INTEGER_OF  (a_unit_letter)      INTEGER_OF  (a_point_letter)
INTEGER_OF  (a_flag)             INTEGER_OF  (no_flag)

inline long long   position_of_a_spaced_letter ()   { return (long long) (unsigned char) letters::a_spaced_letter; }
inline long long   position_of_held            ()   { return (long long) (unsigned char) Lettering::held; }
inline long long   integer_of_broad            ()   { return (long long) Lettering::broad; }
inline long long   integer_of_set              ()   { return (long long) Lettering::set; }


/* Constants of a typedef of an enumeration: each has the value which one of the enumeration has. (Until 2026-12-20 the
   tool asked whether the type itself is an enumeration: such a constant was left out, with a warning, and a static
   member was imported by a symbol which C++ gives it only where it is defined outside its class.) */

enum Shading { faint, strong = 4, stark, below = -2 };

typedef Shading         shading_t;
typedef shading_t       shading_of_t;       /* A typedef of the typedef. */
typedef const Shading   fixed_shading_t;
using   Shading_alias = Shading;

enum class Fathom : short { shoal = 3, abyss = 900 };
typedef Fathom          fathom_t;

typedef enum { tog_on = 1, tog_off = 2 } Toggle;
typedef Toggle          toggle_t;

namespace murk { enum Murky { dim = 1, dark = 7 };   typedef Murky murky_t;   const murky_t a_spaced_shade = dark; }
typedef murk::Murky     outer_murky_t;

const       Shading           a_shade           = strong;
const       shading_t         a_typed_shade     = strong;
const       shading_of_t      a_further_shade   = stark;
constexpr   shading_t         a_fixed_shade     = stark;
static const shading_t        a_static_shade    = strong;
inline const shading_t        an_inline_shade   = stark;
const       shading_t         a_shade_below     = below;
fixed_shading_t               a_const_shade     = strong;
const       Shading_alias     an_aliased_shade  = stark;
const       shading_t         a_cast_shade      = (shading_t) 4;
const       shading_t         a_shade_of_none   = (shading_t) (strong | 2);        /* Which no literal has: the wrapper gives it. */
const       shading_t         a_named_shade     = a_typed_shade;
const       fathom_t          a_fathom          = fathom_t::abyss;
const       toggle_t          a_toggle          = tog_off;
const       outer_murky_t     an_outer_murk     = murk::dark;
extern "C" { const shading_t  a_shade_of_C      = stark; }

struct Shaded
{
   enum Within { inner = 2, outer = 3 };
   typedef Within   within_t;

   static const     shading_t      held   = strong;
   static constexpr shading_of_t   fixed  = stark;
   static const     fathom_t       deep   = fathom_t::abyss;
   static const     within_t       own    = outer;
   static const     shading_t      none   = (shading_t) 6;

   int                             kept;
};

template <shading_t S> struct Shade_holder { static const shading_t which = S;   int kept; };

INTEGER_OF (a_shade)           INTEGER_OF (a_typed_shade)     INTEGER_OF (a_further_shade)   INTEGER_OF (a_fixed_shade)
INTEGER_OF (a_static_shade)    INTEGER_OF (an_inline_shade)   INTEGER_OF (a_shade_below)     INTEGER_OF (a_const_shade)
INTEGER_OF (an_aliased_shade)  INTEGER_OF (a_cast_shade)      INTEGER_OF (a_shade_of_none)   INTEGER_OF (a_named_shade)
INTEGER_OF (a_fathom)          INTEGER_OF (a_toggle)          INTEGER_OF (an_outer_murk)     INTEGER_OF (a_shade_of_C)

inline long long   integer_of_a_spaced_shade ()             { return (long long) murk::a_spaced_shade; }
inline long long   integer_of_Shaded         (int which)    { return which == 0 ? (long long) Shaded::held : which == 1 ? (long long) Shaded::fixed
                                                                   : which == 2 ? (long long) Shaded::deep : which == 3 ? (long long) Shaded::own
                                                                   : (long long) Shaded::none; }
inline long long   shade_as_it_is            (shading_t s)  { return (long long) s; }


/* Four forms of a constant which is a character, or a string. (Until 2026-12-11 each was left out: a character which
   is the value of a constant of the interface file of another type of numbers, with a warning; a '#define' with a
   cast to a wide character type, of a wide character, or of a truth value, with nothing said; an array of wide
   characters with a value, with a warning; and a constant string of a typedef of a pointer to 'char', with a
   warning.) */

typedef const char*   text_t;
typedef text_t        caption_t;          /* A typedef of the typedef. */

#define A_CAST_WIDE          ((wchar_t) L'a')
#define A_CAST_WIDE_LETTER   ((wide_letter_t) L'b')
#define A_CAST_UNIT          ((char16_t) u'\u20AC')                /* A universal character name. */
#define A_CAST_ACCENT        ((wchar_t) L'é')                     /* A character which the source holds as two bytes of UTF-8. */
#define A_CAST_POINT         ((char32_t) U'\U0001F600')
#define A_CAST_OF_A_CHAR     ((wchar_t) 'f')
#define A_CAST_TRUTH         ((bool) true)
#define A_CAST_FLAG          ((flag_t) false)
#define A_WIDE_AS_AN_INT     ((int) L'g')
#define A_WIDE_SUM           (L'\u00e9' + 1)

const wchar_t         wide_marks   [3]    = {L'a', L'b', L'c'};
const char16_t        unit_marks   [2]    = {u'\u20AC', u'€'};          /* A universal character name, and the character as the source holds it. */
const char32_t        point_marks  [2]    = {U'\U0001F600', U'g'};
const wide_letter_t   typed_marks  [2]    = {L'h', L'i'};
const wchar_t         some_marks   [4]    = {L'j', L'k'};          /* The rest are zero. */
const wchar_t         no_marks     [2]    = {};
const char32_t        grid_marks   [2][2] = {{U'l', U'm'}, {U'n', U'o'}};

const     text_t      a_text       = "typedef";
const     caption_t   a_caption    = "caption";
constexpr text_t      a_fixed_text = "say \"fixed\"";

namespace letters { const text_t a_spaced_text = "spaced"; }

INTEGER_OF (A_CAST_WIDE)         INTEGER_OF (A_CAST_WIDE_LETTER)   INTEGER_OF (A_CAST_UNIT)
INTEGER_OF (A_CAST_POINT)        INTEGER_OF (A_CAST_OF_A_CHAR)     INTEGER_OF (A_CAST_TRUTH)
INTEGER_OF (A_CAST_FLAG)         INTEGER_OF (A_WIDE_AS_AN_INT)     INTEGER_OF (A_WIDE_SUM)
INTEGER_OF (A_CAST_ACCENT)

inline long long   integer_of_a_signed_a   ()   { return (long long) (signed char)   'a'; }
inline long long   integer_of_a_high_byte  ()   { return (long long) (unsigned char) '\xE9'; }
inline long long   integer_of_a_high_sign  ()   { return (long long) (signed char)   '\xE9'; }
inline long long   integer_of_a_short_line ()   { return (long long) (short)         '\n'; }
inline double      real_of_a_d             ()   { return (double) 'd'; }

inline long long   wide_mark_at   (int at)            { return (long long) wide_marks  [at]; }
inline long long   unit_mark_at   (int at)            { return (long long) unit_marks  [at]; }
inline long long   point_mark_at  (int at)            { return (long long) point_marks [at]; }
inline long long   typed_mark_at  (int at)            { return (long long) typed_marks [at]; }
inline long long   some_mark_at   (int at)            { return (long long) some_marks  [at]; }
inline long long   no_mark_at     (int at)            { return (long long) no_marks    [at]; }
inline long long   grid_mark_at   (int row, int at)   { return (long long) grid_marks  [row][at]; }

inline const char*   the_text         ()   { return a_text; }
inline const char*   the_caption      ()   { return a_caption; }
inline const char*   the_fixed_text   ()   { return a_fixed_text; }
inline const char*   the_spaced_text  ()   { return letters::a_spaced_text; }


/* A constant string which is empty has its value too, the empty string, and so has a static constant member which
   is a string. (Until 2026-12-18 the first was taken to have no value, and was left out, with a warning; the second
   was imported by its symbol, which C++ gives such a member only where something uses it.) */

const char* const   a_blank_text    = "";
const text_t        a_blank_caption = "";

struct Titled
{
  static constexpr const char*      title = "titled";
  static constexpr const char*      blank = "";
  static inline const char* const   fixed = "fixed";

  int n;
};

inline int   length_of_text   (const char* s)   { int n = 0;  while (s [n] != 0) ++n;  return n; }


/* A constant which is declared in no class, and whose value the tool does not work out (a call of a function, a
   member of a template of the library), has it from the wrapper, as a constant member of a class has. (Until
   2026-12-18 it was left out, with a warning, as C++ gives a constant no symbol outside its file.) */

#include <limits>

const int             a_made_count   = twice (21);
constexpr long        a_made_most    = (std::numeric_limits<int>::max) ();
static const double   a_made_ratio   = twice (3) / 4.0;
const bool            a_made_truth   = twice (1) == 2;
const Marks           a_made_mark    = (Marks) twice (10);

namespace letters { const char a_made_letter = (char) twice (33); }


/* A constant which is written with braces and no equals sign has its value from the wrapper too: the parser passes
   over the braces, and keeps no value. (Until 2026-12-18 it was left out, with a warning, and a member of a class
   which is written so was imported by a symbol which C++ gives it only where something uses it.) */

const int          a_braced_count {3};
constexpr double   a_braced_ratio {2.5};
const Marks        a_braced_mark  {High_mark};

struct Braced
{
  static constexpr int depth {4};

  int n;
};


/* A wide string which a '#define' or a directive gives is a pointer to its characters, which the wrapper defines and
   Ada imports. (Until 2026-12-18 the text between its quotes was written as its value, which names nothing: the spec
   of a module with one did not compile.) */

#define A_WIDE_TITLE   L"title"
#define A_WIDE_MIXED   L"a\u20acb\t\"q\\"

inline int   wide_length   (const wchar_t*  s)          { int n = 0;  while (s [n] != 0) ++n;  return n; }
inline int   wide_at       (const wchar_t*  s, int i)   { return (int) s [i]; }
inline int   at_16         (const char16_t* s, int i)   { return (int) s [i]; }
inline int   at_32         (const char32_t* s, int i)   { return (int) s [i]; }


/* A constant pointer to a wide string has no symbol in C++, and Ada no literal for it: the wrapper gives it too.
   (Until 2026-12-18 it was left out, with a warning, and a member of a class which is one was imported by a symbol
   which C++ gives it only where something uses it.) */

const wchar_t* const        a_wide_name   = L"name\u20ac";
constexpr const char16_t*   a_name_16     = u"sixteen";

namespace letters { const char32_t* const a_name_32 = U"t\U0001F600"; }

struct Worded
{
  static constexpr const wchar_t* label = L"label";

  int n;
};


/* A universal character name in a narrow string is the bytes of UTF-8 which it stands for, and an escaped question
   mark is a question mark. (Until 2026-12-18 the core's scanner left each as it is written, with its backslash, so
   that the string of the binding held the text of the escape: six characters for a name of three bytes.) */

#define A_NAMED_TEXT     "a\u20acb"
#define A_QUERY_TEXT     "what\?"
#define A_BIG_TEXT       "x\U0001F600y"
#define A_SLASHED_TEXT   "a\\u20acb"          /* A backslash and six characters, which is no name. */

const char* const   a_named_pointer    = "d\u00e9f";
const char          a_named_array []   = "\u20ac\?";

inline int   named_length   (const char* s = "d\u00e9f")   { return length_of_text (s); }


/* A wide string which is the value of an array is its characters and its nul, as a narrow one is. (Until 2026-12-18
   the array was left out, with a warning.) */

const wchar_t    a_wide_array   []    = L"ab\u20ac";
const wchar_t    a_wide_room    [6]   = L"ab";
const char16_t   an_array_16    []    = u"s\U0001F600";     /* Whose last character is a surrogate pair. */
const char32_t   an_array_32    []    = U"t\U0001F600";


/* A string with a nul within it is all of its characters to an array which it is the value of, as 'sizeof' counts
   them: what follows that nul too, and the nul which ends the string. (Until 2026-12-27 the array was as long as the
   string up to its first nul, with nothing said: the module read the text of the literal as a string of C, and the
   core's own copy of that text held what the heap had in the place of what follows the nul.) A pointer to such a
   string is as it was: a string of C ends at its nul. */

const char          two_parts     []    = "ab\0cd";
const char          parts_in_room [8]   = "ab\0cd";
const char          ends_twice    []    = "ab\0";
const char          starts_at_nul []    = "\0ab";
const char          nul_alone     []    = "\0";
const char          joined_parts  []    = "ab\0" "cd" "\x00" "ef";     /* Three literals, which are one string. */
const char          octal_parts   []    = "a\000b\0001";               /* An escape of three digits, and a '1' after the second. */
const char          high_parts    []    = "\xe9\0\xff";
const wchar_t       wide_parts    []    = L"ab\0cd";
const wchar_t       wide_in_room  [8]   = L"a\0b";
const char16_t      parts_16      []    = u"a\0\U0001F600";            /* A surrogate pair after the nul. */
const char32_t      parts_32      []    = U"a\0b";
constexpr char      fixed_parts   []    = "x\0y";
const char* const   pointed_parts       = "ab\0cd";

#define PARTS_TEXT        "ab\0cd"
#define PARTS_WIDE_TEXT   L"ab\0cd"

struct Parted   { static constexpr char held [] = "xy\0z"; };

#define PARTS_LENGTH(the_Array)   ((int) (sizeof (the_Array) / sizeof (the_Array [0])))

inline int   parts_length (int which)     /* The number of the elements of each, as the compiler has it. */
{
  switch (which)
  {
    case  0:   return PARTS_LENGTH (two_parts);
    case  1:   return PARTS_LENGTH (parts_in_room);
    case  2:   return PARTS_LENGTH (ends_twice);
    case  3:   return PARTS_LENGTH (starts_at_nul);
    case  4:   return PARTS_LENGTH (nul_alone);
    case  5:   return PARTS_LENGTH (joined_parts);
    case  6:   return PARTS_LENGTH (octal_parts);
    case  7:   return PARTS_LENGTH (high_parts);
    case  8:   return PARTS_LENGTH (wide_parts);
    case  9:   return PARTS_LENGTH (wide_in_room);
    case 10:   return PARTS_LENGTH (parts_16);
    case 11:   return PARTS_LENGTH (parts_32);
    case 12:   return PARTS_LENGTH (fixed_parts);
    case 13:   return PARTS_LENGTH (Parted::held);
    default:   return -1;
  }
}

inline long   part_of (int which, int i)     /* And each element, by its number. */
{
  switch (which)
  {
    case  0:   return (unsigned char) two_parts     [i];
    case  1:   return (unsigned char) parts_in_room [i];
    case  2:   return (unsigned char) ends_twice    [i];
    case  3:   return (unsigned char) starts_at_nul [i];
    case  4:   return (unsigned char) nul_alone     [i];
    case  5:   return (unsigned char) joined_parts  [i];
    case  6:   return (unsigned char) octal_parts   [i];
    case  7:   return (unsigned char) high_parts    [i];
    case  8:   return (long)          wide_parts    [i];
    case  9:   return (long)          wide_in_room  [i];
    case 10:   return (long)          parts_16      [i];
    case 11:   return (long)          parts_32      [i];
    case 12:   return (unsigned char) fixed_parts   [i];
    case 13:   return (unsigned char) Parted::held  [i];
    default:   return -1;
  }
}


/* An array which 'constexpr' declares is constant, though its type has no qualifier, and is given its value as one
   which 'const' declares is. (Until 2026-12-18 it was left out, with a warning.) */

constexpr int      fixed_steps  [3]      = {1, 2, 3};
constexpr double   fixed_scales []       = {0.5, 1.5};
constexpr char     fixed_name   []       = "abc";
constexpr int      fixed_grid   [2][2]   = {{1, 2}, {3, 4}};

inline int      fixed_step_at    (int i)          { return fixed_steps  [i]; }
inline double   fixed_scale_at   (int i)          { return fixed_scales [i]; }
inline int      fixed_grid_at    (int i, int j)   { return fixed_grid   [i][j]; }
inline int      fixed_name_size  ()               { return (int) sizeof (fixed_name); }


/* A literal of an enumeration is, to an expression which names it, of the type which C++ gives it. Where its
   enumeration names its underlying type it is of that type, within the braces and after them. Where it names none,
   it is within the braces of the type of its value (or of that of the literal before it), and after them of the type
   which the compiler gives the enumeration for all its literals. (Until 2026-12-11 it was of the first type which
   holds its own value: 'flag_all = ~flag_none' was -1, 'sign_all + 1LL' was 0 and 'beyond_none - 1' was -1, with nothing
   said.) */

enum class Flags_over : unsigned             { flag_none  = 0,  flag_all    = ~flag_none,  flag_most = flag_all >> 1 };
enum       Plain_over : unsigned             { plain_none = 0,  plain_all   = ~plain_none, plain_low = plain_none - 4 };
enum class Long_over  : unsigned long long   { long_none  = 0,  long_all    = ~long_none };
enum       Byte_over  : unsigned char        { byte_none  = 0,  byte_all    = (unsigned char) ~byte_none,  byte_few = byte_all - 250 };
enum       Short_over : short                { short_low  = -3, short_twice = short_low * 2 };
enum class Plain_scope                       { scope_three = 3, scope_not   = ~scope_three };

enum No_sign  { sign_none   = 0u, sign_all   = ~sign_none };             /* It has no sign within the braces. */
enum Beyond   { beyond_none = 0,  beyond_big = 4000000000 };             /* An 'unsigned' once it is whole. */
enum Both     { both_low    = -1, both_big   = 4000000000 };             /* A 'long' once it is whole. */
enum Grows    { grows_big   = 4000000000u, grows_twice = grows_big * 2,  /* Which wraps: 3705032704. */
                grows_wide  = 4000000000,  grows_more  = grows_wide * 2 };    /* Which does not: 8000000000. */

/* The type of a literal with no value which is beyond the type of the one before it is left to the compiler. This is
   the choice of GCC, which the tool has: the first of 'int', 'unsigned', 'long' and 'unsigned long' which holds it. */

enum Past     { past_last   = 2147483647,  past_next,  past_has_no_sign = (past_next - 2147483649u > 0),  past_size = sizeof (past_next) };

enum { loose_none = 0u, loose_all = ~loose_none };
enum { apart_none = 0,  apart_big = 4000000000 };

const unsigned long long   flags_wide     = (unsigned long long) Flags_over::flag_all;     /* 4294967295, and not all ones of 64 bits. */
const unsigned long long   long_wide      = (unsigned long long) Long_over::long_all;      /* All ones of 64 bits. */
const long long            scope_less     = (long long) Plain_scope::scope_not;            /* -4. */
const long long            plain_sum      = plain_all + 1LL;                               /* 4294967296, and not 0. */
const long long            plain_below    = plain_none - 1;                                /* 4294967295, and not -1. */
const long long            plain_is_above = (plain_none - 1 > 0);                          /* 1. */
const long long            byte_below     = byte_none - 1;                                 /* -1: a byte is promoted to an 'int'. */
const long long            short_below    = short_low - 1;                                 /* -4. */
const long long            sign_sum       = sign_all + 1LL;                                /* 4294967296. */
const long long            beyond_below   = beyond_none - 1;                               /* 4294967295. */
const long long            both_twice     = both_big * 2;                                  /* 8000000000, and not 3705032704. */
const long long            both_below     = both_low - 1;                                  /* -2. */
const long long            both_size      = sizeof (both_low);                             /* 8. */
const long long            beyond_size    = sizeof (beyond_none);                          /* 4. */
const long long            loose_sum      = loose_all + 1LL;                               /* 4294967296. */
const long long            apart_below    = apart_none - 1;                                /* 4294967295. */

/* A literal which is named from another scope than its own has the type of its own enumeration: one of a namespace,
   one of a class, and one which a class has from its base, where a literal of the same name belongs to another. */

namespace near_flags { enum Near_set : unsigned { nothing = 0, entire = ~nothing };                      const long long near_sum = entire + 1LL; }
namespace far_flags  { enum Far_set             { nothing = 7, entire = nothing - 8, far = 3000000000 };  const long long far_sum  = entire + 1LL; }

const long long   from_near = near_flags::entire + 1LL;       /* 4294967296. */
const long long   from_far  = far_flags::nothing - 8;        /* -1. */

struct Reach_base    { enum Reach { reach_none = 0, reach_big = 4000000000 };   static const long long within = reach_none - 1; };
struct Other_reach   { enum Reach { reach_none = 5, reach_low = -1, reach_far = 4000000000 }; };
struct Reach_derived : Reach_base { static const long long inherited = reach_none - 1; };       /* 4294967295. */

const long long   from_class = Reach_base::reach_none - 1;   /* 4294967295. */
const long long   from_other = Other_reach::reach_none - 6;  /* -1. */

#define VALUE_OF(NAME, VALUE)   inline long long   value_of_##NAME () { return (long long) (VALUE); }

VALUE_OF (flag_all,  Flags_over::flag_all)   VALUE_OF (flag_most,   Flags_over::flag_most)   VALUE_OF (scope_not,  Plain_scope::scope_not)
VALUE_OF (plain_all, plain_all)              VALUE_OF (plain_low,   plain_low)               VALUE_OF (byte_all,   byte_all)
VALUE_OF (byte_few,  byte_few)               VALUE_OF (short_twice, short_twice)             VALUE_OF (sign_all,   sign_all)
VALUE_OF (beyond_big, beyond_big)            VALUE_OF (both_big,    both_big)                VALUE_OF (grows_twice, grows_twice)
VALUE_OF (grows_more, grows_more)            VALUE_OF (past_next,   past_next)               VALUE_OF (past_has_no_sign, past_has_no_sign)
VALUE_OF (past_size,  past_size)             VALUE_OF (loose_all,   loose_all)               VALUE_OF (apart_big,  apart_big)
VALUE_OF (near_entire, near_flags::entire)   VALUE_OF (far_entire,  far_flags::entire)       VALUE_OF (within,     Reach_base::within)
VALUE_OF (inherited,  Reach_derived::inherited)

inline unsigned long long   value_of_long_all ()   { return (unsigned long long) Long_over::long_all; }

INTEGER_OF (scope_less)    INTEGER_OF (plain_sum)    INTEGER_OF (plain_below)    INTEGER_OF (plain_is_above)   INTEGER_OF (byte_below)
INTEGER_OF (short_below)   INTEGER_OF (sign_sum)     INTEGER_OF (beyond_below)   INTEGER_OF (both_twice)       INTEGER_OF (both_below)
INTEGER_OF (both_size)     INTEGER_OF (beyond_size)  INTEGER_OF (loose_sum)      INTEGER_OF (apart_below)      INTEGER_OF (from_near)
INTEGER_OF (from_far)      INTEGER_OF (from_class)   INTEGER_OF (from_other)

inline long long            integer_of_near_sum   ()   { return near_flags::near_sum; }
inline long long            integer_of_far_sum    ()   { return far_flags::far_sum; }
inline unsigned long long   integer_of_flags_wide ()   { return flags_wide; }
inline unsigned long long   integer_of_long_wide  ()   { return long_wide; }


/* A macro whose value holds the size of a type ('#define MAXCONDLEN_1 (MAXCONDLEN - sizeof(char*))', of hunspell) is
   a constant, as it is in C. (Until 2026-12-18 the preprocessor of the core handed none on, as upstream does not, and
   nothing was said of it.) The size of a class is not known as a constant is worked out: a macro of it is left out,
   with a warning. */

struct sized_hidden;
struct sized_pair   { int first;  char second; };

typedef double          sized_real;
typedef unsigned char   sized_octet;

#define SIZED_LENGTH         20
#define SIZED_LESS_POINTER   (SIZED_LENGTH - sizeof(char*))
#define SIZED_TWO_POINTERS   (2 * sizeof (void *))
#define SIZED_BITS_OF_LONG   (sizeof (long) * 8)
#define SIZED_SUM            (sizeof (int) + sizeof (short) + sizeof (sized_octet))
#define SIZED_AS_AN_INT      ((int) sizeof (int))                 /* A cast ahead of the size. */
#define SIZED_BELOW_ZERO     ((int) sizeof (int) - 100)           /* An 'int', so it is below zero. */
#define SIZED_ABOVE_ZERO     (sizeof (int) - 100)                 /* Unsigned, so it wraps. */
#define SIZED_IS_WIDE        (sizeof (long) == 8)
#define SIZED_CHOSEN         (sizeof (long) > 4 ? 64 : 32)
#define SIZED_TYPEDEF        sizeof (sized_real)                  /* The size of the type of Ada. */
#define SIZED_FOUR           sizeof (int [4])
#define SIZED_DECLARED       sizeof (sized_hidden*)               /* A type which the package of the module cannot name: the number. */
#define SIZED_PAIR_POINTER   sizeof (sized_pair*)
#define SIZED_STRUCT_POINTER sizeof (struct sized_pair *)
#define SIZED_TRUTH          sizeof (bool)
#define SIZED_LONG_DOUBLE    sizeof (long double)
#define SIZED_WIDE_LETTER    sizeof (wchar_t)
#define SIZED_HALF_AGAIN     (sizeof (int) * 1.5)                 /* A 'double'. */
#define SIZED_PAIR           sizeof (sized_pair)                  /* Given by the wrapper (until 2026-12-18 it was left out). */

INTEGER_OF (SIZED_LESS_POINTER)   INTEGER_OF (SIZED_TWO_POINTERS)     INTEGER_OF (SIZED_BITS_OF_LONG)   INTEGER_OF (SIZED_SUM)
INTEGER_OF (SIZED_AS_AN_INT)      INTEGER_OF (SIZED_BELOW_ZERO)       INTEGER_OF (SIZED_IS_WIDE)        INTEGER_OF (SIZED_CHOSEN)
INTEGER_OF (SIZED_TYPEDEF)        INTEGER_OF (SIZED_FOUR)             INTEGER_OF (SIZED_DECLARED)       INTEGER_OF (SIZED_PAIR_POINTER)
INTEGER_OF (SIZED_STRUCT_POINTER) INTEGER_OF (SIZED_TRUTH)            INTEGER_OF (SIZED_LONG_DOUBLE)    INTEGER_OF (SIZED_WIDE_LETTER)

inline unsigned long   unsigned_of_SIZED_ABOVE_ZERO ()   { return SIZED_ABOVE_ZERO; }
inline double          real_of_SIZED_HALF_AGAIN     ()   { return SIZED_HALF_AGAIN; }
inline int             size_of_the_pointer_stated   ()   { return (int) sizeof (sized_pair*); }


/* The size of a type which is no number: of an enumeration, of a typedef of a pointer, of an array or of a pointer to
   a function, of an array of a typedef, and of a type which is written with a qualifier. (Until 2026-12-18 the
   evaluator knew the sizes of the numbers, of the pointers which are written with a star and of the arrays of numbers
   alone: a macro of any of these was left out, with a warning.) */

enum       sized_hue                { hue_red, hue_green, hue_blue };
enum       sized_tiny : unsigned char { tiny_one, tiny_two };
enum class sized_far  : long long   { far_one, far_two };
enum       sized_tight              { tight_one, tight_two } __attribute__ ((packed));
enum       sized_great              { great_one = 5000000000, great_two };

typedef sized_pair*      sized_ref;
typedef int              sized_quad [4];
typedef sized_quad       sized_grid [3];
typedef sized_hue        sized_tint;
typedef void           (*sized_handler) (int);
typedef const char*      sized_text;

namespace sized_geo { enum heading { north, south };  typedef long span;  typedef span* span_ref; }

#define SIZED_OF_HUE       sizeof (sized_hue)
#define SIZED_OF_TINY      sizeof (sized_tiny)
#define SIZED_OF_FAR       sizeof (sized_far)
#define SIZED_OF_TIGHT     sizeof (sized_tight)
#define SIZED_OF_GREAT     sizeof (sized_great)
#define SIZED_OF_TINT      sizeof (sized_tint)
#define SIZED_OF_REF       sizeof (sized_ref)
#define SIZED_OF_QUAD      sizeof (sized_quad)
#define SIZED_OF_GRID      sizeof (sized_grid)
#define SIZED_OF_HANDLER   sizeof (sized_handler)
#define SIZED_OF_TEXT      sizeof (sized_text)
#define SIZED_OF_OCTETS    sizeof (sized_octet [16])
#define SIZED_OF_TWO_DIM   sizeof (sized_octet [2][3])
#define SIZED_OF_CONSTANT  sizeof (const sized_geo::span)
#define SIZED_OF_VOLATILE  sizeof (volatile int)
#define SIZED_OF_HEADING   sizeof (sized_geo::heading)
#define SIZED_OF_SPAN_REF  sizeof (sized_geo::span_ref)
#define SIZED_OF_REFS      sizeof (sized_ref [5])
#define SIZED_OF_SEVERAL   (sizeof (sized_hue [3]) + sizeof (sized_tint))
#define SIZED_OF_PAIRS     sizeof (sized_pair [2])              /* An array of a class: given by the wrapper, as the size of the class is. */

INTEGER_OF (SIZED_OF_HUE)        INTEGER_OF (SIZED_OF_TINY)       INTEGER_OF (SIZED_OF_FAR)        INTEGER_OF (SIZED_OF_TIGHT)
INTEGER_OF (SIZED_OF_GREAT)      INTEGER_OF (SIZED_OF_TINT)       INTEGER_OF (SIZED_OF_REF)        INTEGER_OF (SIZED_OF_QUAD)
INTEGER_OF (SIZED_OF_GRID)       INTEGER_OF (SIZED_OF_HANDLER)    INTEGER_OF (SIZED_OF_TEXT)       INTEGER_OF (SIZED_OF_OCTETS)
INTEGER_OF (SIZED_OF_TWO_DIM)    INTEGER_OF (SIZED_OF_CONSTANT)   INTEGER_OF (SIZED_OF_VOLATILE)   INTEGER_OF (SIZED_OF_HEADING)
INTEGER_OF (SIZED_OF_SPAN_REF)   INTEGER_OF (SIZED_OF_REFS)       INTEGER_OF (SIZED_OF_SEVERAL)


/* A real literal of a 'long double' which has an exponent and no point, and what names one. Each is a real number to
   Ada, where a literal with no point is an integer there. (A '#define' of one which is beyond the type, which C takes
   for infinity, is left out with a warning, as one beyond a 'double' is: the interface file has it. Until 2026-12-18
   it was given as it is written, '1e10000', and the spec did not compile. Found by 'HUGE_VALL' of <math.h>.) */

#define A_LONG_GREAT         1e4000L
#define A_LONG_SLIGHT        1e-4000L
#define TWICE_A_LONG_GREAT   (A_LONG_GREAT * 2)

LONG_REAL_OF (A_LONG_GREAT)   LONG_REAL_OF (A_LONG_SLIGHT)   LONG_REAL_OF (TWICE_A_LONG_GREAT)


/* A '#define' which is a string of UTF-16 or of UTF-32 is a pointer to its characters, of the type which its prefix
   says, as a wide string is: the wrapper defines it and Ada imports it. So is one which is joined of several strings,
   of which one has the prefix, and a raw one. A string of UTF-8 is a narrow one. (Until 2026-12-18 the core's
   scanner dropped the prefix, as upstream's does, and each was a narrow string of the same text, where C++ has a
   'const char16_t*' or a 'const char32_t*'.) */

#define A_MACRO_16     u"title"
#define A_MACRO_32     U"title"
#define A_MACRO_8      u8"title"
#define A_JOINED_16    "one" u"two"
#define A_JOINED_32    U"one" "two"
#define A_RAW_16       uR"(a\n)"
#define A_BLEND_16     u"a\u20acb\t\"q\\"
#define A_BLEND_32     (U"t\U0001F600")
#define AN_EMPTY_16    u""

inline int   length_16   (const char16_t* s)   { int n = 0;  while (s [n] != 0) ++n;  return n; }
inline int   length_32   (const char32_t* s)   { int n = 0;  while (s [n] != 0) ++n;  return n; }


/* A macro whose value is the size of a class, or is worked out from one, is a constant which the wrapper gives, of
   the type which C++ gives the expression: the tool lays a class out after its constants are made, and the compiler
   knows the size. The class is one which the macro names as it is known outside any scope. (Until 2026-12-18 each
   was left out, with a warning.) */

namespace sizes
{
  struct Spot  { int x, y;   char tag; };
  struct Crate { struct Part { long a;   char b; };   Part p;   int n; };
}

struct Sized_spot { double d;   char c; };
typedef Sized_spot sized_spot_t;

#define THE_SIZE_OF_A_SPOT      sizeof (sizes::Spot)
#define THE_SIZE_OF_A_PART      sizeof (sizes::Crate::Part)
#define THE_SIZE_OF_A_TYPEDEF   sizeof (sized_spot_t)
#define THE_SIZE_IS_GREAT       (sizeof (Sized_spot) > 8)
#define THE_SIZE_OR_A_LONG      (sizeof (Sized_spot) > 8 ? 1 : 2L)
#define THE_SIZE_AS_A_REAL      (sizeof (Sized_spot) * 1.5)
#define THE_SIZE_SHIFTED        (1u << (sizeof (Sized_spot) / 4))

inline unsigned long  size_as_compiled      (int which)   { return which == 0 ? THE_SIZE_OF_A_SPOT : which == 1 ? THE_SIZE_OF_A_PART : THE_SIZE_OF_A_TYPEDEF; }
inline bool           great_as_compiled     ()            { return THE_SIZE_IS_GREAT; }
inline long           long_as_compiled      ()            { return THE_SIZE_OR_A_LONG; }
inline double         real_as_compiled      ()            { return THE_SIZE_AS_A_REAL; }
inline unsigned       shifted_as_compiled   ()            { return THE_SIZE_SHIFTED; }


/* What the constants of an enumeration which the interface file makes are held against: the values which the compiler has for them, and
   enumerations of a namespace and of a class whose literals the compiler alone knows. */

namespace murk
{
  enum Late { late_one = twice (4), late_two };     /* 8 and 9. */

  struct Keeps { enum Later { later_one = twice (5) };   int kept; };
}

enum class Vast : unsigned long long { vast_most = 18000000000000000000u };

#define A_LATE_SHADE   murk::late_two

inline Shading   the_shade_of_now = stark;

inline long long            fathom_as_it_is   (Fathom f)               { return (long long) f; }
inline long long            within_as_it_is   (Shaded::Within w)       { return (long long) w; }
inline long long            murky_as_it_is    (murk::Murky m)          { return (long long) m; }
inline long long            late_as_it_is     (murk::Late l)           { return (long long) l; }
inline long long            later_as_it_is    (murk::Keeps::Later l)   { return (long long) l; }
inline unsigned long long   vast_as_it_is     (Vast v)                 { return (unsigned long long) v; }

inline long long            shade_as_compiled (int which)              { return (long long) (which == 0 ? (Shading) 6   : which == 1 ? (Shading) 3
                                                                                           : which == 2 ? (Shading) -3  : which == 3 ? (Shading) 4.7
                                                                                           : which == 4 ? (Shading) 4294967294u
                                                                                           :              (Shading) sizeof (Sized_spot)); }


/* What a '%constant' of the interface file which is a pointer names: one which is null, an address which is no object, and an object of
   the library, a text among them. */

struct Kept_mark { int mark; };

typedef Kept_mark*   mark_ref;
typedef const char*  label_t;

inline Kept_mark     the_kept_mark = {7};
inline const char*   the_kept_label = "kept";

inline Kept_mark*    the_kept_one  ()                      { return &the_kept_mark; }
inline int           mark_of       (const Kept_mark* m)    { return m ? m->mark : -1; }
inline bool          is_the_end    (const void* p)         { return p == (const void*) -1; }


/* Constant pointers of the header which are null, however that is written, and constants whose values are worked out of one. (Until
   2026-12-20 each to a 'char', and each whose null is cast or names another, was left out with a warning.) */

const char* const             null_text      = nullptr;
const char* const             null_cast      = (const char*) 0;
char* const                   null_static    = static_cast<char*> (nullptr);
const char* const             null_as_well   = null_text;
const label_t                 null_label     = 0;
constexpr const char*         null_constexpr = nullptr;
inline constexpr const char*  null_inline    = nullptr;
const int* const              null_number    = (int*) 0;
const int* const              null_number_2  = null_number;
void* const                   null_place     = (void*) 0L;
const Kept_mark* const        null_mark      = static_cast<const Kept_mark*> (0);

namespace murk { const char* const null_within = nullptr; }

const int                     null_which     = null_text ? 1 : 2;
const int                     null_size      = sizeof (null_text);
enum Of_null { null_eight = sizeof (null_text), null_next };

inline bool   is_a_null_text     (const char* t)    { return t == nullptr; }
inline int    null_as_compiled   (int which)        { return which == 0 ? null_which : which == 1 ? null_size : which == 2 ? (int) null_eight : (int) null_next; }


/* Constant pointers whose value is neither null nor a text: each has it from the wrapper. */

inline int                 a_spot       = 7;
static void* const         no_such_place = (void*) -1;
static const char          spoken []    = "abc";
static const char* const   spoken_too   = spoken;
static int* const          at_the_spot  = &a_spot;
static const char* const   in_braces    {nullptr};
namespace gloom { static int* const spot_too = &a_spot + 1;   typedef int* spot_ptr;   static const spot_ptr by_typedef = &a_spot; }

inline int which_spot (const int* p)   { return p == &a_spot ? 1 : p == &a_spot + 1 ? 2 : 0; }


/* Values which would each make a line of more characters than a compiler of Ada reads: an array of numbers, one of wide characters,
   and a text, which holds what begins and ends a text of Ada. */

#define LL_4(n)      n, n + 1, n + 2, n + 3
#define LL_16(n)     LL_4 (n),    LL_4 (n + 4),      LL_4 (n + 8),      LL_4 (n + 12)
#define LL_64(n)     LL_16 (n),   LL_16 (n + 16),    LL_16 (n + 32),    LL_16 (n + 48)
#define LL_256(n)    LL_64 (n),   LL_64 (n + 64),    LL_64 (n + 128),   LL_64 (n + 192)
#define LL_1024(n)   LL_256 (n),  LL_256 (n + 256),  LL_256 (n + 512),  LL_256 (n + 768)
#define LL_4096(n)   LL_1024 (n), LL_1024 (n + 1024), LL_1024 (n + 2048), LL_1024 (n + 3072)

const unsigned   long_numbers [4096] = { LL_4096 (4000000000u) };
const char32_t   long_marks   [2048] = { LL_1024 (0x1F600), LL_1024 (0x20) };

#define LT_16        "ab\"c, d'; (e)\\."
#define LT_64        LT_16  LT_16  LT_16  LT_16
#define LT_256       LT_64  LT_64  LT_64  LT_64
#define LT_1024      LT_256 LT_256 LT_256 LT_256
#define LT_8192      LT_1024 LT_1024 LT_1024 LT_1024 LT_1024 LT_1024 LT_1024 LT_1024

const char* const   long_text = LT_8192 LT_8192 LT_8192 LT_8192 LT_8192;

inline unsigned  long_number_at (int i)   { return long_numbers [i]; }
inline unsigned  long_mark_at   (int i)   { return (unsigned) long_marks [i]; }
inline bool      is_long_text   (const char* t)   { const char* e = long_text;   while (*t && *t == *e) { ++t;  ++e; }   return *t == *e; }


/* A character of UTF-8 is a 'char' in C++17, as which this is compiled, and has its sign ('parser_forms_7' has it of C++20). */

const int   high_of_8   = u8'\xE9';

inline int  high_of_8_is ()   { return high_of_8; }


/* Literals of an enumeration whose values are wide characters. (Until 2026-12-20 each ended the run: 'Type error. Expecting an
   integral type'.) */

enum kinds_of_mark { PLAIN_KIND = 'a', WIDE_KIND = L'b', EURO_KIND = u'\u20AC', FACE_KIND = U'\U0001F600', BYTE_KIND = u8'c', SUM_KIND = L'a' + 10, AFTER_KIND };

inline int  wide_mark_is (kinds_of_mark m)   { return m; }
