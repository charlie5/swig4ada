/* Constants and enumerations of every kind. */

#define COUNT       12
#define SCALE       2.5
#define NAME        "constants"
#define LETTER      'x'
#define FLAGS       (0x10 | 0x03)
#define SHIFTED     (1 << 6)
#define NEGATIVE    (-7)
#define DERIVED     (COUNT * 2 + 1)
#define QUOTED      "a \"quoted\" word"
#define TABBED      "one\ttwo"
#define BINARY      0b1010
#define PACKED      (('a' << 8) | 'b')
#define LETTER_SUM  ('A' + 2)
#define COMPARED    (COUNT > 10)
#define REMAINDER   (COUNT % 5)
#define IN_ORDER    (10 - 4 + 3)
#define SUM_SHIFTED (1 + 2 << 3)
#define AND_THEN_OR (6 & 3 | 8)
#define TWICE_MINUS (- - 5)
#define OCTAL       0755
#define OCTAL_SUM   (010 + 1)
#define CAST_SEVENTH     ((float) 1.0 / 7 * 3.0f)     /* Worked out in 'float', as C works it out. */
#define DOUBLE_SEVENTH   (1.0 / 7 * 3.0)
#define CAST_TRUNCATED   ((int) 2.5 * 2)
#define CAST_ALL_ONES    ((unsigned) -1)
#define CAST_BYTE        ((unsigned char) 300)
#define CAST_SIGNED_BYTE ((signed char) 200)
#define CAST_SHORT_MINUS ((short) -1)                 /* Of the type of the cast, where the operand has a sign. */
#define CAST_LONG_NOT    ((long) ~0)
#define CAST_NOT_ZERO    ((unsigned) !0)

typedef float real_t;

const real_t real_eps      = (real_t) 1e-6;
const real_t real_more     = real_eps * 3;
const float  float_seventh = 1.0f / 7 * 3.0f;

const unsigned named_all_ones = static_cast<unsigned> (-1);     /* The other forms of a cast. */
const short    call_short     = short (70000) + 1;
const unsigned call_unsigned  = unsigned (-1);                   /* Which the core writes 'unsigned int(-1)'. */

typedef unsigned char byte_t;

const byte_t   call_byte      = byte_t (300);                   /* Through a typedef. */
const int      byte_sum       = (byte_t) 301 + 1;

const int      limit   = 100;
const double   epsilon = 0.25;

const int    flat_grid  [2][2]    = {1, 2, 3, 4};             /* Arrays whose values leave out the braces within, */
const int    mixed_grid [2][3]    = {{1, 2}, 3, 4, 5};        /* which fill their rows in order.                  */
const int    open_grid  [][2]     = {1, 2, 3};
const int    flat_cube  [2][2][2] = {{1, 2, {3, 4}}, 5};
const double real_grid  [2][2]    = {1.5, 2.5, 3.5};

const bool   switches [3]         = { true, false, true };    /* An array of truth values.                       */
const int    nothing  [2]         = {};                       /* Empty braces: each element is zero.             */
const double no_reals [2]         = {};
const char   no_text  []          = "";                       /* The empty string, which is its nul alone.       */
const char   blank    [3]         = "";

typedef const int fixed_t;
fixed_t      steps    [3]         = { 3, 4, 5 };              /* Elements which are constant through a typedef:  */
inline int   c_steps (int i)      { return steps [i]; }       /* the array has no symbol, and is given its value. */

const char   slashes [2]          = { '\\', 'a' };                /* A backslash, which is written with another, */
const char   quoted  [4]          = { 'b', '\\', '\'', 'c' };      /* and a quote after one.                      */

enum Level        { Low = -1, Middle, High = 10, Top };
enum              { anonymous_one = 1, anonymous_five = 5 };
enum Flags        { None = 0, Read = 1, Write = 2, Execute = 4, All = Read | Write | Execute };
enum class Mode   { Off, On, Automatic = 7 };
enum Small : unsigned char  { Tiny = 1, Huge = 200 };
enum Octals       { Eighth = 010, Ninth, Sixteenth = 020 };                                           // values which are octal
enum Marks        { Comma = ',', Newline = '\n', Capital = 'A', After, Escaped = '\x43' + 1 };     // values which are characters
enum shade        { dark, dim };                                                                    // two whose names differ only in case:
enum Shade        { Light, Bright = 5 };                                                            // the later is suffixed

const Level  levels   [3]         = { High, Low };            /* Arrays of an enumeration, with a literal below zero, */
const Level  ladder   [2][2]      = { { Low, Middle }, { Top } };     /* whose elements which are not given are 'Middle'. */
const Level  lowest               = Low;                      /* And a constant of that literal.                      */

struct Limits {
  enum Kind { Soft, Hard = 3 };
  static const int maximum = 64;
  static int    clamp (int value)        { return value > maximum ? maximum : value; }
  static Kind   kind_of (int value)      { return value > maximum ? Hard : Soft; }
};

/* An enumeration of one byte, as a member. */
struct Packet { Small first;  Small second;  int length; };

inline int   packet_sum   (Packet* p)       { return (int) p->first + (int) p->second + p->length; }
inline void  packet_fill  (Packet* p)       { p->first = Huge;  p->second = Tiny;  p->length = 5; }

inline int   level_number (Level l)         { return (int) l; }
inline Level raise_level  (Level l)         { return l == Low ? Middle : l == Middle ? High : Top; }
inline bool  can          (Flags f, Flags wanted)   { return (f & wanted) == wanted; }
inline int   mode_number  (Mode m)          { return (int) m; }
inline Mode  next_mode    (Mode m)          { return m == Mode::Off ? Mode::On : Mode::Automatic; }
inline int   small_number (Small s)         { return (int) s; }
inline void  set_level    (Level* l, Level to)   { *l = to; }
inline void  top_level    (Level& l)        { l = Top; }
inline int   kind_number  (Limits::Kind k)  { return (int) k; }
inline int   mark_number  (Marks m)         { return (int) m; }
inline Marks mark_of      (char c)          { return (Marks) c; }
inline int   c_in_order ()                  { return IN_ORDER; }
inline int   c_sum_shifted ()               { return SUM_SHIFTED; }
inline int   c_and_then_or ()               { return AND_THEN_OR; }
inline int   c_twice_minus ()               { return TWICE_MINUS; }
inline int   c_octal ()                     { return OCTAL; }
inline int   c_octal_sum ()                 { return OCTAL_SUM; }
inline int   octal_mark ()                  { return (int) Eighth; }
inline const char* quoted_text ()           { return QUOTED; }
inline const char* tabbed_text ()           { return TABBED; }
inline float       c_cast_seventh ()        { return CAST_SEVENTH; }
inline double      c_double_seventh ()      { return DOUBLE_SEVENTH; }
inline int         c_cast_truncated ()      { return CAST_TRUNCATED; }
inline unsigned    c_cast_all_ones ()       { return CAST_ALL_ONES; }
inline int         c_cast_byte ()           { return CAST_BYTE; }
inline int         c_cast_signed_byte ()    { return CAST_SIGNED_BYTE; }
inline short       c_cast_short_minus ()    { return CAST_SHORT_MINUS; }
inline long        c_cast_long_not ()       { return CAST_LONG_NOT; }
inline unsigned    c_cast_not_zero ()       { return CAST_NOT_ZERO; }
inline float       c_real_more ()           { return real_more; }
inline float       c_float_seventh ()       { return float_seventh; }
inline unsigned    c_named_all_ones ()      { return named_all_ones; }
inline int         c_call_short ()          { return call_short; }
inline unsigned    c_call_unsigned ()       { return call_unsigned; }
inline int         c_call_byte ()           { return call_byte; }
inline int         c_cast_byte_sum ()       { return byte_sum; }
inline int         c_flat_grid  (int i, int j)          { return flat_grid  [i][j]; }
inline int         c_mixed_grid (int i, int j)          { return mixed_grid [i][j]; }
inline int         c_open_grid  (int i, int j)          { return open_grid  [i][j]; }
inline int         c_flat_cube  (int i, int j, int k)   { return flat_cube  [i][j][k]; }
inline double      c_real_grid  (int i, int j)          { return real_grid  [i][j]; }
inline bool        c_switches   (int i)                 { return switches [i]; }
inline Level       c_levels     (int i)                 { return levels   [i]; }
inline Level       c_ladder     (int i, int j)          { return ladder   [i][j]; }
inline Level       c_lowest     ()                      { return lowest; }
inline char        c_slashes    (int i)                 { return slashes [i]; }
inline char        c_quoted     (int i)                 { return quoted  [i]; }
inline Shade       brighter     (shade s)               { return s == dim ? Bright : Light; }

