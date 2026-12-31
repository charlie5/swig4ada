/* swig4ada: the macros by which GCC tells the data of the platform, as the compiler which built the tool has them:
   the sizes, the widths, the limits and the names of its types, the order of its bytes, its processor and its system.

   The Ada module defines them for the preprocessor where it is asked to ('-platform-macros'), so that a header which
   lays out its types by one ('#if __SIZEOF_LONG__ == 8', '#ifdef __LP64__', '#if __BYTE_ORDER__ == ...', '#ifdef
   __x86_64__') is bound as the compiler compiles it. It binds for the platform on which it was built, as it lays out
   a record by the sizes which that platform has.

   The macros of the compiler itself ('__GNUC__') are at the end of the table, each marked as one, and are defined
   where the tool is asked for those too ('-compiler-macros', since 2026-12-20): a header which is told that GCC
   compiles it takes to GCC's extensions, of which the parser does not read every one. Those of what the compiler was
   asked to do ('__OPTIMIZE__', '__AVX2__', '__PIC__') are not in the table, nor is a name which a program may use
   ('linux', 'unix', 'i386'); those of what every compile for the processor has ('__SSE2__') are, since 2027-01-01.

   The limits of the types are among them by the names which the two headers of the compiler give them as well
   ('INT_MAX' of '<limits.h>', 'UINTPTR_MAX' of '<stdint.h>'): a header includes one of the two and then asks ('#if
   INT_MAX == 2147483647', and an '#error' otherwise, of libffi), and the tool, which reads neither, had none.

   A macro is named once, below. One which the compiler does not define has itself as its text, by which it is told.

   The macros which make a constant of each type of a fixed width ('UINT64_C (1)', of '<stdint.h>', and GCC's own
   '__UINT64_C', by which the C library defines its limits) have a parameter, and are known by the suffix which each
   gives a number ('CONSTANT', whose text is that of the call with 0: '0UL'), from which the module makes its
   definition ('UINT64_C(c) c ## UL'). (Until 2026-12-23 they were not among them: an enumeration which one of them
   kept 64 bits wide, as samba's 'ndr.h' has its flags, was not worked out, and was bound as an 'int'.)

   The macros which the compiler defines otherwise at one standard of the language than at another are not among them,
   as this file is compiled at one: the features of the language ('__cpp_if_constexpr', whose values grow with the
   standard), '__GNUC_STDC_INLINE__' (which C90 has as '__GNUC_GNU_INLINE__'), '__CHAR8_TYPE__' and the like. They are
   in 'standard_macros.h', which 'make_standard_macros.py' makes by asking GCC at each standard which the tool takes,
   and which fails where a macro of this file differs between standards. (Until 2026-12-23 there was no such table, and
   the tool had two of the features of C++ alone, as C++98 has them, whatever the standard: a header which tests one,
   as Boost's configuration does, took the compiler for one of C++98.) */

#include <limits.h>
#include <stdint.h>
#include <string.h>

#define AS_TEXT_OF(the_Text)   #the_Text
#define AS_TEXT(the_Macro)     AS_TEXT_OF (the_Macro)
#define THE(the_Macro)         { #the_Macro, AS_TEXT (the_Macro), of_the_Platform },
#define OWN(the_Macro)         { #the_Macro, AS_TEXT (the_Macro), of_the_Compiler },
#define OWN_OF_CPP(the_Macro)  { #the_Macro, AS_TEXT (the_Macro), of_the_Compiler_of_Cpp },
#define CONSTANT(the_Macro)    { #the_Macro, AS_TEXT (the_Macro (0)), of_a_Constant },

enum a_Kind { of_the_Platform, of_the_Compiler, of_the_Compiler_of_Cpp,     /* The third it has where it compiles C++ alone. */
              of_a_Constant };                                              /* One of the platform which has a parameter. */

struct a_Macro
{
  const char * Name;
  const char * Value;     /* What the compiler has it stand for, and its name where it does not define it. */
  a_Kind       Kind;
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

  /* The macros which make a constant of each type of a fixed width, of '<stdint.h>' ... */

  CONSTANT (INT8_C)
  CONSTANT (INT16_C)
  CONSTANT (INT32_C)
  CONSTANT (INT64_C)
  CONSTANT (UINT8_C)
  CONSTANT (UINT16_C)
  CONSTANT (UINT32_C)
  CONSTANT (UINT64_C)
  CONSTANT (INTMAX_C)
  CONSTANT (UINTMAX_C)

  /* ... and the compiler's own, by which the C library defines its limits. */

