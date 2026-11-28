/* Directives which change a binding: names, what is bound, and how parameters are passed. */

%module directives

%{
#include "example.h"
int Token::alive = 0;
int Tally::alive = 0;
%}

%rename (new_name)       old_name;
%rename (sample)         Sensor::read;
%rename (less_than)      Sensor::operator<;
%rename (element)        Sensor::operator[];
%rename (negated)        Sensor::operator-;

%ignore                  not_wanted;
%ignore                  Sensor::secret;
%ignore                  Sensor::internal_state;
%ignore                  Reading::hidden_detail;
%ignore                  HIDDEN_LIMIT;

%immutable               Reading::raw;

%apply char * { const unsigned char * };

%newobject               new_text;          // The caller is given a new object, and frees it: 'free_new_text' runs the
%newobject               new_token;         // 'newfree' typemap of its result, which the core has for a 'char*' and
%newobject               Press::print;      // the interface file gives for a 'Token*'.
%newobject               Press::stamp;

%typemap (newfree) Token * "delete $1;"

%refobject               Tally "$this->take ();"     // An object of 'Tally' is counted: a new one is given with a
%unrefobject             Tally "$this->give ();"     // reference for its caller, which 'free_new_tally' gives back.
%newobject               new_tally;

%inline %{
  inline int added_here (int a)   { return a + 100; }
%}

%constant int ANSWER = 42;

/* A typemap of a kind which neither the Ada module nor the core seeks is kept by the core, and changes nothing: the
   Ada type of a C type is worked out from its declaration. (One of the kind 'adatype_new' was taken by the module,
   until 2026-11-29, as naming the Ada type of a C type, and ended the run however it was written: ahead of the
   declaration of the type, after it, or of a type of C itself.) */

%typemap (adatype_new) Span  "interfaces.c.long"

%inline %{
  typedef int   Span;
  typedef short Step;
  inline Span wider (Span s, Step by)   { return s + by; }
%}

%typemap (adatype_new) Step  "interfaces.c.long"
%typemap (adatype_new) float "interfaces.c.double"

%include "example.h"
