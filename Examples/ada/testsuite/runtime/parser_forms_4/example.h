/* What the fourth list of the GUI's faults holds: three runs which did not end, two forms which the parser refused, and what did
   not compile, of the wrapper (from 'a static constant member' on) and of the specs (from 'names which differ by their case' on). */

#include <cstddef>
#include <utility>

/* A default argument of a template which names the one before it, whose own default is a 'decltype', beside an overload. */

struct Row { typedef int value_type; const int *begin () const { return 0; } };

template <class C, class I = decltype (std::declval<const C &> ().begin ()), class = decltype (*std::declval<I> ()), class = typename C::value_type>
inline int contains (int)    { return 1; }
template <class C>
inline int contains (long)   { return 2; }

inline int row_contains ()   { return contains<Row> (0) * 10 + contains<int> (0); }


/* A class whose 'operator ->' returns the class itself, two of which each returns the other, and one which leads to a pointer. */

struct Counter { int x; Counter (int v) : x (v) {} Counter operator-> () const { return *this; } };

struct Pong;
struct Ping { int x; Pong operator-> () const; };
struct Pong { int y; Ping operator-> () const { Ping p; p.x = y; return p; } };
inline Pong Ping::operator-> () const { Pong p; p.y = x; return p; }

struct Thing  { int weight; int doubled () const { return weight * 2; } };
struct Handle { Thing *t; Thing *operator-> () const { return t; } };
struct Outer  { Handle h; Handle operator-> () const { return h; } };
inline Outer outer_of (Thing *t) { Outer o; o.h.t = t; return o; }


/* A chain of aliases, each through the one before. */

template <class A, class F> struct Factory { using Promise = F; };
template <class T>          struct Traits  { using Unwrapped = T; };
struct Step { using Result = Step; int n; };

template <template <typename> class T, class P, class F0, class F1, class F2, class F3, class F4, class F5, class F6, class F7>
struct Sequence {
  using Promise0 = P;
  using Result0 = typename Promise0::Result;   using Traits0 = T<Result0>;   using Next0 = Factory<typename Traits0::Unwrapped, F0>;
  using Promise1 = typename Next0::Promise;
  using Result1 = typename Promise1::Result;   using Traits1 = T<Result1>;   using Next1 = Factory<typename Traits1::Unwrapped, F1>;
  using Promise2 = typename Next1::Promise;
  using Result2 = typename Promise2::Result;   using Traits2 = T<Result2>;   using Next2 = Factory<typename Traits2::Unwrapped, F2>;
  using Promise3 = typename Next2::Promise;
  using Result3 = typename Promise3::Result;   using Traits3 = T<Result3>;   using Next3 = Factory<typename Traits3::Unwrapped, F3>;
  using Promise4 = typename Next3::Promise;
  using Result4 = typename Promise4::Result;   using Traits4 = T<Result4>;   using Next4 = Factory<typename Traits4::Unwrapped, F4>;
  using Promise5 = typename Next4::Promise;
  using Result5 = typename Promise5::Result;   using Traits5 = T<Result5>;   using Next5 = Factory<typename Traits5::Unwrapped, F5>;
  using Promise6 = typename Next5::Promise;
  using Result6 = typename Promise6::Result;   using Traits6 = T<Result6>;   using Next6 = Factory<typename Traits6::Unwrapped, F6>;
  using Promise7 = typename Next6::Promise;
  using Result7 = typename Promise7::Result;   using Traits7 = T<Result7>;   using Next7 = Factory<typename Traits7::Unwrapped, F7>;
  using Promise8 = typename Next7::Promise;

  int length;
  Sequence () : length (8) {}
  int size_of_last () const { return (int) sizeof (Promise8); }
};
typedef Sequence<Traits, Step, Step, Step, Step, Step, Step, Step, Step, Step> sequence_t;


/* A conversion operator, and a function, which a class has from a base that is named with its namespace, or from the outermost scope. */

namespace made {
  struct Convertible {
    int v;
    Convertible () : v (7) {}
    operator bool ()         const   { return v == 7; }
    operator const char * () const   { return "seven"; }
    operator int * ()                { return &v; }
    int told ()              const   { return v + 1; }
  };
  namespace within {
    template <class T> struct Optional { T t; Optional () : t (5) {} operator T () const { return t; } bool has () const { return true; } };
  }
}
#ifdef SWIG
%template (Optional_int) made::within::Optional<int>;     /* Ahead of the class which is derived from it. */
#endif
class As_truth   : private made::Convertible           { public: using made::Convertible::operator bool; };
class As_text    : private made::Convertible           { public: using made::Convertible::operator const char *; using made::Convertible::told; };
class As_address : private made::Convertible           { public: using made::Convertible::operator int *; };
class As_marked  : private made::Convertible           { public: using ::made::Convertible::operator bool; using ::made::Convertible::told; };
class As_number  : private made::within::Optional<int> { public: using made::within::Optional<int>::operator int; using made::within::Optional<int>::has; };


