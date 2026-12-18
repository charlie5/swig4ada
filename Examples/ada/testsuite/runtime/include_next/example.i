/* Headers of one name in several folders of the search path, each of which includes the next of its name
   ('#include_next', of GNU C), generated with '-includeall'. */

%module include_next

%{
#include "example.h"
%}

%include "example.h"
