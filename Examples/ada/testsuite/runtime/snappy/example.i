/* A binding to snappy, from its three headers of C++ and its header of C: functions which compress from and into the
   buffers of their caller and a string of the library, the same through a source and a sink which the caller gives,
   classes with virtual functions of which a program may declare its own, and the functions of C beside them. */

%module snappy

%include <std_string.i>
%include <stdint.i>

%{
#include <snappy-stubs-public.h>
#include <snappy.h>
#include <snappy-sinksource.h>
#include <snappy-c.h>
%}

%include <snappy-stubs-public.h>
%include <snappy.h>
%include <snappy-sinksource.h>
%include <snappy-c.h>
