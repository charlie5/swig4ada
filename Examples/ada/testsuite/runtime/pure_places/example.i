/* Pure virtual functions whose place is held, as Ada cannot define them. The place holder of each is abstract, so
   that the compiler refuses a type of Ada which is derived from the class and would be made an object of
   ('refused', which the launcher has it refuse), and a class which defines the function overrides the place
   holder by one which is not abstract, so that a type of Ada which is derived from that class is asked for
   nothing, and has the definition of C++ ('Places').

   And pure virtual functions of a second base class, which C++ calls by the table of that base: the class which is
   abstract by one, and does not declare it again, has no construction function, with warning 861, so that the
   compiler refuses a type of Ada which is derived from it ('underivable'). One which declares the function pure
   again has a place for it in its own table, which a type of Ada defines: the wrapper hands the call of the second
   base on to that ('Anew' of 'Places'; the case 'further_tables' has the rest of it). */

%module pure_places

%{
#include "example.h"
%}

class Cell;
class Report;

%feature ("director") Scale;
%feature ("director") Gauge;

%ignore Hider::hidden;
%ignore Half_unseen::hidden;

%include "example.h"
