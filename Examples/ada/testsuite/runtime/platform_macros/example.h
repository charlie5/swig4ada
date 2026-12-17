/* A header which lays out its types by the macros by which GCC tells the data of the platform. The tool defines none
   of them unless it is asked to ('-platform-macros', with which this case is generated). Until 2026-12-18 it could not
   be asked: each structure below failed its check of layout, each constant was another than the compiler's, and
   'own_size' was a type which is not known. */

#include <climits>
#include <cstring>


/* As 'Xmd.h' of X11 has it: a number of 32 bits is an 'unsigned long' where a 'long' is not of 64. */

#if __SIZEOF_LONG__ == 8
typedef unsigned int   Card32;
#else
typedef unsigned long  Card32;
#endif

struct Carded     { char tag;   Card32 value;   char after; };

inline int      size_of_carded ()                       { return sizeof (Carded); }
inline unsigned carded_value   (const Carded* c)        { return c->value + c->after; }


/* A member which is of one type where a 'long' and an address are of 64 bits, and of another elsewhere. */

struct Modelled
{
  char   tag;
#ifdef __LP64__
  long   wide;
#else
  short  wide;
#endif
  char   after;
};

inline int      size_of_modelled ()                     { return sizeof (Modelled); }
inline int      modelled_wide    (const Modelled* m)    { return int (m->wide) + m->after; }


/* Members whose order is that of the bytes of the platform. */

struct Halved
{
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
  unsigned short high;
  unsigned short low;
#else
  unsigned short low;
  unsigned short high;
#endif
};

inline unsigned halved_whole (const Halved* h)          { unsigned whole;   std::memcpy (&whole, h, sizeof whole);   return whole; }


/* What the tool has each macro stand for, as a constant, beside what the compiler has it stand for. */

#define TOLD_BITS          __CHAR_BIT__
#define TOLD_SHORT         __SIZEOF_SHORT__
#define TOLD_INT           __SIZEOF_INT__
#define TOLD_LONG          __SIZEOF_LONG__
#define TOLD_LONG_LONG     __SIZEOF_LONG_LONG__
#define TOLD_POINTER       __SIZEOF_POINTER__
#define TOLD_SIZE          __SIZEOF_SIZE_T__
#define TOLD_WIDE          __SIZEOF_WCHAR_T__
#define TOLD_FLOAT         __SIZEOF_FLOAT__
#define TOLD_DOUBLE        __SIZEOF_DOUBLE__
#define TOLD_LONG_DOUBLE   __SIZEOF_LONG_DOUBLE__
#define TOLD_INT_WIDTH     __INT_WIDTH__
#define TOLD_INT_MAX       __INT_MAX__
#define TOLD_LONG_MAX      __LONG_MAX__
#define TOLD_ORDER         __BYTE_ORDER__
#define TOLD_LITTLE        __ORDER_LITTLE_ENDIAN__
#define TOLD_BIG           __ORDER_BIG_ENDIAN__

inline int  bits_of_char        ()   { return CHAR_BIT; }
inline int  size_of_short       ()   { return sizeof (short); }
inline int  size_of_int         ()   { return sizeof (int); }
inline int  size_of_long        ()   { return sizeof (long); }
inline int  size_of_long_long   ()   { return sizeof (long long); }
inline int  size_of_pointer     ()   { return sizeof (void*); }
inline int  size_of_size        ()   { return sizeof (std::size_t); }
inline int  size_of_wide        ()   { return sizeof (wchar_t); }
inline int  size_of_float       ()   { return sizeof (float); }
inline int  size_of_double      ()   { return sizeof (double); }
inline int  size_of_long_double ()   { return sizeof (long double); }
inline int  int_max             ()   { return INT_MAX; }
inline long long_max            ()   { return LONG_MAX; }
inline int  byte_order          ()   { return __BYTE_ORDER__; }


/* Its processor and its system, which the tool and the compiler are each asked of. */

#if defined (__x86_64__) || defined (__i386__) || defined (__aarch64__) || defined (__arm__) || defined (__riscv) || defined (__powerpc__) || defined (__s390__) || defined (__mips__) || defined (__sparc__) || defined (__loongarch__)
#define PROCESSOR_IS_NAMED  1
#else
#define PROCESSOR_IS_NAMED  0
#endif

#if defined (__x86_64__) || defined (__aarch64__) || defined (__powerpc64__) || defined (__s390x__) || defined (__mips64) || defined (__loongarch64)
#define PROCESSOR_IS_OF_64  1
#else
#define PROCESSOR_IS_OF_64  0
#endif

#ifdef __linux__
#define SYSTEM_IS_LINUX     1
#else
#define SYSTEM_IS_LINUX     0
#endif

#if defined (__unix__) || defined (__APPLE__)
#define SYSTEM_IS_UNIX      1
#else
#define SYSTEM_IS_UNIX      0
#endif

#ifdef _WIN32
#define SYSTEM_IS_WINDOWS   1
#else
#define SYSTEM_IS_WINDOWS   0
#endif

inline int compiled_processor_is_named ()   { return PROCESSOR_IS_NAMED; }
inline int compiled_processor_is_of_64 ()   { return PROCESSOR_IS_OF_64; }
inline int compiled_system_is_linux    ()   { return SYSTEM_IS_LINUX; }
inline int compiled_system_is_unix     ()   { return SYSTEM_IS_UNIX; }
inline int compiled_system_is_windows  ()   { return SYSTEM_IS_WINDOWS; }


/* A type which is named by the macro of its type, as a header which includes no other names it. */

typedef __SIZE_TYPE__    own_size;
typedef __INT64_TYPE__   own_int64;
typedef __UINT16_TYPE__  own_uint16;

inline own_size   sized    (own_size s)      { return s + sizeof (own_size); }
inline own_int64  widened  (own_uint16 n)    { return own_int64 (n) << 40; }


/* The macros of the compiler itself are not defined: a header which is told that GCC compiles it takes to extensions
   which the parser does not read. */

#ifdef __GNUC__
#define COMPILER_IS_TOLD    1
#else
#define COMPILER_IS_TOLD    0
#endif


/* A macro which the command line defines is left as it was given (the case is generated with
   '-D__FLOAT_WORD_ORDER__=77', which the compiler is not given). */

#define TOLD_AS_GIVEN       __FLOAT_WORD_ORDER__
