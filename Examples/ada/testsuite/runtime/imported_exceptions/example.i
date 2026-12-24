/* A module which imports another, generated with '-cpp-exceptions': the exceptions of the classes of the other
   module are those of that module's binding, as its own run wrote them. */

%module imported_exceptions

%import "base.i"

%{
#include "example.h"
%}

%exceptionclass upper::Own;
%exceptionclass upper::Marked_here;

/* Of a class of the other module, which says nothing of it: the class has no exception, as its package is that
   module's, and the tool says so. */

%catches (lower::Unmarked) upper::throw_the_unmarked;

/* Of classes of the other module which that one says are thrown: nothing is said. */

%catches (lower::Marked) upper::throw_the_marked;
%catches (lower::Caught) upper::throw_the_caught;

%include "example.h"
