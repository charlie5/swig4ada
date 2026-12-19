/* References, pointers, enumerations, plain structures and callbacks. */

enum Colour { Red, Green = 5, Blue };

struct Point { int x; int y; };

inline void          increment (int& value)                 { value++; }
inline int           twice     (const int& value)           { return value * 2; }
inline const double& largest   (const double& a, const double& b)  { return a > b ? a : b; }
inline void          swap_ints (int* a, int* b)             { int t = *a;  *a = *b;  *b = t; }

inline Colour        next      (Colour c)                   { return c == Red ? Green : c == Green ? Blue : Red; }
inline int           value_of  (Colour c)                   { return (int) c; }

inline Point         make_point (int x, int y)              { Point p;  p.x = x;  p.y = y;  return p; }
inline int           manhattan  (Point p)                   { return p.x + p.y; }
inline void          shift      (Point* p, int dx, int dy)  { p->x += dx;  p->y += dy; }

typedef int (*Operation) (int, int);

inline int           add        (int a, int b)              { return a + b; }
inline int           apply      (Operation op, int a, int b)       { return op (a, b); }
inline int           apply_raw  (int (*op) (int, int), int a, int b)  { return op (a, b); }

/* A wide character is passed and returned by value, as any number is: to a function, to a constructor and to the
   functions of a class. */

inline wchar_t       after_wide (wchar_t c)                 { return (wchar_t) (c + 1); }
inline int           wide_code  (wchar_t c)                 { return (int) c; }

struct Glyph {
  wchar_t sign;
  int     step;
  Glyph (wchar_t c, int n) : sign (c), step (n)             {}
  wchar_t        stepped (wchar_t c) const                  { return (wchar_t) (c + step); }
  static wchar_t first   ()                                 { return L'a'; }
};

/* The characters of UTF-16 and of UTF-32 are known as a wide character is: each is passed and returned by value, is a
   member of a structure, is reached through a pointer as a string, and is a constant. */

inline char16_t        after_16      (char16_t c)             { return (char16_t) (c + 1); }
inline char32_t        after_32      (char32_t c)             { return (char32_t) (c + 1); }

struct Runes {
  char16_t small;
  char32_t large;
  char16_t word [3];
  int      count;
};

inline int             size_of_runes ()                       { return (int) sizeof (Runes); }
inline int             large_of      (const Runes& r)         { return (int) r.large; }
inline int             word_of       (const Runes& r, int i)  { return (int) r.word [i]; }

inline const char16_t* text_16       ()                       { return u"ab\u20ac"; }
inline const char32_t* text_32       ()                       { return U"a\U0001F600"; }
inline int             length_16     (const char16_t* text)   { int n = 0;  while (text [n]) n++;  return n; }
inline int             length_32     (const char32_t* text)   { int n = 0;  while (text [n]) n++;  return n; }

const char16_t         euro_16 = u'\u20ac';
const char32_t         grin_32 = U'\U0001F600';

/* Constants which have their type from their value: a character with a prefix is of the type which the prefix
   says, and a hexadecimal escape of a wide one may be of more than a byte. */

#define MARK_16   u'c'
#define FACE_32   U'\x1F600'
#define EURO_WIDE L'\x20AC'

inline int             c_mark_16     ()                       { return (int) MARK_16; }
inline int             c_face_32     ()                       { return (int) FACE_32; }
inline int             c_euro_wide   ()                       { return (int) EURO_WIDE; }
inline bool            mark_is_of_16 ()                       { return sizeof (MARK_16) == 2 && sizeof (FACE_32) == 4; }

/* A character of UTF-8 ('char8_t' of C++20) is a 'char' in Ada, which has no other type for one, and a string of
   them is a string. */

#define MARK_8    u8'c'

const char8_t     high_8 = u8'h';

struct Tagged_8   { char8_t tag;   int value; };

inline char8_t         next_8        (char8_t c)               { return (char8_t) (c + 1); }
inline int             length_8      (const char8_t* text)     { int n = 0;  while (text [n]) ++n;  return n; }
inline const char8_t*  text_8        ()                        { return u8"abc"; }
inline char8_t         tag_of        (Tagged_8 t)              { return t.tag; }
inline bool            mark_is_of_8  ()                        { return sizeof (MARK_8) == 1; }

/* A function with a 'ret' typemap, which the interface file gives, and which runs once the result has been given. */

static int counted_returns = 0;

inline int           counted         ()                     { return 7; }
inline int           returns_counted ()                     { return counted_returns; }



