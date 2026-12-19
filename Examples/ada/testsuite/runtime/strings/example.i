/* Strings of the C++ standard library. */

%module strings

%include <std_string.i>
%include <std_string_view.i>

%{
#include "example.h"
%}

%include "example.h"

%template (kept_string) kept_text<std::string>;
