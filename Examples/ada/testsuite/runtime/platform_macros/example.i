/* A header which lays out its types by the macros of the platform, which the tool defines where it is asked to ('-platform-macros'). */

%module platform_macros

%{
#include "example.h"
%}

%include "example.h"
