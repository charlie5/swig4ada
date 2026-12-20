/* Members whose type the interface does not show, and whose size is known: each keeps its storage. */

%module kept_storage

%{
#include "example.h"
%}

%include "example.h"
