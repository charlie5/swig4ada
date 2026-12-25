/* Constants which are strings of C, each given as a string of Ada too, in the package 'Text' within its own: the
   case is generated with '-thicken'. */

%module text_constants

/* The strings of a module which is imported are those of its own binding: nothing is written of them here. */

%import "base.i"

%constant const char*    DIRECTIVE      = "by a directive";
%constant const wchar_t* WIDE_DIRECTIVE = L"wide, by a directive";

%{
#include "example.h"
%}

%include "example.h"

%template (Box_of_int) Box<int>;
