/* Strings of wide characters of C, each bound as a 'Wide_String' or a 'Wide_Wide_String' too: the case is generated
   with '-thicken'. */

%module wide_string_forms

/* A result which its caller owns is freed as the interface says: of a 'wchar_t*' nothing else says how it was made.
   Of the 'char32_t*' which 'made_32' returns nothing says it, so that function has no form which returns a string,
   whose caller could never free what it had made. */

%typemap (newfree) wchar_t * "delete [] $1;"

%newobject wide_made;
%newobject wide_made_beyond;
%newobject made_32;

%{
#include "example.h"
%}

%include "example.h"