/* A typedef of a character of UTF-8 is a 'char' too, and 'char8_t' is still one in the declarations which follow it.
   (Until 2026-12-11 such a typedef was a structure which is declared and not defined, and so was 'char8_t' itself
   from then on: a function which took or returned either by value took an address, where the wrapper has one byte,
   and a member of either had no size, so that its class was one which C++ alone makes.) */

typedef char8_t          unit_8;
typedef unit_8           again_8;
typedef const char8_t*   text_8_t;
typedef char8_t          line_8 [4];
using   code_8 = char8_t;

namespace marks
{
  typedef char8_t        stamp_8;

  inline stamp_8         stamped       (stamp_8 s)             { return (stamp_8) (s + 2); }
}

struct Held_8
{
  typedef char8_t        inner_8;

  char      a;
  inner_8   i;
  unit_8    u;
  char8_t   v;
  line_8    l;
  again_8   g;
  int       after;

  inner_8   raised (inner_8 by) const                          { return (inner_8) (i + by); }
};

inline unit_8          next_unit     (unit_8 u)                { return (unit_8) (u + 1); }
inline char8_t         after_them    (char8_t c)               { return (char8_t) (c + 1); }     /* 'char8_t' itself, after its typedefs. */
inline again_8         again_unit    (again_8 u)               { return (again_8) (u + 3); }
inline code_8          coded         (code_8 u)                { return (code_8) (u + 4); }
inline text_8_t        same_text     (text_8_t t)              { return t; }
inline int             length_of     (text_8_t t)              { int n = 0;  while (t [n]) ++n;  return n; }
inline unit_8          first_of      (const unit_8* text)      { return text [0]; }
inline void            fill_held     (Held_8* h)               { h->a = 'a';   h->i = u8'i';   h->u = u8'u';   h->v = u8'v';
                                                                 h->l [0] = u8'w';   h->l [1] = u8'x';   h->l [2] = u8'y';   h->l [3] = u8'z';
                                                                 h->g = u8'g';   h->after = 7; }
inline int             held_sum      (const Held_8* h)         { return h->i + h->u + h->v + h->l [3] + h->g + h->after; }
inline int             size_of_held  ()                        { return (int) sizeof (Held_8); }


/* A '#define' with a cast to a character of UTF-8, and to a typedef of one, is a constant of 'char'. (Until
   2026-12-11 it was no constant, and nothing was said: the core's preprocessor did not hand it on.) */

#define CAST_8        ((char8_t) u8'e')
#define CAST_UNIT_8   ((unit_8)  u8'f')
#define CAST_HIGH_8   ((char8_t) 0xE9)                           /* Beyond 127, which a 'char8_t' holds as it is. */

inline int             position_of_cast_8       ()            { return (int) CAST_8; }
inline int             position_of_cast_unit_8  ()            { return (int) CAST_UNIT_8; }
inline int             position_of_cast_high_8  ()            { return (int) CAST_HIGH_8; }


/* A value of a character of UTF-8 has no sign, as that of an 'unsigned char' has none: a cast to one within the value
   of another constant, and a constant of one which another names, are worked out so. (Until 2026-12-11 each was
   worked out as a 'char' with a sign is, as the model had 'char8_t' for 'char' itself: 'const int int_of_cast_8 =
   (char8_t) 200;' was -56, where C++ has 200.) */

const int              int_of_cast_8         = (char8_t) 200;
const int              int_of_cast_unit_8    = (unit_8)  200;                /* Through a typedef, */
const int              int_of_cast_again_8   = (again_8) 200;                /* and a typedef of that. */
const int              int_of_call_8         = char8_t (200);
const int              int_of_static_8       = static_cast<char8_t> (200);
const int              int_of_sum_8          = (char8_t) 200 + 100;          /* Which is promoted to an 'int' of 200. */

const char8_t          top_8                 = 200;
const unit_8           top_unit_8            = 201;
const int              int_after_top_8       = top_8      + 1;               /* A constant of one which another names. */
const int              int_after_top_unit_8  = top_unit_8 + 1;

#define SUM_OF_CAST_8  ((char8_t) 200 + 1)

enum Marks_8           { low_mark_8 = (char8_t) 1,   high_mark_8 = (char8_t) 200 };

struct Static_8
{
  static constexpr int      held  = (char8_t) 200;
  static constexpr char8_t  unit  = 200;
  static constexpr int      after = unit + 1;
  int                       kept;
};

