/* Static member variables: of each kind of type, constants, and in classes of several kinds. */

%module static_members

%{
#include "example.h"

const Stamp Stamp::first (4);
Stamp       Stamp::spare (5);
Beacon      Beacon::chief (9);
Flare       Flare::last;
thread_local int th_depth = 7;
thread_local int Threaded::tally = 8;

const Token Token::none  (6);
Token       Token::pair [2] = { Token (7), Token (8) };

//  A task of Ada gives its thread a stack for signals, as AddressSanitizer does, which then ends the program as the task ends.
//
extern "C" const char *__asan_default_options ()   { return "use_sigaltstack=0"; }
%}

%ignore Flare::ray;

%include "example.h"

%template (int_Pool) Pool<int>;
%template (int_Ledger) Ledger<int>;
%template (Counted_3) Counted<int, long, char>;
%template (short_Rows) Rows<short>;
%template (long_Bins) Bins<long>;
%template (on_Switch) Switch<true>;
%template (off_Switch) Switch<false>;
%template (Slots_4) Slots<4>;
%template (kept_Block) Block<short, 5>;
%template (loose_Block) Block<short, 5, false>;
%template (deep_Swatch) Swatch<deep, 'c'>;
%template (blue_Vat) dyes::Vat<dyes::Hue::blue>;
%template (Shifted_back) Shifted<-3>;
%template (Fixed_7) Fixed_at<unsigned char, 7>;
%template (Mix_of_2) Mix<int, char>;
%template (Mix_of_none) Mix<>;
%template (count_Cell) Cell<a_Count>;
%template (place_Cell) Cell<a_Place*>;
%template (block_Cell) Cell<Block<short, 5> >;
%template (lamp_on) lamp<true>;
%template (int_held_limit) held_limit<int>;
%template (long_Linked) Linked<long>;
%template (Joined_2) Joined<int, char>;
%template (int_Th_holder) Th_holder<int>;
