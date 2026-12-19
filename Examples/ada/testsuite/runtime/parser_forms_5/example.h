/* Forms which upstream's parser refuses, each of which ended the reading of the header. */


/* The constraint of a concept is any expression, of which nothing is evaluated. */

template <class T> struct Trait { static constexpr bool value = sizeof (T) > 1;   static constexpr bool is () { return value; } };

template <class T> concept Always  = true;
template <class T> concept Wide    = sizeof (T) > 1;
template <class T> concept Narrow  = !Wide<T>;
template <class T> concept Adds    = requires (T t) { t + 1; };
template <class T> concept Either  = !Narrow<T> && Adds<T> || sizeof (T) == 1 && !requires (T t) { t.none; };
template <class T> concept Traited = Trait<T>::is () && noexcept (T ()) && !(Narrow<T> || !Trait<T>::value);

template <class T> requires true       int size_of   (T)                       { return int (sizeof (T)); }
template <class T> requires Wide<T>    int wide_size (T) requires Adds<T>      { return int (sizeof (T)) + 10; }

inline int constrained (Either auto const& n)   { return n * 2; }


/* A function whose parameter is a pack of 'auto': each element has a parameter of its own. */

inline int how_many     (auto const&... a)      { return sizeof... (a); }
inline int bytes_of     (auto... a)             { return (int (sizeof (a)) + ... + 0); }
inline int adds_them    (Adds auto... a)        { return int ((a + ... + 0)); }


/* A fold whose pack is on its right, with no other operand. */

template <int N> struct Numbered { int number () const { return N; } };

template <int... N> struct Folded {
  enum { sum = (... + N), product = (... * N), any = (... || (N > 3)), all = (... && (N > 1)), bits = (... | N) };
  int      held [(... + N)];
  Numbered<(... + N)> its_sum;
  Folded () : held () { held [0] = sum; }
};


/* A function which has a qualifier within the brackets of its declarator, and what returns or is a reference to a function. */

inline int  seven      (int a)          { return a + 7; }
inline int* at_a_place (int n)          { static int places [4] = {10, 20, 30, 40};   return &places [n]; }

struct Teller {
  int level;
  Teller () : level (5) {}

  bool is_high () const                 { return level > 3; }
  int  raised  (int by)                 { level += by;   return level; }
  int* reach   () const                 { return const_cast<int*> (&level); }

  bool (Teller::*asks    () const) () const   { return &Teller::is_high; }
  int  (Teller::*raises  () const) (int)      { return &Teller::raised; }
  int* (Teller::*reaches () const) () const   { return &Teller::reach; }
  int* (*places          () const) (int)      { return &at_a_place; }
  int  (*adds            () const) (int)      { return &seven; }
};

inline int* (&the_places) (int) = at_a_place;
inline int  (&the_seven)  (int) = seven;

inline int  asked_of  (const Teller* t, bool (Teller::*p) () const)      { return (t->*p) () ? 1 : 0; }
inline int  raised_by (Teller* t, int (Teller::*p) (int), int by)        { return (t->*p) (by); }
inline int* reached   (const Teller* t, int* (Teller::*p) () const)      { return (t->*p) (); }
inline int  through   (int* (&f) (int), int n)                           { return *f (n); }
inline int* (&the_places_again ()) (int)                                 { return the_places; }


/* A lambda which is 'constexpr'. */

inline auto twice_it  = [] (int a) constexpr          { return a * 2; };
inline auto thrice_it = [] (int a) constexpr noexcept { return a * 3; };

template <class T> inline constexpr auto four_times = [] (T a) constexpr { return a * 4; };


/* The literals of an enumeration, which 'using enum' brings into another scope. */

namespace paint {
  enum class hue   { red = 4, green, blue };
  enum       shade { pale = 2, dark = 7 };
  typedef hue hue_t;
}

using enum paint::shade;

struct Painted {
  using enum paint::hue_t;
  paint::hue now;
  Painted (paint::hue h = green) : now (h) {}
  int is (paint::hue h = blue) const              { return now == h; }
};

inline int shade_number (paint::shade s = dark)   { return s; }


/* A comparison which is defaulted, whose type C++ deduces: it is left out, and what stands beside it is bound. */

struct Ordered {
  int value;
  Ordered (int v) : value (v) {}
  constexpr auto operator<=> (const Ordered&) const noexcept = default;
  int doubled () const                            { return value * 2; }
};


/* A bit field whose width is not worked out: C++ alone makes its class. */

constexpr int three ()                            { return 3; }

