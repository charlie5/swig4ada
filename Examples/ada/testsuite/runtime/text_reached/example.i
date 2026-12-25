/* The members of a class which C++ alone makes, each reached by a function which returns a pointer to it: the
   function of a member which holds a string, of C or of C++, has a form which returns that string as one of Ada.
   The case is generated with '-thicken'. */

%module text_reached

%include "std_string.i"
%include "std_wstring.i"
%include "std_string_view.i"

%{
#include "example.h"
%}

%include "example.h"
