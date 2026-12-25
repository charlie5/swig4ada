/* Strings of C++ with a nul among their characters, each given and read whole as a string of Ada: the case is
   generated with '-thicken'. */

%module whole_string_forms

/* The string of UTF-16 of this module has nothing which is given a count: the interface ignores the constructor which
   takes the number of the characters, the functions which return it and the one which assigns as many. A form then
   makes, reads and sets such a string up to a nul, as it did before a string was carried by its length. */

%ignore std::basic_string<char16_t>::basic_string (const char16_t*, size_t);
%ignore std::basic_string<char16_t>::size;
%ignore std::basic_string<char16_t>::length;
%ignore std::basic_string<char16_t>::assign (const char16_t*, size_t);

%include <std_string.i>
%include <std_wstring.i>
%include <std_u16string.i>

/* A reference to a new string, which the form frees once it has its text. */

%typemap (newfree) std::string &  minted      "delete $1;"
%typemap (newfree) std::wstring & wide_minted "delete $1;"

%newobject minted;
%newobject wide_minted;

%{
#include "example.h"
%}

%include "example.h"
