%module standard_array_functions

%include <std_string.i>

%feature ("director") gauge;

%{
#include "example.h"
%}

%include "example.h"
