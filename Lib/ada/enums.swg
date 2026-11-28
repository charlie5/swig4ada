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

%typemap (ctype)                        enum SWIGTYPE                  "int"

%typemap (in)                           enum SWIGTYPE                  %{ $1 = ($1_ltype) $input; %}
%typemap (out)                          enum SWIGTYPE                  %{ $result = (int) $1; %}


%typecheck (SWIG_TYPECHECK_POINTER)     enum SWIGTYPE                  ""


%typemap (throws)                       enum SWIGTYPE 
%{
  (void) $1;
  SWIG_AdaThrowException (SWIG_AdaException, "C++ $1_type exception thrown");
%}



%adaenum (proper);