/* Truth values which are worked out from expressions that begin with a number in another base: each is 0 or 1,
   whatever the base. And one of each other kind of value which is not a number as it stands: a character itself,
   one by its position, and the size of a type. */

#define UNEQUAL_OF_HEX   (0xFF != 255)
#define EQUAL_OF_HEX     (0xFF == 255)
#define LESS_OF_OCTAL    (010 < 8)
#define PLAIN_LETTER     'q'
#define TAB_LETTER       '\t'

const int int_size = sizeof (int);

inline bool c_unequal_of_hex ()   { return UNEQUAL_OF_HEX; }
inline bool c_equal_of_hex   ()   { return EQUAL_OF_HEX; }
inline bool c_less_of_octal  ()   { return LESS_OF_OCTAL; }

/* A number is one token, whatever macros there are of the names of the letters which it holds: its suffix, the
   mark of its base with its digits, and its exponent. */

#define UL            42UL
#define xAB           3
#define e3            7
#define MASK_AB       0xAB
#define THOUSAND      1e3
#define PASTE_UL(a)   a##UL
#define SEVEN_UL      PASTE_UL (7)

inline unsigned long c_ul        ()   { return UL; }
inline int           c_mask_ab   ()   { return MASK_AB; }
inline double        c_thousand  ()   { return THOUSAND; }
inline unsigned long c_seven_ul  ()   { return SEVEN_UL; }


/* The specifiers of a declaration may come in any order: a 'constexpr' which follows the type, of a function and of
   a constant. (Imath has a function so, and the parser of the core took it for a syntax error.) */

inline int constexpr one_more (int number)   { return number + 1; }

static int constexpr after_its_type = 7;


/* A '#define' whose value is an expression of names. One which names a literal of an enumeration, and no more, is a
   constant of that enumeration; an expression of literals, and of constants, is a number; and one which names a
   function, a type or a reserved word is no constant, and is not warned of. (The preprocessor of the core keeps out
   every macro which holds a name, as it cannot know what the name is: libcurl's 'CURLVERSION_NOW', which a program
   is meant to give, was no constant of the binding.) */

#define USUAL_LEVEL       Middle
#define HIGHEST_LEVEL     (Top)
#define READ_AND_WRITE    (Read | Write)
#define ABOVE_THE_TOP     (Top + 1)
#define TWICE_THE_FIVE    (2 * anonymous_five)

#define level_of          level_number             // A function.
#define Level_type        Level                    // A type.
#define level_inline      inline                   // A reserved word.
#define AS_A_LEVEL        ((Level) -1)             // A cast.


/* A conditional of the preprocessor is worked out as C works it out: each operator is done ahead of those which bind
   less tightly, however many stand before it. (The core did the last of them alone when it met one which binds less
   tightly: '1 + 2 * 3 == 8' was '1 + (6 == 8)', which is true; and a sign was done, and the comparison ahead of it was
   not, so that 'SHRT_MIN == -32768 && SHRT_MAX == 32767' was false, and the header of libpng which tests it so, to
   choose its types, ended the run. Upstream SWIG does the same.) */

#if 1 + 2 * 3 == 7
#  define THE_SUM_IS_SEVEN   1
#else
#  define THE_SUM_IS_SEVEN   0
#endif

#if 1 + 2 * 3 == 8
#  define THE_SUM_IS_EIGHT   1
#else
#  define THE_SUM_IS_EIGHT   0
#endif

#if -32768 == -32768 && 32767 == 32767
#  define BOTH_WITH_A_SIGN   1
#else
#  define BOTH_WITH_A_SIGN   0
#endif

#if 2 == -2 && 1
#  define TWO_IS_ITS_NEGATIVE   1
#else
#  define TWO_IS_ITS_NEGATIVE   0
#endif

#if 10 - 4 - 3 == 3 && 16 >> 1 + 1 == 4 && !0 == 1
#  define THE_REST_HOLDS     1
#else
#  define THE_REST_HOLDS     0
#endif


/* A conditional is worked out with numbers which are signed or unsigned, as C works it out: a number is unsigned
   where its suffix says so or where it is beyond the greatest signed number, and a result is unsigned where an
   operand is. (The core worked in a signed 'long' alone, and took a number beyond the greatest for that one: an
   unsigned number was never beyond a signed one, '-1' was below '0U', and a shift, a quotient and a remainder of an
   unsigned number were those of another. A value which is not zero, and whose lower half is, was false. And a '>>'
   which follows a '<' was refused. Upstream SWIG does the same.) Each macro is 1 where its conditional holds for the
   preprocessor which reads this header: SWIG's, for the constant of the binding, and the compiler's, for the function
   below, which says what each is to it. */

#if 18446744073709551615UL > 9223372036854775807L
#  define AN_UNSIGNED_IS_BEYOND     1
#else
#  define AN_UNSIGNED_IS_BEYOND     0
#endif

#if -1 < 0U
#  define MINUS_ONE_IS_BELOW        1
#else
#  define MINUS_ONE_IS_BELOW        0
#endif

#if 18446744073709551615UL >> 63 == 1 && 1U << 63 > 0 && 1 << 63 < 0 && -1 >> 1 == -1
#  define A_SHIFT_KEEPS_ITS_SIGN    1
#else
#  define A_SHIFT_KEEPS_ITS_SIGN    0
#endif

#if ~0U > 0xffffU
#  define EVERY_BIT_IS_MANY         1
#else
#  define EVERY_BIT_IS_MANY         0
#endif

#if 0U - 1 > 0 && 0xFFFFFFFFFFFFFFFF == 18446744073709551615UL
#  define AN_UNSIGNED_WRAPS         1
#else
#  define AN_UNSIGNED_WRAPS         0
#endif

#if 18446744073709551615UL / 2 == 9223372036854775807 && 18446744073709551615UL % 10 == 5 && -7 / 2 == -3 && -7 % 2 == -1
#  define A_QUOTIENT_HAS_ITS_SIGN   1
#else
#  define A_QUOTIENT_HAS_ITS_SIGN   0
#endif

#if 1L << 32
#  define MORE_THAN_AN_INT_HOLDS    1
#else
#  define MORE_THAN_AN_INT_HOLDS    0
#endif

#if 3 < 16 >> 2 && 10 > 3 >> 1
#  define A_SHIFT_AFTER_A_LESS      1
#else
#  define A_SHIFT_AFTER_A_LESS      0
#endif

/* A conditional with the conditional operator. Its condition is all that stands ahead of the '?', the third operand
   of one may be another, its value is unsigned where either operand is, and the operand which is not chosen is not
   worked out, so that a division by zero within it is no error. (The core refused each, with warning 202, and took
   the '#if' for false: four conditionals of <features.h> and <sys/cdefs.h> of the C library, which every header of
   it includes, were so. Upstream SWIG does the same.) */

#if (defined NOT_DEFINED_ANYWHERE ? NOT_DEFINED_ANYWHERE : 0) < 201112 && (defined A_SHIFT_AFTER_A_LESS ? 3 : 0) == 3
#  define A_CHOICE_BY_A_MACRO       1
#else
#  define A_CHOICE_BY_A_MACRO       0
#endif

#if 0 ? 0 : 0 ? 0 : 2 > 1
#  define A_CHOICE_AFTER_A_CHOICE   1
#else
#  define A_CHOICE_AFTER_A_CHOICE   0
#endif

#if 1 + 1 ? 0 : 1
#  define A_SUM_IS_NO_CONDITION     1
#else
#  define A_SUM_IS_NO_CONDITION     0
#endif

#if (1 ? -1 : 0U) > 0
#  define A_CHOICE_IS_UNSIGNED      1
#else
#  define A_CHOICE_IS_UNSIGNED      0
#endif

#if (0 ? 1 / 0 : 5) == 5 && (1 ? 5 : 1 % 0) == 5
#  define ONE_OPERAND_IS_WORKED_OUT 1
#else
#  define ONE_OPERAND_IS_WORKED_OUT 0
#endif

