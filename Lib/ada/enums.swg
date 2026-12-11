// -----------------------------------------------------------------------------
// Include this file in order for C/C++ enums to be wrapped by proper Ada enums.
// Note that the PINVOKE layer handles the enum as an int.
// -----------------------------------------------------------------------------


// const enum SWIGTYPE & typemaps

%typemap (ctype)                        const enum SWIGTYPE &            "int*"



//  The reference is to the object of the caller, which Ada passes by pointer, as for a number (an enumeration of
//  convention C has the size of an 'int', or of the type which it names, as in C++). Until 2026-11-26 it was to a copy
//  of it in the wrapper, so that a function which returns the reference which it is given returned the address of
//  that copy, which was gone ('director_enum').
//
%typemap (in)                           const enum SWIGTYPE &
%{
   $1 = ($1_ltype) $input;
%}


%typemap (out)                          const enum SWIGTYPE & 
%{ 
  $result = (int*) $1; 
//  $result = *$1; 
%}



%typecheck (SWIG_TYPECHECK_POINTER)     const enum SWIGTYPE & ""



%typemap (throws)                       const enum SWIGTYPE & 
%{
  (void) $1;
  SWIG_AdaThrowException (SWIG_AdaException, "C++ $1_type exception thrown");
%}



// enum SWIGTYPE typemaps

//  The 'ctype' says that it takes an enumeration as an 'int' (its attribute 'narrows'), which is right for one of four
//  bytes or fewer: the module gives one of more bytes the typemaps which follow these, unless the enumeration has a
//  'ctype' of its own.
//
%typemap (ctype, narrows="1")           enum SWIGTYPE                  "int"

%typemap (in)                           enum SWIGTYPE                  %{ $1 = ($1_ltype) $input; %}
%typemap (out)                          enum SWIGTYPE                  %{ $result = (int) $1; %}


%typecheck (SWIG_TYPECHECK_POINTER)     enum SWIGTYPE                  ""


%typemap (throws)                       enum SWIGTYPE 
%{
  (void) $1;
  SWIG_AdaThrowException (SWIG_AdaException, "C++ $1_type exception thrown");
%}



//  An enumeration of more bytes than an 'int' ('enum class Far : long', or one which names no underlying type and has
//  a literal that an 'int' does not hold) is taken and returned as a number of eight bytes: an 'int' cuts a literal
//  which is beyond it. The module gives these to such an enumeration where its size is first known, as '%apply enum
//  SWIGTYPE SWIG_ADA_WIDE_ENUM { Far };' would, since the model knows its size and a typemap does not
//  ('pass_as_a_wide_Number'). One whose values have no sign is given those of the number which has none, as a value
//  beyond the half of the range is no value of the other. (Until 2026-12-11 every enumeration had those above.)
//
%typemap (ctype)                        enum SWIGTYPE SWIG_ADA_WIDE_ENUM              "long long"

%typemap (in)                           enum SWIGTYPE SWIG_ADA_WIDE_ENUM              %{ $1 = ($1_ltype) $input; %}
%typemap (out)                          enum SWIGTYPE SWIG_ADA_WIDE_ENUM              %{ $result = (long long) $1; %}


%typemap (ctype)                        enum SWIGTYPE SWIG_ADA_WIDE_UNSIGNED_ENUM     "unsigned long long"

%typemap (in)                           enum SWIGTYPE SWIG_ADA_WIDE_UNSIGNED_ENUM     %{ $1 = ($1_ltype) $input; %}
%typemap (out)                          enum SWIGTYPE SWIG_ADA_WIDE_UNSIGNED_ENUM     %{ $result = (unsigned long long) $1; %}



%adaenum (proper);
