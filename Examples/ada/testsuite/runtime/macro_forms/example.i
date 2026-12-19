/* What a compiler makes of macros, the preprocessor of the core makes of them too. */

%module macro_forms

%{
#include "example.h"
%}

%include "example.h"
