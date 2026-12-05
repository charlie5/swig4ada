/* -----------------------------------------------------------------------------
 * limits.i
 *
 * The limits of the integer types of C for Ada, which <limits.h> defines ('CHAR_BIT', 'INT_MAX', 'ULONG_MAX' and
 * the like), for a header which tests them in a conditional ('#if UINT_MAX > 4294967294U', of libpng's 'pngconf.h').
 * SWIG does not read the headers of the compiler, so its preprocessor knows none of them, and takes each for nothing.
 *
 * Each is given as it is on a machine of 64 bits that runs Linux, as a macro of SWIG, of which no constant of the
 * binding is made. The compiler alone knows what each of them is, so the wrapper asks it: where one is not as it is
 * taken here, the wrapper does not compile, and says which. The interface file then defines the macros itself, in
 * the place of this file.
 *
 * 'CHAR_MIN' and 'CHAR_MAX' are not here: a 'char' has a sign on some of the machines of 64 bits, and none on others.
 *
 * SWIG's preprocessor works a conditional out in 'long', with a sign: a number beyond the greatest 'long' is taken for
 * that one, so 'ULONG_MAX' and 'ULLONG_MAX' compare as 'LONG_MAX' does. A test of whether one of them is beyond a number
 * of 32 bits holds as it should; one of them against 'LONG_MAX', or one which shifts them, does not.
 * ----------------------------------------------------------------------------- */

%{
#include <limits.h>

#define SWIG_ADA_LIMIT_IS(Name, Taken)  SWIG_ADA_LIMIT_ASSERT ((Name) == (Taken), "swig4ada: '" #Name "' is not " #Taken ", which <limits.i> takes it for.")

#ifdef __cplusplus
#  define SWIG_ADA_LIMIT_ASSERT(Condition, Message)  static_assert  (Condition, Message);
#else
#  define SWIG_ADA_LIMIT_ASSERT(Condition, Message)  _Static_assert (Condition, Message);
#endif

SWIG_ADA_LIMIT_IS (CHAR_BIT,   8)
SWIG_ADA_LIMIT_IS (SCHAR_MIN,  (-128))
SWIG_ADA_LIMIT_IS (SCHAR_MAX,  127)
SWIG_ADA_LIMIT_IS (UCHAR_MAX,  255)
SWIG_ADA_LIMIT_IS (SHRT_MIN,   (-32768))
SWIG_ADA_LIMIT_IS (SHRT_MAX,   32767)
SWIG_ADA_LIMIT_IS (USHRT_MAX,  65535)
SWIG_ADA_LIMIT_IS (INT_MIN,    (-2147483647 - 1))
SWIG_ADA_LIMIT_IS (INT_MAX,    2147483647)
SWIG_ADA_LIMIT_IS (UINT_MAX,   4294967295U)
SWIG_ADA_LIMIT_IS (LONG_MIN,   (-9223372036854775807L - 1L))
SWIG_ADA_LIMIT_IS (LONG_MAX,   9223372036854775807L)
SWIG_ADA_LIMIT_IS (ULONG_MAX,  18446744073709551615UL)
SWIG_ADA_LIMIT_IS (LLONG_MIN,  (-9223372036854775807LL - 1LL))
SWIG_ADA_LIMIT_IS (LLONG_MAX,  9223372036854775807LL)
SWIG_ADA_LIMIT_IS (ULLONG_MAX, 18446744073709551615ULL)
%}

%define CHAR_BIT    8                                %enddef
%define SCHAR_MIN   (-128)                           %enddef
%define SCHAR_MAX   127                              %enddef
%define UCHAR_MAX   255                              %enddef
%define SHRT_MIN    (-32768)                         %enddef
%define SHRT_MAX    32767                            %enddef
%define USHRT_MAX   65535                            %enddef
%define INT_MIN     (-2147483647 - 1)                %enddef
%define INT_MAX     2147483647                       %enddef
%define UINT_MAX    4294967295U                      %enddef
%define LONG_MIN    (-9223372036854775807L - 1L)     %enddef
%define LONG_MAX    9223372036854775807L             %enddef
%define ULONG_MAX   18446744073709551615UL           %enddef
%define LLONG_MIN   (-9223372036854775807LL - 1LL)   %enddef
%define LLONG_MAX   9223372036854775807LL            %enddef
%define ULLONG_MAX  18446744073709551615ULL          %enddef
