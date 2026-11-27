/* Unions, bit-fields and structures within structures. */

%module layouts

%{
#include "example.h"
%}

%ignore Sensor::apart_1;     // Members which a macro declares on one line.
%ignore Sensor::apart_2;
%ignore Sensor::apart_3;
%ignore Packed::unseen;
%ignore Paired::one;         // Declarators of one declaration.
%ignore Paired::three;
%ignore Paired::four;

%include "example.h"
