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

%template (raised_by_3)   raised_by_N<double>;     // Each leaves an argument to its default.
%template (raised_by_7)   raised_by_N<double, 7>;
%template (points_at_int) points_at<int>;
%template (kept_number)   kept_number<int>;         // By the name of the template.
%template (kept_nothing)  kept_number<int, false>;

%template (Tail_none)     Tail_of<>;               // Those ahead of a pack.
%template (Tail_of_two)   Tail_of<long, int, char>;
%template (Row_none)      Row_of<>;

%template (Shelf_with_int) Shelf_with<int>;

%template (Pool_of_8)      Pool_of<8>;
%template (Held_apart_int) Held_apart<int>;
