/* Forms which the grammar of upstream's parser has not. */

%module parser_forms

%{
#include "example.h"

Base  the_base = { 21 };
Base  make_base () { Base b = { 5 };  return b; }

static unsigned const char  the_id [4] = { 250, 251, 252, 253 };
unsigned const char (*get_id ()) [4]  { return &the_id; }

const int  const_extern = 11;

int  labelled = 17;
int  labelled_function (int value)  { return value + labelled; }

int  the_held_one = 23;

double  extern_after_its_type = 2.5;
%}

%include "example.h"

%template (Held_member)   Member_of<Held, int>;
%template (Chosen_int)    Chosen<int>;
%template (Boxed_int)     Boxed<int>;
%template (Boxed_twice)   Boxed<Boxed<int>>;
%template (Number_3)      Number<3>;
%template (Shifted_123)   Shifted<1, 2, 3>;
%template (Plain_member)  Requirement<int Point::*>;
%template (Member_twice)  Requirement<int Point::**>;
%template (No_function)        Function_kind<int>;
%template (A_function)         Function_kind<int (int)>;
%template (A_const_function)   Function_kind<int (int) const>;
%template (A_volatile_one)     Function_kind<double (char) volatile>;
%template ()              Quote::fn<int>;
%template ()              Apply<Quote::fn>;
%template (Quoted)        Apply_quoted<Quote>;
%template (Chain_of_none)   Chain<>;
%template (Chain_of_one)    Chain<int>;
%template (Chain_of_three)  Chain<double, int, char>;
%template (Listed_one)      Listed<int>;
%template (Listed_two)      Listed<int, double>;
%template (Listed_three)    Listed<int, double, char>;
%template (Ranged_2)      Ranged<2>;
%template (Plain_char)    Plain<char>;
%template (Plain_twice)   Plain<Plain<int>>;
%template (Forwards_int)  Forwards<int>;
%template (Member_const)     Requirement<int Point::* const *>;
%template (Member_const_to)  Requirement<int *Point::* const *>;
%template (Doubled_123)    Doubled<1, 2, 3>;
%template (Doubled_less)   Doubled_less<1, 2, 3>;
%template (Squared_123)    Squared<1, 2, 3>;
%template (Grid_2_3)       Grid<2, 3>;
%template (Pointers_to_a)  Pointers_to<Point>;
%template (Holder)         Holds_one<int, &the_held_one>;
%template (of_an_int)      of_a_template<int>;
%template (Pair_reader)    Reader<Pair>;
