/* The integers of 128 bits of GCC and Clang in C ('__int128', 'unsigned __int128', and the typedefs which the
   compiler has of them, '__int128_t' and '__uint128_t'): each is a number of its own to Ada ('swig.int128' and
   'swig.unsigned_int128'), which a function takes and returns by value. */

#ifndef EXAMPLE_H
#define EXAMPLE_H

#include <stddef.h>


static          __int128   wc_next       (         __int128   v)            { return v + 1; }
static unsigned __int128   wc_unext      (unsigned __int128   v)            { return v + 1; }
static          __int128_t wc_halved     (         __int128_t v)            { return v / 2; }
static         __uint128_t wc_shifted    (        __uint128_t v,  int by)   { return v << by; }


/* The halves of a number, and arguments of other sizes ahead of and between them, the last of which is passed on the
   stack. */

static unsigned long long  wc_high_of    (unsigned __int128 v)              { return (unsigned long long) (v >> 64); }
static unsigned long long  wc_low_of     (unsigned __int128 v)              { return (unsigned long long)  v; }

static __int128            wc_sum_of     (int a,  __int128 b,  double c,  unsigned __int128 d,  char e,  __int128 f)
                                                                            { return a + b + (__int128) c + (__int128) d + e + f; }


/* By a pointer, and as an array. */

static void                wc_doubled    (__int128 *v)                      { *v *= 2; }
static __int128            wc_total      (const __int128 v [3])             { return v [0] + v [1] + v [2]; }


/* Typedefs of them. */

typedef          __int128   wc_wide_t;
typedef unsigned __int128   wc_uwide_t;

static wc_wide_t           wc_next_typed (wc_wide_t v)                      { return v + 1; }


/* A structure with members of them, whose layout the wrapper holds against the compiler's. */

struct wc_wide
{
  char               tag;
  __int128           big;
  short              s;
  unsigned __int128  ubig;
  wc_wide_t          typed;
};

static struct wc_wide      wc_made        (void)                            { struct wc_wide w = { 'w', -((__int128) 1 << 100), 7, (unsigned __int128) 1 << 127, 42 };   return w; }
static int                 wc_size_of     (void)                            { return (int) sizeof (struct wc_wide); }
static int                 wc_align_of    (void)                            { return (int) _Alignof (struct wc_wide); }
static int                 wc_place_of    (void)                            { return (int) offsetof (struct wc_wide, ubig); }
static __int128            wc_wide_sum    (const struct wc_wide *w)         { return w->tag + w->big + w->s + (__int128) w->ubig + w->typed; }


/* A pointer to a function which takes and returns one. */

typedef __int128  (*wc_fn) (__int128);

static __int128            wc_applied     (wc_fn f,  __int128 v)            { return f (v); }


/* A variable, a constant which the tool works out, and the size of one. */

extern __int128            wc_count;

static const __int128      wc_limit       = ((__int128) 1 << 100) + 5;

enum { wc_bytes = sizeof (__int128) };


/* Macros which cast to one, each a constant of its type which the tool works out (until 2026-12-24 the core's
   preprocessor dropped each, with nothing said), and a function which holds what Ada is given against them. */

#define WC_ONE        ((__int128) 1)
#define WC_MAX        ((unsigned __int128) -1)
#define WC_FAR        (((unsigned __int128) 1) << 100)
#define WC_NEGATIVE   ((signed __int128) -5)
#define WC_HIGHEST    ((__uint128_t) 1 << 127)

static int                 wc_macros_are_c_s (__int128 one,  unsigned __int128 max,  unsigned __int128 far,  __int128 negative,  __uint128_t highest)
{
  return one == WC_ONE && max == WC_MAX && far == WC_FAR && negative == WC_NEGATIVE && highest == WC_HIGHEST;
}

#endif
