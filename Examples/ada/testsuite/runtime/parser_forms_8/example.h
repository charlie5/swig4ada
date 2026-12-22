#ifndef PARSER_FORMS_8_H
#define PARSER_FORMS_8_H


/* What is called. */

struct Num
{
   int v;

   double      half  () const    { return v / 2.0; }
   Num         twice () const    { return Num {v * 2}; }
   static long count ()          { return 5; }
};

struct Base_of
{
   int from_base;

   long in_base () const         { return 11; }
   static double shared;
};

inline double Base_of::shared = 1.5;

struct Derived_of : Base_of
{
   short own;

   const char *text_at (int)         { return "varying"; }
   short       text_at (int) const   { return 7; }            /* The form which a constant object calls. */
};

inline double      ratio    (int a)            { return a + 0.5; }
inline const char *name_of  (char)             { return "name"; }
inline const char *name_of  (int)              { return "number"; }
inline int         a_number = 9;
inline int        &counter  ()                 { return a_number; }
inline char        a_letter ()                 { return 'q'; }
typedef char line_t [20];
inline line_t     &whole    ()                 { static line_t l;   return l; }
template <class T> T same   (T t)              { return t; }

inline Num         number   {6};
inline Derived_of  derived  {{3}, 4};
inline const Derived_of fixed {{13}, 14};

namespace ns
{
   enum Hue { Red, Green };

   struct In { int q; };

   typedef In alias;

   inline In        made   ()      { return In {4}; }
   inline Hue       hue    (int)   { return Green; }
   inline const int steady ()      { return 8; }
}


/* Variables whose type is that of a call: each is of the type which the compiler gives it. */

inline auto  from_ratio   = ratio (2);
inline auto  from_name    = name_of ('c');
inline auto  from_counter = counter ();                /* An 'int', and not the reference. */
inline auto &to_counter   = counter ();
inline auto  from_member  = number.half ();
inline auto  from_chain   = number.twice ().twice ().v;
inline auto  from_static  = Num::count ();
inline auto  from_base    = derived.in_base ();
inline auto  from_varying = derived.text_at (1);
inline auto  from_fixed   = fixed  .text_at (1);
inline auto  from_object  = Num {21};
inline auto  from_scope   = ns::made ();
inline auto  from_hue     = ns::hue (1);
inline auto  from_steady  = ns::steady ();
inline auto  from_comma   = (a_number, ratio (4));


/* Functions whose type is that of a call. */

inline decltype (ratio (1))                by_decltype  ()   { return ratio (1); }
inline decltype (counter ())               by_reference ()   { return counter (); }
inline decltype (number.twice ())          by_object    ()   { return number.twice (); }
inline decltype (number.twice ().half ())  by_chain     ()   { return number.twice ().half (); }
inline decltype (a_number, ratio (1))      by_comma     ()   { return ratio (3); }
inline decltype (ns::alias {3}.q)          by_alias     ()   { return 33; }


/* An attribute ahead of a template function whose name stands in brackets: the type after it was noted twice, and the function was
   read as a variable with a value ('get_c_array' of Boost's 'array', for GCC). */

template <class T> __attribute__ ((unused)) T (&the_three (T (&a) [3])) [3]             { return a; }
template <class T> __attribute__ ((unused)) inline T (*where_the_three (T (&a) [3])) [3]  { return &a; }
inline int after_the_three ()                                                           { int a [3] = {4, 5, 6};   return the_three (a) [2] + (*where_the_three (a)) [0]; }


/* The sizes of calls and of other operands, each against that of the compiler. */

#define SIZE_OF_CALL   sizeof (ratio (2))

const int  size_of_ratio   = sizeof (ratio (1));
const int  size_of_letter  = sizeof (a_letter ());
const int  size_of_member  = sizeof (number.half ());
const int  size_of_whole   = sizeof (whole ());
const int  size_of_element = sizeof (whole () [0]);
const int  size_of_comma   = sizeof (number, a_letter ());
const int  size_of_chain   = sizeof (derived.from_base);

/* What was taken for an 'int', with nothing said. */

const int  size_of_next    = sizeof (&number + 1);
const int  size_of_sum     = sizeof (from_ratio + 1);
const int  size_of_negated = sizeof (-from_ratio);
const int  size_of_cast    = sizeof ((Derived_of) derived);
const int  size_of_made    = sizeof (Derived_of (derived));
const int  size_of_choice  = sizeof (true ? 1 : from_ratio);
const int  size_of_decayed = sizeof (whole () + 1);

inline int the_size (int which)
{
   switch (which)
   {
      case  1:   return size_of_ratio;
      case  2:   return size_of_letter;
      case  3:   return size_of_member;
      case  4:   return size_of_whole;
      case  5:   return size_of_element;
      case  6:   return size_of_comma;
      case  7:   return size_of_chain;
      case  8:   return size_of_next;
      case  9:   return size_of_sum;
      case 10:   return size_of_negated;
      case 11:   return size_of_cast;
      case 12:   return size_of_made;
      case 13:   return size_of_choice;
      case 14:   return size_of_decayed;
      default:   return SIZE_OF_CALL;
   }
}


