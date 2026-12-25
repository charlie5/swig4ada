/* The variables and the members which hold the characters of a string themselves, each set to a string of Ada by a
   procedure 'set_<name>': one of the package 'Text' for a variable and for a component of a record, and one beside
   the function which reaches a member that the record has no component for. The case is generated with
   '-thicken'. */

%module text_setters

%include "std_string.i"
%include "std_wstring.i"
%include "std_u16string.i"
%include "std_string_view.i"

/* What the interface says is not to be set is read, and has no such procedure. */

%immutable locked;
%immutable kept;
%immutable Person::locked;
%immutable Sealed::locked;

%{
#include "example.h"
%}

%include "example.h"
