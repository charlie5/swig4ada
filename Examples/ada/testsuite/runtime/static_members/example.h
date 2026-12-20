/* Static member variables of classes. */

#include <array>
#include <cstddef>
#include <limits>

struct Point { int x;  int y; };

class Counter {
public:
  enum Mode { Up, Down = 5 };

  static int          total;
  static double       rate;
  static int          history [3];
  static const char*  label;
  static Point        origin;
  static Point*       target;
  static Mode         mode;
  static Counter*     first;                /* A pointer to the class itself. */

  static const int    limit      = 16;      /* Constants with a value need have no symbol. */
  static const long   big_limit  = 1L << 20;
  static const int    unset;                /* A constant whose value is given elsewhere. */
  static const Mode   start      = Down;    /* Of an enumeration, of a truth value and of a character, likewise. */
  static const bool   enabled    = true;
  static const char   mark       = 'M';

  int id;
  Counter () : id (++total)       {}

  static void adopt (Counter* c)  { first = c; }

  static int  read_total ()       { return total; }
  static int  read_history (int i)   { return history [i]; }
  static int  mode_number ()      { return (int) mode; }
};

int          Counter::total   = 0;
double       Counter::rate    = 1.5;
int          Counter::history [3] = { 7, 8, 9 };
const char*  Counter::label   = "counter";
Point        Counter::origin  = { 3, 4 };
Point*       Counter::target  = &Counter::origin;
Counter::Mode Counter::mode   = Counter::Down;
Counter*     Counter::first   = 0;
const int    Counter::unset   = 99;

/* In a class with virtual functions, and in a class derived from it. */
class Widget {
public:
  static int made;
  Widget ()                       { made++; }
  virtual ~Widget ()              {}
  virtual int kind ()             { return 1; }
};

class Dial : public Widget {
public:
  static int dials;
  Dial ()                         { dials++; }
  virtual int kind ()             { return 2; }
};

int Widget::made = 0;
int Dial::dials  = 0;

/* In a class of a namespace, and in a template instance. */
namespace store {
  class Shelf {
  public:
    static int capacity;
    static int read_capacity ()   { return capacity; }
  };
}

int store::Shelf::capacity = 40;

template <typename T>
class Pool {
public:
  static int size;
  static int read_size ()         { return size; }
};

template <typename T> int Pool<T>::size = 11;

/* A static member of a template which is declared and never defined. Nothing may use it, and the wrapper, which
   refers to each static member of an instance so that C++ makes it, is linked all the same. */
template <typename T>
class Ledger {
public:
  static int entries;
  static int pages ()             { return 3; }
};


/* A class which has static members of its own class, as a library has the names which it knows ('static const
   PdfName KeyType;', of PoDoFo). The declaration of such an object freezes the type of Ada, so it follows the
   subprograms of its package: the virtual functions of the first class, and the constructors of the second, which has
   none that is virtual. */

class Stamp {
public:
  int mark;
  Stamp ()           : mark (0) {}
  Stamp (int m)      : mark (m) {}
  virtual ~Stamp ()  {}
  virtual int doubled () const   { return mark * 2; }

  static const Stamp first;
  static Stamp       spare;
};

class Token {
public:
  int value;
  Token ()        : value (0) {}
  Token (int v)   : value (v) {}
  Token (const Token& other) : value (other.value) {}
  int tripled () const   { return value * 3; }

  static const Token none;
  static Token       pair [2];
};


/* Static member functions which are protected, as a class has for those which are derived from it ('static
   ByteVectorList parseData (const Atom*, const ByteVector&, int expectedFlags = -1, bool freeForm = false);', of the
   factory of items of TagLib). One which is overloaded, or has default arguments, has a function of the wrapper for
   each of its forms, as one which is public has. One which is private cannot be called from outside its class, and
   is left out: 'folded' is the first function of the class, and 'sum' follows one which is bound. */

class Parser {
  static int folded (int a)                                       { return -a; }
public:
  static int open_parse (int a, int flags = -1)                   { return a + flags; }
protected:
  static int parse  (int a, int flags = -1, bool wide = false)    { return a + flags + (wide ? 100 : 0); }
  static int scaled (int a)                                       { return 2 * a; }
  static int scaled (int a, int b)                                { return 2 * (a + b); }
private:
  static int sum (int a, int b)                                   { return a + b; }
};