/* An enumeration of ten thousand literals. The grammar has a list of them which is as deep as it is long, and the parser ended the run
   at some five thousand (until 2026-12-21: 'Parser exceeded stack depth or ran out of memory'. Found by Clang's 'TargetBuiltins.h'). */

#define TEN(Make, P)         Make (P##0) Make (P##1) Make (P##2) Make (P##3) Make (P##4) Make (P##5) Make (P##6) Make (P##7) Make (P##8) Make (P##9)
#define TEN_OF_THEM(P)       P##0, P##1, P##2, P##3, P##4, P##5, P##6, P##7, P##8, P##9,
#define HUNDRED_OF_THEM(P)   TEN_OF_THEM (P##0) TEN_OF_THEM (P##1) TEN_OF_THEM (P##2) TEN_OF_THEM (P##3) TEN_OF_THEM (P##4) \
                             TEN_OF_THEM (P##5) TEN_OF_THEM (P##6) TEN_OF_THEM (P##7) TEN_OF_THEM (P##8) TEN_OF_THEM (P##9)

enum Ten_thousand
{
   TEN (HUNDRED_OF_THEM, lit_0)   TEN (HUNDRED_OF_THEM, lit_1)   TEN (HUNDRED_OF_THEM, lit_2)   TEN (HUNDRED_OF_THEM, lit_3)
   TEN (HUNDRED_OF_THEM, lit_4)   TEN (HUNDRED_OF_THEM, lit_5)   TEN (HUNDRED_OF_THEM, lit_6)   TEN (HUNDRED_OF_THEM, lit_7)
   TEN (HUNDRED_OF_THEM, lit_8)   TEN (HUNDRED_OF_THEM, lit_9)
   of_them
};

const int how_many = of_them;


/* Operators whose names stand in brackets, as Eigen's macros write them ('EIGEN_MAKE_CWISE_BINARY_OP'), with a qualifier after their
   parameters. The parser took 'int (operator-)' for a constructor, whose parameter was 'operator-', and stopped at the qualifier
   (until 2026-12-21: 'Syntax error in input(3)'). One is in a file which is included within the class, as Eigen's 'MatrixBase.h'
   includes its plugins. */

struct Vec
{
   int x;

   int  (operator-)  (const Vec &o) const            { return x - o.x; }
   bool (operator<)  (const Vec &o) const            { return x < o.x; }
   int  (operator()) (int n) const noexcept          { return x * n; }
   int  (operator[]) (int n) const                   { return x + n; }
#include "vec_operators.inc"
};

inline int (operator+) (const Vec &a, const Vec &b)   { return a.x + b.x; }


/* A macro whose value is a '#' alone, by which boost fusion's headers write their '#include' lines ('#define FUSION_HASH #'): it is no
   constant, as a '#' is an operator only in a macro with parameters. (Until 2026-12-21 the preprocessor handed its mark of the
   operator on as the value of a constant, and the parser ended the run: "Unexpected token ''.") */

#define LONE_HASH #

inline int after_the_hash ()   { return 12; }


/* '__typeof__' of a type which the tool is not shown, as 'unseen.h' is not read ('SPA_DEFINE_AUTOPTR_CLEANUP (FILE, FILE, ...)' of
   PipeWire), and of an expression which is an lvalue (2026-12-23). The parser read each as 'decltype': the first was written so in the
   wrapper, where 'decltype (unseen_t)' is no type, and the wrapper did not compile; the second gave a reference, where '__typeof__'
   gives none, so that a parameter so declared was bound as a pointer. 'decltype' gives one still. */

#include "unseen.h"

typedef __typeof__ (unseen_t) *unseen_ptr;

inline unseen_ptr unseen_made    ()                            { static unseen_t it = {7};   return &it; }
inline int        unseen_value   (__typeof__ (unseen_t) **u)   { return (*u)->v; }
inline int        typeof_deref   (int *p, __typeof__ (*p) v)   { return *p + v; }
inline int        typeof_paren   (int n, __typeof__ ((n)) v)   { return n * v; }
inline int        decltype_deref (int *p, decltype (*p) v)     { return v = *p + 1; }


/* A parameter whose type has a length which names a parameter ahead of it, where it is not evaluated, the one place which C++ allows
   (2026-12-23): the wrapper declared an object of that type, where the parameter is no name, and did not compile. C++ converts no
   pointer to an array to one of another length, so the wrapper compiles where the length is the one of the header. */

inline int        vl_sized       (long n, char (*q) [sizeof (n)])                   { return (int) sizeof *q; }
inline int        vl_declared    (short &r, int (*q) [sizeof (decltype (r)) * 2])   { return r + (int) sizeof *q; }

#endif