  CONSTANT (__INT8_C)
  CONSTANT (__INT16_C)
  CONSTANT (__INT32_C)
  CONSTANT (__INT64_C)
  CONSTANT (__UINT8_C)
  CONSTANT (__UINT16_C)
  CONSTANT (__UINT32_C)
  CONSTANT (__UINT64_C)
  CONSTANT (__INTMAX_C)
  CONSTANT (__UINTMAX_C)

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

  /* Which compiler it is, and its version. Clang says that it is GCC 4.2, and then what it is. */

  OWN (__GNUC__)
  OWN (__GNUC_MINOR__)
  OWN (__GNUC_PATCHLEVEL__)
  OWN (__VERSION__)
  OWN (__clang__)
  OWN (__clang_major__)
  OWN (__clang_minor__)
  OWN (__clang_patchlevel__)
  OWN_OF_CPP (__GNUG__)

  /* What its C++ has and may be asked to do without: a header which knows that GCC compiles it takes one which is not
     defined for exceptions, or the types of objects, which were turned off (Boost), and declares other classes. */

  OWN_OF_CPP (__EXCEPTIONS)
  OWN_OF_CPP (__cpp_exceptions)
  OWN_OF_CPP (__GXX_RTTI)
  OWN_OF_CPP (__cpp_rtti)

  /* Its C++ asks the C library for all that it has, as its own library needs it: the library then declares more, and
     some of it otherwise ('strerror_r', which returns a 'char *'). */

  OWN_OF_CPP (_GNU_SOURCE)

  /* What it has for atomic operations: the orders of memory which its builtins take, which of its types are free of
     locks, and which widths its older builtins swap. A header chooses by one how it declares its atomic types (grpc's
     'support/port_platform.h' takes its 'atm_gcc_atomic.h' where '__ATOMIC_RELAXED' is defined, and 'atm_gcc_sync.h'
     where it is not), and the C++ library names two in its own macros ('_GLIBCXX_READ_MEM_BARRIER'). 83 headers of
     this system test one. None follows an option of the compile: measured on 2027-01-01 with G++ 16.2 against 24
     options and standards ('-O2', '-Os', '-ffast-math', '-fPIC', '-pthread', '-fopenmp', two sanitizers, '-mavx2',
     '-mavx512f', '-march=native', '-mno-sse2', '-m32' and others), and in C as in C++. Not among them:
     '__GCC_ATOMIC_CHAR8_T_LOCK_FREE', which the compiler has from C++20 and C23 alone ('standard_macros.h'), and
     '__GCC_HAVE_SYNC_COMPARE_AND_SWAP_16', which it has where it is told a processor ('-mcx16', '-march='). */

  OWN (__ATOMIC_RELAXED)
  OWN (__ATOMIC_CONSUME)
  OWN (__ATOMIC_ACQUIRE)
  OWN (__ATOMIC_RELEASE)
  OWN (__ATOMIC_ACQ_REL)
  OWN (__ATOMIC_SEQ_CST)
  OWN (__ATOMIC_HLE_ACQUIRE)
  OWN (__ATOMIC_HLE_RELEASE)
  OWN (__GCC_ATOMIC_BOOL_LOCK_FREE)
  OWN (__GCC_ATOMIC_CHAR_LOCK_FREE)
  OWN (__GCC_ATOMIC_CHAR16_T_LOCK_FREE)
  OWN (__GCC_ATOMIC_CHAR32_T_LOCK_FREE)
  OWN (__GCC_ATOMIC_WCHAR_T_LOCK_FREE)
  OWN (__GCC_ATOMIC_SHORT_LOCK_FREE)
  OWN (__GCC_ATOMIC_INT_LOCK_FREE)
  OWN (__GCC_ATOMIC_LONG_LOCK_FREE)
  OWN (__GCC_ATOMIC_LLONG_LOCK_FREE)
  OWN (__GCC_ATOMIC_POINTER_LOCK_FREE)
  OWN (__GCC_ATOMIC_TEST_AND_SET_TRUEVAL)
  OWN (__GCC_HAVE_SYNC_COMPARE_AND_SWAP_1)
  OWN (__GCC_HAVE_SYNC_COMPARE_AND_SWAP_2)
  OWN (__GCC_HAVE_SYNC_COMPARE_AND_SWAP_4)
  OWN (__GCC_HAVE_SYNC_COMPARE_AND_SWAP_8)

  /* The version of its ABI of C++, by which a header tells what a class is laid out as and how a name is mangled, the
     sizes by which it keeps objects of two threads apart or together ('std::hardware_destructive_interference_size'),
     and that it has weak symbols, which the C++ library asks ('_GLIBCXX_USE_WEAK_REF'). Of the same measurement: the
     first differs between compilers (1019 of G++ 14, 1020 of 15, 1021 of 16) and follows '-fabi-version=' alone, and
     the last, which the compiler has for C++ alone, follows '-fno-weak' alone. Those which an ordinary compile is
     given an option for stay out of the table: '__NO_INLINE__' ('-O2'), '__DEPRECATED' ('-Wno-deprecated'),
     '__GCC_IEC_559' ('-ffast-math') and '__FLT_EVAL_METHOD__' ('-mfpmath='). */

