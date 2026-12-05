%module hunspell

//  A binding to hunspell, made from its own headers: its class of C++, and beside it its interface of C, whose
//  functions have the names which the core gives the functions of the class.

%include <std_string.i>
%include <std_vector.i>

%{
#include <hunspell/hunspell.hxx>
#include <hunspell/hunspell.h>
%}

//  The lists of words which the class takes and returns.
//
%template (strings) std::vector<std::string>;

%include <hunspell/hunvisapi.h>
%include <hunspell/hunversion.h>
%include <hunspell/w_char.hxx>

//  The characters which a word may hold beside letters, as the class gives them in UTF-16.
//
%template (w_chars) std::vector<w_char>;

%include <hunspell/atypes.hxx>
%include <hunspell/hunspell.hxx>
%include <hunspell/hunspell.h>
