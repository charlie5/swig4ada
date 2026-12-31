/* Forms which upstream's parser refuses: the second list of the GUI's faults. */

%module parser_forms_2

%{
#include "example.h"

Says_so  says (int)               { return Says_so (); }
int      no_value (Place place)   { return place.x; }
int      nor_this (Place *place, int value)     { return place->y + value; }

static int * (Place::*the_member) = &Place::to;
int * (Place::**the_members)      = &the_member;
void set_the_member (int * (Place::**which))            { the_members = which; }
int * (Place::* const *the_other_member (int which))    { return &the_member; }

Wrapped<decltype (a_pointer<int ()> ())> *the_wrapped ()  { return 0; }
%}

%include "templates.h"

%template ()              Choice<true, char, double>;
%template ()              Choice<false, char, double>;
%template (Is_true)       Truth<true>;
%template (Is_false)      Truth<false>;
%template (Number_7)      Number<7>;
%template (Number_less_8) Number<-8>;
%template (Number_3)      Number<3>;
%template (Number_9)      Number<9>;
%template (Kinds_function)  Kinds<int (int)>;
%template (Kinds_functions) Kinds<int (int), int (Place)>;

%include "example.h"

%template (Three_below)   Below_four<3>;
%template (Five_below)    Below_four<5>;
%template (Char_small)    Is_small<char>;
%template (Int_small)     Is_small<int>;
%template (Nests_char)    Nests_one<char>;
%template (Nests_int)     Nests_one<int>;
%template (Default_char)  By_default<char>;
%template (Default_int)   By_default<int>;
%template (Doubled_123)   Doubled<1, 2, 3>;
%template (Functions_2)   Functions<int, char>;
%template (Functions_of_2)  Functions_of<int, Place>;
%template (Pointer_int)   Has_a_pointer<int>;
%template (One_to_int)    Has_one_to_int<>;
%template (Reference_int) Has_a_reference<int>;
%template (More_int)      Has_more<int>;
%template (Function_int)  Has_a_function<int>;
%template (Callback_int)  Has_a_callback<int>;
%template (Null_int)      Has_a_null<int>;
%template (Getter_int)    Getter<int Place::*>;
%template (One_template)  Templates<Plain>;
%template (Templates_3)   Templates<Plain, Kind, Is_small>;
%template (by_a_tag)      by_a_member<Lane_tag>;
