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

%include "example.h"

%template (Crated_int) Crated<int>;
