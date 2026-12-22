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

%template (Kept_needing) Kept_in<Needing>;    // Named after the class which holds one: what is decided of that class does
%template (Kept_int)     Kept_in<int>;        // not depend on the order of the two.

%template (Keyed_holder) Keyed<Key_holder>;   // An instance which names its argument a friend ('friend T;').

%template (Aligned_slot_double) Aligned_slot<double>;     // An instance of a template whose member an attribute aligns.
