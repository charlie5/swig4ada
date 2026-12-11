
// tbd: do we need to provide backwards compatability ? is this file needed ? (RAK)

/* -----------------------------------------------------------------------------
 * This file provides backwards compatible enum wrapping. SWIG versions 1.3.21
 * and earlier wrapped global enums with constant integers in the module
 * class. Enums declared within a C++ class were wrapped by constant integers
 * in the Ada proxy class.
 * ----------------------------------------------------------------------------- */

// const enum SWIGTYPE & typemaps
%typemap(ctype) const enum SWIGTYPE & "int"

%typemap(in) const enum SWIGTYPE & ($*1_ltype temp)
%{
   temp = ($*1_ltype)$input; 
   $1 = &temp; 
%}

%typemap(out) const enum SWIGTYPE & %{ $result = *$1; %}

%typecheck(SWIG_TYPECHECK_INT32) const enum SWIGTYPE & ""

%typemap(throws) const enum SWIGTYPE & %{
  (void)$1;
  SWIG_AdaThrowException(SWIG_AdaException, "C++ $1_type exception thrown");
%}




// enum SWIGTYPE typemaps
%typemap(ctype, narrows="1") enum SWIGTYPE "int"     // (See 'enums.swg'.)

%typemap(in) enum SWIGTYPE %{ $1 = ($1_ltype)$input; %}
%typemap(out) enum SWIGTYPE %{ $result = (int) $1; %}

%typecheck(SWIG_TYPECHECK_INT32) enum SWIGTYPE ""

%typemap(throws) enum SWIGTYPE %{
  (void)$1;
  SWIG_AdaThrowException(SWIG_AdaException, "C++ $1_type exception thrown");
%}



%adaenum(simple);

