/* The types of calls, as 'decltype', 'auto' and 'sizeof' have them. */

%module parser_forms_8

%{
#include "example.h"
%}

%ignore Ten_thousand;     // Which the parser reads all the same.

%include "example.h"
