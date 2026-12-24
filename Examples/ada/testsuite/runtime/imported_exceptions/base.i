/* The module which is imported. */

%module exceptions_base

%include <std_except.i>

%{
#include "base.h"
%}

%exceptionclass lower::Marked;
%catches (lower::Caught) lower::throw_caught;

%include "base.h"
