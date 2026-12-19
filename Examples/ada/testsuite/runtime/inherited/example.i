/* What a class has from its base classes: constructors which it inherits, places in the vtable which a base holds,
   and the packages which a base and what it names need of each other. */

%module inherited

%{
#include "example.h"
%}

%rename (to_tint)  operator paint_box::Tint;
%rename (to_level) operator int;

%include "example.h"
