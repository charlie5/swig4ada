/* Strings of C, each bound as a 'String' too: the case is generated with '-thicken'. */

%module string_forms

%{
#include "example.h"
%}

%newobject make_name;
%newobject Named::copy_title;

%typemap (newfree) char* "release_text ($1);"

%include "example.h"