/* The address of an operator, whose name is of several words, as an argument of a template, within a class and without. */

template <class U, U x>     struct tested   { int t; };
template <class U, class V> struct two_of   { int t; };
typedef char yes_t;
struct      no_t { char held [2]; };

template <class T> struct Asked {
  template <class U> static yes_t by_new    (U *, tested<void *(*) (std::size_t), &U::operator new> * = 0);
  template <class U> static no_t  by_new    (U *, ...);
  template <class U> static yes_t by_array  (U *, tested<void *(*) (std::size_t), &U::operator new[]> * = 0);
  template <class U> static no_t  by_array  (U *, ...);
  template <class U> static yes_t by_truth  (U *, two_of<int, tested<bool (U::*) () const, &U::operator bool>> * = 0);
  template <class U> static no_t  by_truth  (U *, ...);
  static int asked () { T *t = 0; return (sizeof (by_new (t, 0)) == 1) + 10 * (sizeof (by_array (t, 0)) == 1); }
};
struct Pooled  { static void *operator new (std::size_t); };
struct Pools   { static void *operator new[] (std::size_t); operator bool () const { return true; } };

inline int given (bool (Pools::*p) () const = &Pools::operator bool, int n = 3) { Pools s; return (s.*p) () ? n : 0; }


/* The type of a function for an rvalue, which is another than a reference to a function. */

template <class S> struct kind_of                     { static const int value = 0; };
template <class R> struct kind_of<R () &&>            { static const int value = 1; };
template <class R> struct kind_of<R () &>             { static const int value = 2; };
template <class R> struct kind_of<R () const &>       { static const int value = 3; };
template <class R> struct kind_of<R (&&) ()>          { static const int value = 4; };
template <class R> struct kind_of<R (&) ()>           { static const int value = 5; };
template <class R> struct kind_of<R (int) && noexcept>{ static const int value = 6; };

template <class S> class Call { public: int kind; int n; Call () : kind (kind_of<S>::value), n (0) {} };

class Stream {
 public:
  virtual ~Stream () {}
  virtual int back    (Call<int () &&> c)                        = 0;
  virtual int again   (const Call<int () &> &c, Call<int (&&) ()> *d)   = 0;
  virtual int further (Call<int () const &> c, Call<int (&) ()> d, Call<int (int) && noexcept> e) { return c.kind * 100 + d.kind * 10 + e.kind; }
  Call<int () &&> held (int n)                                   { Call<int () &&> c; c.n = n; return c; }
};
class Opened : public Stream {
 public:
  int back  (Call<int () &&> c)                                  { return c.kind * 10 + c.n; }
  int again (const Call<int () &> &c, Call<int (&&) ()> *d)      { return c.kind * 10 + d->kind; }
};


/* A static constant member of a class which is nested in another and is private: no object holds it. */

class Cord {
 public:
  Cord () : after (9) {}
  int long_one () const { return (int) contents_.data_[1]; }
  int after;
 private:
  class Inline_rep {
   public:
    static constexpr unsigned char kMax = 15;
    static const int               kMin = 2;
    Inline_rep () { data_[0] = kMax; data_[1] = kMax + kMin; }
    long data_[2];
  };
  Inline_rep contents_;
};
inline int cord_size () { return (int) sizeof (Cord); }


/* A class which the tool is not shown, returned by value: it has no constructor without an argument. */

namespace hidden {
#ifndef SWIG
  class Float { public: Float (double x) : v (x) {} double v; };
#else
  class Float;
#endif
}
namespace shown { using hidden::Float; }
struct Iterating {
  hidden::Float map (int x) const       { return hidden::Float (x * 1.5); }
  shown::Float  by_using (int x) const  { return hidden::Float (x * 2.5); }
};
inline double value_of   (const hidden::Float *f)   { return f->v; }
inline void   let_go_of  (hidden::Float *f)         { delete f; }


/* Names which differ by their case alone: the literals and the members of one class. */

enum class Char : unsigned char { nought, single };
struct Letters {
  enum class Enum : unsigned char { x, X, y };
  static constexpr Char x = static_cast<Char> (Enum::x);
  static constexpr Char X = static_cast<Char> (Enum::X);
  static int            Y;
};


