/* A binding to snappy which is generated with '-thicken': what the library compresses and expands is given and read
   as strings of Ada, bytes with nuls among them, by the forms of its functions. The headers are those of the case
   'snappy', which binds the same library without the option. */

%module snappy_thick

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
