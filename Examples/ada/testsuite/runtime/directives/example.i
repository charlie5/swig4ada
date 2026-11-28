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

%include "example.h"
