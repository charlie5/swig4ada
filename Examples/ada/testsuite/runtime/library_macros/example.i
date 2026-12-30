/* A header which asks what the C++ library of the compiler has, by the macros of that library ('__cpp_lib_...'), and
   which library it is, by that library's own ('__GLIBCXX__', '_GLIBCXX_RELEASE'): the tool says both where it is told
   that GCC compiles the wrapper ('-compiler-macros'). */

%module library_macros

%{
#include <any>
#include "example.h"
%}

/* The block above includes a header of the library ahead of the one which is bound. The preprocessor is not shown
   what a block holds, so the interface says it. */

#pragma SWIG included=<any>

%include "example.h"
