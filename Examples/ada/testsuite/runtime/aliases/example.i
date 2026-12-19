/* An instance of an alias of a template, which is the type that the alias stands for. */

%module aliases

%{
#include "example.h"

Crate<int>  a_crate (41);
Same<int>   a_number = 42;
%}

%include "templates.h"

%template (Box_int)        Box<int>;
%template (Box_short)      Box<short>;
%template (Box_box)        Box<Box<short> >;
%template (Number_2)       Number<2>;
%template (Number_3)       Number<3>;
%template (Number_7)       Number<7>;
%template (Pair_char_int)  Pair<char, int>;
%template (Pair_int_at)    Pair<int, int *>;
%template (Pair_shorts)    Pair<short, short>;
%template (Pair_inner)     Pair<Box<int>, Pair<short, short> >;
%template (Array_6)        Array<int, 6>;
%template (Array_2)        Array<int, 2>;
%template (Sum_2_3)        Sum<2, 3>;
%template (Sum_none)       Sum<>;
%template (Kinds_at)       Kinds<char *, double *>;
%template (Kinds_3)        Kinds<char, short, int>;
%template (Shape_int)      Shape<int>;
%template (Traits_int)     Traits<int>;

%template (Chest_int)      Chest<int>;          // Named by the alias, where 'Drawer<int>' is not.

%extend Crate<int> { int extra () { return $self->held + 9; } }

%include "example.h"

%template (Stack_2)        Stack<int, 2>;
%template (Follows_1)      Follows<1>;
%template (Steps_1_2)      Steps<1, 2>;
%template (fill)           fill<int>;
%template (Is_int)         Is_a_crate<int>;
%template (Is_crate)       Is_a_crate<Box<short> >;
%template (Held_crate)     Held<Crate>;
%template (Allocator_int)  Allocator<int>;
%template (Owner_int)      Owner<Allocator<int> >;
%template (Pair_marked)    Pair<plane::Point, Point>;

%inline %{
inline int chest (Chest<int> *it)   { return it->both (); }
%}
