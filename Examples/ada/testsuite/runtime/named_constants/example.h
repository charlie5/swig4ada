/* Constants, lengths, widths and casts which name what several scopes declare by one name. Each has the value which C++
   gives it, which 'seen' tells the tester. */

#ifndef NAMED_CONSTANTS_H
#define NAMED_CONSTANTS_H

/* The first of each name is never the one which is meant. */
struct First
{
  static const int wide = 10;
  static const int bits = 3;
  enum             { lit = 11 };
  enum class       Scoped { one = 12 };
  enum             Hue { red = 13, green = 14 };
  typedef short    unit;
};

struct Second
{
  static const int   wide = 20;
  static const int   bits = 5;
  enum               { lit = 21 };
  enum class         Scoped { one = 22 };
  enum               Hue { red = 23, green = 24 };
  typedef signed char unit;

  static const int   cut   = (unit) 200;
  static const int   bytes = sizeof (unit);
};

struct Third : Second {};

typedef Second Other;
using   Aliased = Second;

namespace ns
{
  struct First { static const int wide = 30; };

  const int     top = 33;
  typedef short num;
}

namespace nt = ns;

const int     top = 3;
typedef int   num;


/* A member, through a base class, a typedef, an alias and an alias of a namespace. */
const int by_base       = Third::wide;
const int by_typedef    = Other::wide;
const int by_alias      = Aliased::wide;
const int by_itself     = First::wide;
const int by_namespace  = ns::First::wide;
const int by_ns_alias   = nt::top;
const int by_sum        = Third::wide * 2 + First::wide;
const int by_literal    = Third::lit;
const int by_scoped     = (int) Third::Scoped::one;
const int by_enum       = Third::Hue::green;

extern "C" { const int by_extern_c = Third::wide; }


/* From within a class and a namespace. */
struct User : Second
{
  static const int mine = wide;
  static const int its  = lit;
  static const int far  = First::wide;
};

struct Hides : Second
{
  static const int wide = 40;
  static const int up   = Second::wide;
  static const int own  = wide;
};

struct Counts : Third
{
  enum { more = wide + 1, less = First::lit };
};

namespace ns
{
  const int inner_top = top;
  const int outer_top = ::top;
  const int inner_cut = (num) 70000;
}

const int outer_cut = (num) 70000;

namespace user
{
  using ns::First;
  using namespace ns;

  const int by_using     = First::wide;
  const int by_directive = inner_top;
}


/* A length, a width and a default argument. */
struct Shape : Second
{
  int      row [wide];
  unsigned narrow : bits;
  unsigned sized  : sizeof (unit) * 7;
  unsigned rest   : 20;
  int      last;
};

struct Reader
{
  int given (int n = later) { return n; }

  static const int later = 9;
};

struct Earlier
{
  static const int later = 4;
};

struct Later
{
  int given (int n = later) { return n; }

  static const int later = 5;
};

inline int twice_of (int n = Third::wide) { return 2 * n; }

inline int narrow_of (const Shape &s) { return s.narrow; }
inline int sized_of  (const Shape &s) { return s.sized;  }
inline int rest_of   (const Shape &s) { return s.rest;   }
inline int last_of   (const Shape &s) { return s.last;   }
inline int length_of (const Shape &s) { return sizeof (s.row) / sizeof (s.row [0]); }


/* A constant of an enumeration, which has the name of one of its literals. */
enum Mode { slow, quick, idle };

struct Keeps     { static const Mode slow = quick; };
struct Keeps_too { static const Mode slow = idle;  };
struct Keeps_on  : Keeps_too {};

const Mode mode_kept = Keeps::slow;
const Mode mode_on   = Keeps_on::slow;
const Mode mode_slow = slow;

inline int mode_number (Mode m) { return m; }


/* An instance of a template, one which '%template' names and one which it does not. */
template <int N> struct Box
{
  static const int held = N;
  enum             { more = N + 1 };
};

const int box_3      = Box<3>::held;
const int box_4      = Box<4>::held;
const int box_4_more = Box<2 + 2>::more;
const int box_5      = Box<5>::held;


/* A macro, which names a member with its scope, and one which may be used within a class alone, where one class has its names. */
struct Single
{
  enum             { only = 77 };
  static const int single = 78;
};

#define NAMED_WIDE  (Third::wide)
#define NAMED_LIT   Third::lit
#define NAMED_SUM   (Third::lit + First::wide)
#define NAMED_ONLY  (only + single)
#define NAMED_WHICH (wide + 1)        /* Of any of five classes: no constant. */

struct Single_user : Single
{
  static int sum () { return NAMED_ONLY; }
};


/* Enumerations each of which ends with a literal of one name, whose value is that of the literal ahead of it, as LLVM ends each
   of its enumerations of bits; and one whose last literal of the name has a value of its own. */
enum class Marks { none = 0, bold = 1, wide = 2, LARGEST_ENUMERATOR = wide };
enum class Tones { flat = 0, sharp = 8,          LARGEST_ENUMERATOR = sharp };
enum class Tints { pale = 4,                     LARGEST_ENUMERATOR = 5 };


inline int seen (int which)
{
  switch (which)
  {
    case  0: return by_base;
    case  1: return by_typedef;
    case  2: return by_alias;
    case  3: return by_itself;
    case  4: return by_namespace;
    case  5: return by_ns_alias;
    case  6: return by_sum;
    case  7: return by_literal;
    case  8: return by_scoped;
    case  9: return by_enum;
    case 10: return by_extern_c;
    case 11: return User::mine;
    case 12: return User::its;
    case 13: return User::far;
    case 14: return Hides::up;
    case 15: return Hides::own;
    case 16: return Counts::more;
    case 17: return Counts::less;
    case 18: return ns::inner_top;
    case 19: return ns::outer_top;
    case 20: return ns::inner_cut;
    case 21: return outer_cut;
    case 22: return user::by_using;
    case 23: return user::by_directive;
    case 24: return Second::cut;
    case 25: return Second::bytes;
    case 26: return box_3;
    case 27: return box_4;
    case 28: return box_4_more;
    case 29: return box_5;
    case 30: return NAMED_WIDE;
    case 31: return NAMED_LIT;
    case 32: return NAMED_SUM;
    case 33: return Single_user::sum ();
    case 34: return (int) Marks::LARGEST_ENUMERATOR;
    case 35: return (int) Tones::LARGEST_ENUMERATOR;
    case 36: return (int) Tints::LARGEST_ENUMERATOR;
  }

  return -1;
}

#endif
