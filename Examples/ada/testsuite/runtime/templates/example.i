/* Templates which the library defines: functions, a structure, a class with a default argument, and a virtual class. */

%module templates

%{
#include "derived.h"
%}

%include "example.h"

%template (largest_int)    largest<int>;
%template (largest_double) largest<double>;

%template (int_Pair)       Pair<int>;
%template (double_Pair)    Pair<double>;

%template (int_Ring)       Ring<int>;
%template (long_Ring_8)    Ring<long, 8>;

%template (int_Source)     Source<int>;

%template (whole_Tracked)  Tracked<Whole>;

%extend Sorter { %template (In_int) In<int>;   %template (In_long) In<long>;   %template (End) End<int>; }

%include "derived.h"     // After the instance of the template which it uses as a base class.

%template (Backing_none)  Backing<>;          // With no argument, each with its defaults.
%template (Chest_of_int)  Chest_of<>;
