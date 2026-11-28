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

