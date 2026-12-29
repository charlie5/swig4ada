/* Overloaded functions, constructors and members, default arguments and operators. */

inline int    describe (int)             { return 1; }
inline int    describe (double)          { return 2; }
inline int    describe (const char*)     { return 3; }
inline int    describe (int, int)        { return 4; }

inline int    scale (int value, int factor = 10, int offset = 1)   { return value * factor + offset; }

/* Functions whose names differ only in case are no forms of one function: C tells them apart, and Ada does not. The
   later is prefixed, with each of its forms. */

inline int    twice (int n)              { return 2 * n; }
inline int    Twice (int n)              { return 3 * n; }
inline int    Twice (double)             { return 6; }
inline int    TWICE (int n)              { return 4 * n; }

class Money {
public:
  long cents;

  Money ()                          : cents (0)                       {}
  Money (long whole)                : cents (whole * 100)             {}
  Money (long whole, long part)     : cents (whole * 100 + part)      {}

  void add (long whole)             { cents += whole * 100; }
  void add (long whole, long part)  { cents += whole * 100 + part; }
  void add (const Money& other)     { cents += other.cents; }

  Money operator+ (const Money& other) const   { Money r;  r.cents = cents + other.cents;  return r; }
  bool  operator== (const Money& other) const  { return cents == other.cents; }
  bool  operator<  (const Money& other) const  { return cents <  other.cents; }

  static Money of_cents (long c)    { Money r;  r.cents = c;  return r; }
};

/* Static member functions which differ so, likewise. */
class Mint {
public:
  static int coin ()                { return 1; }
  static int Coin ()                { return 2; }
};


/* A function of no class which has the name that the core gives a function of a class, its class and its own name:
   a library which has an interface of C beside its class names the functions of that so ('int Hunspell_add
   (Hunhandle*, const char*);' beside 'Hunspell::add', of hunspell). The two are in two packages, and each is bound.
   The class comes first for 'Speller', and the functions of no class for 'Lexicon'. */

class Speller {
public:
  int        words;
  Speller () : words (3) {}
  int        add     (int more)     { words += more;  return words; }
  static int version ()             { return 7; }
};

typedef Speller Speller_handle;

inline int Speller_add     (Speller_handle* s, int more)   { return s->add (more) + 100; }
inline int Speller_version (void)                          { return 70; }

inline int Lexicon_size    (int scale)                     { return scale * 10; }

class Lexicon {
public:
  int size () const   { return 5; }
};


/* Four forms of a function of no class, of which one takes a 'bool' and another an 'unsigned char': Ada tells them
   apart, as 'swig.bool' is a Boolean, and each is bound. (Until 2026-12-28 a 'bool' was a subtype of the unsigned
   character of C in Ada, and the later of those two was left out, with a warning, as that of a class was; until
   2026-12-18 each was bound, and the spec of the binding did not compile. Found by 'int mod (bool, bool);' and
   'int mod (unsigned char, unsigned char);' of CImg.) */

inline int kind_of (const bool x, const bool y)                     { return 1; }
inline int kind_of (const unsigned char x, const unsigned char y)   { return 2; }
inline int kind_of (const char x, const char y)                     { return 3; }
inline int kind_of (const signed char x, const signed char y)       { return 4; }


/* Forms of a function which differ in the length of an integer are each bound: a 'long' is another type of Ada than an
   'int' and than a 'long long', and a sized integer of 64 bits another than either. (Until 2026-12-18 a 'long' had
   the precedence of an 'int' among the type checks of the library, and 'int64_t' that of a 'long long': the later
   form of two was left out, with warning 516, though Ada tells them apart.) */

#include <cstdint>

inline int width_of (int)                   { return 1; }
inline int width_of (long)                  { return 2; }
inline int width_of (long long)             { return 3; }
inline int width_of (unsigned)              { return 4; }
inline int width_of (unsigned long)         { return 5; }
inline int width_of (unsigned long long)    { return 6; }

inline int sized_as (int64_t)               { return 7; }
inline int sized_as (long long)             { return 8; }
inline int sized_as (uint64_t)              { return 9; }
inline int sized_as (unsigned long long)    { return 10; }


/* An overload is imported by a twin of its own name, 'make_v1', 'make_v2' and so on, in the private part of the spec. A function or a
   variable of the interface may have such a name already, as 'make_address_v4' of Boost.Asio has beside 'make_address': the twin then has
   the next which is free. (Until 2026-12-20 it had the same, and the spec did not compile where the two are of one profile.) */

struct Addr { int a; };

inline int make    (int a)                  { return a; }
inline int make    (double a)               { return (int) a + 1; }
inline int make    (const Addr &a)          { return a.a + 2; }
inline int make_v2 (const char *)           { return 10; }
inline int make_v3 (const Addr &a)          { return a.a + 20; }
inline int make_V1 (int a)                  { return a + 30; }      /* Which is the same name to Ada. */

struct Box
{
   int n;
   int put_v2;

   int put    (int a)          { return n = a; }
   int put    (double)         { return n = 2; }
   int put_v1 (int a)          { return n = a + 40; }
};

