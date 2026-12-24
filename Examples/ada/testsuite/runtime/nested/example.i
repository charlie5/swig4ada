/* Declarations which are nested in a class: an enumeration, typedefs, a constant, a structure and a class. */

%module nested

%{
#include "example.h"
%}

// A nested class is bound as a class of the module, beside the class which holds it. Nothing asks for that here.

// A conversion operator is bound where it is given a name. This one is to a type which is written from the outermost
// scope, and is named as it is written.

%rename (as_reading)   Dial::operator ::Reading;

// Two classes which are ignored, each of which holds a class of one name, which is bound.

%ignore geo::Hidden_a;
%ignore geo::d::Hidden_b;

%include "example.h"

// A list of a structure which is nested in a class, and has a member of an enumeration of it.

%template (Events) Listing<Timeline::Event>;
