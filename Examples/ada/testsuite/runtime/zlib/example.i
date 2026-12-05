/* A binding to zlib, from its own headers: a library of C which reads from and writes into the buffers of its caller,
   through a structure whose members point into them, and which calls functions of the program for what it reads and
   what it writes. */

%module zlib

%{
#include <zlib.h>
%}

%include <sys_types.i>       // 'off_t', which the header takes the places in a file to be.

%include <zconf.h>
%include <zlib.h>
