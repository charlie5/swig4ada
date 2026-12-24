/* The types of calls, as 'decltype', 'auto' and 'sizeof' have them. */

%module parser_forms_8

%{
#include "example.h"
%}

%ignore Ten_thousand;     // Which the parser reads all the same.

%rename (minus)   Vec::operator-;
%rename (less)    Vec::operator<;
%rename (call)    Vec::operator();
%rename (element) Vec::operator[];
%rename (times)   Vec::operator*;
%rename (plus)    operator+;

%include "example.h"

%template (meter_Gauge) Gauge<Meter>;
%template (meter_Shadowing) Shadowing<Meter>;
%template (meter_reading_of) reading_of<Meter>;
%template (five_Sized) Sized<5>;