struct Watched
{
   virtual ~Watched () {}

   int         get    (int a)        { return a; }
   int         get    (double)       { return 2; }
   int         get_v1 (int a)        { return a + 50; }
   virtual int get_v2 (int a)        { return a + 60; }
};

/* A variadic function beside a template of its name which a using declaration brings in. The wrapper gives the '...' a 'void *', which
   the template takes before it, so the call names the function by a pointer of its own type. (Until 2026-12-22 the template was called:
   the result of one was another, and one which returns a reference to an array, of boost's proto, did not compile.) */

namespace va_other
{
   template <class T> int  va_pick  (T *)    { return 1; }
   template <class T> T   *va_slots (T *p)   { return p; }
}

namespace va_space
{
   using va_other::va_pick;
   using va_other::va_slots;

   inline int va_pick (...)                  { return 2; }
   inline void *(&va_slots (...)) [2]        { static void *slots [2] = {&slots [1], &slots [0]}; return slots; }
}

/* A variadic member function beside one of its name which a using declaration brings in from a base, and which takes a pointer: the '...'
   is given a 'void *', which that one takes before it, so the call names the function by a pointer to a member of its own type
   (2026-12-23). (Until then the function of the base was called, with nothing said.) */

struct va_base
{
   int pick (int n, void *)          { return n + 100; }
   int peek (int n, void *) const    { return n + 200; }
};

struct va_derived : va_base
{
   using va_base::pick;
   using va_base::peek;

   int pick (int n, ...)             { return n + 1; }
   int peek (int n, ...) const       { return n + 2; }
};


/* Forms of a function which differ as a 'double' and a 'long double' do, or as a 'wchar_t' and a 'char16_t' do, are each bound: every
   type of 'interfaces.C' is a type of its own to Ada, 'double' and 'long_double' among them, and 'wchar_t' and 'char16_t'. (Until
   2026-12-29 the later of each such two was left out, with a warning, as the model has each pair as subtypes of one type of
   'Standard', and a type was known by what it resolves to: some 620 functions of the 2,300 interface files which the GUI surveyed,
   'f (long double)' beside 'f (double)'.) A typedef of one is that one. Those which return what they are given show that the value
   arrives at its width. */

inline int           real_kind (float)                { return 1; }
inline int           real_kind (double)               { return 2; }
inline int           real_kind (long double)          { return 3; }

inline double        halved    (double x)             { return x / 2; }
inline long double   halved    (long double x)        { return x / 2; }

inline int           wide_kind (wchar_t)              { return 1; }
inline int           wide_kind (char16_t)             { return 2; }
inline int           wide_kind (char32_t)             { return 3; }

inline wchar_t       after     (wchar_t c)            { return c + 1; }
inline char16_t      after     (char16_t c)           { return c + 2; }
inline char32_t      after     (char32_t c)           { return c + 3; }

typedef double        real_t;
typedef long double   extended_t;
typedef char16_t      unit_t;

inline int           typed_kind (real_t)              { return 2; }
inline int           typed_kind (extended_t)          { return 3; }
inline int           typed_kind (wchar_t)             { return 4; }
inline int           typed_kind (unit_t)              { return 5; }

inline int           both_kinds (double, wchar_t)             { return 1; }
inline int           both_kinds (double, char16_t)            { return 2; }
inline int           both_kinds (long double, wchar_t)        { return 3; }
inline int           both_kinds (long double, char16_t)       { return 4; }

struct Gauge
{
   long double   level;
   int           made_by;

   Gauge (double x)        : level (x), made_by (2) {}
   Gauge (long double x)   : level (x), made_by (3) {}

   int          set  (double x)            { level = x; return 2; }
   int          set  (long double x)       { level = x; return 3; }

   static int   kind (double)              { return 2; }
   static int   kind (long double)         { return 3; }
};

/* Virtual functions which differ so each have a place in the table of their class, in the order of their declaration, and each is
   overridden: by a class of C++, and by a type of Ada ('Scalers'), which C++ calls. (Until 2026-12-29 the later of two had a place
   holder, and no type of Ada could override it.) */

struct Scaler
{
   virtual ~Scaler () {}

   virtual int   scale (double)            { return 2; }
   virtual int   scale (long double)       { return 3; }
   virtual int   mark  (wchar_t)           { return 4; }
   virtual int   mark  (char16_t)          { return 5; }
   virtual int   last  ()                  { return 6; }       /* Whose place follows those of the overloads. */
};

struct Finer : Scaler
{
   int   scale (double)        override    { return 12; }
   int   scale (long double)   override    { return 13; }
   int   mark  (char16_t)      override    { return 15; }
};

inline int   scaled_as_double        (Scaler &s)     { return s.scale (1.0);  }
inline int   scaled_as_long_double   (Scaler &s)     { return s.scale (1.0L); }
inline int   marked_as_wchar         (Scaler &s)     { return s.mark  (L'a'); }
inline int   marked_as_char16        (Scaler &s)     { return s.mark  (u'a'); }
inline int   last_of                 (Scaler &s)     { return s.last  ();     }
