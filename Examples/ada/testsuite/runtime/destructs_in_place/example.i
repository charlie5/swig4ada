/* Classes with a table of virtual functions whose destructor is not virtual, of which 'destruct' frees nothing, and
   classes whose destructor is virtual, of which it frees. */

%module destructs_in_place

%{
#include "example.h"
%}

%ignore count_of;     // It returns a reference to a number, which the tester has no use for.

%include "example.h"

%template (Boxed_int) Boxed<int>;
