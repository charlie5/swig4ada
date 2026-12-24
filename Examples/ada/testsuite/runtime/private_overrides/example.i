/* Virtual functions which a class overrides by ones that are private or protected, of a wrapper which is compiled with access closed. */

%module private_overrides

%{
#include "example.h"
%}

%ignore Lamp::tone (int);     // The one which is not constant.

%include "example.h"
