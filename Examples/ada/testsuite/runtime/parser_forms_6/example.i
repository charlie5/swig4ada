/* Forms which a survey of the headers of a system found. */

%module parser_forms_6

%{
#include "example.h"
%}

%include "example.h"

%template (Room_of_8)       Room_of<8>;
%template (Pointers_to_int) Pointers<int>;
