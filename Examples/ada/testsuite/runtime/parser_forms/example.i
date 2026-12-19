/* Forms which the grammar of upstream's parser has not. */

%module parser_forms

%{
#include "example.h"

Base  the_base = { 21 };
Base  make_base () { Base b = { 5 };  return b; }
%}

%include "example.h"

%template (Held_member)   Member_of<Held, int>;
%template (Chosen_int)    Chosen<int>;
%template (Boxed_int)     Boxed<int>;
%template (Boxed_twice)   Boxed<Boxed<int>>;
%template (Number_3)      Number<3>;
%template (Shifted_123)   Shifted<1, 2, 3>;
%template (Plain_member)  Requirement<int Point::*>;
%template (Member_twice)  Requirement<int Point::**>;
%template (No_function)        Function_kind<int>;
%template (A_function)         Function_kind<int (int)>;
%template (A_const_function)   Function_kind<int (int) const>;
%template (A_volatile_one)     Function_kind<double (char) volatile>;
%template ()              Quote::fn<int>;
%template ()              Apply<Quote::fn>;
%template (Quoted)        Apply_quoted<Quote>;
