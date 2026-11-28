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

/* A function with a 'ret' typemap, which the interface file gives, and which runs once the result has been given. */

static int counted_returns = 0;

inline int           counted         ()                     { return 7; }
inline int           returns_counted ()                     { return counted_returns; }

