/* Strings of C++ which a function may change in their place, each bound as an unbounded string of Ada too: the case
   is generated with '-thicken'. */

%module changed_string_forms

%include <std_string.i>
%include <std_wstring.i>
%include <std_u16string.i>
%include <std_string_view.i>

/* Results which the caller owns, and which a form frees once it has their text. */

%typemap (newfree) char*          "release_text ($1);"
%typemap (newfree) std::wstring & minted "delete $1;"

%newobject drafted;
%newobject minted;

%{
#include "example.h"
%}

%include "example.h"
