/* Declarations in namespaces: functions, a structure, an enumeration, and classes with and without virtual functions. */

%module namespaces

%{
#include "example.h"
int geometry::Figure::alive = 0;
namespace hidden { class Part {}; }     // Which SWIG is not shown.
%}

%rename (xl_renamed) plain_c::xl_alone;

%include "example.h"
