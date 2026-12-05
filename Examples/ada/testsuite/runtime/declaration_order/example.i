/* Classes which are used ahead of their definition, and instances which are named after the functions that
   return them. */

%module declaration_order

%include <std_string.i>
%include <std_vector.i>

%template (Counts)        std::vector<int>;     // Ahead of the header, by the name of the typedef which it has.

%{
#include "example.h"
%}

%include "example.h"

%template (PairedInt)     Paired<int>;
%template (WrappedString) Wrapped<std::string>;
%template (WrappedInt)    Wrapped<int>;
%template (BasedInt)      Based<int>;
%template (ClonedInt)     Cloned<int>;
%template (VirtualInt)    Virtual<int>;

%template (Pointf)        space::Point<float>;
%template (Spanf)         space::Span<space::Point<float> >;

%template (Tripled)       Triple<real>;         // Which the header names 'Triplef' too, as 'Triple<float>'.

