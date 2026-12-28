/* Classes whose own 'operator new' or 'operator delete' a wrapper may not use, each taken and returned by value, with
   classes of which the tool does not see either operator, as a base class is kept from SWIG, and classes which are
   held as they were. */

%module held_in_place

%{
#include "example.h"
%}

%ignore count_of;           // It returns a reference to a number, which the tester has no use for.
%ignore note_the_place;

/* 'new_Item' and 'delete' of a class whose base is not shown ask the compiler whether C++ lets an object be made and
   deleted, and with access opened, as a wrapper is compiled, it does by operators which are not public; those of this
   base are never defined, so neither function would link. The interface file of such a class leaves both out. */

%ignore        Under_stack_only::Under_stack_only;
%nodefaultdtor Under_stack_only;

%include "example.h"

%template (Boxed_int) Boxed <int>;
