/* What the fourth list of the GUI's faults holds: runs which did not end, forms which the parser refused, and wrappers and specs which
   did not compile. */

%module parser_forms_4

%{
#include "example.h"
int Letters::Y = 4;
void *Pooled::operator new (std::size_t)  { return 0; }
void *Pools::operator new[] (std::size_t) { return 0; }
%}

%rename (to_Truth)   operator bool;
%rename (to_Text)    operator const char *;
%rename (to_Address) operator int *;
%rename (to_Number)  operator int;
%rename (to_Number)  operator T;

/* Ada knows 'hidden::Float' by its address alone, so a function which returns one gives that of an object of its own. */

%typemap (ctype)  hidden::Float   "hidden::Float *"
%typemap (out)    hidden::Float   %{ $result = new hidden::Float ((const hidden::Float &) $1); %}

%include "example.h"

%template (contains_Row)   contains<Row>;
%template (Asked_pooled)   Asked<Pooled>;
%template (Asked_pools)    Asked<Pools>;
%template (Sequence_of_8)  Sequence<Traits, Step, Step, Step, Step, Step, Step, Step, Step, Step>;

%template (Call_rvalue)    Call<int () &&>;
%template (Call_lvalue)    Call<int () &>;
%template (Call_constant)  Call<int () const &>;
%template (Call_by_rvalue) Call<int (&&) ()>;
%template (Call_by_lvalue) Call<int (&) ()>;
%template (Call_silent)    Call<int (int) && noexcept>;
