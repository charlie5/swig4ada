%module standard_numbers

%include <sys_types.i>     // 'time_t', which the header names in 'std'.

%{
#include "example.h"
%}

%include "example.h"
