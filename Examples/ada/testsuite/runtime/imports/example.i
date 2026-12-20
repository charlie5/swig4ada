/* A module which imports another: it uses its types, and derives from one of its classes. */

%module imports

/* An extension which is written ahead of the import of its class: the core keeps it until the class is declared. */

%extend Tag {
  int prior_id ()                   { return $self->id - 1; }
}

%import "base.i"

/* A header which is imported with no module name: its types are bound with this module, in full. */

%import "plain.h"

%ignore Donkey::speed;

%feature ("compactdefaultargs") spanned;     // Whose defaults are then those of its parameters in Ada.

%{
#include "example.h"

static int  Animal_reach_get (Animal* a)          { return a->legs * 10; }
static void Animal_reach_set (Animal* a, int r)   { a->legs = r / 10; }
%}

%include "example.h"

/* Members which this module adds to classes of the imported one. The package of such a class is the other module's,
   so each function and variable is a function of this module, which takes the object, and a static constant is a
   constant of this module; a constructor, which no function of another package can stand for, is left out with a
   warning. */

%extend Animal {
  int        legs_twice ()          { return 2 * $self->legs; }
  int        more_legs (int count)  { return $self->legs + count; }
  static int kinds ()               { return 3; }
  int        reach;
  static const int most_legs = 100;
}

%extend Tag {
  Tag (int a, int b)                { return new Tag (a + b); }
  int next_id ()                    { return $self->id + 1; }
}
