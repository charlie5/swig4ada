/* A header of C which asks whether GCC compiles it, which the tool says where it is asked to ('-compiler-macros'). */

%module compiler_macros_c

%{
#include "example.h"
%}

%include "example.h"
