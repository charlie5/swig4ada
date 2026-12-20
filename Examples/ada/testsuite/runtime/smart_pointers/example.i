/* A smart pointer: the functions of the class it points to are reached through it. */

%module smart_pointers

%{
#include "example.h"
int Engine::alive = 0;
%}

%rename (assign)      Price::operator=;
%rename (assign_int)  Amount::operator=;
%rename (same)        Amount::operator==;

%ignore Pilot::skipped;
%ignore WatchedPtr::hidden;

%include "example.h"

%extend Amount { %template (assign_double) operator =<double>;  %template (same_int) operator ==<int>; }

%extend Gauge { int doubled; }

%{
static int  Gauge_doubled_get (Gauge* g)          { return g->level * 2; }
static void Gauge_doubled_set (Gauge* g, int v)   { g->level = v / 2; }
%}
