/* The integers of 128 bits of GCC and Clang, each a number of its own, taken and returned by value. */

%module wide_integers

%{
#include "example.h"

__int128  wide_count = 40;
%}

%include "example.h"

%template (int128_Holder)  Holder<__int128>;
%template (uint128_Holder) Holder<unsigned __int128>;