inline int as_the_compiler_has (int which)
{
  static const int the_values [] = { AN_UNSIGNED_IS_BEYOND,   MINUS_ONE_IS_BELOW,        A_SHIFT_KEEPS_ITS_SIGN,   EVERY_BIT_IS_MANY,
                                     AN_UNSIGNED_WRAPS,       A_QUOTIENT_HAS_ITS_SIGN,   MORE_THAN_AN_INT_HOLDS,   A_SHIFT_AFTER_A_LESS,
                                     A_CHOICE_BY_A_MACRO,     A_CHOICE_AFTER_A_CHOICE,   A_SUM_IS_NO_CONDITION,    A_CHOICE_IS_UNSIGNED,
                                     ONE_OPERAND_IS_WORKED_OUT };
  return the_values [which];
}


/* A macro which casts a number to a type of numbers that has a name is a constant of that type, with the value which
   C gives the cast: one to a typedef of an 'unsigned char' wraps as it does, and '(size_t) (-1)' is the greatest
   'size_t'. One which casts to a pointer, or to an enumeration, is none. (The preprocessor of the core keeps out each
   macro which holds a name, and handed on to the Ada module an expression of names alone: 'XML_TRUE' of expat,
   '((XML_Bool) 1)', and 'PNG_SIZE_MAX' of libpng, '((size_t) (-1))', were no constants of their bindings.) Each is
   held against the function below, which says what the compiler has it as. */

#include <stddef.h>

typedef unsigned char   flag_t;
typedef unsigned int    tally_t;
typedef double          share_t;
typedef void          (*undo_t) (void*);

#define FLAG_ON         ((flag_t) 1)
#define FLAG_WRAPPED    ((flag_t) 300)
#define TALLY_MOST      ((tally_t) -1)
#define SIZE_MOST       ((size_t) (-1))
#define SIZE_SHIFTED    ((size_t) 1 << 40)
#define TALLY_AND_ONE   ((tally_t) FLAG_ON + 1)
#define FLAG_AND_ONE    ((flag_t) 255 + 1)             // An 'int', as C adds two of them.
#define SHARE_HALF      ((share_t) 1 / 2)

#define UNDO_NOTHING    ((undo_t) 0)                   // A pointer to a function: no constant.
#define UNDO_ALWAYS     ((undo_t) -1)

inline unsigned long long the_cast_of_the_compiler (int which)
{
  static const unsigned long long the_values [] = { FLAG_ON, FLAG_WRAPPED, TALLY_MOST, SIZE_MOST, SIZE_SHIFTED, TALLY_AND_ONE, FLAG_AND_ONE };
  return the_values [which];
}

inline double the_share_of_the_compiler ()            { return SHARE_HALF; }
inline flag_t flag_given                (flag_t f)    { return f; }
inline int    undone                    (undo_t u)    { return u == UNDO_NOTHING ? 0 : u == UNDO_ALWAYS ? -1 : 1; }


/* Literals of one enumeration which differ by case alone, as the operators of a page of PDF do ('J' and 'j', of
   PoDoFo). Ada takes the two for one name, so the later of each pair is prefixed. */

enum class Stroke { w, J, j, M, m, Q, q, W };

inline int    stroke_number (Stroke s)   { return (int) s; }
inline Stroke stroke_after  (Stroke s)   { return (Stroke) ((int) s + 1); }

/* A literal which has the name of a class that is declared ahead of its enumeration ('Variant', of PoDoFo's
   'PdfPostScriptTokenType', after the structure 'Variant'): the class has a package of that name, so the literal
   is prefixed. */

struct Sprocket { int teeth; };

enum class Part { Chain, Sprocket, Pedal };

inline int part_number (Part p)   { return (int) p; }


/* An enumeration which names its underlying type by a name of the C library, by a typedef or as a wide character is of
   the size of that type, as one which names it by the words of C is ('Small', above). (Until 2026-12-11 each was of
   the size of an 'int': a class which held one did not pass the check of its layout, and a variable of one was
   imported with four bytes where it has one.) */

#include <cstdint>

typedef std::uint16_t      word_t;
using   octet_t            = std::uint8_t;
namespace sized            { typedef std::int8_t tiny_t; }

enum class By_uint8        : std::uint8_t    { u8_low    = 1,     u8_high    = 200 };
enum class By_plain8       : uint8_t         { p8_low    = 1,     p8_high    = 200 };             /* By its name of C. */
enum class By_int8         : std::int8_t     { i8_low    = -5,    i8_high    = 100 };
enum class By_int16        : int16_t         { i16_low   = -300,  i16_high   = 300 };
enum class By_uint16       : std::uint16_t   { u16_low   = 1,     u16_high   = 40000 };
enum class By_uint32       : std::uint32_t   { u32_low   = 1,     u32_high   = 3000000000u };     /* Of the size of an 'int'. */
enum class By_int64        : std::int64_t    { i64_low   = -1,    i64_high   = 5000000000 };
enum class By_uint64       : std::uint64_t   { u64_low   = 1,     u64_high   = 5000000000u };
enum class By_size         : std::size_t     { size_low  = 1,     size_high  = 5000000000u };
enum class By_char16       : char16_t        { c16_low   = 1,     c16_high   = 40000 };           /* A wide character. */
enum class By_char32       : char32_t        { c32_low   = 1,     c32_high   = 70000 };
enum class By_wide         : wchar_t         { wide_low  = 1,     wide_high  = 70000 };
enum class By_word         : word_t          { word_low  = 1,     word_high  = 40000 };           /* A typedef of the interface. */
enum class By_octet        : octet_t         { octet_low = 1,     octet_high = 200 };             /* An alias. */
enum class By_tiny         : sized::tiny_t   { tiny_low  = -5,    tiny_high  = 100 };             /* A typedef of a namespace. */
enum       By_old8         : std::uint8_t    { old_low   = 1,     old_high   = 200 };             /* One which is not scoped. */
enum class By_ahead        : std::uint8_t;                                                        /* One which is declared ahead, */
struct Ahead_holder        { By_ahead held;   char after; };                                      /* and used before it is defined. */
enum class By_ahead        : std::uint8_t    { ahead_low = 1,     ahead_high = 200 };
typedef enum : std::uint8_t                  { typed_low = 1,     typed_high = 200 } By_typedef;  /* One which a typedef names. */
namespace sized            { enum class Within : std::int16_t { within_low = -300, within_high = 300 }; }

struct Sized_holder
{
  enum class Inner : std::uint8_t { inner_low = 1, inner_high = 200 };                           /* One of a class. */

  By_uint8   a;     By_plain8   b;     By_int8        c;     By_int16  d;     By_uint16  e;
  By_uint32  f;     By_int64    g;     By_uint64      h;     By_size   i;     By_char16  j;
  By_char32  k;     By_wide     l;     By_word        m;     By_octet  n;     By_tiny    o;
  By_old8    p;     By_ahead    q;     By_typedef     r;     sized::Within s;  Inner      t;
  char       after;
};

inline void  sized_fill   (Sized_holder* x)
{
  x->a = By_uint8::u8_high;       x->b = By_plain8::p8_high;      x->c = By_int8::i8_low;              x->d = By_int16::i16_low;
  x->e = By_uint16::u16_high;     x->f = By_uint32::u32_high;     x->g = By_int64::i64_high;           x->h = By_uint64::u64_high;
  x->i = By_size::size_high;      x->j = By_char16::c16_high;     x->k = By_char32::c32_high;          x->l = By_wide::wide_high;
  x->m = By_word::word_high;      x->n = By_octet::octet_high;    x->o = By_tiny::tiny_low;            x->p = old_high;
  x->q = By_ahead::ahead_high;    x->r = typed_high;              x->s = sized::Within::within_low;    x->t = Sized_holder::Inner::inner_high;
  x->after = 'z';
}

inline bool  sized_is_low (const Sized_holder* x)
{
  return    x->a == By_uint8::u8_low       && x->b == By_plain8::p8_low      && x->c == By_int8::i8_high
         && x->d == By_int16::i16_high     && x->e == By_uint16::u16_low     && x->f == By_uint32::u32_low
         && x->g == By_int64::i64_low      && x->h == By_uint64::u64_low     && x->i == By_size::size_low
         && x->j == By_char16::c16_low     && x->k == By_char32::c32_low     && x->l == By_wide::wide_low
         && x->m == By_word::word_low      && x->n == By_octet::octet_low    && x->o == By_tiny::tiny_high
         && x->p == old_low                && x->q == By_ahead::ahead_low    && x->r == typed_low
         && x->s == sized::Within::within_high                               && x->t == Sized_holder::Inner::inner_low
         && x->after == 'y';
}

inline void  ahead_fill   (Ahead_holder* x)                 { x->held = By_ahead::ahead_high;   x->after = 'k'; }

/* The size of each, as the compiler has it. */

