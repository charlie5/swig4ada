/* The arguments of a template which are values: each instance is found, whatever way its arguments are written in. */

%module template_arguments

%{
#include "example.h"
%}

/* A directive stands ahead of the template, and may write an argument otherwise than the instance is asked for. */

%rename (extent) Row<double, 3 * 2>::length;
%ignore          Row<double, SIX * 1>::spare;
%rename (truth)  Flag<1>::get;
%rename (which_of_six) which (Row<double, 1 + 5> *);
%typemap (in) Row<double, 5 + 1> *by_typemap "$1 = $input ? ($1_ltype) $input : six_1 ();"

%extend Row<double, 2 * 3>
{
  double last () { return $self->cells [5]; }
}

%include "blocks.h"

%template (Row_6)      Row<double, 6>;
%template (Row_8)      Row<double, 2 * 4>;
%template (Row_2_of_6) Row<Row<double, 6>, 2>;

%template (Num_3_back) Num<-3>;
%template (Num_1_back) Num<-1>;
%template (Num_1)      Num<1>;
%template (Num_2)      Num<2>;
%template (Num_3)      Num<3>;
%template (Num_4)      Num<4>;
%template (Num_5)      Num<5>;
%template (Num_8)      Num<8>;
%template (Num_9)      Num<9>;
%template (Num_16)     Num<16>;

%template (Flag_on)    Flag<1>;
%template (Flag_off)   Flag<false>;
%template (Size_3)     Size<3>;
%template (Count_3)    Count<3>;
%template (Mark_b)     Mark<'b'>;
%template (Fixed_on)   Fixed<bool, true>;
%template (Fixed_6)    Fixed<short, 6>;
%template (Any_int)      Any<3>;
%template (Any_unsigned) Any<3u>;
%template (Any_long)     Any<3ul>;
%template (Any_bool)     Any<true>;
%template (Dye_green)  Dye<Green>;
%template (Pack_3)     Pack<1, 2, 3>;

%template (Kind_4)     Kind<int, 8 / 2>;
%template (Kind_5)     Kind<int, 5>;
%template (Kind_8)     Kind<char, 8>;
%template (Span_3)     Span<3>;

%template (Mat_2_3)    Mat<double, 2, 3>;
%template (Mat_3_2)    Mat<double, 1 + 2, TWO>;
%template (Offset_2)   Offset<-2>;
%template (Pick_9)     Pick<9, false>;
%template (its_own_3)  of_its_own<3>;
%template (doubled_4)  doubled<4>;

%include "example.h"

%template (Bin_of_8)   apart::Bin<double>;

%inline
%{
  double last_by_typemap (Row<double, 6> *by_typemap) { return by_typemap->cells [5]; }
%}
