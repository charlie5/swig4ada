/* Arrays of C which have the length of their value. */

%module value_lengths_c

%{
#include "example.h"

int elsewhere [] = { 1, 2, 3, 4 };     /* The array which the header declares with no length and no value. */
%}

%include "example.h"
