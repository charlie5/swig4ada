/* Constructors which take a string of C or of C++, each with a form which takes a string of Ada too: the case is
   generated with '-thicken'. */

%module constructor_forms

%include <std_string.i>
%include <std_wstring.i>
%include <std_u16string.i>
%include <std_string_view.i>

%{
#include "example.h"
%}

%include "example.h"
