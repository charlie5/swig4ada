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

%template (Slot_int)    Slot<int>;            // An instance of a template which is packed, named outside its packing.
%template (Slot_double) Slot<double>;
%template (Loose_int)   Loose_slot<int>;      // And one of a template which is not.

%template (At_slot_double) At_slot<double>;   // An instance of a template which an attribute packs.
