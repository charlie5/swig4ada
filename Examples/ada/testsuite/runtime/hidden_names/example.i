/* Classes and an enumeration whose name another declaration of their scope hides: each is named with its keyword in
   the wrapper. */

%module hidden_names

%include <std_vector.i>

%{
#include "example.h"
%}

%include "example.h"

// An instance of a template of the library, of a structure whose name a function hides. The code which the library
// file adds to the instance names the structure too.

%template (Points) std::vector<point>;