#define BITS_OF(Type)   inline int bits_of_##Type () { return (int) (sizeof (Type) * 8); }

BITS_OF (By_uint8)     BITS_OF (By_plain8)    BITS_OF (By_int8)      BITS_OF (By_int16)     BITS_OF (By_uint16)
BITS_OF (By_uint32)    BITS_OF (By_int64)     BITS_OF (By_uint64)    BITS_OF (By_size)      BITS_OF (By_char16)
BITS_OF (By_char32)    BITS_OF (By_wide)      BITS_OF (By_word)      BITS_OF (By_octet)     BITS_OF (By_tiny)
BITS_OF (By_old8)      BITS_OF (By_ahead)     BITS_OF (By_typedef)

inline int        bits_of_Within     ()                    { return (int) (sizeof (sized::Within) * 8); }
inline int        bits_of_Inner      ()                    { return (int) (sizeof (Sized_holder::Inner) * 8); }

/* A variable and an array of one, which are imported by their symbols, and one which is passed and returned. */

By_uint8          a_sized_variable   = By_uint8::u8_high;
By_uint8          sized_row [3]      = { By_uint8::u8_low, By_uint8::u8_high, By_uint8::u8_low };
By_int16          sized_pair [2]     = { By_int16::i16_low, By_int16::i16_high };

inline By_uint8   sized_other        (By_uint8 given)      { return given == By_uint8::u8_low ? By_uint8::u8_high : By_uint8::u8_low; }
inline By_int16   sized_negated      (By_int16 given)      { return given == By_int16::i16_low ? By_int16::i16_high : By_int16::i16_low; }
inline int        sized_variable_is  ()                    { return (int) a_sized_variable; }
inline int        sized_row_sum      ()                    { return (int) sized_row [0] + (int) sized_row [1] + (int) sized_row [2]; }


/* An enumeration of eight bytes is taken and returned by the wrapper as a number of eight bytes. (Until 2026-12-11 it
   was taken and returned as an 'int', as any other enumeration is: 'i64_high', which is 5000000000, reached C++ as
   705032704, and what was returned was no literal of the enumeration.) Each function gives the other literal for the
   one which it is given, and what it is given where that is neither. */

enum       By_old64        : long long       { old64_low = -5000000000,  old64_high = 5000000000 };             /* One which is not scoped. */
typedef    By_int64        far_t;
typedef enum : long                          { named_low = -1,           named_high = 5000000000 } By_named64;  /* One which a typedef names. */
namespace sized            { enum class Distant : std::int64_t { distant_low = -1, distant_high = 5000000000 }; }

enum class By_ahead64      : long;                                                                              /* One which is declared ahead, */
inline long long           far_ahead_number (By_ahead64 given)       { return (long long) given; }              /* and taken before it is defined. */
By_ahead64                 far_ahead_of     (long long given);
enum class By_ahead64      : long            { ahead64_low = -1,         ahead64_high = 5000000000 };
inline By_ahead64          far_ahead_of     (long long given)        { return (By_ahead64) given; }

/* One which names no underlying type is of the size which the compiler gives it for its literals: eight bytes where
   neither an 'int' nor an 'unsigned' holds them all. (Until 2026-12-11 the tool took each to be of four bytes: the
   record of 'Grown_holder' did not pass the check of its layout, and a function took and returned one as an 'int'.) */

enum       Grown           { grown_low  = 1,            grown_high  = 5000000000 };                             /* Of eight bytes, with no sign. */
enum       Grown_signed    { signed_low = -5000000000,  signed_high = 1 };                                      /* Of eight, with one. */
enum       Grown_mixed     { mixed_low  = -1,           mixed_high  = 4000000000 };                             /* Of eight, as it has a sign. */
enum       Stays           { stays_low  = 1,            stays_high  = 4000000000 };                             /* Of four, with no sign. */
typedef enum                                 { gnamed_low = -1,          gnamed_high = 5000000000 } Grown_named;

struct Grown_holder        { char before;   Grown a;   char between;   Grown_mixed b;   Stays c;   Grown_signed d;   char after; };

inline void  grown_fill    (Grown_holder* x)
{
  x->before = 'p';   x->a = grown_high;   x->between = 'q';   x->b = mixed_high;   x->c = stays_high;   x->d = signed_low;   x->after = 'r';
}

inline bool  grown_is_low  (const Grown_holder* x)
{
  return    x->before == 's'   && x->a == grown_low   && x->between == 't'   && x->b == mixed_low   && x->c == stays_low
         && x->d == signed_high                       && x->after   == 'u';
}

BITS_OF (By_old64)     BITS_OF (By_named64)   BITS_OF (By_ahead64)   BITS_OF (Grown)        BITS_OF (Grown_signed)
BITS_OF (Grown_mixed)  BITS_OF (Stays)        BITS_OF (Grown_named)

inline int   bits_of_Distant  ()                                     { return (int) (sizeof (sized::Distant) * 8); }

struct Far_user
{
  enum class Reach : long  { reach_low = -1, reach_high = 5000000000 };                                         /* One of a class. */

  Reach          held;

  Far_user (Reach start) : held (start)                               {}
  Reach          get       () const                                   { return held; }
  void           set       (Reach now)                                { held = now; }
  static Reach   other     (Reach given)                              { return given == Reach::reach_low ? Reach::reach_high : given == Reach::reach_high ? Reach::reach_low : given; }
};

inline int   bits_of_Reach    ()                                     { return (int) (sizeof (Far_user::Reach) * 8); }

#define FAR_OTHER(Type, name, low, high)   inline Type name (Type given) { return given == low ? high : given == high ? low : given; }

FAR_OTHER (By_int64,        far_other,          By_int64::i64_low,             By_int64::i64_high)
FAR_OTHER (By_uint64,       far_other_u,        By_uint64::u64_low,            By_uint64::u64_high)
FAR_OTHER (By_size,         far_other_size,     By_size::size_low,             By_size::size_high)
FAR_OTHER (By_named64,      far_other_named,    named_low,                     named_high)
FAR_OTHER (far_t,           far_other_typed,    By_int64::i64_low,             By_int64::i64_high)             /* Through a typedef. */
FAR_OTHER (sized::Distant,  far_other_distant,  sized::Distant::distant_low,   sized::Distant::distant_high)
FAR_OTHER (By_ahead64,      far_other_ahead,    By_ahead64::ahead64_low,       By_ahead64::ahead64_high)
FAR_OTHER (Grown,           grown_other,        grown_low,                     grown_high)
FAR_OTHER (Grown_signed,    grown_other_signed, signed_low,                    signed_high)
FAR_OTHER (Grown_mixed,     grown_other_mixed,  mixed_low,                     mixed_high)
FAR_OTHER (Grown_named,     grown_other_named,  gnamed_low,                    gnamed_high)
FAR_OTHER (Stays,           stays_other,        stays_low,                     stays_high)

inline By_old64             far_other_old       (enum By_old64 given)                             { return given == old64_low ? old64_high : given == old64_high ? old64_low : given; }     /* Written with its keyword. */
inline long long            far_number          (By_int64 given)                                  { return (long long) given; }
inline By_int64             far_of              (long long given)                                 { return (By_int64) given; }
inline unsigned long long   far_number_u        (By_uint64 given)                                 { return (unsigned long long) given; }
inline unsigned long long   grown_number        (Grown given)                                     { return (unsigned long long) given; }
inline long long            grown_mixed_number  (Grown_mixed given)                               { return (long long) given; }
inline By_int64             far_default         (By_int64 given = By_int64::i64_high)             { return given; }
inline long long            far_sum             (By_int64 first, int between, By_int64 second)    { return (long long) first + between + (long long) second; }

/* A virtual function which takes and returns one, and a function of Ada which C++ calls with one. */

struct Far_seer
{
  virtual By_int64   seen    (By_int64 given)                         { return given; }
  virtual By_uint64  seen_u  (By_uint64 given)                        { return given; }
  virtual ~Far_seer  ()                                               {}
};

typedef By_int64            (*far_callback)     (By_int64);

inline By_int64             far_seen            (Far_seer* seer, By_int64 given)                  { return seer->seen (given); }
inline By_uint64            far_seen_u          (Far_seer* seer, By_uint64 given)                 { return seer->seen_u (given); }
inline By_int64             far_called          (far_callback call, By_int64 given)               { return call (given); }


