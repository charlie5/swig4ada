#ifndef PARSER_FORMS_7_H
#define PARSER_FORMS_7_H

#include <stdexcept>
#include <type_traits>
#include <utility>


/* A variable whose type is a pointer, by 'auto'. */

int                first_number   = 41;
const double       first_ratio    = 2.5;
auto              *to_a_number    = &first_number;
auto              *to_it_again    {&first_number};
const auto        *to_a_ratio     = &first_ratio;


/* An alias of a pointer to a function, and of a function, whose result follows its parameters. */

struct Context { int at; };

using steps_t  = auto (*) (const Context &, int) -> int;
using names_t  = auto (*) (int) -> const char *;
template <typename T>
using makes_t  = auto (*) (T) -> T *;

struct Steps
{
   steps_t step;
   names_t name;
   int     count;
};

inline int         step_by  (const Context &c, int by)  { return c.at + by; }
inline const char *name_of  (int n)                     { return n == 0 ? "none" : "some"; }
inline Steps       steps_of (int count)                 { return Steps {step_by, name_of, count}; }
inline int         run_the  (Steps s, int at)           { Context c = {at};   return s.step (c, s.count); }


/* A conversion operator to an instance whose argument is the type of a function, for an object which is moved and for others. */

template <typename F>                  struct Once;
template <typename R, typename... A>   struct Once<R (A...)> { int from; };

class Giver
{
public:
   int given;
   explicit Giver (int n) : given (n) {}

   template <typename R, typename... A>   operator Once<R (A...)> () &&       { return Once<R (A...)> {given}; }
   template <typename R, typename... A>   operator Once<R (A...)> () const &  { return Once<R (A...)> {-given}; }

   int twice () const  { return given * 2; }
};


/* Bit fields with an initial value, and ones with no name within a list, and ahead of one. */

struct Settings
{
   bool     web   : 1 = true;
   unsigned level : 3 {5}, other : 4 = 2;
   int      after = 8;
};

struct Control
{
   unsigned short invalid : 1, denorm : 1,
                  precis  : 1, : 2, pc : 2, rc : 2, : 1, : 3;
   int : 5, low : 6;
   short after;
};

inline int      sum_of   (const Settings &s)  { return s.web + 10 * s.level + 100 * s.other + 10000 * s.after; }
inline Control  a_control ()                 { Control c {};   c.invalid = 1;   c.precis = 1;   c.pc = 2;   c.rc = 3;   c.low = -7;   c.after = 99;   return c; }
inline int      rounds   (const Control &c)   { return 10 * c.pc + c.rc; }


/* A clause which a template requires, ahead of each word of a storage class. */

template <typename T>
concept Small = sizeof (T) <= 4;

template <typename T>
class Wrapped
{
public:
   constexpr Wrapped () noexcept = default;

   template <typename U>   requires std::is_convertible_v<U, T>
   constexpr Wrapped (const Wrapped<U> &other) noexcept : value (other.value) {}

   template <typename U>   requires Small<U>
   static constexpr int size_of (U)           { return (int) sizeof (U); }

   template <typename U>   requires Small<U> && (sizeof (U) > 1)
   inline int           plus    (U u) const   { return value + (int) u; }

   T value = 3;
};


/* An object which is made where it is used, as the default of an argument. */

struct Stamp { unsigned sec, frac; };

#define NOW_STAMP  ((Stamp) {0U, 1U})

struct Bundle
{
   int held;
   Bundle (int n) : held (n) {}
   Bundle (const char *path, Stamp tt = NOW_STAMP) : held (path [0] + (int) tt.frac) {}
   int stamped (Stamp t = (Stamp) {3, 4}) const  { return (int) (t.sec * 10 + t.frac); }
};

inline int frac_of (Stamp t = NOW_STAMP, int more = 2)  { return (int) t.frac + more; }


/* A friend which no other declaration names, and which returns a pointer, or a reference. */

namespace lib
{
   struct Env { int n; };

   class Keeper
   {
   public:
      friend Env              *next_env  (Env *env)  { env->n++;   return env; }
      friend Env              &same_env  (int)       { static Env e = {17};   return e; }
      friend const char *const *the_names (int)      { static const char *n [] = {"a", "b"};   return n; }
      int count = 1;
   };
}


/* Classes which a namespace names by their keyword alone, one which the interface never shows and one which is declared outside. */

struct outer_vector { int base; };

namespace lib
{
   struct Holder
   {
      Holder (struct Hidden &o, int n);
      Holder (int n) : size (n), held (0) {}
      int            size;
      struct Hidden *held;
   };

   struct Hidden *hidden_new   (int n);
   void           hidden_free  (struct Hidden *h);
   int            hidden_value (const struct Hidden *h);
   int            sum_so       (struct outer_vector *v);

#ifndef SWIG
   struct Hidden { int n; };

   inline Holder::Holder (struct Hidden &o, int n) : size (n + o.n), held (&o) {}

