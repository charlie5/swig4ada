/* Views of strings of C++, each bound as a 'String' too: the case is generated with '-thicken'. */

%module string_view_forms

%include <std_string.i>
%include <std_string_view.i>

/* A reference to a new view, which its caller owns. The interface says how that of 'minted' is freed, and its form
   frees the view once it has the text; nothing says how that of 'coined' is, so it has no form, whose caller could
   never free what was made. */

%typemap (newfree) std::string_view & minted "delete $1;"

%newobject minted;
%newobject coined;

%{
#include "example.h"
%}

%include "example.h"
