/* Strings of C++, each bound as a 'String' too: the case is generated with '-thicken'. */

%module standard_string_forms

%include <std_string.i>

/* A reference to a new string, which its caller owns ('%attributestring' of 'attribute.i' makes such functions). The
   interface says how the string of 'minted' is freed, and the form frees it once it has its text; nothing says how
   that of 'coined' is, so it has no form, whose caller could never free what was made. */

%typemap (newfree) std::string & minted "delete $1;"

%newobject minted;
%newobject coined;

%{
#include "example.h"
%}

%include "example.h"
