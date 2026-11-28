/* Values of the simpler kinds, passed in each direction. */

%module values

%{
#include "example.h"
%}

%typemap (ret) int counted "++counted_returns;"     // Which the wrapper of 'counted' runs after its result is given.

%ignore counted_returns;

%include "example.h"