/* Two classes, each of which is constructed from the other, the one by one of two constructors. */

class Narrow;
class Wide   { public: Wide (int v) : x (v) {} Wide (Narrow v); int x; };
class Narrow { public: Narrow (Wide v) : y (v.x + 1) {} int y; };
inline Wide::Wide (Narrow v) : x (v.y * 10) {}


/* Two enumerations with the same literals, the values of one of which the compiler alone knows; and two such. */

constexpr unsigned long bit_of (char c) { return 1ul << (c - 'a'); }
enum class Mark     : unsigned char { c, s, plain };
enum class Mark_set : unsigned long { c = bit_of ('c'), s = bit_of ('s'), other = 1 };
enum class Mark_two : unsigned long { c = bit_of ('d'), other = bit_of ('e') };
enum class Mark_end : unsigned char { other, last };

inline unsigned long marked     (Mark_set m)   { return (unsigned long) m; }
inline unsigned long marked_two (Mark_two m)   { return (unsigned long) m; }
inline int           marked_by  (Mark m)       { return (int) m; }
inline int           marked_end (Mark_end m)   { return (int) m; }


/* Classes which this header declares and never defines, returned by value: nothing can call such a function, and the rest is bound. */

namespace alone {
  class UniqueFD;
  template <class T> class sp;
  struct info { int x; };
  typedef struct Engine engine_t;

  UniqueFD  open_fd      (int n);
  engine_t  start_engine (int n);
  UniqueFD *no_fd        ();
  inline UniqueFD *no_fd () { return 0; }

  class SharedFD {
  public:
    SharedFD () : fd (3) {}
    UniqueFD              dup  () const;
    static UniqueFD       open (int n);
    struct Named_here     here () const;
    int                   get  () const  { return fd; }
  private:
    int fd;
  };

  class Container {
  public:
    virtual int      first    () const       { return 1; }
    virtual sp<info> get      () const = 0;
    virtual int      add      (int n) const = 0;
    virtual void     put      (sp<info> i) = 0;
    virtual UniqueFD own      () = 0;
    virtual int      last     () const       { return 9; }
    int n;
  protected:
    Container () : n (7) {}
    ~Container () {}
  };
  inline int use_of (const Container *c)  { return c->first () * 1000 + c->add (5) * 10 + c->last (); }
}


/* A class which the header declares alone, and the wrapper's code defines: the interface file says by its typemaps what is returned. */

namespace alone {
  class Token;
  class Maker {
  public:
    Maker () {}
    virtual ~Maker () {}
    virtual int   before ()             { return 1; }
    virtual Token made   (int n) const;
    virtual int   after  ()             { return 2; }
  };
  class Doubler : public Maker {
  public:
    Token made  (int n) const;
    int   after ()                      { return 22; }
  };
  Maker *new_maker   (bool doubles);
  int    number_of   (const Token *t);
  void   let_it_go   (Token *t);
}


/* A type which the interface file alone declares as a class, and which is a pointer: a function which returns one is bound. */

#ifndef SWIG
typedef const int *Cell;
#endif
inline Cell cell_of (int n)   { static int the_cells [3] = {10, 20, 30};  return &the_cells [n]; }
inline int  held_in (const void *c)  { return *(Cell) c; }


/* A conversion operator which is called by its name, in the arguments of a template: the '>' after it closes them. */

namespace converting {
  template <class T>          T &&declval ();
  template <class T>          struct Caster  { operator T & ();  operator T * (); };
  template <class T, class U> struct Same        { enum { value = 0 }; };
  template <class T>          struct Same<T, T>  { enum { value = 1 }; };
  template <bool B>           struct Where        {};
  template <>                 struct Where<true>  { typedef void type; };

  template <class T, class U = void> struct Moves { enum { value = 0 }; };
  template <class T> struct Moves<T, typename Where<Same<decltype (declval<Caster<T> > ().operator T & ()), T &>::value>::type> { enum { value = 1 }; };
  template <class T> struct Points { enum { value = Same<decltype (declval<Caster<T>> ().operator T * ()), T *>::value }; };

  inline int moves_an_int   ()  { return Moves<int>::value; }
  inline int points_to_one  ()  { return Points<int>::value; }
}


/* A using declaration with several names (C++17), of functions, of a variable, of operators, of types and of literals. */

namespace listed {
  struct First  { int one (int a) { return a + 1; }  int shared (int a) { return a; }  int kept;  operator int () { return 7; }
                  First () : kept (3) {} };
  struct Second { int two (int a) { return a + 2; }  int shared (const char *t) { return t [0]; }  int operator() (int a) { return a * 5; } };

