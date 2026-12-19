/* Forms which upstream's parser refuses: concepts, packs of 'auto', folds, and the declarators of functions. */

%module parser_forms_5

%{
#include "example.h"
%}

%include "example.h"

%template (size_of_char)     size_of<char>;
%template (wide_size_int)    wide_size<int>;
%template (constrained_int)  constrained<int>;

%template (how_many_none)    how_many<>;
%template (how_many_3)       how_many<int, double, char>;
%template (bytes_of_2)       bytes_of<int, char>;
%template (adds_them_3)      adds_them<int, int, int>;

%template (Numbered_9)       Numbered<9>;
%template (Folded_234)       Folded<2, 3, 4>;

%template (Real_3)           Real_of<3.0>;
%template (Real_25)          Real_of<2.5e1>;
%template (Grams_3)          Grams<int (a_weight.more + 1.0)>;
%template (Cup_int)          Cup<int>;

%constant int    five_more = five_of () + 5;
%constant double half_more = 1.0 + paint::half_of ();
