
// tbd: do we need to provide backwards compatability ? is this file needed ? (RAK)

/* -----------------------------------------------------------------------------
 * This file provides backwards compatible enum wrapping. SWIG versions 1.3.21
 * and earlier wrapped global enums with constant integers in the module
 * class. Enums declared within a C++ class were wrapped by constant integers
 * in the Ada proxy class.
 * ----------------------------------------------------------------------------- */

// const enum SWIGTYPE & typemaps
//
//  A constant reference to an enumeration has the typemaps of 'enums.swg', which every module has: the model has such
//  a reference as a pointer to the enumeration, whichever of these files a module includes, and the wrapper must take
//  and give that pointer. (Until 2026-12-18 this file had the wrapper take and give the value, as the file of C# which
//  it was made from does: a spec passed a pointer, of which the wrapper read the low half as the value, and Ada took
//  the value which was returned for an address. Found by './check_arguments' of the suite.)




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

