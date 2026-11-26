/* A binding to C: structures, a union, arrays, strings, callbacks and variables. */

%module c_library

%{
#include "example.h"
%}

%include "example.h"

/* A default argument, which C gives in the interface file alone: in Ada it is the default of the parameter, a literal of
   an enumeration and a number. */

%{
static int state_number (State s, int offset) { return (int) s + offset; }
%}

int state_number (State s = RUNNING, int offset = 0);
