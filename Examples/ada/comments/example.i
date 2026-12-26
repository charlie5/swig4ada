/* File : example.i */

/* The comments of a header in its binding: the binding is generated with '-comments', or with '-doxygen' (see the builder). */

%module commented_example

%{
#include "example.h"
%}

%include "example.h"
