/* Forms which a survey of more headers of a system found. */

%module parser_forms_7

%{
#include "example.h"
%}

%include "example.h"

%template (Wrapped_int)  Wrapped<int>;
%template (Once_of_int)  Once<int (char)>;