#define VALUE_OF(Name)   inline int value_of_##Name () { return (int) (Name); }

VALUE_OF (int_of_cast_8)      VALUE_OF (int_of_cast_unit_8)   VALUE_OF (int_of_cast_again_8)
VALUE_OF (int_of_call_8)      VALUE_OF (int_of_static_8)      VALUE_OF (int_of_sum_8)
VALUE_OF (top_8)              VALUE_OF (top_unit_8)
VALUE_OF (int_after_top_8)    VALUE_OF (int_after_top_unit_8)
VALUE_OF (SUM_OF_CAST_8)      VALUE_OF (high_mark_8)

inline Marks_8         the_low_mark_8        ()                       { return low_mark_8; }
inline Marks_8         the_high_mark_8       ()                       { return high_mark_8; }
inline int             value_of_static_held  ()                       { return Static_8::held; }
inline int             value_of_static_unit  ()                       { return (int) Static_8::unit; }
inline int             value_of_static_after ()                       { return Static_8::after; }


/* An enumeration whose underlying type is a character of UTF-8 is of one byte, and has no sign. (Until 2026-12-11 it
   was of the size of an 'int', as the type was not sought in the model.) */

enum class By_char8    : char8_t    { c8_low   = 1,   c8_high   = 200 };
enum class By_unit8    : unit_8     { unit_low = 1,   unit_high = 200 };     /* Through a typedef. */

struct Sized_8         { By_char8 first;   By_unit8 second;   char after; };

By_char8               a_sized_8    = By_char8::c8_high;

inline void            sized_8_fill   (Sized_8* x)                  { x->first = By_char8::c8_high;   x->second = By_unit8::unit_high;   x->after = 'z'; }
inline int             sized_8_sum    (const Sized_8* x)            { return (int) x->first + (int) x->second + x->after; }
inline int             bits_of_char8  ()                            { return (int) (sizeof (By_char8) * 8); }
inline int             bits_of_unit8  ()                            { return (int) (sizeof (By_unit8) * 8); }
inline By_char8        other_8        (By_char8 given)              { return given == By_char8::c8_low ? By_char8::c8_high : By_char8::c8_low; }


/* The type which 'decltype' gives of a name is the one which that is declared with, and of a name in brackets a reference
   to it. (Until 2026-12-19 a pointer, an array, a function and a reference were each taken for what they point to, hold,
   return or name, with nothing said; and the type of 'dt_untouched' was made a pointer to a constant, by the function
   which names it.) */

namespace dt_space
{
  enum   Dt_tint  { dt_red, dt_blue };
  struct Dt_spot  { int z; };
  Dt_spot         dt_a_spot = {3};
}

int                       dt_base         = 7;
int                      *dt_pointer      = &dt_base;
int                       dt_row [3]      = {4, 5, 6};
int                      &dt_reference    = dt_base;
int                       dt_untouched    = 9;
inline int                dt_twice (int i)   { return 2 * i; }

decltype (dt_pointer)     dt_second       = &dt_row [1];
decltype (dt_row)         dt_rows         = {14, 15, 16};
decltype (dt_reference)   dt_named        = dt_base;
decltype (dt_reference)  &dt_named_again  = dt_base;                  /* Which is one reference. */
decltype ((dt_base))      dt_bracketed    = dt_base;
decltype (dt_twice)      *dt_call         = dt_twice;
decltype (dt_twice)       dt_thrice;                                  /* Which declares a function. */

struct Dt_holder
{
  char                tag;
  int                *link;
  decltype (link)     next;
  decltype (dt_row)   row;
  char                after;
};

inline int   dt_read   (const decltype (dt_untouched) *p)             { return *p; }
inline void  dt_reset  (decltype (dt_reference) it)                   { it = 70; }
inline auto  dt_last   (decltype (dt_row) row) -> decltype (dt_pointer)   { return row + 2; }
inline int   dt_sum    (const Dt_holder *h)                           { return *h->link + 10 * *h->next + 100 * h->row [2] + h->after; }

inline decltype (dt_space::dt_red)      dt_other (decltype (dt_space::dt_red) it)       { return it == dt_space::dt_red ? dt_space::dt_blue : dt_space::dt_red; }
inline decltype (dt_space::dt_a_spot)   dt_moved (decltype (dt_space::dt_a_spot) it)    { it.z += 10;   return it; }

#ifndef SWIG
int dt_thrice (int i)   { return 3 * i; }
#endif
