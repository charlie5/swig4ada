/* Forms which upstream's parser refuses, as the third list of the GUI's faults gave them (2026-12-19), with those beside each;
   and the functions of which the wrapper did not compile. A class which is derived from an instance shows what its argument
   was read as: the instance gives it its functions. */

#include "templates.h"


/* A line end, or a comment, within what the scanner reads ahead. */

struct Over_lines      : Truth<Place::flat &&
                               Place::width> {};
struct With_a_comment  : Truth<Place::flat && // Why it is so.
                               (Place::width
                                < 4)> {};
struct Starred         : Number<Place::width *
                                Place::width> {};


/* A name in round brackets: they keep a macro of the name from being expanded, and say nothing. */

#define smallest(a, b)  ((a) < (b) ? (a) : (b))

template <typename R> struct Bounds
{
  R  held;
  static constexpr R  (smallest) ()                { return R (1); }
  R                   (largest)  (R a, R b) const  { return a > b ? a : b; }
  R                  *(address)  ()                { return &held; }
  const R            &(constant) () const noexcept { return held; }
  Bounds<R>           (doubled)  () const          { Bounds<R> it = { R (held * 2) };   return it; }
};

class Kept
{
  int its_value;
public:
  (Kept) () : its_value (5)                        {}
  (Kept) (int a, int b = 1)          : its_value (a * b)  {}
  virtual ~Kept ()                                 {}
  int             (value)  () const                { return its_value; }
  int             (more)   (int a = 2) const noexcept { return its_value + a; }
  unsigned long   (wide)   () const;
  const char     *(text)   () const                { return "kept"; }
  virtual int     (shared) () const                { return 1; }
  static int      (common) (int a)                 { return a * 3; }
  int             (field);
};

inline unsigned long (Kept::wide) () const         { return 40000000000; }

struct Asks           { virtual ~Asks () {}   virtual int (asked) (int a) const = 0; };
struct Answers : Asks { int (asked) (int a) const override  { return a + 100; } };

inline int  (smallest) (int a, int b)              { return a - b; }
template <class T> T (same) (T a)                  { return a; }
extern "C" inline int (of_the_language) (int a)    { return a + 7; }
int         (a_variable) = 12;
inline int  called_back (int (callback) (int), int a)  { return (callback) (a); }

#undef smallest


/* 'typename' ahead of a 'decltype', and what a 'decltype' or a 'noexcept' may hold. */

typedef Pair<typename decltype (make<long> (0, 0))::type, int>  Of_a_scope;
template <class T> struct Element_of          { typedef typename decltype (make<T> (0, 0))::type  type;   int size () const { return sizeof (type); } };

template <class T, class = decltype (declared<T &> () += declared<T> ())>  struct Adds   { int which () const { return 21; } };
template <class T, class = decltype (declared<T &> () <<= 1)>              struct Shifts { int which () const { return 22; } };
template <class T, class = decltype (++declared<T &> ())>                  struct Counts { int which () const { return 23; } };
template <class T, class = decltype (*declared<T &> ()--)>                 struct Walks  { int which () const { return 24; } };
template <class T> void taken_up (T &a) noexcept (noexcept (declared<T &> () = declared<T> ()))  { a = T (); }


/* An instantiation which is written out, or only declared. */

template <typename T> int        *address_of (T a)         { static int it;   it = int (a) + 1;   return &it; }
template <typename T> auto        as_number  (T a) -> int  { return int (a) * 2; }

extern template int *address_of (bool);
extern template int *address_of<long>
                        (long);
extern template auto as_number<char> (char a) -> int;
template int *address_of (bool);
template int *address_of<long> (long);
template auto as_number<char> (char a) -> int;


/* The qualifiers of a function which are an argument. */

template <class>                  struct Shape                                    { int which () const { return 1; } };
template <class R, class... P>    struct Shape<R (P...) && noexcept (false)>      { int which () const { return 2; } };
template <class R, class... P>    struct Shape<R (P...) const & noexcept (false)> { int which () const { return 3; } };


/* A pure destructor which overrides, and is not said to be virtual. */

