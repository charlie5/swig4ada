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

// A wide string of the interface file alone, with a nul within it: the wrapper writes its literal, from the text
// which the core holds, and that is of every character too. (Until 2026-12-27 it ended at the nul.)

#define OWN_PARTS_WIDE_TEXT L"p\0q"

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

// Constants of an enumeration. One whose value no literal has has it from the wrapper, as has one which is a literal that the
// compiler alone knows. (Until 2026-12-20 the first was written as ''Enum_Val (6)' and the second as the name which C++ has for
// it, and the spec did not compile.)

%constant shading_t            K_OF_NO_LITERAL = (shading_t) 6;
%constant Shading              K_BARE          = 3;
%constant Shading              K_BELOW         = (Shading) -3;
%constant Shading              K_OF_A_REAL     = (Shading) 4.7;                // 'strong'.
%constant Shading              K_WRAPPED       = (Shading) 4294967294u;        // 'below'.
%constant Shading              K_OF_A_SIZE     = (Shading) sizeof (Sized_spot);
%constant fathom_t             K_FATHOM        = (fathom_t) 4;
%constant Shaded::Within       K_WITHIN        = (Shaded::Within) 1;
%constant murk::Murky          K_MURKY         = (murk::Murky) 3;
%constant murk::Late           K_LATE          = murk::late_one;
%constant murk::Keeps::Later   K_LATER         = murk::Keeps::later_one;
%constant Vast                 K_VAST          = (Vast) 18000000000000000001u;
%constant int                  K_AFTER         = K_OF_NO_LITERAL + 1;
%constant Shading              K_OF_A_CALL     = (Shading) twice (2);
%constant Shading              K_OF_A_VARIABLE = the_shade_of_now;
%constant Shading              K_OF_A_LATE     = (Shading) (murk::late_one + 1);

// And one of a namespace whose value is not worked out is left out with a warning, as a number is. (It was written as it is,
// '(Murky) twice(2)'.)

namespace murk { %constant Murky K_LEFT_OUT = (Murky) twice (2); }

// A constant which is a pointer: one which is null is the null of its Ada type, and any other is defined by the wrapper. (Until
// 2026-12-20 the value was written as it is, ':= 0' or ':= nullptr', so the spec did not compile, and 'P_NO_TEXT' was the string "NULL".)

%constant int*               P_NONE         = 0;
%constant int*               P_NONE_NAMED   = NULL;
%constant const int*         P_NONE_CAST    = (const int*) 0;
%constant int*               P_NONE_WORKED  = 1 - 1;
%constant int*               P_NONE_AS_WELL = P_NONE;
%constant Kept_mark*         P_NO_MARK      = nullptr;
%constant mark_ref           P_NO_REF       = static_cast<mark_ref> (nullptr);
%constant void*              P_NO_ADDRESS   = 0;
%constant int***             P_NO_DEPTH     = 0;
%constant const char*        P_NO_TEXT      = NULL;
%constant label_t            P_NO_LABEL     = 0;
%constant Operation          P_NO_OPERATION = nullptr;
%constant int              (*P_NO_FUNCTION) (int) = 0;
%constant void*              P_END          = (void*) -1;
%constant const void*        P_END_AS_WELL  = P_END;
%constant Kept_mark*         P_MARK         = the_kept_one ();
%constant const char*        P_LABEL        = the_kept_label;
%constant const char*        P_LITERAL      = "literal";

// And what is left out with a warning: a reference, a number which is an address, and an expression which is written within a namespace.

%constant const int&         P_REFERENCE    = 5;
%constant int                P_NUMBER       = P_END;
namespace murk { %constant int* P_WITHIN = &the_one_within; }
namespace murk { %constant int* P_OF_A_CALL = call_within (); }

// A text which names another constant of the interface, of which C++ knows no name, is that text.

%constant const char*        P_LITERAL_AS_WELL = P_LITERAL;
%constant label_t            P_LABEL_AS_WELL   = P_LABEL;
