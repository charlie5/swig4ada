/* File : example.i */

/* The strings of a library as strings of Ada: the binding is generated with '-thicken' (see the builder). */

%module thick_example

%include <std_string.i>
%include <std_wstring.i>
%include <std_string_view.i>

%{
#include "example.h"
%}

%include "example.h"
