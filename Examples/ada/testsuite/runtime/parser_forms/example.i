/* Forms which the grammar of upstream's parser has not. */

%module parser_forms

%{
#include "example.h"
%}

%include "example.h"

%template (Held_member)   Member_of<Held, int>;
