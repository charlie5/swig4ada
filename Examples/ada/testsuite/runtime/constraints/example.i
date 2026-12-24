/* The constraints of the members of an instance of a class template, weighed where the module works them out. */

%module constraints

%{
#include "example.h"
%}

%include "example.h"

%template (normal_Hook) links::Hook<links::normal_link>;
%template (safe_Hook)   links::Hook<links::safe_link>;
%template (auto_Hook)   links::Hook<links::auto_unlink>;

%template (normal_Lone) links::Lone<links::normal_link>;
%template (safe_Lone)   links::Lone<links::safe_link>;