/* A constant member which has its value in its class, where the tool does not work that value out (a call of a
   function, a member of a template of the library, the number of the arguments of a template), has it from the
   wrapper. Nothing of this header uses one, so C++ gives none a symbol. (Until 2026-12-18 each was imported by its
   own symbol, and a program which read one did not link.) */

enum Grade { coarse, fine = 6 };

constexpr int     twice_of (int n)     { return 2 * n; }
constexpr Grade   finer    (Grade g)   { return g == coarse ? fine : coarse; }

struct Quota
{
  static constexpr long     most    = (std::numeric_limits<int>::max) ();
  static constexpr int      doubled = twice_of (21);
  static constexpr double   ratio   = twice_of (3) / 4.0;
  static constexpr bool     ready   = twice_of (1) == 2;
  static constexpr char     letter  = (char) twice_of (33);
  static constexpr Grade    grade   = finer (coarse);

  int held;
};

template <class... Parts>
struct Counted
{
  static const int parts = sizeof... (Parts);

  int held;
};


/* A constant member which is an array, and has its value in its class, is given that value, as an array which is
   declared in no class is. Nothing of this header uses one, so C++ gives none a symbol. (Until 2026-12-18 each was
   imported by its own symbol, and a program which read one did not link; and one of no given length had no bounds.) */

typedef int trio [3];

struct Tables
{
  static constexpr int                  steps  [3]      = {1, 2, 3};
  static constexpr double               scales []       = {0.5, 1.5};
  static constexpr char                 name   []       = "abc";
  static constexpr int                  grid   [2][2]   = {{1, 2}, {3, 4}};
  static constexpr Grade                grades [2]      = {fine, coarse};
  static constexpr trio                 three           = {4, 5, 6};
  static constexpr std::array<int, 2>   pair            = {8, 9};
  static inline const int               kept   [2]      = {7, 8};
  static constexpr unsigned char        bytes  [4]      = {sizeof (short), 1 << 4};     /* The rest are zero. */

  int held;
};

template <class T>
struct Rows
{
  static constexpr T row [2] = {11, 12};

  T held;
};


/* Variables which are 'inline', of C++17: each is defined where it is declared, and the compiler gives an object the
   definition only where the object uses it. Nothing of this header uses any but 'shared_tally' and 'kept', so the
   wrapper must refer to each for C++ to give its symbol. (Until 2026-12-18 nothing did, and a program which named
   one did not link. A constant member which is an array of strings or of structures, whose value Ada is not given,
   was so too.) */

inline int        tally          = 40;
inline Point      marker         = {8, 9};
inline int        shared_tally   = 7;

inline int        read_shared    ()     { return shared_tally; }
inline void       bump_shared    ()     { shared_tally += 1; }

namespace gauge
{
  inline double   ratio          = 1.5;
}

struct Stock
{
  static inline int                count          = 2;
  static inline Point              corner         = {3, 4};
  static inline const Point        fixed          = {5, 6};
  static constexpr const char*     words   [2]    = {"first", "second"};
  static constexpr Point           corners [2]    = {{1, 2}, {3, 4}};
  static inline int                kept           = 9;

  static int   read_kept ()        { return kept; }
  static void  bump_kept ()        { kept += 1; }

  int held;
};

template <class T>
struct Bins
{
  static inline T level = 21;

  T held;
};


/* Static members of templates whose arguments are not all types. The symbol of each member has the type of the
   parameter as well as the value ('Lb1E' of 'true', 'Lm4E' of a 'size_t'), and what is not given has its default.
   (Until 2026-12-19 each number was taken for an 'int', and any word for a type, so that a program which named such
   a member did not link, with nothing said.) */

enum Shade { pale, deep = 3 };

typedef unsigned int  a_Count;
typedef Point         a_Place;

namespace dyes
{
  enum class Hue { red, blue };

  template <Hue The_hue>
  struct Vat      { static int level;   static int read () { return level; }   int held; };

  template <Hue The_hue>
  int Vat<The_hue>::level = 100 + int (The_hue);
}

template <bool Is_on>
struct Switch     { static int level;   static int read () { return level; }   int held; };

template <bool Is_on>
int Switch<Is_on>::level = Is_on ? 111 : 110;

template <unsigned int Size>
struct Slots      { static int level;   static int read () { return level; }   int held; };

template <unsigned int Size>
int Slots<Size>::level = 120 + Size;

template <class T, std::size_t Size, bool Is_kept = true>
struct Block      { static int level;   static int read () { return level; }   T held [Size]; };

