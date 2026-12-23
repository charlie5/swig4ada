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


/* The macros of the compiler itself are not defined by this option: a header which is told that GCC compiles it takes to
   extensions, of which the parser does not read every one. They have an option of their own ('compiler_macros'). */

#ifdef __GNUC__
#define COMPILER_IS_TOLD    1
#else
#define COMPILER_IS_TOLD    0
#endif


/* A macro which the command line defines is left as it was given (the case is generated with
   '-D__FLOAT_WORD_ORDER__=77', which the compiler is not given). */

#define TOLD_AS_GIVEN       __FLOAT_WORD_ORDER__


/* The limits of the types by the names which '<limits.h>' and '<stdint.h>' give them. A header includes one of the
   two and then asks, and the tool, which reads neither, had none. As 'ffi.h' of libffi has it, a type is chosen by a
   limit, and it is an error where none is known; as CImg has it, a type is chosen by the greatest address. (Until
   2026-12-18 the option defined the limits by the names of the compiler alone, '__INT_MAX__': the first was the
   '#error', which ended the run, and the second would have been the type of 16 bits.) */

#include <cstdint>

#if   INT_MAX == 32767
typedef long   Word;
#elif INT_MAX == 2147483647
typedef int    Word;
#else
#error "int size not supported"
#endif

#if UINTPTR_MAX > 0xffffffff
typedef unsigned long long  Span;
#else
typedef unsigned short      Span;
#endif

struct Bounded   { char tag;   Word word;   Span span;   char after; };

inline int        size_of_bounded ()                     { return sizeof (Bounded); }
inline long long  bounded_sum     (const Bounded* l)     { return (long long) l->word + (long long) l->span + l->after; }

#define TOLD_LIMIT_BITS          CHAR_BIT
#define TOLD_LIMIT_INT           INT_MAX
#define TOLD_LIMIT_INT_LEAST     INT_MIN
#define TOLD_LIMIT_UINT          UINT_MAX
#define TOLD_LIMIT_LONG_LEAST    LONG_MIN
#define TOLD_LIMIT_ULLONG        ULLONG_MAX
#define TOLD_LIMIT_INT64_LEAST   INT64_MIN
#define TOLD_LIMIT_SIZE          SIZE_MAX
#define TOLD_LIMIT_ADDRESS       UINTPTR_MAX

inline int                 limit_int         ()   { return INT_MAX; }
inline int                 limit_int_least   ()   { return INT_MIN; }
inline unsigned            limit_uint        ()   { return UINT_MAX; }
inline long                limit_long_least  ()   { return LONG_MIN; }
inline unsigned long long  limit_ullong      ()   { return ULLONG_MAX; }
inline long long           limit_int64_least ()   { return INT64_MIN; }
inline unsigned long long  limit_size        ()   { return SIZE_MAX; }
inline unsigned long long  limit_address     ()   { return UINTPTR_MAX; }


/* Whether the implementation is a hosted one ('__STDC_HOSTED__', of the standard), by which the compiler's own
   <stdint.h> chooses between that of the C library, which it names by '#include_next', and a file of its own. (Until
   2026-12-18 the tool did not define the macro: with the compiler's folder in the search path, the <stdint.h> of the
   library was not read, nor what that includes.) */

#if __STDC_HOSTED__
#define SYSTEM_IS_HOSTED    1
#else
#define SYSTEM_IS_HOSTED    0
#endif

#ifdef __STDC_HOSTED__
#define HOSTED_IS_TOLD      1
#else
#define HOSTED_IS_TOLD      0
#endif

inline int compiled_system_is_hosted ()     { return SYSTEM_IS_HOSTED; }
inline int compiled_hosted_is_told   ()     { return HOSTED_IS_TOLD; }


/* A header's own definition of a limit which the tool has defined for the platform, in other words than the tool's,
   as the C library's <stdint.h> and <limits.h> have theirs ('# define INT64_MAX (__INT64_C(9223372036854775807))').
   It takes the place of the tool's, and is no macro which is defined again: no warning is given, and this case has no
   file of expected warnings. (Until 2026-12-18 each gave warning 207, in two lines: 58 lines for a header which
   includes the two.) The compiler has its own, of <cstdint> and <climits>. */

#ifdef SWIG
#define INT64_MAX                (9223372036854775807LL)
#define UINT_MAX                 (4294967295U)
#endif

#define TOLD_OWN_INT64           INT64_MAX
#define TOLD_OWN_UINT            UINT_MAX

inline long long           limit_int64       ()   { return INT64_MAX; }


/* The macros which make a constant of a type of a fixed width ('UINT64_C (1)', of <stdint.h>, and GCC's own
   '__UINT64_C'). Until 2026-12-23 the tool had none of them: a literal which one gave was not worked out (warning
   863), and an enumeration which one kept 64 bits wide was bound as an 'int', where the compiler has it of 64 bits,
   as samba's 'ndr.h' has its flags (round 15 of the GUI). */

#include <cstddef>

enum Wide_flags { WIDE_LOW = 1U << 31, WIDE_HIGH = UINT64_C (1) << 32 };

struct Flagged
{
  Wide_flags flags;
  unsigned   depth;
};

#define TOLD_INT8_C       INT8_C (-7)
#define TOLD_UINT32_C     UINT32_C (4000000000)
#define TOLD_INT64_C      INT64_C (-9000000000)
#define TOLD_UINTMAX_C    UINTMAX_C (18000000000000000000)
#define TOLD_GCC_UINT64   (__UINT64_C (1) << 40)

inline unsigned long long  wide_high           ()   { return WIDE_HIGH; }
inline int                 size_of_flagged     ()   { return sizeof (Flagged); }
inline int                 place_of_depth      ()   { return offsetof (Flagged, depth); }
inline long long           compiled_int8_c     ()   { return TOLD_INT8_C; }
inline unsigned long long  compiled_uint32_c   ()   { return TOLD_UINT32_C; }
inline long long           compiled_int64_c    ()   { return TOLD_INT64_C; }
inline unsigned long long  compiled_uintmax_c  ()   { return TOLD_UINTMAX_C; }
inline unsigned long long  compiled_gcc_uint64 ()   { return TOLD_GCC_UINT64; }