struct Packed_bits {
  unsigned a : three ();
  unsigned b : 5;
  int      c;
  Packed_bits () : a (6), b (17), c (9) {}
  int sum () const                                { return int (a + b) + c; }
};


/* An argument of a template which is a real number, and the name of a parameter in brackets. */

template <double D> struct Real_of { double tells () const { return D; } };

struct Weight { double held;   double more; };
constexpr Weight a_weight {1.5, 2.5};
template <int N> struct Grams { int tells () const { return N; } };

typedef int count_of;

inline int first_of (int (a), const char *(text), int (b) [2])          { return a * 100 + text [0] + b [1]; }
inline int asked_by (int (count_of), int (c))                           { return c; }


/* Pointers to members of an instance, and a typedef of one to a function which is 'noexcept'. */

template <class T> struct Cup {
  T held;
  Cup (T h) : held (h) {}
  T    tells () const                   { return held; }
  int  adds (int n) const noexcept      { return held + n; }
  int Cup::*place () const              { return &Cup::held; }
  T  (Cup::*teller () const) () const   { return &Cup::tells; }
};

typedef int (Cup<int>::*adder_t) (int) const noexcept;

inline adder_t an_adder ()                                              { return &Cup<int>::adds; }
inline int held_at (int Cup<int>::* p, const Cup<int> *c)               { return c->*p; }
inline int told_by (int (Cup<int>::* p) () const, const Cup<int> *c)    { return (c->*p) (); }
inline int added_by (adder_t p, const Cup<int> *c, int n)               { return (c->*p) (n); }


/* Static members which one declaration defines. */

struct Counts { static int first, second;   int own; };
inline int Counts::first = 11, Counts::second = 12;


/* What a constant of the interface file is worked out from, as the program starts. */

inline int five_of ()                   { return 5; }
namespace paint { inline double half_of () { return 0.5; } }


inline int after_them_all () { return twice_it (20) + thrice_it (1); }


/* An argument of a template which is a function of a type that the tool is not shown: the word in its brackets is no name. */

#ifndef SWIG
struct hidden_t { int n; };
#endif

template <class F> struct Caller { int called; };

inline int asked_of (Caller<int (hidden_t)> *c) { return c->called; }


/* A base class which is a specialisation that no '%template' names: an error, which failed the run, until 2026-12-20. */

template <class T> struct Trait_of;
template <> struct Trait_of<int> { int held; };

struct Of_a_trait : Trait_of<int> { int own; };


/* A '>>' within the brackets of a 'decltype' closes no arguments of a template, also where '::type' follows. */

template <class T> T&& a_value_of ();
template <class T> struct make_a_void { typedef void type; };
template <class T, class U, class R = void> struct has_a_shift { static const bool value = false; };
template <class T, class U> struct has_a_shift<T, U, typename make_a_void<decltype (a_value_of<T> () >> a_value_of<U> ())>::type>
{ static const bool value = true; };

inline int after_the_shift (int n)   { return n + (has_a_shift<int, int>::value ? 1 : 0); }


/* Literals with a suffix which the program defines: each was a syntax error until 2026-12-20. */

struct Tagged { int n; constexpr Tagged (int v) : n (v) {}   constexpr int twice () const { return n * 2; } };

constexpr Tagged operator"" _tag  (unsigned long long v)          { return Tagged ((int) v); }
constexpr int    operator"" _len  (const char *, unsigned long n) { return (int) n; }
constexpr int    operator"" _next (char c)                        { return c + 1; }
constexpr double operator"" _half (long double v)                 { return (double) v / 2; }

static const int    length_of_four  = "four"_len;
static const int    length_of_both  = "ab" "cde"_len;
static const int    after_an_a      = 'a'_next;
static const double half_of_3       = 3.0_half;
inline const int    held_in_a_tag   = (12_tag).n;
inline const int    twice_a_tag     = (0x10_tag).twice ();

struct Uses_literals { int held = "ab"_len;   static constexpr int count = "abc"_len + 1;   int after; };

enum length_t { THREE_LONG = "abc"_len, FOUR_LONG };

inline int one_beyond (int a = "abcde"_len)               { return a + 1; }
inline int after_the_literals (const Uses_literals *u)    { return u->after; }


/* A value in braces with no equals sign, and several declarators of which some have one: the comma was a syntax error. */

const int    sizes_in_braces [] {1, 2, 3};
const int    two_in_braces  [2] {4, 5};
const int    rows_in_braces [2][2] {{1, 2}, {3, 4}};
const char   letters_in_braces [] {'a', 'b'};
constexpr int one_in_braces {7};
const double real_in_braces {1.5};
const int    none_in_braces {};
const int    first_in_braces {11}, second_in_braces [2] {12, 13}, third_in_braces = 14;

