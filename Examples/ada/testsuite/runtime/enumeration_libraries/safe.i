/* The module which is imported: its enumerations are bound with the library of enumerations 'enumtypesafe.swg'. */

%module enumeration_libraries_safe

%include "enumtypesafe.swg"

%{
#include "safe.h"
%}

%include "safe.h"
