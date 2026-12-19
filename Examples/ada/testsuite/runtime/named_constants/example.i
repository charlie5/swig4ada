/* Constants which name what several scopes declare by one name. */

%module named_constants

%{
#include "example.h"
%}

%include "example.h"

%template (Box_3) Box<3>;
%template (Box_4) Box<4>;
