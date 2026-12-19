/* -----------------------------------------------------------------------------
 * std_string.i
 *
 * std::string for Ada, which is the type 'std_String' of the support package
 * 'swig.std_Strings'. This file makes the type known, and asks for the functions
 * which that package imports to be added to the wrapper.
 * ----------------------------------------------------------------------------- */

// The functions are a fragment of 'ada.swg', as a spec may need them where this file is not included.
//
%fragment ("SwigAdaStdString");

// A member variable of the type is read and set by a reference to it, as every language has it, which the functions
// of '%attributestring' (attribute.i) take and return.
//
// It has a default constructor, so that no object of it needs the value wrapper, as one of a class which is declared alone does.
//
namespace std {
  %naturalvar     string;
  %novaluewrapper string;

  class string;
}

// A string which is thrown is recorded as a pending exception with its own text, as the other languages give it.
//
%typemap (throws)                       std::string,  const std::string &
%{
  SWIG_AdaThrowException (SWIG_AdaException, $1.c_str ());
%}
