/* Classes of which C++ refuses a 'delete', for the 'operator delete' which each declares or inherits, and classes
   beside them which may be deleted; and classes with a base class which the header keeps from SWIG, of which the
   compiler says, in the wrapper, whether an object may be deleted. */

%module refused_deletes

%{
#include "example.h"
%}

%ignore count_of;       // Each returns a reference to a number, which the tester has no use for.
%ignore size_given;
%ignore the_pool;
%ignore pool_take;

%newobject make_chip;      // Of a class which C++ refuses to delete: nothing frees the result.
%newobject make_mixed;     // Of one which may be deleted: 'free_make_mixed' deletes it.

%newobject make_below_pooled;     // Of a class which a base that is not shown keeps from being deleted: what frees the result frees nothing.
%newobject make_below_plain;      // Of one with such a base which may be deleted: 'free_make_below_plain' deletes it.

%extend Lent
{
  ~Lent ()   { lent_back ($self); }
}

%extend Kept
{
  ~Kept ()   { kept_back ($self); }
}

%include "example.h"
