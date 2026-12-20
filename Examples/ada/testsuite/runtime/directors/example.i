/* Directors: virtual functions which Ada cannot call through the vtable, overridden in Ada. */

%module directors

%include <std_string.i>

%include <swigmove.i>

%feature ("director") Speaker;
%feature ("director") Voice;
%feature ("director") Talker;
%feature ("director") Joiner;
%feature ("director") Hider;
%feature ("director") Chime;
%feature ("director") Bell;
%feature ("director") lodge::Lodger;
%feature ("director") lodge::Tenant;

// A parcel which is passed by value is moved, as it cannot be copied: its class says so, and nothing is said here.
%rename (times)   Joiner::operator*;
%rename (as_text) Joiner::operator std::string;

%{
#include "example.h"
%}

%include "example.h"

%extend Joiner
{
  Joiner (int start)     // A constructor which is no member of the class.
  {
    Joiner* made = new Joiner;
    made->count  = start;
    return made;
  }
}
