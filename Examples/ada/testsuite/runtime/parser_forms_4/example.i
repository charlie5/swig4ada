/* What the fourth list of the GUI's faults holds: runs which did not end, forms which the parser refused, and wrappers and specs which
   did not compile. */

%module parser_forms_4

%{
#include "example.h"
int Letters::Y = 4;
int (Gauge::*const Gauge::reads)  () const = &Gauge::read;
int (Gauge::*const Gauge::resets) ()       = &Gauge::reset;
void *Pooled::operator new (std::size_t)  { return 0; }
void *Pools::operator new[] (std::size_t) { return 0; }

namespace alone {
  class Token { public: Token (int n) : number (n) {} ~Token () { number = 0; } int number; double more [4]; };

  Token  Maker::made   (int n) const     { return Token (n); }
  Token  Doubler::made (int n) const     { return Token (n * 2); }
  Maker *new_maker     (bool doubles)    { if (doubles) return new Doubler; return new Maker; }
  int    number_of     (const Token *t)  { return t->number; }
  void   let_it_go     (Token *t)        { delete t; }
}
%}

%rename (to_Truth)   operator bool;
%rename (to_Text)    operator const char *;
%rename (to_Address) operator int *;
%rename (to_Number)  operator int;
%rename (to_Number)  operator T;

/* Ada knows 'hidden::Float' by its address alone, so a function which returns one gives that of an object of its own. */

%typemap (ctype)  hidden::Float   "hidden::Float *"
%typemap (out)    hidden::Float   %{ $result = new hidden::Float ((const hidden::Float &) $1); %}

%typemap (ctype)  alone::Token    "alone::Token *"
%typemap (out)    alone::Token    %{ $result = new alone::Token ((const alone::Token &) $1); %}

/* A handle: the compiler is not given this declaration, and has 'Cell' as a pointer. */

class Cell;

%rename (called_with) listed::Second::operator();
%rename (called_with) listed::Both::operator();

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

%template (Third_int)      listed::Third<int>;
%template (Holder_int)     listed::Holder<int>;

%template (sum_after_Crumb)    sum_after<Crumb>;
%template (sum_before_Crumb)   sum_before<Crumb>;
%template (at_the_first_int)   at_the_first<int>;
%template (held_so_int)        held_so<int>;
%template (both_sides_int)     both_sides<int>;
%template (counted_so_int)     counted_so<int>;
%template (counted_both_int)   counted_both<int, int>;
%template (Fixed_at_6)         Fixed_at<6>;

%extend Scale {
  %template (times_int) times<int>;
  %template (less_int)  less<int>;
}
