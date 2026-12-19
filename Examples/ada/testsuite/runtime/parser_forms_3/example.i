/* Forms which upstream's parser refuses: the third list of the GUI's faults, with the functions of which the wrapper did not compile. */

%module parser_forms_3

%{
#include "example.h"
%}

%include "templates.h"

%template (Is_true)         Truth<true>;
%template (Is_false)        Truth<false>;
%template (Number_3)        Number<3>;
%template (Number_5)        Number<5>;
%template (Number_9)        Number<9>;
%template (Number_11)       Number<11>;
%template (Number_12)       Number<12>;

%include "example.h"

%template (Bounds_int)      Bounds<int>;
%template (Bounds_double)   Bounds<double>;
%template (same_int)        same<int>;
%template (Element_of_char) Element_of<char>;
%template (Adds_int)        Adds<int>;
%template (Shifts_int)      Shifts<int>;
%template (Counts_int)      Counts<int>;
%template (Walks_pointer)   Walks<int *>;
%template (taken_up_int)    taken_up<int>;
%template (address_of_int)  address_of<int>;
%template (as_number_int)   as_number<int>;
%template (Shape_int)       Shape<int>;
%template (Shape_constant)  Shape<int (char) const & noexcept (false)>;
%template (Values_3)        Values<1, 2, 3>;
%template (Values_none)     Values<>;
%template (Values_of_int)   Values_of<int, 1, true>;
%template (how_many_2)      how_many<1, 2>;
