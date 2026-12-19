/* Constants and enumerations of every kind. */

%module constants

%{
#include "example.h"
%}

%include "example.h"

%template (vn_size_of_short) vn_size <short>;
%template (vn_held_int)      vn_held <int>;
