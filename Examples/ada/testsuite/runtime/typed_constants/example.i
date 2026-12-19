/* Constants, default arguments and literals whose values depend on the types of C. */

%module typed_constants

%rename (second_scale) second::scale;     // Two constants of one name cannot both be 'scale' in Ada.

%feature ("compactdefaultargs") byte_of;
%feature ("compactdefaultargs") scaled;
%feature ("compactdefaultargs") widened;
%feature ("compactdefaultargs") narrowed;
%feature ("compactdefaultargs") is_no_address;
%feature ("compactdefaultargs") is_no_depth;
%feature ("compactdefaultargs") is_no_number;
%feature ("compactdefaultargs") is_no_text;
%feature ("compactdefaultargs") is_no_operation;
%feature ("compactdefaultargs") speed_of;
%feature ("compactdefaultargs") lowered;
%feature ("compactdefaultargs") sunk;
%feature ("compactdefaultargs") ages::earlier;
%feature ("compactdefaultargs") Floors::shifted;
%feature ("compactdefaultargs") Floors::placed;

%{
#include "example.h"
%}

%include "example.h"

// Values which C does not define, and which are left out with a warning: the tool once ended on the first, and wrote
// a spec for the second which the compiler could not hold.

#define BEYOND_A_DOUBLE (1e308 * 10)
%constant int shifted_too_far = 1 << 100000000;

// And a literal which is beyond a 'long double', as 'HUGE_VALL' of <math.h> is. (Until 2026-12-18 it was written as it
// is, '1e10000', which is an integer to Ada, and the spec did not compile.)

#define BEYOND_A_LONG_DOUBLE 1e10000L

%template (Pool8) Pool<8>;     // Whose literals depend on its parameter.

// The size of a pointer to a class, whose type of Ada is declared in a package which that of the module cannot name:
// the constant is given the number. (Until 2026-12-18 it named the type, and the spec did not compile.)

%constant unsigned long SIZED_STATED = sizeof (sized_pair*);

%template (Stark_holder) Shade_holder<stark>;     // Whose constant is of a typedef of an enumeration.

// Constants of a typedef of a character type which a directive makes.

%constant letter_t        A_CONSTANT_LETTER = 'k';
%constant wide_letter_t   A_CONSTANT_WIDE   = L'K';

// A character which is the value of a constant of another type of numbers, and strings of a typedef of a pointer.

%constant signed char     A_SIGNED_A      = 'a';
%constant unsigned char   A_HIGH_BYTE     = '\xE9';
%constant signed char     A_HIGH_SIGN     = '\xE9';
%constant short           A_SHORT_LINE    = '\n';
%constant int             AN_INT_OF_A_C   = 'c';
%constant double          A_REAL_OF_A_D   = 'd';
%constant text_t          A_CONSTANT_TEXT = "directive";
%constant text_t          AN_EMPTY_TEXT   = "";

// Wide strings of which the wrapper knows no macro: one of the interface file alone, and two which a directive gives.

#define A_WIDE_HERE L"here\u20ac\\"
%constant char16_t*       A_TITLE_16      = u"six\u20acteen";
%constant char32_t*       A_TITLE_32      = U"thirty\U0001F600two";

// A constant which is declared with a type, and whose value is the size of a class, has its value from the wrapper,
// as a macro of such a size has. (Until 2026-12-18 it was left out, with a warning.)

%constant int the_stated_size = sizeof (Sized_spot);
