/* A binding to expat, from its own headers: a library of C which does all of its work by calling functions of the
   program, each with a pointer which the program gave it, and which takes its storage from functions of the program
   too, where it is given them in a structure. */

%module expat

%{
#include <expat.h>
%}

%include <expat_external.h>     // The types of a character and of a place in the text, which the other is written with.
%include <expat.h>
