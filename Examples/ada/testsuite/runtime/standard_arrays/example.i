%module standard_arrays

%include <std_string.i>

%{
#include "example.h"
%}

%include "example.h"

%template (sized_3) sized<3>;
