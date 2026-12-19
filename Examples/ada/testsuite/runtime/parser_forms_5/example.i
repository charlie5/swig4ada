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
