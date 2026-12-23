/* The integers of 128 bits of GCC and Clang in C, each a number of its own, taken and returned by value. */

%module wide_integers_c

%{
#include "example.h"

__int128  wc_count = 40;
%}

%include "example.h"
