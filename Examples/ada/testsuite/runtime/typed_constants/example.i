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

%template (Pool8) Pool<8>;     // Whose literals depend on its parameter.

// Constants of a typedef of a character type which a directive makes.

%constant letter_t        A_CONSTANT_LETTER = 'k';
%constant wide_letter_t   A_CONSTANT_WIDE   = L'K';
