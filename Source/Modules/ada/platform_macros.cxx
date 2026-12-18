/* swig4ada: the macros by which GCC tells the data of the platform, as the compiler which built the tool has them:
   the sizes, the widths, the limits and the names of its types, the order of its bytes, its processor and its system.

   The Ada module defines them for the preprocessor where it is asked to ('-platform-macros'), so that a header which
   lays out its types by one ('#if __SIZEOF_LONG__ == 8', '#ifdef __LP64__', '#if __BYTE_ORDER__ == ...', '#ifdef
   __x86_64__') is bound as the compiler compiles it. It binds for the platform on which it was built, as it lays out
   a record by the sizes which that platform has.

   The macros of the compiler itself are not among them ('__GNUC__', '__VERSION__', '__cplusplus'), nor those of what
   it was asked to do ('__OPTIMIZE__', '__SSE2__', '__PIC__'), nor a name which a program may use ('linux', 'unix',
   'i386'): a header which is told that GCC compiles it takes to extensions which the parser does not read.

   The limits of the types are among them by the names which the two headers of the compiler give them as well
   ('INT_MAX' of '<limits.h>', 'UINTPTR_MAX' of '<stdint.h>'): a header includes one of the two and then asks ('#if
   INT_MAX == 2147483647', and an '#error' otherwise, of libffi), and the tool, which reads neither, had none.

   A macro is named once, below. One which the compiler does not define has itself as its text, by which it is told. */

#include <limits.h>
#include <stdint.h>
#include <string.h>

#define AS_TEXT_OF(the_Text)   #the_Text
#define AS_TEXT(the_Macro)     AS_TEXT_OF (the_Macro)
#define THE(the_Macro)         { #the_Macro, AS_TEXT (the_Macro) },

struct a_Macro
{
  const char * Name;
  const char * Value;     /* What the compiler has it stand for, and its name where it does not define it. */
};

