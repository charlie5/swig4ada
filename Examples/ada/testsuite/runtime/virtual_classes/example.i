/* Classes with virtual functions: dispatching in both directions, and the lifetime of objects. */

%module virtual_classes

%{
#include "example.h"
int Shape::count = 0;
int Staged::staged = 0;
int Arena::given   = 0;
int Arena::sized   = 0;
int Arena::lined   = 0;
%}

%ignore Guarded::hidden;     // A virtual function which is not bound keeps its place among the others.

%ignore Hidden;              // A base class which is ignored is still there in the classes which are derived from it.

%rename (added_to) Termed::operator+ (int) const;     // An operator which has a name, where that of its base has none.

%ignore Sketch::outline;     // A pure virtual function which is ignored, and which a derived class defines.

%ignore Bolted::turned;      // An override of a protected function, which is ignored: it has the place of that function.
%ignore Hinged::flank;       // An override of a function of the second base, which is ignored: it has a place of its own.

%include "example.h"

%template (Crated_int) Crated<int>;
%template (Weighed_int) Weighed<int>;