   inline struct Hidden *hidden_new   (int n)                    { return new Hidden {n}; }
   inline void           hidden_free  (struct Hidden *h)         { delete h; }
   inline int            hidden_value (const struct Hidden *h)   { return h->n; }
   inline int            sum_so       (struct outer_vector *v)   { return v->base + 1; }
#endif
}


/* An abstract class whose constructors take the same to the wrapper: a copy and a move, a reference and a pointer. */

class Encoded
{
public:
   int how;
   Encoded ()                 : how (1) {}
   Encoded (const Encoded &)  : how (2) {}
   Encoded (Encoded &&)       : how (3) {}
   Encoded (int &n)           : how (n)      { n = 4; }
   Encoded (const int *n)     : how (*n * 2) {}
   virtual ~Encoded () {}
   virtual int encode (int) const = 0;
};

inline int encoded_by (const Encoded &e, int n)  { return e.encode (n) * 100 + e.how; }


/* Constants of a class which gives itself a value, and of one which gives itself none: C++ deletes the constructor of what holds
   the second. */

struct Handlers { int a;   void (*f) (int); };
struct Made     { int n;   Made () : n (6) {} };
struct Valued   { int n = 7; };

struct Holds_handlers { const Handlers handlers;       int n; };
struct Holds_two      { const Handlers handlers [2];   int n; };
struct Holds_made     { const Made made;               int n; };
struct Holds_valued   { const Valued valued;           int n; };

inline int handled (const Holds_handlers *h)  { return h == 0 ? 0 : h->handlers.a; }


/* Classes which declare a copy constructor alone, or a template of a constructor, and the exceptions which are made of a message: C++
   gives neither a constructor which takes no argument, and so none to what holds one. */

struct Copied_alone   { int n;   Copied_alone (const Copied_alone &o) : n (o.n) {} };
struct Made_of_any    { int n;   template <typename T> Made_of_any (T t)           : n ((int) t) {} };
struct Made_of_many   { int n;   template <typename... T> Made_of_many (T... t)    : n (sizeof... (t)) {} };

struct Holds_copied   { Copied_alone held;   int n; };
struct Holds_of_any   { Made_of_any  held;   int n; };
struct Holds_of_many  { Made_of_many held;   int n; };

class Bad_format : public std::runtime_error
{
public:
   using std::runtime_error::runtime_error;
};

inline int said_by (const Bad_format *f)  { return f == 0 ? 0 : f->what () [0]; }


/* A class whose bases are empty and not public, which is no plain structure, and one which is derived from it. */

class no_assign   { void operator= (const no_assign &) = delete;   public: no_assign () = default; };
class no_copy     : no_assign { public: no_copy () = default; };

struct first_part  : no_copy    { int n = 5; };
struct second_part : first_part { int m = 6; };

inline int size_of_parts ()                     { return (int) (100 * sizeof (first_part) + sizeof (second_part)); }
inline int sum_of_parts  (const second_part &p) { return 10 * p.n + p.m; }


/* Constructors which are left to the compiler, or deleted. From C++20 a class which declares one is no aggregate, and GCC up to 15 then had
   a class which is derived from it begin in its tail (8 bytes here, where C++17 has 12). From its ABI of version 21 (GCC 16) it lays such a
   class out at every standard as at C++17, as Clang does. The tool has the rule of the compiler which built it (2027-01-01; until then that
   of GCC 15, whatever the compiler), and that compiler compiles this wrapper. */

struct Left_to_it    { Left_to_it () = default;   int n;   char c; };
struct Not_copied    { Not_copied (const Not_copied &) = delete;   Not_copied () = default;   int n;   char c; };

struct On_left_to_it : Left_to_it  { char d = 'd'; };
struct On_not_copied : Not_copied  { char d = 'e'; };

inline int size_on_both ()  { return (int) (100 * sizeof (On_left_to_it) + sizeof (On_not_copied)); }

inline int the_tail_is_freed_by_the_abi ()
{
#if defined (__GNUC__) && !defined (__clang__) && __GXX_ABI_VERSION < 1021
  return 1;
#else
  return 0;
#endif
}


/* A character of UTF-8 has no sign in C++20, where it is a 'char8_t' ('typed_constants' has it of C++17, where it is a 'char'). */

const int            high_of_8   = u8'\xE9';
const unsigned char  octet_of_8  = u8'\xFF';
enum                 of_marks    { HIGH_MARK = u8'\xF0', NEXT_MARK };

#if u8'\xE9' > 0
   #define U8_HAS_NO_SIGN  1
#endif

inline int high_of_8_is ()   { return high_of_8; }
inline int next_mark_is ()   { return NEXT_MARK; }

#endif


