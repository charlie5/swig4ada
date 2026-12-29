/* A function which is declared a second time, with a type of it written otherwise: it is bound once, and nothing is said. */

%module second_declarations

%{
#include "example.h"
%}

%include "example.h"
