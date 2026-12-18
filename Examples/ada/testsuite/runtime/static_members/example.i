/* Static member variables: of each kind of type, constants, and in classes of several kinds. */

%module static_members

%{
#include "example.h"

const Stamp Stamp::first (4);
Stamp       Stamp::spare (5);
const Token Token::none  (6);
Token       Token::pair [2] = { Token (7), Token (8) };
%}

%include "example.h"

%template (int_Pool) Pool<int>;
%template (int_Ledger) Ledger<int>;
%template (Counted_3) Counted<int, long, char>;
%template (short_Rows) Rows<short>;
%template (long_Bins) Bins<long>;
