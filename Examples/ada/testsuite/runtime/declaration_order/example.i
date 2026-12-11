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

%template (Holder_1)      Held< ::Seat_1 >;     // With the mark of the outermost scope within it, or with none: the header
%template (Holder_2)      Held<Seat_2>;         // uses each ahead of these lines, and what follows uses each otherwise.
%template (Holder_3)      Held< ::Seat_3 >;
%template (Holder_4)      Held< ::Seat_4 >;

%inline %{
inline int   seat_of_1 (::Held< ::Seat_1 > held)          { return held.v.v; }
inline int   seat_of_2 (const Held<Seat_2>& held)         { return held.v.v; }
inline int   seat_of_3 (const ::Held< ::Seat_3 >* held)   { return held->v.v; }
inline int   seat_of_4 (Held<Seat_4> held)                { return held.v.v; }
%}

