/* The module which is imported. */

%module text_readers_base

%include "std_string.i"

%{
#include "base.h"

const char* base_title = "of the module which is imported";
%}

%include "base.h"
