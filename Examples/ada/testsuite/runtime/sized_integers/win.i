/* The module which is imported: it includes 'windows.i' of SWIG's library, which declares the typedefs of Windows
   and gives the sized integers the typemaps of the types of C which they are. */

%module sized_integers_win

%include <windows.i>

%{
#include "win.h"
%}

%include "win.h"
