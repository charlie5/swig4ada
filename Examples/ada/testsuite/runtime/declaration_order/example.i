/* Classes which are used ahead of their definition, and instances which are named after the functions that
   return them. */

%module declaration_order

%include <std_string.i>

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
