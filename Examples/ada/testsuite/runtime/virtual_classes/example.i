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

%ignore Metered::reading;    // The definitions of pure virtual functions which are bound: each class is one which C++ constructs.
%ignore Metered::ranged;
%ignore Finished::reading;
%ignore Finished::ranged;

%ignore Closed::~Closed;     // The destructor of a class whose base declares its own pure: its places are held.
%ignore Lashed::~Lashed;     // The destructor of a class whose base has a virtual one: that of the class below overrides it.

%ignore Screened;            // Base classes which are ignored, and whose virtual functions the classes below override
%ignore Wefted;              // with no 'virtual': each override is a primitive, at the place which C++ gives it.
%ignore Carded;
%ignore Combed;

%ignore Planked::~Planked;   // A destructor which is virtual by a second base alone: its places are held, ahead of 'plank'.
%nodefaultdtor Ribbed;       // A class which is given no destructor: the places of the compiler's are held, after 'rib'.

%feature ("notabstract") Brimmed;                // Its definition of 'fill' is not shown: the interface says that it has one.
%warnfilter (SWIGWARN_TYPE_ABSTRACT) Brimmed;

%ignore Hooded::glow;        // Functions which override those of a base: the package of the class overrides them in its private part.
%rename ("%s") Relit::glow;  // (It ignores that of each class below too, but for one which is named again.)
%ignore Hooded::spread;
%ignore Snuffed::glow;
%ignore Smoky::ember;
%ignore Unnamed_one::glow;

%include "example.h"

%extend Spanned { int reach () { return 20 + $self->width; } }     // A function of the name of a virtual one of its base, which it hides.

%template (Crated_int) Crated<int>;
%template (Weighed_int) Weighed<int>;
