/* Constants which name what several scopes declare by one name. */

%module named_constants

%{
#include "example.h"
%}

%include "example.h"

%template (Box_3) Box<3>;
%template (Box_4) Box<4>;

// Two constants of the interface of one name, in two namespaces, and one which has the same value in each.

namespace near_one { %constant int LIMIT_OF = 1;   %constant int SAME_IN_BOTH = 7; }
namespace far_one  { %constant int LIMIT_OF = 2;   %constant int SAME_IN_BOTH = 7; }
