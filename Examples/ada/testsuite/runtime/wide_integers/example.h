// The integers of 128 bits of GCC and Clang ('__int128', 'unsigned __int128', 'signed __int128', and the typedefs
// which the compiler has of them, '__int128_t' and '__uint128_t'): each is a number of its own to Ada
// ('swig.int128' and 'swig.unsigned_int128', of 'interfaces.Integer_128' and 'Unsigned_128'), which a function
// takes and returns by value.

#ifndef EXAMPLE_H
#define EXAMPLE_H

#include <cstddef>


inline          __int128   next_wide      (         __int128   v)            { return v + 1; }
inline unsigned __int128   next_uwide     (unsigned __int128   v)            { return v + 1; }
inline signed   __int128   negated        (signed   __int128   v)            { return -v; }
inline          __int128_t halved         (         __int128_t v)            { return v / 2; }
inline         __uint128_t shifted        (        __uint128_t v,  int by)   { return v << by; }


// The halves of a number, which C++ has where Ada gave them, and arguments of other sizes ahead of and between them,
// so that each is passed in its own place: the last is passed on the stack, as no pair of registers is left for it.

inline unsigned long long  high_of        (unsigned __int128 v)                                { return (unsigned long long) (v >> 64); }
inline unsigned long long  low_of         (unsigned __int128 v)                                { return (unsigned long long)  v; }
inline unsigned __int128   made_of        (unsigned long long high,  unsigned long long low)   { return ((unsigned __int128) high << 64) | low; }

inline __int128            sum_of         (int a,  __int128 b,  double c,  unsigned __int128 d,  char e,  __int128 f)
                                                                             { return a + b + (__int128) c + (__int128) d + e + f; }


// By a constant reference, which is a pointer in Ada, by a pointer, as an array, and a reference as a result.

inline const __int128&     same           (const __int128& v)                { return v; }
inline void                doubled        (__int128* v)                      { *v *= 2; }
inline __int128            total          (const __int128 v [3])             { return v [0] + v [1] + v [2]; }
inline unsigned __int128&  element_at     (unsigned __int128* v,  int i)     { return v [i]; }


// Typedefs of them.

typedef          __int128   wide_t;
typedef unsigned __int128   uwide_t;

inline wide_t              next_typed     (wide_t v)                         { return v + 1; }
inline uwide_t             typed_max      ()                                 { return ~(uwide_t) 0; }


// A structure with members of them, whose layout the wrapper holds against the compiler's: each is of 16 bytes, and
// aligned to 16.

struct Wide
{
  char               tag;
  __int128           big;
  short              s;
  unsigned __int128  ubig;
  wide_t             typed;
};

inline Wide         made_wide     ()                   { Wide w = { 'w', -((__int128) 1 << 100), 7, (unsigned __int128) 1 << 127, 42 };   return w; }
inline int          size_of_wide  ()                   { return (int) sizeof (Wide); }
inline int          align_of_wide ()                   { return (int) alignof (Wide); }
inline int          place_of_ubig ()                   { return (int) offsetof (Wide, ubig); }
inline __int128     wide_sum      (const Wide* w)      { return w->tag + w->big + w->s + (__int128) w->ubig + w->typed; }


// A pointer to a function which takes and returns one.

typedef __int128  (*wide_fn) (__int128);

inline __int128     applied       (wide_fn f,  __int128 v)     { return f (v); }


// A variable, constants which the tool works out, and the size of one.

extern __int128               wide_count;

const          __int128       wide_limit    = ((__int128) 1 << 100) + 5;
const          __int128       wide_least    = -((__int128) 1 << 120);
const unsigned __int128       wide_mask     = ~(unsigned __int128) 0;

enum { wide_bytes = sizeof (__int128),   uwide_bytes = sizeof (unsigned __int128) };


// Overloads which Ada tells apart by the type of their argument.

inline int          which         (long long)                 { return 1; }
inline int          which         (__int128)                  { return 2; }
inline int          which         (unsigned __int128)         { return 3; }


// A template of one, whose static member Ada imports by the symbol which the compiler gives it.

template <class T> struct Holder
{
  T           value;
  static int  count;
};

template <class T> int Holder<T>::count = 5;

inline int          held_count    ()                          { return Holder<__int128>::count + Holder<unsigned __int128>::count; }


/* Macros which cast to one, each a constant of its type which the tool works out (until 2026-12-24 the core's
   preprocessor dropped each, with nothing said), and a function which holds what Ada is given against them. */

#define WIDE_ONE        ((__int128) 1)
#define WIDE_MAX        ((unsigned __int128) -1)
#define WIDE_SHIFTED    (((unsigned __int128) 1) << 100)
#define WIDE_NEGATIVE   ((signed __int128) -5)
#define WIDE_HIGHEST    ((__uint128_t) 1 << 127)

inline int          macros_are_cxx_s (__int128 one,  unsigned __int128 max,  unsigned __int128 shifted,  __int128 negative,  __uint128_t highest)
{
  return one == WIDE_ONE && max == WIDE_MAX && shifted == WIDE_SHIFTED && negative == WIDE_NEGATIVE && highest == WIDE_HIGHEST;
}

#endif
