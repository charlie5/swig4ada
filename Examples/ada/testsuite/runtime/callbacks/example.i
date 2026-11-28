/* Functions of Ada which C++ calls: through pointer types, structure members and classes. */

%module callbacks

%{
#include "example.h"

static int by_length  (const char* name)   { int n = 0;  while (name [n]) ++n;  return n; }
static int by_initial (const char* name)   { return name [0]; }
%}

%include "example.h"

/* Functions which the interface declares by constants alone, as upstream's callbacks are: one by its own name, which
   is then a function of the binding, and one by another, which is a constant of the access of its function. */

%constant int by_length (const char* name);
%constant int (*BY_INITIAL) (const char* name) = by_initial;
