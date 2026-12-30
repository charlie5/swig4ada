/* Virtual functions which C++ calls by the table of a further base class: a second base, a third, and the base of a
   second base. A type of Ada replaces the first table of its object alone, so the wrapper makes, in the place of a
   class which overrides such a function, a class of its own that hands each call of a further table on to what the
   first table holds: a type of Ada which is derived from the class then overrides the function for every base. */

%module further_tables

%{
#include "example.h"
%}

%feature ("director") Guided;

%extend Whole
{
  Whole (int from_the_interface)     /* It makes an object of the class itself, which the object of the caller is a copy of. */
  {
    Whole *made = new Whole;

    made->made_by = from_the_interface;
    return made;
  }
}

%include "example.h"
