/* Functions which take a string of C, or one of C++, and throw: the case is generated with '-thicken' and
   '-cpp-exceptions'. */

%module string_forms_thrown

%include <std_except.i>     // The standard exceptions, each a class which is thrown.
%include <std_string.i>

%{
#include "example.h"
%}

%newobject draft;

%typemap (newfree) char* "release_text ($1);"

%include "example.h"
