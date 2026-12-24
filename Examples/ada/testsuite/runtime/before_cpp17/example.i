/* Classes which C++ constructs, in a binding whose wrapper is compiled as C++11. */

%module before_cpp17

%{
#include "example.h"
%}

%include "example.h"

%template (int_Box) Box<int>;
