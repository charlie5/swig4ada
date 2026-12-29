/* A header which asks what the C++ library of the compiler has. G++ predefines none of the macros by which the library
   says so ('__cpp_lib_optional'): each header of the library defines its own, so a header asks once it has included
   one. The tool is not given the headers of the compiler, and until 2026-12-30 had none of those macros, whatever the
   standard: it bound the branch which the header has for a compiler with no such library, and the wrapper, in which
   G++ reads the other one, did not compile. With '-compiler-macros', with which this case is generated (and
   '-std=c++17'), an '#include' of a header of the library defines what G++ has once it has read that header.

   Each question is asked twice: by a macro, which the tool makes a constant of as it reads the header, and by a
   function, which G++ compiles within the wrapper. The two must agree. */


/* Ahead of any '#include' of this header: G++ has what the wrapper has included by then, and nothing else. Every
   wrapper includes <utility>, and the interface file of this case <any>, and says so. */

#ifdef __cpp_lib_exchange_function
#define LM_EARLY_EXCHANGE 1
#else
#define LM_EARLY_EXCHANGE 0
#endif

#ifdef __cpp_lib_any
#define LM_EARLY_ANY 1
#else
#define LM_EARLY_ANY 0
#endif

#ifdef __cpp_lib_optional
#define LM_EARLY_OPTIONAL 1
#else
#define LM_EARLY_OPTIONAL 0
#endif

inline int compiled_early_exchange () { return LM_EARLY_EXCHANGE; }
inline int compiled_early_any      () { return LM_EARLY_ANY; }
inline int compiled_early_optional () { return LM_EARLY_OPTIONAL; }


/* An '#include' which is not read defines nothing. */

#if 0
#include <variant>
#endif

#ifdef __cpp_lib_variant
#define LM_VARIANT 1
#else
#define LM_VARIANT 0
#endif

inline int compiled_variant () { return LM_VARIANT; }


/* After an '#include' of a header: what that header has at the standard, with the value which the library gives it. */

#include <optional>

#if defined (__cpp_lib_optional) && __cpp_lib_optional >= 201606L
#define LM_OPTIONAL 1
#define LM_OPTIONAL_IS __cpp_lib_optional
#else
#define LM_OPTIONAL 0
#define LM_OPTIONAL_IS 0
#endif

inline int  compiled_optional    () { return LM_OPTIONAL; }
inline long compiled_optional_is () { return LM_OPTIONAL_IS; }


/* As a library has it: a class which is laid out by what the library has. */

#include <string_view>

#ifdef __cpp_lib_string_view
struct Lm_shape { long long wide;   int narrow;   double ratio; };
#else
struct Lm_shape { char small; };
#endif

inline int lm_size_of_shape ()                  { return sizeof (Lm_shape); }
inline int lm_narrow        (const Lm_shape *s) { return s->narrow; }


/* A header which has nothing at the standard of the wrapper: <span> is of C++20. */

#include <span>

#ifdef __cpp_lib_span
#define LM_SPAN 1
#else
#define LM_SPAN 0
#endif

inline int compiled_span () { return LM_SPAN; }


/* Whether the compiler has a header is asked too, and <version> has every macro of the library. */

#ifdef __cpp_lib_filesystem
#define LM_FILESYSTEM_AHEAD 1
#else
#define LM_FILESYSTEM_AHEAD 0
#endif

#if defined (__has_include) && __has_include (<version>)
#include <version>
#define LM_HAS_VERSION 1
#else
#define LM_HAS_VERSION 0
#endif

#if defined (__has_include) && __has_include (<lm_no_such_header>)
#define LM_HAS_ABSENT 1
#else
#define LM_HAS_ABSENT 0
#endif

#ifdef __cpp_lib_filesystem
#define LM_FILESYSTEM 1
#else
#define LM_FILESYSTEM 0
#endif

inline int compiled_filesystem_ahead () { return LM_FILESYSTEM_AHEAD; }
inline int compiled_has_version      () { return LM_HAS_VERSION; }
inline int compiled_has_absent       () { return LM_HAS_ABSENT; }
inline int compiled_filesystem       () { return LM_FILESYSTEM; }
