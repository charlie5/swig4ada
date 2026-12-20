/* A header which asks whether GCC compiles it, which the tool says where it is asked to ('-compiler-macros'). */

%module compiler_macros

%{
#include "example.h"
%}

%include "example.h"