  template <class T> struct Third { typedef T kind;  T three (T a) { return a * 3; }  T four (T a) { return a * 4; } };

  class Both : private First, private Second {
  public:
    using First::one, Second::two;
    using First::shared, Second::shared;
    using First::kept, First::operator int,     // The list goes on on the next line.
          Second::operator();
    int own (int a) { return one (a) * two (a); }
  };

  template <class T> struct Holder : private Third<T> {
    using Third<T>::three, Third<T>::four, typename Third<T>::kind;
    kind twelve (kind a) { return three (four (a)); }
  };

  enum tone { low = 3, high = 8 };
  struct Spot { int x; };
  typedef short brief;
  inline int reach (int a)        { return a * 10; }
  inline int reach (int a, int b) { return a * b; }
}

using listed::Spot, listed::tone, listed::low, listed::high;
using listed::brief, ::listed::reach;

inline int   moved_by  (Spot s, int by)   { return s.x + by; }
inline tone  other_one (tone t = high)    { return t == low ? high : low; }
inline brief cut_to    (brief b)          { return b; }
inline int   reached   ()                 { return reach (4) + reach (2, 3); }


/* What is 'static' and has the qualifier of a pointer to a member function after it: a variable, a member, and a function which
   returns one. The qualifier is not that of the declaration. */

struct Gauge {
  int level;
  Gauge () : level (7) {}
  int read   () const       { return level; }
  int twice  (int a) const  { return level * 2 + a; }
  int reset  ()             { level = 0;  return 1; }

  static int (Gauge::*const reads)  () const;
  static int (Gauge::*const resets) ();
  static constexpr int (Gauge::*twices) (int) const = &Gauge::twice;
  static int (Gauge::*which (int n)) () const       { return n ? &Gauge::read : nullptr; }
};

static int (Gauge::*const the_reader) () const = &Gauge::read, (Gauge::*const the_other) () const = &Gauge::read;

struct Two_of_them { int (Gauge::*one) (int) const, (Gauge::*two) (int) const; };

inline int  is_read      (const Gauge *g, int (Gauge::*p) () const = the_reader)   { return p ? (g->*p) () : -1; }
inline int  is_called    (Gauge *g, int (Gauge::*p) ())                            { return (g->*p) (); }
inline int  is_twice     (const Gauge *g, int (Gauge::*p) (int) const, int a)      { return (g->*p) (a); }
inline void fill_the_two (Two_of_them *t)                                          { t->one = 0;  t->two = &Gauge::twice; }


inline int after_them_all () { return 99; }


/* A parameter which is 'auto' with a qualifier after the word, and one which a concept constrains: each makes a template of its
   function, which the interface file instantiates. The two packs are read, and no instance is made of them. */

struct Crumb { int x, y;   Crumb (int a, int b) : x (a), y (b) {} };

template <class T> concept Counted = requires (T t) { t + 1; };

inline int sum_after    (auto const& c)                       { return c.x + c.y; }
inline int sum_before   (const auto& c)                       { return c.x + c.y; }
inline int at_the_first (auto const* p, int by)               { return *p * by; }
inline int held_so      (int by, auto const n)                { return by - n; }
inline int both_sides   (const auto volatile& n)              { return n + 3; }
inline int counted_so   (Counted auto const& n)               { return n + 1; }
inline int counted_both (Counted auto const a, Counted auto b) { return a * 10 + b; }
inline int how_many_so  (auto const&... a)                    { return sizeof... (a); }
inline int how_many_of  (Counted auto const... a)             { return sizeof... (a) + 100; }

struct Scale {
  int by;
  Scale () : by (4) {}
  int        times (auto const& n) const { return by * n; }
  static int less  (auto const n)        { return n - 1; }
};

template <auto const N> struct Fixed_at { int value () const { return N; } };

inline auto const the_doubler = [] (auto const& a) { return a * 2; };

inline int after_the_autos () { return the_doubler (21); }


/* A pointer to a function which returns by value a class that is declared alone is an address: a structure which holds one has its
   layout, and a function takes and returns one. */

class Sealed_result;
typedef Sealed_result (*sealed_maker_t) (int);

struct Makers { int before;   sealed_maker_t make;   sealed_maker_t makers [2];   int after; };

inline int            is_no_maker (sealed_maker_t m)      { return m == 0; }
inline sealed_maker_t no_maker    ()                      { return 0; }
inline int            after_the_makers (const Makers *m)  { return m->after; }
