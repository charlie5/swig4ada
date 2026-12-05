/* A C library whose binding uses the further library files: 'typemaps.i', 'cdata.i', 'argcargv.i' and 'file.i'. */

#include <stdio.h>
#include <string.h>

/* Parameters which are input, output, or both ('typemaps.i'). */
static inline double add       (double *a, double *b)                   { return *a + *b; }
static inline void   split     (double x, int *whole, double *part)     { *whole = (int) x;  *part = x - *whole; }
static inline void   negate    (int *x)                                 { *x = -*x; }
static inline void   scale_all (short *s, unsigned long *u, float *f)   { *s *= 2;  *u *= 3;  *f *= 0.5f; }
static inline int    is_set    (unsigned char *flag)                    { return *flag != 0; }

/* The arguments of a program ('argcargv.i'). */
static inline int total_length (int ARGC, char **ARGV)   { int n = 0;  for (int i = 0; i < ARGC; i++) n += (int) strlen (ARGV [i]);  return n; }

/* A file, which is used by pointer ('file.i'). */
static inline FILE* open_scratch (void)                         { return tmpfile (); }
static inline int   put_text     (FILE *f, const char *text)    { return fputs (text, f) >= 0; }
static inline long  size_of_file (FILE *f)                      { fflush (f);  return ftell (f); }
static inline int   close_file   (FILE *f)                      { return fclose (f); }

/* Raw data ('cdata.i'). */
static inline int sum_of_bytes (const char *data, size_t len)   { int s = 0;  for (size_t i = 0; i < len; i++) s += (unsigned char) data [i];  return s; }

/* A typemap for a parameter which is applied to every pointer of its type, and so to a result too. */
static inline long *kept (long *value)   { static long the_kept;  the_kept = *value;  return &the_kept; }


/* The limits of the integer types ('limits.i'), which a header tests in a conditional to choose a type, as that of
   libpng does: SWIG reads no header of the compiler, and knows none of them unless it is told. (Each was taken for
   nothing, so that no branch held, and the '#error' of the last ended the run.) */

#include <limits.h>

#if INT_MIN == -32768 && INT_MAX == 32767
   typedef int   of_sixteen;
#elif SHRT_MIN == -32768 && SHRT_MAX == 32767
   typedef short of_sixteen;
#else
#  error "No integer type is of sixteen bits."
#endif

#if UINT_MAX == 65535
   typedef unsigned long of_thirty_two;
#elif UINT_MAX > 4294967294U
   typedef unsigned int  of_thirty_two;
#else
#  error "No unsigned integer type is of thirty two bits."
#endif

#if CHAR_BIT == 8 && UCHAR_MAX == 255 && SCHAR_MIN == -128
   typedef unsigned char of_eight;
#else
#  error "No integer type is of eight bits."
#endif

#if LONG_MAX > 2147483647 && ULONG_MAX > 4294967295U && LLONG_MIN < -2147483647
#  define LONG_IS_WIDE   1
#else
#  define LONG_IS_WIDE   0
#endif

/* An unsigned limit is beyond the signed one of its type, and is every bit of it: a header may find the size of a type
   by shifting its limit, or by holding it against that of another. (SWIG worked in a signed 'long', and took each
   unsigned limit of 64 bits for the signed one.) */

#if ULONG_MAX > LONG_MAX && ULLONG_MAX > LLONG_MAX && UINT_MAX > INT_MAX
#  define UNSIGNED_IS_BEYOND   1
#else
#  define UNSIGNED_IS_BEYOND   0
#endif

#if ULONG_MAX >> 31 >> 31 >> 1 == 1 && UINT_MAX >> 31 == 1 && ULLONG_MAX == ~0ULL
#  define LIMITS_ARE_EVERY_BIT   1
#else
#  define LIMITS_ARE_EVERY_BIT   0
#endif

static inline int limits_of_the_compiler (void)   { return UNSIGNED_IS_BEYOND * 10 + LIMITS_ARE_EVERY_BIT; }

static inline of_sixteen     most_of_sixteen     (void)   { return SHRT_MAX; }
static inline of_thirty_two  most_of_thirty_two  (void)   { return UINT_MAX; }
static inline of_eight       most_of_eight       (void)   { return UCHAR_MAX; }