  OWN (__GXX_ABI_VERSION)
  OWN (__GCC_CONSTRUCTIVE_SIZE)
  OWN (__GCC_DESTRUCTIVE_SIZE)
  OWN_OF_CPP (__GXX_WEAK__)

  /* What the processor has, where every compile for it has that: the vector unit of x86-64 and its older one, that
     the real numbers are worked out in the first, and the instructions which save its state. A header chooses by one
     what it declares and which of its files it reads (Boost's 'uuid/detail/config.hpp' takes 'uuid_x86.ipp' where
     '__SSE2__' is defined and 'uuid_uint128.ipp' where it is not, and simde's 'simde-f16.h' has '_Float16' for its
     real of 16 bits where it is, and a structure where it is not, by which the wrapper of its 'x86/sse2.h' did not
     compile). 110 headers of this system outside the C++ library test one. Measured on 2027-01-01 with G++ 16.2:
     '-march=native', '-mavx2' and '-march=x86-64-v3' add to the seven and take none away, and one goes only with an
     option which takes a part of the processor away ('-mno-sse', '-mno-sse2', '-mno-mmx', '-mno-fxsr',
     '-mgeneral-regs-only'), with '-mfpmath=387' and with '-m32', so they follow no option which a wrapper for x86-64
     is ordinarily compiled with. What a compile has only where it is told a later processor ('__SSE3__', '__AVX__',
     '__AVX2__') stays out of the table. On another processor the compiler has none of the seven, and none is defined;
     Clang has six of them, and not '__MMX_WITH_SSE__'. (They were left out until vector types were types which are
     not known, the same day: what they open in a header is of those, '__m128' and its like, which were bound as
     their elements.) */

  OWN (__SSE__)
  OWN (__SSE2__)
  OWN (__SSE_MATH__)
  OWN (__SSE2_MATH__)
  OWN (__MMX__)
  OWN (__MMX_WITH_SSE__)
  OWN (__FXSR__)

  { 0, 0, of_the_Platform }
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

  if (the_Macros [Index].Kind == of_a_Constant)     /* The suffix which it gives 0, and nothing where it is not defined. */
    {
      return (the_Macros [Index].Value [0] == '0') ? the_Macros [Index].Value + 1 : 0;
    }

  return the_Macros [Index].Value;
}


/* Whether it is one of the compiler itself: 0 where it is one of the platform, 1 where it is, and 2 where it is one which
   the compiler has for C++ alone. */

extern "C" int swig4ada_platform_macro_kind (int Index)
{
  return (Index >= 0 && Index < the_Count) ? the_Macros [Index].Kind : 0;
}



/* The macros which differ between the standards, from 'standard_macros.h'. */

struct swig4ada_standard_macro
{
  const char * Name;
  int          for_Cpp;            /* 0 for C, 1 for C++. */
  int          of_the_Compiler;    /* 1 where it is one of the compiler itself, 0 where it is of the platform and the standard. */
  const char * Values [6];         /* What it stands for at each standard which the tool takes, in its order, and null where it is not defined. */
};

#include "standard_macros.h"

static const int the_standard_Count = sizeof (swig4ada_standard_macros) / sizeof (swig4ada_standard_macros [0]) - 1;


/* The name of each such macro, from zero, and null after the last. */

extern "C" const char * swig4ada_standard_macro (int Index)
{
  return (Index >= 0 && Index < the_standard_Count) ? swig4ada_standard_macros [Index].Name : 0;
}


/* What it stands for at the standard, from 0 (C90 and C++98) to 5 (C23 and C++23), and null where it is not defined. */

extern "C" const char * swig4ada_standard_macro_value (int Index, int Standard)
{
  if (Index < 0 || Index >= the_standard_Count || Standard < 0 || Standard > 5)
    {
      return 0;
    }

  return swig4ada_standard_macros [Index].Values [Standard];
}


/* Its language, 0 for C and 1 for C++, and whether it is one of the compiler itself (1) or of the platform (0). */

extern "C" int swig4ada_standard_macro_is_of_cpp (int Index)
{
  return (Index >= 0 && Index < the_standard_Count) ? swig4ada_standard_macros [Index].for_Cpp : 0;
}

extern "C" int swig4ada_standard_macro_is_of_the_compiler (int Index)
{
  return (Index >= 0 && Index < the_standard_Count) ? swig4ada_standard_macros [Index].of_the_Compiler : 0;
}
