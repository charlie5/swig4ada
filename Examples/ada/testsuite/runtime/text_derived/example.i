/* The members which a class adds to its base, and those which a smart pointer reaches, each read and set as a
   string of Ada from the member itself: the form of the function which reads one reads no more than the member
   has, and the procedure which sets one raises for a string which is too long. The case is generated with
   '-thicken'. */

%module text_derived

%include "std_string.i"
%include "std_wstring.i"
%include "std_u16string.i"
%include "std_string_view.i"

/* What the interface says is not to be set is read, and has no such procedure. */

%immutable Pupil::locked;
%immutable Pupil::kept;

%{
#include "example.h"
%}

%include "example.h"
