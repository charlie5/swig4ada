/* A binding to libpng, from its own headers: a library of C whose configuration header chooses its integer types by
   the limits of <limits.h>, which holds what it reads and writes in structures that no header defines, which calls
   functions of the program for each run of bytes, and whose simpler interface works in a structure that the program
   declares. */

%module png

%{
#include <png.h>
%}

%include <sys_types.i>       // 'off_t' and the like.
%include <limits.i>          // 'INT_MAX' and the like, which 'pngconf.h' tests to choose 'png_int_16' and the others.
%include <file.i>            // 'FILE', for the functions which read and write one.

%include <pnglibconf.h>      // What this build of the library has, which the other two test.
%include <pngconf.h>
%include <png.h>