/* A literal of an enumeration whose value is beyond 63 bits has that value. (Until 2026-12-11 the tool kept the value
   of each literal in a number of 64 bits with a sign: 'top_high' was 8776627963145224192 in the spec, which is its
   value less its top bit, and 'bit_63' was 0. Ada so gave C++ a number which is no literal.) */

enum class By_top64        : std::uint64_t   { top_low = 1,   top_high = 18000000000000000000u };
enum class By_next64       : std::uint64_t   { next_a = 9223372036854775807,   next_b,   next_c,   next_last = 18446744073709551615u };   /* Which follow one, across 63 bits. */
enum class By_bits64       : std::uint64_t   { bit_0 = 1,   bit_62 = 1ull << 62,   bit_63 = 1ull << 63,   bit_hex = 0x8000000000000001,   bit_every = ~0ull };
enum       Grown_top                         { gtop_low = 1,   gtop_high = 18000000000000000000u };                                       /* Which names no underlying type. */
enum class By_least64      : long long       { least = -9223372036854775807 - 1,   least_mid = -1,   least_high = 9223372036854775807 };
enum class By_mixed64      : std::uint64_t   { mixed64_big = 18000000000000000000u,   mixed64_small = 5,   mixed64_mid = 9223372036854775808u,
                                               mixed64_again = 18000000000000000000u };                                                    /* Out of order, and one which repeats. */

struct Top_holder          { char before;   By_top64 a;   By_bits64 b;   Grown_top c;   char after; };

inline void  top_fill      (Top_holder* x)          { x->before = 'v';   x->a = By_top64::top_high;   x->b = By_bits64::bit_63;   x->c = gtop_high;   x->after = 'w'; }
inline bool  top_is_low    (const Top_holder* x)    { return x->before == 'x' && x->a == By_top64::top_low && x->b == By_bits64::bit_every && x->c == gtop_low && x->after == 'y'; }

const By_top64              a_top_constant      = By_top64::top_high;
const By_top64              top_row [2]         = { By_top64::top_low, By_top64::top_high };
By_bits64                   a_top_variable      = By_bits64::bit_63;

BITS_OF (By_top64)     BITS_OF (Grown_top)

inline unsigned long long   top_number          (By_top64 given)                                  { return (unsigned long long) given; }
inline By_top64             top_of              (unsigned long long given)                        { return (By_top64) given; }
inline unsigned long long   next_number         (By_next64 given)                                 { return (unsigned long long) given; }
inline unsigned long long   bits_number         (By_bits64 given)                                 { return (unsigned long long) given; }
inline By_bits64            bits_of             (unsigned long long given)                        { return (By_bits64) given; }
inline unsigned long long   gtop_number         (Grown_top given)                                 { return (unsigned long long) given; }
inline Grown_top            gtop_of             (unsigned long long given)                        { return (Grown_top) given; }
inline long long            least_number        (By_least64 given)                                { return (long long) given; }
inline unsigned long long   mixed64_number      (By_mixed64 given)                                { return (unsigned long long) given; }
inline By_top64             top_default         (By_top64 given = By_top64::top_high)             { return given; }


/* A pointer and a reference to an enumeration which has no tag, and which a typedef names. The core knows such a type,
   once its typedefs are followed, as 'enum Tagless', and wrote the cast of an argument so: '(enum Tagless const *)arg1'.
   C++ refuses the name of a typedef after 'enum', and C takes it for another enumeration, which is never completed.
   (Until 2026-12-17 the wrapper of each function below which takes a pointer or a reference did not compile, in
   upstream too. Found by the swig4ada GUI in GStreamer, 32 of 150 drafts, and in Clutter.) */

typedef enum                                     { tagless_low = 2,   tagless_mid = 5,   tagless_high = 9 } Tagless;
typedef Tagless            Tagless_too;                                                                             /* A typedef of it. */
namespace sized            { typedef enum        { near_low = 1,      near_high = 7 } Near; }                       /* One of a namespace, */

struct Tagless_holder                                                                                               /* and one of a class. */
{
  typedef enum { choice_first = 3, choice_last = 11 } Choice;

  Choice          chosen;
  const Choice*   choices;

  Tagless_holder () : chosen (choice_last), choices (&chosen) {}

  int             taken    (const Choice* list, const Choice& one, const Tagless* other) const   { return (int) list [1] + (int) one + (int) *other; }
  const Choice&   same     (const Choice& given) const                                           { return given; }
  static int      counted  (const Choice list [], int count)                                     { int sum = 0;   for (int i = 0; i < count; i++) sum += (int) list [i];   return sum; }
  virtual int     weighed  (const Choice* list, const sized::Near& by) const                     { return (int) *list * (int) by; }
  virtual ~Tagless_holder () {}
};

typedef int                 (*tagless_callback) (const Tagless* each, const Tagless_holder::Choice& with);

inline int                  tagless_sum         (const Tagless* list, int count)                  { int sum = 0;   for (int i = 0; i < count; i++) sum += (int) list [i];   return sum; }
inline int                  tagless_number      (const Tagless& given)                            { return (int) given; }
inline void                 tagless_set         (Tagless* into, Tagless value)                    { *into = value; }
inline void                 tagless_raise       (Tagless& given)                                  { given = tagless_high; }
inline const Tagless*       tagless_all         ()                                                { static const Tagless all [3] = { tagless_low, tagless_mid, tagless_high };   return all; }
inline const Tagless&       tagless_same        (const Tagless& given)                            { return given; }
inline int                  tagless_twice       (const Tagless_too* one, const Tagless_too& other) { return (int) *one + (int) other; }
inline int                  tagless_second      (const Tagless* const* lists)                     { return (int) lists [1][0]; }
inline int                  near_sum            (const sized::Near* list, int count, const sized::Near& more)   { int sum = (int) more;   for (int i = 0; i < count; i++) sum += (int) list [i];   return sum; }
inline int                  tagless_weighed     (const Tagless_holder* holder, const Tagless_holder::Choice* list)   { return holder->weighed (list, sized::near_high); }
inline int                  tagless_visit       (tagless_callback visit, const Tagless* list, int count)
{
  int sum = 0;   for (int i = 0; i < count; i++) sum += visit (list + i, Tagless_holder::choice_first);   return sum;
}


/* An enumeration which has no tag and more names than one: it is named after the first of them which declares the
   enumeration itself, and each other is a typedef of that name, or of a pointer to one. (Until 2026-12-18 each further
   name was a typedef of a name which nothing declares, as upstream has it: a structure which is not shown, and the
   wrapper of 'octave_both' and of 'chord_both' did not compile. 'Chord_at', a pointer, was bound as the enumeration.) */

typedef enum                                     { octave_low = 2,    octave_high = 5 } Octave, Octave_too, *Octave_at;
namespace sized            { typedef enum        { chord_minor = 3,   chord_major = 8 } *Chord_at, Chord, Chord_too; }     /* The first is a pointer. */

struct Octave_holder
{
  typedef enum { pedal_soft = 4, pedal_loud = 6 } Pedal, Pedal_too;

  Pedal             pedal  = pedal_soft;
  Pedal_too         other  = pedal_loud;
  Octave_too        octave = octave_high;

  int               pressed (const Pedal_too* p, const sized::Chord_too& c) const   { return (int) pedal + (int) other + (int) *p + (int) c + (int) octave; }
};

inline int                  octave_both         (const Octave* one, const Octave_too& other, Octave_at place)   { return (int) *one * 100 + (int) other * 10 + (int) *place; }
inline Octave_too           octave_raised       (Octave_too given)                                { return given == octave_low ? octave_high : octave_low; }
inline int                  chord_both          (sized::Chord_at place, const sized::Chord_too* other)   { return (int) *place * 10 + (int) *other; }


// A number whose digits a single quote separates (C++14: 1'000'000). Until 2026-12-18 the quote was taken for the start
// of a character constant, which has no end: an error which ended the run. A character constant beside one is still one.

#define SEPARATED_MILLION   1'000'000
#define SEPARATED_HEX       0x7f'ff'ff'ff
#define SEPARATED_SUM       (1'000 + 2'000)
#define SEPARATED_MARK      '\''

const unsigned long long    separated_pi      = 0x243f'6a88'85a3'08d3ULL;
const int                   separated_bits    = 0b1010'1010;
const double                separated_real    = 1'234.5;
const char                  separated_quote   = '\'';
const char                  separated_digit   = '1';

enum Separated { separated_low = 1'0,   separated_tick = '0',   separated_high = 20'000 };