static const a_Macro the_Macros [] =
{
  /* The sizes of its types, in bytes, the bits of a byte and the greatest alignment. */

  THE (__CHAR_BIT__)
  THE (__SIZEOF_SHORT__)
  THE (__SIZEOF_INT__)
  THE (__SIZEOF_LONG__)
  THE (__SIZEOF_LONG_LONG__)
  THE (__SIZEOF_POINTER__)
  THE (__SIZEOF_SIZE_T__)
  THE (__SIZEOF_PTRDIFF_T__)
  THE (__SIZEOF_WCHAR_T__)
  THE (__SIZEOF_WINT_T__)
  THE (__SIZEOF_FLOAT__)
  THE (__SIZEOF_DOUBLE__)
  THE (__SIZEOF_LONG_DOUBLE__)
  THE (__SIZEOF_FLOAT80__)
  THE (__SIZEOF_FLOAT128__)
  THE (__SIZEOF_INT128__)
  THE (__BIGGEST_ALIGNMENT__)

  /* Their widths, in bits. */

  THE (__SCHAR_WIDTH__)
  THE (__SHRT_WIDTH__)
  THE (__INT_WIDTH__)
  THE (__LONG_WIDTH__)
  THE (__LONG_LONG_WIDTH__)
  THE (__PTRDIFF_WIDTH__)
  THE (__SIZE_WIDTH__)
  THE (__WCHAR_WIDTH__)
  THE (__WINT_WIDTH__)
  THE (__INTMAX_WIDTH__)
  THE (__INTPTR_WIDTH__)
  THE (__SIG_ATOMIC_WIDTH__)
  THE (__INT_LEAST8_WIDTH__)
  THE (__INT_LEAST16_WIDTH__)
  THE (__INT_LEAST32_WIDTH__)
  THE (__INT_LEAST64_WIDTH__)
  THE (__INT_FAST8_WIDTH__)
  THE (__INT_FAST16_WIDTH__)
  THE (__INT_FAST32_WIDTH__)
  THE (__INT_FAST64_WIDTH__)

  /* Their limits. */

  THE (__SCHAR_MAX__)
  THE (__SHRT_MAX__)
  THE (__INT_MAX__)
  THE (__LONG_MAX__)
  THE (__LONG_LONG_MAX__)
  THE (__WCHAR_MAX__)
  THE (__WCHAR_MIN__)
  THE (__WINT_MAX__)
  THE (__WINT_MIN__)
  THE (__PTRDIFF_MAX__)
  THE (__SIZE_MAX__)
  THE (__INTMAX_MAX__)
  THE (__UINTMAX_MAX__)
  THE (__INTPTR_MAX__)
  THE (__UINTPTR_MAX__)
  THE (__SIG_ATOMIC_MAX__)
  THE (__SIG_ATOMIC_MIN__)
  THE (__INT8_MAX__)
  THE (__INT16_MAX__)
  THE (__INT32_MAX__)
  THE (__INT64_MAX__)
  THE (__UINT8_MAX__)
  THE (__UINT16_MAX__)
  THE (__UINT32_MAX__)
  THE (__UINT64_MAX__)
  THE (__INT_LEAST8_MAX__)
  THE (__INT_LEAST16_MAX__)
  THE (__INT_LEAST32_MAX__)
  THE (__INT_LEAST64_MAX__)
  THE (__UINT_LEAST8_MAX__)
  THE (__UINT_LEAST16_MAX__)
  THE (__UINT_LEAST32_MAX__)
  THE (__UINT_LEAST64_MAX__)
  THE (__INT_FAST8_MAX__)
  THE (__INT_FAST16_MAX__)
  THE (__INT_FAST32_MAX__)
  THE (__INT_FAST64_MAX__)
  THE (__UINT_FAST8_MAX__)
  THE (__UINT_FAST16_MAX__)
  THE (__UINT_FAST32_MAX__)
  THE (__UINT_FAST64_MAX__)

  /* Their limits, by the names of '<limits.h>' ... */

  THE (CHAR_BIT)
  THE (SCHAR_MIN)
  THE (SCHAR_MAX)
  THE (UCHAR_MAX)
  THE (CHAR_MIN)
  THE (CHAR_MAX)
  THE (SHRT_MIN)
  THE (SHRT_MAX)
  THE (USHRT_MAX)
  THE (INT_MIN)
  THE (INT_MAX)
  THE (UINT_MAX)
  THE (LONG_MIN)
  THE (LONG_MAX)
  THE (ULONG_MAX)
  THE (LLONG_MIN)
  THE (LLONG_MAX)
  THE (ULLONG_MAX)

  /* ... and of '<stdint.h>'. */

  THE (INT8_MIN)
  THE (INT8_MAX)
  THE (UINT8_MAX)
  THE (INT16_MIN)
  THE (INT16_MAX)
  THE (UINT16_MAX)
  THE (INT32_MIN)
  THE (INT32_MAX)
  THE (UINT32_MAX)
  THE (INT64_MIN)
  THE (INT64_MAX)
  THE (UINT64_MAX)
  THE (INT_LEAST8_MIN)
  THE (INT_LEAST8_MAX)
  THE (UINT_LEAST8_MAX)
  THE (INT_LEAST16_MIN)
  THE (INT_LEAST16_MAX)
  THE (UINT_LEAST16_MAX)
  THE (INT_LEAST32_MIN)
  THE (INT_LEAST32_MAX)
  THE (UINT_LEAST32_MAX)
  THE (INT_LEAST64_MIN)
  THE (INT_LEAST64_MAX)
  THE (UINT_LEAST64_MAX)
  THE (INT_FAST8_MIN)
  THE (INT_FAST8_MAX)
  THE (UINT_FAST8_MAX)
  THE (INT_FAST16_MIN)
  THE (INT_FAST16_MAX)
  THE (UINT_FAST16_MAX)
  THE (INT_FAST32_MIN)
  THE (INT_FAST32_MAX)
  THE (UINT_FAST32_MAX)
  THE (INT_FAST64_MIN)
  THE (INT_FAST64_MAX)
  THE (UINT_FAST64_MAX)
  THE (INTPTR_MIN)
  THE (INTPTR_MAX)
  THE (UINTPTR_MAX)
  THE (INTMAX_MIN)
  THE (INTMAX_MAX)
  THE (UINTMAX_MAX)
  THE (PTRDIFF_MIN)
  THE (PTRDIFF_MAX)
  THE (SIZE_MAX)
  THE (SIG_ATOMIC_MIN)
  THE (SIG_ATOMIC_MAX)
  THE (WCHAR_MIN)
  THE (WCHAR_MAX)
  THE (WINT_MIN)
  THE (WINT_MAX)

  /* The types which its named types are. */

  THE (__SIZE_TYPE__)
  THE (__PTRDIFF_TYPE__)
  THE (__WCHAR_TYPE__)
  THE (__WINT_TYPE__)
  THE (__INTMAX_TYPE__)
  THE (__UINTMAX_TYPE__)
  THE (__INTPTR_TYPE__)
  THE (__UINTPTR_TYPE__)
  THE (__SIG_ATOMIC_TYPE__)
  THE (__CHAR8_TYPE__)
  THE (__CHAR16_TYPE__)
  THE (__CHAR32_TYPE__)
  THE (__INT8_TYPE__)
  THE (__INT16_TYPE__)
  THE (__INT32_TYPE__)
  THE (__INT64_TYPE__)
  THE (__UINT8_TYPE__)
  THE (__UINT16_TYPE__)
  THE (__UINT32_TYPE__)
  THE (__UINT64_TYPE__)
  THE (__INT_LEAST8_TYPE__)
  THE (__INT_LEAST16_TYPE__)
  THE (__INT_LEAST32_TYPE__)
  THE (__INT_LEAST64_TYPE__)
  THE (__UINT_LEAST8_TYPE__)
  THE (__UINT_LEAST16_TYPE__)
  THE (__UINT_LEAST32_TYPE__)
  THE (__UINT_LEAST64_TYPE__)
  THE (__INT_FAST8_TYPE__)
  THE (__INT_FAST16_TYPE__)
  THE (__INT_FAST32_TYPE__)
  THE (__INT_FAST64_TYPE__)
  THE (__UINT_FAST8_TYPE__)
  THE (__UINT_FAST16_TYPE__)
  THE (__UINT_FAST32_TYPE__)
  THE (__UINT_FAST64_TYPE__)

  /* Whether a character has no sign, and which of its numbers are of 64 bits. */

  THE (__CHAR_UNSIGNED__)
  THE (__WCHAR_UNSIGNED__)
  THE (__LP64__)
  THE (_LP64)
  THE (__ILP32__)
  THE (_ILP32)

  /* The order of its bytes. */

  THE (__ORDER_LITTLE_ENDIAN__)
  THE (__ORDER_BIG_ENDIAN__)
  THE (__ORDER_PDP_ENDIAN__)
  THE (__BYTE_ORDER__)
  THE (__FLOAT_WORD_ORDER__)
  THE (__LITTLE_ENDIAN__)
  THE (__BIG_ENDIAN__)
  THE (_LITTLE_ENDIAN)
  THE (_BIG_ENDIAN)

  /* Its processor. */

  THE (__x86_64__)
  THE (__x86_64)
  THE (__amd64__)
  THE (__amd64)
  THE (__i386__)
  THE (__i386)
  THE (__i486__)
  THE (__i586__)
  THE (__i686__)
  THE (__aarch64__)
  THE (__AARCH64EL__)
  THE (__AARCH64EB__)
  THE (__arm__)
  THE (__ARMEL__)
  THE (__ARMEB__)
  THE (__thumb__)
  THE (__ARM_ARCH)
  THE (__riscv)
  THE (__riscv_xlen)
  THE (__riscv_flen)
  THE (__powerpc__)
  THE (__powerpc64__)
  THE (__ppc__)
  THE (__ppc64__)
  THE (__PPC__)
  THE (__PPC64__)
  THE (_ARCH_PPC)
  THE (_ARCH_PPC64)
  THE (__s390__)
  THE (__s390x__)
  THE (__mips__)
  THE (__mips64)
  THE (__MIPSEL__)
  THE (__MIPSEB__)
  THE (__sparc__)
  THE (__sparc_v9__)
  THE (__sparcv9)
  THE (__loongarch__)
  THE (__loongarch64)
  THE (__loongarch_grlen)
  THE (__alpha__)
  THE (__ia64__)
  THE (__m68k__)
  THE (__hppa__)
  THE (__sh__)
  THE (__e2k__)
  THE (__wasm__)
  THE (__wasm32__)
  THE (__wasm64__)

  /* Its system. */

  THE (__linux__)
  THE (__linux)
  THE (__gnu_linux__)
  THE (__unix__)
  THE (__unix)
  THE (__ELF__)
  THE (__ANDROID__)
  THE (__APPLE__)
  THE (__MACH__)
  THE (__FreeBSD__)
  THE (__FreeBSD_kernel__)
  THE (__NetBSD__)
  THE (__OpenBSD__)
  THE (__DragonFly__)
  THE (__sun)
  THE (__sun__)
  THE (__SVR4)
  THE (__svr4__)
  THE (_AIX)
  THE (__hpux)
  THE (__gnu_hurd__)
  THE (__GNU__)
  THE (__HAIKU__)
  THE (__QNX__)
  THE (__QNXNTO__)
  THE (__VXWORKS__)
  THE (__EMSCRIPTEN__)
  THE (__wasi__)
  THE (__CYGWIN__)
  THE (__CYGWIN32__)
  THE (__MINGW32__)
  THE (__MINGW64__)
  THE (_WIN32)
  THE (_WIN64)
  THE (__WIN32__)
  THE (__WIN64__)
  THE (__WINNT__)
  THE (__WINNT)

  /* Whether its implementation is a hosted one, as the standard has it: one which has the whole of the C library.
     The compiler's own <stdint.h> reads that of the library where it is ('#include_next'), and a file of its own
     where it is not, by which what the library's includes is not read ('__flexarr' of <sys/cdefs.h>, which
     <sys/inotify.h> has by its <stdint.h> alone). */

  THE (__STDC_HOSTED__)

  { 0, 0 }
};

static const int the_Count = sizeof (the_Macros) / sizeof (the_Macros [0]) - 1;


/* The name of each macro, from zero, and null after the last. */

extern "C" const char * swig4ada_platform_macro (int Index)
{
  return (Index >= 0 && Index < the_Count) ? the_Macros [Index].Name : 0;
}


/* What it stands for, as text, and null where the compiler does not define it. */

extern "C" const char * swig4ada_platform_macro_value (int Index)
{
  if (Index < 0 || Index >= the_Count || strcmp (the_Macros [Index].Name, the_Macros [Index].Value) == 0)
    {
      return 0;
    }

  return the_Macros [Index].Value;
}
