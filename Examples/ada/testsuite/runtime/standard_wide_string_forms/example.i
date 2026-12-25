/* Strings of wide characters of C++, each bound as a 'Wide_String' or a 'Wide_Wide_String' too: the case is
   generated with '-thicken'. */

%module standard_wide_string_forms

%include <std_string.i>
%include <std_wstring.i>
%include <std_u16string.i>

/* A reference to a new string, which its caller owns. The interface says how the strings of 'minted' and of
   'minted_beyond' are freed, and the form of each frees its string once it has the text, or has failed to read it;
   nothing says how that of 'coined' is, so it has no form, whose caller could never free what was made. */

%typemap (newfree) std::wstring & minted        "delete $1;"
%typemap (newfree) std::wstring & minted_beyond "delete $1;"

%newobject minted;
%newobject minted_beyond;
%newobject coined;

%{
#include "example.h"
%}

%include "example.h"