/* Forms of the GUI's fifteenth round, which the parser did not read until 2026-12-23. An element of what a call gives, among the
   arguments of a template, where the grammar reads them ('string<S::get()[N]...>', of Boost's Hana). And a '<' after the '>' which
   closes the arguments of a template ('enable_if_t<decimal_val_v<DecimalType> < 128, bool>', of Boost's decimal), and one after a
   member of what names a parameter of the template, which is no template where 'template' does not say so
   ('std::numeric_limits<Integer>::digits10 < ...'): each was taken for the start of a template's arguments. */

#include <limits>

template <char... C>           struct Spelled   { static constexpr int count = sizeof... (C); };
template <unsigned long... N>  struct Indices   { };
struct Word                    { static constexpr const char *get () { return "word"; } };

template <typename S, unsigned long... N>
constexpr Spelled<S::get ()[N]...> spelled (S, Indices<N...>)   { return {}; }

template <typename S>          struct Initial   { Spelled<S::get ()[0]> letter;   int after; };

template <class T>             constexpr int width_v = 8 * (int) sizeof (T);

template <typename T, std::enable_if_t<width_v<T> < 64, bool> = true>
constexpr int narrow ()   { return 1; }
template <typename T, std::enable_if_t<width_v<T> >= 64, bool> = true>
constexpr int wide ()     { return 2; }

template <typename T, typename U>
struct Wider { using type = std::conditional_t<std::numeric_limits<T>::digits < std::numeric_limits<U>::digits, U, T>; };

inline int after_the_comparisons ()
{
   return decltype (spelled (Word (), Indices<0, 1, 2> ()))::count * 100 + narrow<int> () * 10 + wide<long long> ()
          + (int) sizeof (Wider<short, int>::type) * 1000;
}


/* Forms of round 16 of the GUI's survey (2026-12-24). */

/* A constructor whose requires-clause is followed by '= default' or '= delete' (boost intrusive's generic_hook.hpp), which was a
   syntax error. Each instance has the default constructor whose constraint holds in it, which the tool weighs (the case
   'constraints'); the copy constructor's holds in both, so that neither can be copied. */
enum link_mode { normal_link, safe_link };

template <class A, class B> concept same_kind = __is_same (A, B);

template <link_mode Mode>
struct Hook
{
   Hook () noexcept requires (Mode != normal_link) : kept (2) { }
   Hook () requires (Mode == normal_link) = default;
   Hook (int) requires (Mode == normal_link) = delete;
   Hook (const Hook &) requires (Mode >= normal_link) = delete;
   int kept = 1;
   int value () const   { return kept * 10 + (int) Mode; }

   /* And a requires-clause after the type which follows an arrow (libcudacxx's '_CCCL_TRAILING_REQUIRES (int) (...)'). */
   template <class T>
   constexpr auto times (T by) const -> int requires (same_kind<T, int>)   { return value () * by; }
   auto doubled () const -> int requires (Mode >= normal_link)              { return value () * 2; }
   friend constexpr auto sum_of (const Hook & a, const Hook & b) noexcept -> int requires true   { return a.value () + b.value (); }
};

inline int hooks_summed ()   { Hook<safe_link> a;   Hook<safe_link> b;   return sum_of (a, b) + a.times (3); }

/* A text which holds an instance of a template and is none, GCC's '__integer_pack (N)...' (boost mp11's make_integer_sequence),
   which the core took for an instance: the null of its arguments ended the run. */
template <class T, T... I> struct Int_sequence   { static constexpr int count = sizeof... (I); };
template <class T, T N>    using  make_int_sequence = Int_sequence<T, __integer_pack (N)...>;
template <class L>         struct Size_of   { typedef Size_of type;   static const int value = 3; };
template <class L>         using  size_of_t = typename Size_of<L>::type;
template <class S>         struct From_sequence   { typedef S type; };
template <class S>         using  from_sequence = typename From_sequence<S>::type;
template <class N>         using  iota = from_sequence<make_int_sequence<int, N::value>>;
template <class A, class B> struct Pair_of   { };
template <class L>         struct Counted   { typedef Pair_of<L, iota<size_of_t<L> > > type; };

inline int counted_sequence ()   { return iota<Size_of<int> >::count; }

/* GCC's '__underlying_type (E)', which was a syntax error, and a typedef of it, or of a 'decltype' which the parser does not work
   out: a type which the compiler alone knows, and is not known, so that what takes or returns it is left out. It was a class
   which is declared and not defined, an address, and a function which returns one was bound with an address for the number. */
enum class Tint : unsigned char { pale = 1, deep = 200 };

template <class E> struct Underlying   { typedef __underlying_type (E) type; };

typedef __underlying_type (Tint) tint_int;

inline tint_int tint_value (Tint t)   { return (tint_int) t; }
inline int      tint_deep  ()         { return (int) tint_value (Tint::deep); }

struct Tally   { short kept = 4;   short get () const   { return kept; } };

typedef decltype (Tally {}.get () * 2) tally_t;

inline tally_t  tally_twice ()        { return Tally {}.get () * 2; }
inline int      tally_kept  ()        { return Tally {}.get (); }
