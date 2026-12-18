/* The sized integers of Microsoft's compilers, in a module which does not include 'windows.i' (the library of Ada
   gives them their typemaps), and which imports one that does. */

%module sized_integers

%import "win.i"

%{
#include "example.h"

__int64  tally = 40;
%}

%include "example.h"