struct Root              { virtual ~Root () {}             virtual int kind () const { return 1; } };
struct Limb : Root       { ~Limb () override = 0;          int only () const         { return 2; } };
struct Leaf : Limb       { int kind () const override      { return 3; } };
inline Limb::~Limb ()    {}


/* The packs of values of any type. */

template <auto... A>                 struct Values                      { int count () const { return sizeof... (A); } };
template <class T, const auto... A>  struct Values_of                   { T held;   int count () const { return sizeof... (A) + 10; } };
template <auto... A>                 int how_many ()                    { return sizeof... (A); }
struct Two_values                                                       { int count () const { return Values<4, 'b'> ().count (); } };


/* Comparisons, shifts and a comma in the brackets of an argument. */

struct By_a_comma      : Truth<((void) 0, true)> {};
struct By_its_last     : Number<(1, 2, 5)> {};
struct In_brackets     : Truth<Place::flat && (Place::width < 100)> {};
struct Greater         : Truth<Place::flat && (Place::width > 100)> {};
struct Of_a_shift      : Number<(Place::width << 2)> {};
struct Of_the_bits     : Number<(Place::width | 8)> {};
struct By_itself       : Number<(Place::width)> {};


/* A function in brackets is called, and is not the type of a cast; nor has what a class is made of the value of a comma. */

constexpr int  (tripled) (int a)         { return a * 3; }
constexpr int  (lesser)  (int a, int b)  { return a < b ? a : b; }
struct Cell                              { int x, y;   constexpr Cell (int a, int b) : x (a), y (b) {}   constexpr int held () const { return x; } };

const int  OF_A_CALL  = (tripled) (3);
const int  OF_TWO     = (lesser) (4, 6);
const int  OF_A_CELL  = Cell (7, 2).held ();
const int  OF_A_CAST  = (unsigned char) (1, 258);


/* Overloads of which a call is ambiguous with no argument, or with one, and is not with more. */

inline char  asked   (const Place *a = 0)                { return a ? 'p' : 'n'; }
inline char  asked   (const Other *b = 0)                { return b ? 'o' : 'n'; }
inline int   counted (int a)                             { return a; }
inline int   counted (int a, int b = 0)                  { return a + b; }
inline int   plain   (int a = 6)                         { return a; }
inline int   written (const char *a, int b)              { return a [0] + b; }
inline int   written (char *a, int b, int c = 1000)      { return b + c; }

struct Asked
{
  int its_way;
  Asked (int a = 0)          : its_way (a)  {}
  Asked (const Other *b = 0) : its_way (-1) {}
  int        by (int a = 1) const           { return its_way + a; }
  int        by (const Other *b = 0) const  { return b ? 50 : 51; }
  static int of (int a = 1)                 { return a; }
  static int of (const Other *b = 0)        { return b ? 60 : 61; }
};


struct Loose
{
  int its_way;
  Loose (...)       : its_way (-1) {}                    /* Is called with nothing for what it takes. */
  Loose (int a = 1) : its_way (a)  {}
};


/* Overloads of one name in two namespaces. */

namespace near_by   { inline int told (int a)  { return a + 1; }   inline int told (double a)  { return int (a) + 2; } }
namespace far_away  { inline int told (char a) { return a + 3; }   inline int told (Place *a)  { return a->x + 4; }    inline int told (int a, int b)  { return a * b; } }


/* A pointer to a member of the class itself. */

namespace within
{
  class Owner
  {
  public:
    int first, second;
    Owner () : first (31), second (32)   {}
    Owner (int Owner::*which) : first (0), second (0)  { this->*which = 33; }
    int  of (int Owner::*which) const    { return this->*which; }
  };

  inline int Owner::*the_second ()       { return &Owner::second; }
}


/* A typedef which has the name of a class of another class. */

struct Tree    { struct Entry { char letter; };    int letter_of (Entry e) const { return e.letter; } };
struct Element { int a;   double b; };
typedef Element Entry;

inline int  a_of       (Entry e)          { return e.a; }
inline int  a_of_it    (Entry *e)         { return e->a + 1; }
inline int  letter_in  (Tree::Entry *e)   { return e->letter; }


/* And all which follows is read. */

inline int  after_them_all ()  { return 99; }
