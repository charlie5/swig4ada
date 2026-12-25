/* Variables and members which hold a string, of C or of C++, each read as a string of Ada by a function of its
   name, in the package 'Text' within its own: the case is generated with '-thicken'. */

%module text_readers

%include "std_string.i"
%include "std_wstring.i"
%include "std_string_view.i"

/* The strings of a module which is imported are read by its own binding: nothing is written of them here. */

%import "base.i"

%{
#include "example.h"
%}

%include "example.h"