template <class T, std::size_t Size, bool Is_kept>
int Block<T, Size, Is_kept>::level = 130 + Size + Is_kept;

template <Shade The_shade, char Letter>
struct Swatch     { static int level;   static int read () { return level; }   int held; };

template <Shade The_shade, char Letter>
int Swatch<The_shade, Letter>::level = 140 + The_shade + (Letter - 'a');

template <int Offset>
struct Shifted    { static int level;   static int read () { return level; }   int held; };

template <int Offset>
int Shifted<Offset>::level = 160 + Offset;

template <class T, T Value>
struct Fixed_at   { static int level;   static int read () { return level; }   int held; };

template <class T, T Value>
int Fixed_at<T, Value>::level = 170 + Value;

template <class... Kinds>
struct Mix        { static int level;   static int read () { return level; }   int held; };

template <class... Kinds>
int Mix<Kinds...>::level = 180 + sizeof... (Kinds);

template <class T>
struct Cell       { static int level;   static int read () { return level; }   int held; };

template <class T>
int Cell<T>::level = 190 + sizeof (T);

template <bool Is_on>
int lamp = Is_on ? 201 : 200;


/* References which are 'inline', and static members whose definition outside their class is. Nothing of this header uses
   one of them, so that each is there for the wrapper's use of it alone. A reference has no address of its own, so the
   wrapper has a pointer to what it names. (Until 2026-12-19 a program which named one of them did not link.) */

typedef int&          a_Reference;

inline int            limit          = 60;
inline int&           top_limit      = limit;
inline const Point&   home           = marker;
inline a_Reference    named_limit    = limit;

template <class T>
T& held_limit = limit;

struct Depot
{
  static int          count;
  static int          first, second;
  static const int    rows [2];
  static Point        corner;
  static int&         lowest;
  static inline int&  highest        = limit;
  static inline int   empty;

  int held;
};

inline int            Depot::count     = 31;
inline int            Depot::first     = 36, Depot::second = 37;
inline const int      Depot::rows [2]  = {32, 33};
inline Point          Depot::corner    = {38, 39};
inline int&           Depot::lowest    = limit;

namespace gauge
{
  struct Meter { static int reading;   int held; };
  inline int Meter::reading = 34;
}

/* Of a template, with one which is declared and never defined: a program is linked all the same, and starts. */

template <class T>
struct Linked
{
  static T   level;
  static T&  nearest;
  static T&  absent;

  T held;
};

template <class T> T         Linked<T>::level   = 35;
template <class T> T&        Linked<T>::nearest = Linked<T>::level;

template <class... Kinds>
struct Joined         { static int& nearest;   int held; };

template <class... Kinds>
inline int& Joined<Kinds...>::nearest = limit;


/* Variables of which each thread has its own: each is reached by a function, which points to that of the thread that calls it. */

struct Th_spot { int x, y; };

extern thread_local int   th_depth;
inline thread_local int   th_shared   = 6;
inline thread_local int   th_marks [3] = {1, 2, 3};

namespace threads
{
  inline thread_local Th_spot       spot  = {3, 4};
  inline thread_local const char   *title = "abc";
  inline thread_local int          &named = th_shared;
}

struct Threaded
{
  static thread_local int          tally;
  static inline thread_local double rate = 1.5;
  static thread_local const int    fixed = 12;
  int                              held;
};

template <class T> struct Th_holder { static thread_local T value;   int held; };
template <class T> thread_local T Th_holder<T>::value = 9;

inline int th_sum ()   { return th_depth + 10 * th_marks [1] + 100 * threads::spot.y + 1000 * Threaded::tally + 10000 * Th_holder<int>::value; }


/* A static member which is an object of its own class, where that is derived from another with virtual functions: the object
   freezes the type of Ada, by when each of its primitives must be imported. (Until 2026-12-20 the spec did not compile.) The
   'ray' of 'Flare' is ignored: the package overrides that of its base ahead of the object. */

struct Torch                    { virtual ~Torch () {}   virtual int ray () { return 1; }   virtual int grip () { return 10; } };
struct Beacon : Torch           { static Beacon chief;   int sparks;   Beacon () : sparks (7) {}   Beacon (int s) : sparks (s) {}
                                  int ray () { return sparks; }   virtual int mast () { return 20; }   int mast (int tall) { return tall; } };
struct Flare  : Torch           { static Flare last;   int sparks;   Flare () : sparks (8) {}   int ray () { return sparks; }   virtual int fuse () { return 30; } };
