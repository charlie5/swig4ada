%module standard_array_typedefs

%feature ("director") gauge;

%{
#include "example.h"

const colour::raw  colour::unit = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0};
lib::triple        gauge::unit  = {1.0, 0.0, 0.0};
lib::triple        shared       = {4.0, 5.0, 6.0};
lib::pair_of       shared_pair  = {{ {{1.0, 2.0, 3.0}}, {{4.0, 5.0, 6.0}} }};
%}

%include "example.h"

%template (int_shelf) shelf<int, 4>;