struct Braced
{
   int before {1}, between {2};
   const char *text {"x,y"};
   int after;
   static constexpr int in_class [] {6, 7, 8};
   static const int alone {9};
   Braced () : after {3} {}
};

inline int after_the_braces (const Braced *b)   { return b->before * 100 + b->between * 10 + b->after; }


/* A storage class after the closing brace of a definition. */

struct Defined_first { int a; } typedef Defined_then;
enum sorted_t { SORT_A, SORT_B = 6 } static a_sort = SORT_B;

inline int held_by (const Defined_then *d)   { return d->a + (a_sort == SORT_B); }


/* A text, whose 'decltype' is a reference to an array of constant characters. */

inline int second_of (decltype ("text") t)   { return t [1]; }


/* A comparison within the arguments of a template, in a name with a scope ('>=' was taken to close them). */

template <bool B, class T = void> struct only_if {};
template <class T> struct only_if<true, T> { typedef T type; };
template <int N, class T, class E = void> struct sized_by;
template <int N, class T> struct sized_by<N, T, typename only_if<N >= 10>::type>   { int big; };
template <int N, class T> struct sized_by<N, T*, typename only_if<N <= 10>::type>  { int small; };
template <int N, class T> struct sized_by<N, T&, typename only_if<(N < 10)>::type> { int smaller; };

inline int after_the_comparisons (int n)   { return n + sizeof (sized_by<12, int>); }


/* Functions which the compiler alone calls, and a variable which is ready when the program starts. */

#if defined (SWIG) || __cplusplus >= 202002L
#define AT_ONCE consteval
constinit int ready_at_once = 5;
#else
#define AT_ONCE constexpr
int ready_at_once = 5;
#endif

struct Settled
{
   int n;
   AT_ONCE Settled (int v) : n (v) {}
   Settled () : n (1) {}
   AT_ONCE int twice () const   { return n * 2; }
   int same () const            { return n; }
};

AT_ONCE int four_at_once (int n)        { return n; }


/* An alias of a type which it defines. */

using Whichever = union { int whole;   float real; };
using Pair_of  = struct { int first, second; };
using Choice_t = enum : short { CHOICE_A, CHOICE_B = 5 };

struct Has_aliases { using Slot = struct { int low;   short high; };   Slot slot;   int after; };

inline int sum_of        (const Pair_of *p)       { return p->first + p->second; }
inline int chosen        (Choice_t c)             { return (int) c; }
inline int after_aliases (const Has_aliases *h)   { return h->slot.low * 100 + h->slot.high * 10 + h->after; }


/* An object of a class with no name which has a base class, and a qualifier ahead of it. */

struct Told { int tell () const { return 6; } };
const class : public Told { public: int kept () const { return 7; } } the_told {};

inline int told_by_it ()   { return the_told.tell () + the_told.kept (); }


/* A namespace which the interface does not show. */

#include <functional>
using namespace std::placeholders;
namespace held_places = std::placeholders;

inline int after_the_namespaces ()   { return 8; }


/* A class of a template with a pack, defined outside it. */

template <class... T>          struct Viewed        { struct Place;   int n; };
template <class... T>          struct Viewed<T...>::Place { int at; };
template <class A, class... T> struct Paired        { class  Place;   int n; };
template <class B, class... U> class  Paired<B, U...>::Place { public: int at; };     // By other names than the class has.
template <class T, int N>      struct Tabled      { struct Place;   int n;   int count () const; };
template <class U, int M>      struct Tabled<U, M>::Place { U at [M]; };
template <class U, int M>      int Tabled<U, M>::count () const   { return M; }

inline int after_the_packs ()   { Viewed<int>::Place one = { 4 };   return one.at + (int) sizeof (Tabled<char, 5>::Place); }


/* A default value ahead of '...', and a lambda which the compiler alone calls. */

struct Makes { int n;   int make (int count = 2, ...) { return n + count; } };

#if defined (SWIG) || __cplusplus >= 202002L
inline constexpr auto lambda_at_once = [] () consteval { return 9; };
#endif

inline int after_the_lambda ()   { return 10; }
const struct span_after { int from, to; } after_a_body = { 3, 40 };     // Directly after the body of a function.
inline const span_after inline_span {5, 60};
inline char a_letter = 'x';
static constexpr decltype (&a_letter) address_of_letter = nullptr;

inline int sum_of_spans ()   { return after_a_body.from + after_a_body.to + inline_span.from + inline_span.to; }
