/* C++ exceptions which reach Ada as exceptions of Ada: the case is generated with '-cpp-exceptions'. */

%module native_exceptions

%include <std_except.i>     // The standard exceptions, each a class which is thrown.
%include <std_vector.i>

%{
#include "example.h"
%}

//  The classes which are thrown, where neither a base nor a function says so.
//
%exceptionclass Status;
%exceptionclass Carrier <int>;
%exceptionclass Machine::Fault;
%exceptionclass Located;
%exceptionclass Coded;

//  Those which Ada throws, and those of which it cannot, as C++ makes no copy of an object of them.
//
%exceptionclass Tally;
%exceptionclass Sealed;
%exceptionclass Shapeless;
%exceptionclass Holder;
%exceptionclass Kept;
%exceptionclass Rooted;

//  A class whose virtual function Ada overrides through a director, and throws from.
//
%feature ("director") Weigher;

//  A class which is derived from one that is thrown, and is said not to be.
//
%noexceptionclass Misuse;

//  Functions which are said to throw: there is no 'try' about the call, and the class of the second is one which
//  is thrown for that alone.
//
%catches (std::runtime_error) checked_divide;
%catches (Oddity)             throw_oddity;
%catches (int)                throw_an_integer;

//  Errors which the wrapper reports, which are thrown too.
//
%contract small_number (int value) {
require:
  value < 10;
}

%exception risky {
  try {
    $action
  } catch (const std::exception& the_Exception) {
    SWIG_exception (SWIG_IndexError, the_Exception.what ());
  }
}

%include "example.h"

%template (int_Carrier) Carrier <int>;
%template (int_Vector)  std::vector <int>;

//  An instance which is thrown and whose type information the tool cannot name: it has no exception of Ada.
//
%exceptionclass Carrier <std::vector <int> >;
%template (vector_Carrier) Carrier <std::vector <int> >;