inline long                 separated_scaled  (long by = 10'000, char mark = '1')               { return by + mark; }
inline unsigned long long   separated_given   ()                                                { return separated_pi; }
inline int                  separated_number  (Separated given)                                 { return (int) given; }


// A macro which is defined again: its later definition holds, and the constant which is bound is that of its last.
// (Until 2026-12-18 a macro which was defined again with no '#undef' was an error which ended the run, and the
// constant of one which was undefined and defined again was that of its first definition, with warning 302.)

#define AGAIN_LIMIT 10
#undef  AGAIN_LIMIT
#define AGAIN_LIMIT 20

#define AGAIN_PLAIN 1                     // With no '#undef': a compiler warns, and so does the tool (207).
#define AGAIN_PLAIN 2

#define AGAIN_TEXT "first"
#undef  AGAIN_TEXT
#define AGAIN_TEXT "second"

#define AGAIN_SCALE(x) ((x) * 2)          // A macro with parameters is expanded as its later definition.
#undef  AGAIN_SCALE
#define AGAIN_SCALE(x) ((x) * 3)
#define AGAIN_SCALED AGAIN_SCALE (7)

#define AGAIN_THRICE 1
#undef  AGAIN_THRICE
#define AGAIN_THRICE 2
#undef  AGAIN_THRICE
#define AGAIN_THRICE \
        3

#define AGAIN_SAME 5                      // The same again is no redefinition.
#define AGAIN_SAME 5

enum Again { again_first = 1,   again_second = 2 };

#define AGAIN_NAMED again_first           // A value which is a name.
#undef  AGAIN_NAMED
#define AGAIN_NAMED again_second

#if AGAIN_LIMIT == 20 && AGAIN_PLAIN == 2
inline int again_later   () { return 1; }
#else
inline int again_earlier () { return 1; }
#endif

inline int         now_limit  () { return AGAIN_LIMIT; }
inline int         now_plain  () { return AGAIN_PLAIN; }
inline const char* now_text   () { return AGAIN_TEXT; }
inline int         now_scaled () { return AGAIN_SCALED; }
inline int         now_thrice () { return AGAIN_THRICE; }
inline int         now_same   () { return AGAIN_SAME; }
inline int         now_named  () { return AGAIN_NAMED; }


// A constant has the value which its macro has for a program which includes the header: that which the macros of
// the end of the header give it, and not those of the place of its definition. (Until 2026-12-18 its value was
// worked out where it stands, in upstream too: 'LATE_NEXT' was 2, with nothing said, and 'EVERY_FLAG', 'LATE_TEXT'
// and 'LATE_AREA', each of which names a macro that is defined after it, were no constants at all.)

#define LATE_BASE   1
#define LATE_NEXT   (LATE_BASE + 1)       // It names a macro which is defined again below.
#undef  LATE_BASE
#define LATE_BASE   5

#define EVERY_FLAG  (FLAG_READ | FLAG_WRITE)     // It names macros which are defined after it.
#define FLAG_READ   1
#define FLAG_WRITE  2

#define LATE_TEXT   LATE_GREETING         // So with a string,
#define LATE_GREETING "late"

#define LATE_AREA   LATE_SQUARE (3)       // and with a macro which has a parameter.
#define LATE_SQUARE(side) ((side) * (side))

#define LATE_CHAIN  LATE_NEXT             // It names a macro which names one that is defined again.

inline int         now_next   () { return LATE_NEXT; }
inline int         now_flags  () { return EVERY_FLAG; }
inline const char* now_late   () { return LATE_TEXT; }
inline int         now_area   () { return LATE_AREA; }
inline int         now_chain  () { return LATE_CHAIN; }

// One whose value names a macro which is taken away after it is as its place gave it, as upstream has it: no program
// can use it after the header.

#define KEPT_SHIFT  4
#define KEPT_MASK   (1 << KEPT_SHIFT)
inline int         then_mask  () { return KEPT_MASK; }     // The compiler is asked while the macro stands.
#undef  KEPT_SHIFT

#define KEPT_CUBE(side) ((side) * (side) * (side))
#define KEPT_VOLUME KEPT_CUBE (2)
inline int         then_volume () { return KEPT_VOLUME; }
#undef  KEPT_CUBE


/* A '#define' which names a literal, or a constant, through its scope ('#define FAVOURITE Colour::Red'): a constant of
   the enumeration of the literal, or a number, as one which names it with no scope is (above). (Until 2026-12-18 the
   preprocessor of the core handed on a macro of names with no '::' alone, and nothing was said of the others.) */

enum class Scoped_hue { Crimson, Olive, Navy };

namespace scoped_paint
{
  enum sheen                { matt, gloss };
  enum class Coat : short   { thin = 3, thick = 9 };

  const int layers = 4;
}

struct Scoped_shape
{
  enum Kind         { Circle, Box };
  enum class Edge   { blunt, sharp };
  enum              { most = 12 };

  static const int sides = 4;
};

#define SCOPED_FAVOURITE   Scoped_hue::Navy
#define SCOPED_BRACKETED   (Scoped_hue::Olive)
#define SCOPED_SHINE       scoped_paint::gloss
#define SCOPED_COVER       scoped_paint::Coat::thick
#define SCOPED_KIND        Scoped_shape::Box
#define SCOPED_EDGE        Scoped_shape::Edge::sharp
#define SCOPED_MOST        Scoped_shape::most
#define SCOPED_SUM         (Scoped_shape::sides + scoped_paint::layers)
#define SCOPED_NEXT        (Scoped_shape::Box + 1)
#define SCOPED_THROUGH     scoped_paint::sheen::gloss      /* Through the name of its enumeration, which is no scope of its own: a number. */

#define SCOPED_UNKNOWN     scoped_nowhere::nothing         /* A name which is not known: no constant. */
#define SCOPED_TYPE        scoped_paint::sheen             /* A type: no constant. */

inline int   scoped_hue_number    (Scoped_hue h)             { return (int) h; }
inline int   scoped_sheen_number  (scoped_paint::sheen s)    { return (int) s; }
inline int   scoped_coat_number   (scoped_paint::Coat c)     { return (int) c; }
inline int   scoped_kind_number   (Scoped_shape::Kind k)     { return (int) k; }
inline int   scoped_edge_number   (Scoped_shape::Edge e)     { return (int) e; }

inline int   scoped_as_C_has (int which)
{
  switch (which)
  {
    case 0:  return (int) SCOPED_FAVOURITE;
    case 1:  return (int) SCOPED_BRACKETED;
    case 2:  return (int) SCOPED_SHINE;
    case 3:  return (int) SCOPED_COVER;
    case 4:  return (int) SCOPED_KIND;
    case 5:  return (int) SCOPED_EDGE;
    case 6:  return (int) SCOPED_MOST;
    case 7:  return (int) SCOPED_SUM;
    case 8:  return (int) SCOPED_NEXT;
    default: return (int) SCOPED_THROUGH;
  }
}


/* A '&&' whose first operand is zero, and a '||' whose first is not, has a second operand which is not worked out,
   so that a division by zero within it is no error. (The core worked both operands out, refused each of these with
   warning 202, and took the '#if' for false: the first and the third were 0, which the compiler has as 1. Upstream
   SWIG does the same.) */

#if !defined NOT_DEFINED_ANYWHERE || 10 / NOT_DEFINED_ANYWHERE > 2
#  define A_GUARD_BY_OR             1
#else
#  define A_GUARD_BY_OR             0
#endif

#if defined NOT_DEFINED_ANYWHERE && 10 % NOT_DEFINED_ANYWHERE > 2
#  define A_GUARD_BY_AND            1
#else
#  define A_GUARD_BY_AND            0
#endif

#if (0 && 1 / 0 || 3 > 2) && (1 || 0 && 1 / 0) && (0 ? 1 / 0 : 1 || 1 / 0)
#  define A_GUARD_AMONG_OTHERS      1
#else
#  define A_GUARD_AMONG_OTHERS      0
#endif

inline int guards_as_the_compiler_has (int which)
{
  static const int the_values [] = { A_GUARD_BY_OR, A_GUARD_BY_AND, A_GUARD_AMONG_OTHERS };
  return the_values [which];
}


/* A shift by a count which is not within the bits of the value. C leaves it undefined, and the preprocessor of GCC
   takes a negative count for a shift the other way, and leaves nothing of a value which is shifted beyond its bits,
   but the sign of a signed one which is shifted to the right. (The core took a negative count for one beyond the
   bits, so that nothing was left: each of these was 0, which the compiler has as 1.) */

#if (8 >> -1) == 16 && (8 << -2) == 2
#  define A_SHIFT_THE_OTHER_WAY     1
#else
#  define A_SHIFT_THE_OTHER_WAY     0
#endif

#if (1U << 64) == 0 && (-8 >> 200) == -1 && (-8 << -70) == -1
#  define A_SHIFT_BEYOND_THE_BITS   1
#else
#  define A_SHIFT_BEYOND_THE_BITS   0
#endif

inline int shifts_as_the_compiler_has (int which)
{
  static const int the_values [] = { A_SHIFT_THE_OTHER_WAY, A_SHIFT_BEYOND_THE_BITS };
  return the_values [which];
}


/* A conditional with a character constant, by which a header asks what the characters of the machine are. A plain
   one is a 'char', which is negative where its byte is beyond 127 and a 'char' has a sign; one with a prefix is the
   number of its character, in the type of its prefix, which is unsigned after 'u' and 'U'. (The core refused each,
   with warning 202, and took the '#if' for false: each of these was 0, which the compiler has as 1 where a 'char'
   and a 'wchar_t' have a sign. Upstream SWIG does the same.) */

#if 'A' == 65 && 'a' - 'A' == 32 && '\n' == 10 && '\0' == 0 && '\'' == 39 && '\\' == 92 && '"' == 34 && '\x41' == 'A'
#  define A_CHARACTER_IS_A_NUMBER       1
#else
#  define A_CHARACTER_IS_A_NUMBER       0
#endif

#if '\377' < 0
#  define A_CHARACTER_HAS_A_SIGN        1
#else
#  define A_CHARACTER_HAS_A_SIGN        0
#endif

#if L'A' == 65 && L'\xffff' == 0xffff && u'\xffff' == 65535 && U'\x10ffff' == 0x10ffff && !(-1 < u'A') && !(-1 < U'A')
#  define A_PREFIX_GIVES_THE_TYPE       1
#else
#  define A_PREFIX_GIVES_THE_TYPE       0
#endif

#if -1 < L'A'
#  define A_WIDE_CHARACTER_HAS_A_SIGN   1
#else
#  define A_WIDE_CHARACTER_HAS_A_SIGN   0
#endif

inline int characters_as_the_compiler_has (int which)
{
  static const int the_values [] = { A_CHARACTER_IS_A_NUMBER, A_CHARACTER_HAS_A_SIGN, A_PREFIX_GIVES_THE_TYPE, A_WIDE_CHARACTER_HAS_A_SIGN };
  return the_values [which];
}


/* A hexadecimal escape of a wide character whose number has its highest bit set. (The scanner of the core worked the
   number out in an 'int', and asked whether it is beyond a byte by a comparison which a negative number fails: it
   kept the last byte alone, so that the conditional was false, which the compiler has as true, and the constant was
   bound as the character of position 0, with no warning. Upstream SWIG does the same.) Ada has no character of
   that position, of either type: the constant is left out, with a warning. */

#if U'\xffffffff' == 4294967295 && U'\x80000000' >> 31 == 1 && (L'\x80000000' & 0xffffffff) == 0x80000000
#  define AN_ESCAPE_OF_ALL_ITS_BITS     1
#else
#  define AN_ESCAPE_OF_ALL_ITS_BITS     0
#endif

#define A_WIDE_EDGE                     L'\x80000000'

inline int escapes_as_the_compiler_has (int which)
{
  static const int the_values [] = { AN_ESCAPE_OF_ALL_ITS_BITS, (A_WIDE_EDGE & 0xffffffff) == 0x80000000 };
  return the_values [which];
}


/* A conditional with the comma operator, which binds less tightly than every other: its value is that of what follows
   the comma, signed or unsigned as that is. (The core refused each, with warning 202, and took the '#if' for false:
   this was 0, which the compiler has as 1. Upstream SWIG does the same.) */

#if (0, 1) && (2, 3) == 3 && (1 ? 2, 5 : 0) == 5 && ((1U, -1) < 0) && (1 || (1, 1 / 0))
#  define A_COMMA_GIVES_WHAT_FOLLOWS    1
#else
#  define A_COMMA_GIVES_WHAT_FOLLOWS    0
#endif

#if 1, 0
#  define A_COMMA_WITH_NO_BRACKETS      1
#else
#  define A_COMMA_WITH_NO_BRACKETS      0
#endif

inline int commas_as_the_compiler_has (int which)
{
  static const int the_values [] = { A_COMMA_GIVES_WHAT_FOLLOWS, A_COMMA_WITH_NO_BRACKETS };
  return the_values [which];
}


/* A constant of a typedef of an array of no length takes the length of its value, as one which is written as the array
   itself does. (Until 2026-12-19 each was left out, with warning 861, and the member of a class was imported, with no
   bounds which are known.) */

typedef int Nl_nums [];
using       Nl_reals = double [];

const Nl_nums            nl_plain  = {1, 2, 3};
constexpr Nl_nums        nl_steps  = {4, 5};
inline constexpr Nl_nums nl_inline = {6};
const Nl_reals           nl_halves  = {1.5, 2.5, -3.5};

namespace nl_deep
{
  typedef short Nums [];
  const Nums nl_shorts = {-9, 10};
}

class Nl_holder
{
public:
  typedef int Own [];
  static constexpr Own     table = {1, 2, 3, 4};
  static constexpr Nl_nums other = {7, 8};
};

inline int nl_count (int which)
{
  switch (which)
  {
    case 0:  return (int) (sizeof (nl_plain)           / sizeof (int));
    case 1:  return (int) (sizeof (nl_steps)           / sizeof (int));
    case 2:  return (int) (sizeof (nl_inline)          / sizeof (int));
    case 3:  return (int) (sizeof (nl_halves)          / sizeof (double));
    case 4:  return (int) (sizeof (nl_deep::nl_shorts) / sizeof (short));
    case 5:  return (int) (sizeof (Nl_holder::table)   / sizeof (int));
    default: return (int) (sizeof (Nl_holder::other)   / sizeof (int));
  }
}

inline double nl_item (int which, int at)
{
  switch (which)
  {
    case 0:  return nl_plain           [at];
    case 1:  return nl_steps           [at];
    case 2:  return nl_inline          [at];
    case 3:  return nl_halves          [at];
    case 4:  return nl_deep::nl_shorts [at];
    case 5:  return Nl_holder::table   [at];
    default: return Nl_holder::other   [at];
  }
}


/* An array whose typedef has its elements constant is a constant, which has no symbol in C++. (Until 2026-12-19 it was
   imported by its name, which no object has, with no warning: a program which read one did not link.) */

typedef const int Ce_pair [2];
typedef const int Ce_open [];
typedef const int Ce_row  [3];
using             Ce_real_pair = const double [2];

Ce_pair      ce_two       = {1, -2};
Ce_open      ce_three     = {3, 4, 5};
Ce_row       ce_rows [2]  = {{1, 2, 3}, {4}};
Ce_real_pair ce_reals     = {1.5, -2.5};

extern Ce_pair ce_shared;     /* Which has a symbol, and is imported. */
#ifndef SWIG
Ce_pair        ce_shared = {8, 9};
#endif

namespace ce_deep
{
  typedef const short Shorts [2];
  Shorts ce_shorts = {-9, 10};
}

class Ce_holder
{
public:
  typedef const int Ce_held [2];
  static constexpr Ce_held  table    = {1, 2};
  static inline    Ce_held  within   = {3, 4};
  static           Ce_held  declared;             /* Which has its definition, and its symbol, elsewhere. */
};

#ifndef SWIG
inline Ce_holder::Ce_held Ce_holder::declared = {5, 6};
#endif

inline double ce_item (int which, int at)
{
  switch (which)
  {
    case 0:  return ce_two               [at];
    case 1:  return ce_three             [at];
    case 2:  return ce_rows              [at / 3] [at % 3];
    case 3:  return ce_reals             [at];
    case 4:  return ce_shared            [at];
    case 5:  return ce_deep::ce_shorts   [at];
    case 6:  return Ce_holder::table     [at];
    case 7:  return Ce_holder::within    [at];
    default: return Ce_holder::declared  [at];
  }
}

inline int ce_three_count ()     { return (int) (sizeof (ce_three) / sizeof (int)); }


/* A constant which is 'inline' (C++17) has a symbol, which another constant of C++ has not: one whose value is not worked
   out is imported by it. (Until 2026-12-19 each was left out, with warning 861, but for the two of the 'extern "C"', which
   were imported by symbols that no object had.) */

struct Iv_point { int x; int y; };
typedef const Iv_point Iv_pair [2];

inline const Iv_point     iv_origin      = {1, 2};
inline constexpr Iv_point iv_unit        = {3, 4};
inline const Iv_point     iv_braced      {5, 6};
inline const Iv_point     iv_corners [2] = {{7, 8}, {9, 10}};
inline Iv_pair            iv_ends        = {{11, 12}, {13, 14}};
inline const char *const  iv_words [2]   = {"one", "two"};

namespace iv_deep { inline const Iv_point iv_within = {15, 16}; }

extern "C"
{
  inline const Iv_point iv_shared = {17, 18};
  inline int            iv_tally  = 40;
}

/* What follows an 'inline' function is not 'inline': neither of these two has a symbol, and each is left out, with the
   warning which the case expects. */

inline int iv_next (int i) noexcept      { return i + 1; }
const Iv_point iv_after = {19, 20};

struct Iv_counter
{
  int n;
  inline Iv_counter () : n (3)           {}
  inline int twice () const              { return 2 * n; }
};
const Iv_point iv_last = {21, 22};

inline int iv_sum (int which)
{
  const Iv_point *const the_points [] = { &iv_origin, &iv_unit, &iv_braced, &iv_corners [0], &iv_corners [1], &iv_ends [0],
                                          &iv_ends [1], &iv_deep::iv_within, &iv_shared, &iv_after, &iv_last };
  return 100 * the_points [which]->x + the_points [which]->y;
}

inline const void *iv_place (int which)     { return which == 0 ? (const void *) &iv_origin : which == 1 ? (const void *) iv_corners : (const void *) &iv_tally; }
inline int         iv_tallied ()            { return iv_tally; }


/* The braces of an 'extern "C"' make no constant within them 'extern': it has no symbol in C++, as it has none outside
   them. (Until 2026-12-19 each but a number and a 'static' one was imported by its name, which no object has, with no
   warning: a program which read one did not link.) */

extern "C"
{
  struct Xc_point { int x; int y; };
  typedef const int Xc_pair [2];

  const int             xc_sizes [2]  = {1, 2};
  constexpr int         xc_steps [3]  = {3, 4, 5};
  constexpr int         xc_limit      = 6;
  const char            xc_name []    = "abc";
  Xc_pair               xc_ends       = {7, 8};
  const int             xc_next       = iv_next (8);          /* Which has its value from the wrapper. */
  const Xc_point        xc_origin     = {10, 11};             /* Which is left out, with a warning which the case expects. */
  const volatile int    xc_ticks [2]  = {12, 13};             /* Which has a symbol, being volatile, */
  extern const Xc_point xc_far;                               /* as has one which is 'extern', */
  extern const int      xc_fars [2];
  int                   xc_tally      = 16;                   /* and a variable. */
}

extern "C" const Xc_point xc_alone = {17, 18};                /* This is 'extern'. */

#ifndef SWIG
extern "C" { const Xc_point xc_far = {14, 15};   const int xc_fars [2] = {19, 20}; }
#endif

inline int xc_item (int which, int at)
{
  switch (which)
  {
    case 0:  return xc_sizes [at];
    case 1:  return xc_steps [at];
    case 2:  return xc_limit;
    case 3:  return xc_name  [at];
    case 4:  return xc_ends  [at];
    case 5:  return xc_next;
    case 6:  return xc_ticks [at];
    case 7:  return at == 0 ? xc_far.x   : xc_far.y;
    case 8:  return xc_fars  [at];
    case 9:  return xc_tally;
    case 10: return at == 0 ? xc_alone.x : xc_alone.y;
    default: return at == 0 ? xc_origin.x : xc_origin.y;
  }
}


/* A variable which is 'auto' with a qualifier beside it. (Until 2026-12-19 'const auto' was a syntax error to the parser,
   which ended the reading of the header.) It has the type which C++ deduces, which for one that is named is not the type
   of its declaration less the declarator: a pointer, an array and a function were each taken for an 'int' here, be the
   'auto' alone, and a copy of a constant for a constant. */

struct Ca_point { int x; int y; };
enum   Ca_tint  { ca_red, ca_blue };

int         ca_sizes [3] = {4, 5, 6};
int         ca_base      = 7;
Ca_point    ca_corner    = {8, 9};
inline int  ca_twice (int i)   { return 2 * i; }

const auto           ca_limit  = 5;
auto const           ca_ratio  = 2.5;
static const auto    ca_name   = "auto";
constexpr const auto ca_letter = 'c';
const auto           ca_shade  = ca_blue;
const auto           ca_next   = ca_limit + 1;
namespace ca_space { const auto ca_depth = 11; }

struct Ca_holder
{
  static const     auto ca_least = 1;
  static constexpr auto ca_most  = 10;
};

inline const auto    ca_near   = ca_corner;          /* These have symbols. */
inline const auto    ca_first  = ca_sizes;
inline const auto    ca_call   = ca_twice;
const auto&          ca_seen   = ca_base;
auto                 ca_second = ca_sizes;           /* These are 'auto' alone, */
auto                 ca_copy   = ca_limit;           /* and this is a variable. */

const auto           ca_called = ca_twice (6);       /* Whose type is not deduced, so that it is left out, */
const auto*          ca_where  = &ca_base;           /* as this is, */
const auto           ca_lambda = [] (int i) { return i + 1; };
inline const auto&   ca_give ()   { return ca_base; }

const int            ca_after  = 12;                 /* What follows them is read. */

inline int ca_item (int which)
{
  switch (which)
  {
    case 0:  return ca_limit;
    case 1:  return (int) (ca_ratio * 10);
    case 2:  return ca_name [3];
    case 3:  return ca_letter;
    case 4:  return ca_shade;
    case 5:  return ca_next;
    case 6:  return ca_space::ca_depth;
    case 7:  return Ca_holder::ca_least * 100 + Ca_holder::ca_most;
    case 8:  return ca_near.x * 100 + ca_near.y;
    case 9:  return ca_seen;
    case 10: return *ca_second;
    case 11: return ca_copy;
    case 12: return ca_called + *ca_where + ca_lambda (1) + ca_give ();
    default: return ca_after;
  }
}


/* A constant of C++ which is volatile has a symbol, and what is read of it may change, so it is read by that. (Until
   2026-12-19 a number, a character, a literal of an enumeration and a text were each given the value which is written
   here, and the object was never read.) */

enum Vn_tint { vn_red, vn_blue };
typedef volatile int vn_reg_t;

const volatile int            vn_ticks    = 5;
volatile const double         vn_ratio    = 2.5;
const vn_reg_t                vn_reg      = 6;
constexpr volatile int        vn_fixed    = 7;
inline const volatile int     vn_shared   = 8;
const volatile char           vn_letter   = 'v';
const volatile Vn_tint        vn_shade    = vn_blue;
const char *const volatile    vn_name     = "volatile";
namespace vn_space { const volatile int vn_depth = 9; }

struct Vn_holder
{
  static constexpr volatile int       vn_most      = 10;
  static inline const volatile bool   vn_is_on     = true;
  static constexpr volatile int       vn_steps [2] = {11, 12};
};

template <class T> constexpr volatile int   vn_size = sizeof (T);      /* An instance of which has a symbol with its arguments, */
template <class T> T                        vn_held = T (14);          /* as has one which is no constant. */

static const volatile int     vn_own      = 13;              /* Which has no symbol, so it has its value. */
const int                     vn_next     = vn_ticks + 1;    /* Which is worked out as C++ reads the other. */

inline const void* vn_place (int which)
{
  switch (which)
  {
    case 0:  return const_cast <int *>    (&vn_ticks);
    case 1:  return const_cast <double *> (&vn_ratio);
    case 2:  return const_cast <int *>    (&vn_reg);
    case 3:  return const_cast <int *>    (&vn_fixed);
    case 4:  return const_cast <int *>    (&vn_shared);
    case 5:  return const_cast <char *>   (&vn_letter);
    case 6:  return const_cast <Vn_tint*> (&vn_shade);
    case 7:  return const_cast <const char **> (&vn_name);
    case 8:  return const_cast <int *>    (&vn_space::vn_depth);
    case 9:  return const_cast <int *>    (&Vn_holder::vn_most);
    case 10: return const_cast <bool *>   (&Vn_holder::vn_is_on);
    case 11: return const_cast <int *>    (&Vn_holder::vn_steps [0]);
    case 12: return const_cast <int *>    (&vn_size <short>);
    default: return &vn_held <int>;
  }
}
