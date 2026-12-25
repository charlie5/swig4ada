/* Virtual functions whose result is of a class derived from that of the function which they override, where C++
   must adjust that result: each has a place of its own among the virtual functions of its class. */

%module covariant_places

%{
#include "example.h"
%}

%ignore Masked::lit;

%include "example.h"
