/* Values of the simpler kinds, passed in each direction. */

%module values

%{
#include "example.h"
%}

%typemap (ret) int counted "++counted_returns;"     // Which the wrapper of 'counted' runs after its result is given.

%ignore counted_returns;

%include "example.h"

%constant int CONSTANT_OF_CAST_8 = (char8_t) 200;     // A value of a character of UTF-8 has no sign (see the header).
