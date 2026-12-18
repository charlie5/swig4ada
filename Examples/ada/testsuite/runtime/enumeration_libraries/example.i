/* A module which includes another library of enumerations than the one which every module has, and imports a module
   which includes the third: whichever is included, a constant reference to an enumeration is a pointer to it. */

%module enumeration_libraries

%import "safe.i"

%include "enumtypeunsafe.swg"

%{
#include "example.h"
%}

%include "example.h"
