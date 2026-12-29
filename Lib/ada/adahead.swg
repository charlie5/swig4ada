/* -----------------------------------------------------------------------------
 * adahead.swg
 *
 * Ada support code - insertions into C wrapper code
 * ----------------------------------------------------------------------------- */

/* What every wrapper includes of the C++ library ahead of the code of the interface file, said to the preprocessor,
   which is not shown what a block of code holds ('#pragma SWIG included=', of 'Source/Preprocessor/cpp.c'). Where GCC
   is said to compile the wrapper ('-compiler-macros'), the macros by which the library says what it has
   ('__cpp_lib_...') are then defined as G++ has them where it comes to a header within the wrapper, which is after
   these. Each line stands for an '#include' of the blocks below, or of 'swig.swg' ('<utility>', ahead of its
   'SwigValueWrapper'): one which is added there is added here, and the suite holds the two against the compiler
   ('./check_conditionals'). A header which a library file includes ('<string>', of 'std_string.i') is not said so,
   as its place in the wrapper, ahead of a header of the interface or after it, is that of its block. */

#ifdef __cplusplus
#pragma SWIG included=<stdlib.h>
#pragma SWIG included=<new>
#if __cplusplus >= 201103L
#pragma SWIG included=<type_traits>
#endif
#pragma SWIG included=<utility>
#ifdef SWIG_ADA_CPP_EXCEPTIONS
#pragma SWIG included=<stdexcept>
#pragma SWIG included=<typeinfo>
#pragma SWIG included=<exception>
#pragma SWIG included=<csignal>
#pragma SWIG included=<cstdlib>
#endif
#endif


%insert(runtime) 
%{
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#if defined(_WIN32) || defined(__CYGWIN32__)
#  define DllExport   __declspec( dllexport )
#  define SWIGSTDCALL __stdcall
#else
#  define DllExport  
#  define SWIGSTDCALL
#endif 

#ifdef __cplusplus
#  include <new>

/* Replaces an object of the caller by a result which C++ has just made: the object is destructed, and the
   result is moved (or, before C++11, copied) into its place. The assignment of the class is not used. The placement
   is the global one ('::new'), as a class may declare an 'operator new' of its own, which hides it (Assimp's classes,
   through 'AllocateFromAssimpHeap'). */
template <typename T> static void swig_ada_replace (T* target, T& value)
{
  target->~T ();
#  if __cplusplus >= 201103L
  ::new (target) T (static_cast<T &&> (value));
#  else
  ::new (target) T (value);
#  endif
}

/* A pointer to a class member, as a result: a structure which holds it, which C returns as it returns the record
   of 'swig' which Ada takes it for ('member_function_Pointer', of two words, or 'member_data_Pointer', of one). */
template <typename T> struct swig_ada_member { T value; };
#endif


/* Exceptions.

   A C++ exception must not leave a wrapper function, so a wrapper which catches one (see the 'throws' typemaps)
   records it here, as does a typemap which detects an error. The record holds the latest such event, and may
   be examined, and cleared, from Ada by importing the three functions below (Convention => C).
*/

typedef enum {
  SWIG_AdaNoException = 0,
  SWIG_AdaException,
  SWIG_AdaNullReferenceException,
  SWIG_AdaOutOfMemoryException,
  SWIG_AdaIndexOutOfRangeException,
  SWIG_AdaDivideByZeroException,
  SWIG_AdaArgumentOutOfRangeException,
  SWIG_AdaIOException,
  SWIG_AdaOverflowException
} SWIG_AdaExceptionCodes;

#ifndef SWIG_ADA_PENDING_EXCEPTION
#define SWIG_ADA_PENDING_EXCEPTION

#  if defined(__GNUC__)
#    define SWIG_ADA_SHARED __attribute__ ((weak))     /* One copy is shared by all of the wrapper files of a program. */
#  else
#    define SWIG_ADA_SHARED
#  endif

#  ifdef __cplusplus
extern "C" {
#  endif

SWIG_ADA_SHARED int  swig_ada_pending_exception_code           = SWIG_AdaNoException;
SWIG_ADA_SHARED char swig_ada_pending_exception_message [1024] = "";

SWIG_ADA_SHARED int         swig_ada_pending_exception      (void) { return swig_ada_pending_exception_code;    }
SWIG_ADA_SHARED const char *swig_ada_pending_exception_text (void) { return swig_ada_pending_exception_message; }

SWIG_ADA_SHARED void swig_ada_clear_pending_exception (void) {
  swig_ada_pending_exception_code        = SWIG_AdaNoException;
  swig_ada_pending_exception_message [0] = 0;
}

#  ifdef __cplusplus
}
#  endif

#endif
%}

/* What records an exception is one of two, which the option '-cpp-exceptions' of the Ada module chooses between by
   the macro which it defines: with it the exceptions of C++ reach Ada, and an error which a typemap, a contract or
   '%exception' reports is thrown too, as the exception of the standard library which is nearest to its kind, so
   that nothing is left pending. The runtime is in three insertions for that alone, and each of the two which follow
   begins on the line of its '%{', so that the text of a wrapper is what it was when it was one. */

#ifdef SWIG_ADA_CPP_EXCEPTIONS
%insert(runtime) %{#include <stdexcept>
#include <typeinfo>
#include <exception>
#include <csignal>
#include <cstdlib>

/* The exceptions of C++ reach Ada ('-cpp-exceptions'), so an error is not recorded as pending: it is thrown, and what
   is said of a pending exception below is of the one which is thrown. */
static void SWIG_AdaThrowException (SWIG_AdaExceptionCodes code, const char *msg) {
  const char *what = msg ? msg : "";

  switch (code) {
    case SWIG_AdaOutOfMemoryException:         throw std::bad_alloc ();
    case SWIG_AdaIndexOutOfRangeException:     throw std::out_of_range (what);
    case SWIG_AdaDivideByZeroException:        throw std::domain_error (what);
    case SWIG_AdaNullReferenceException:
    case SWIG_AdaArgumentOutOfRangeException:  throw std::invalid_argument (what);
    case SWIG_AdaOverflowException:            throw std::overflow_error (what);
    default:                                   throw std::runtime_error (what);
  }
}

/* An exception of C++ which nothing handles ends the program: C++ asks what was last given to 'std::set_terminate',
   which by default says what was thrown and calls 'abort'. GNAT's run-time handles the signal of 'abort', in a
   program which has no tasks, by raising an exception of Ada, and that one cannot leave 'std::terminate' either: the
   program is ended again, and so on until its stack is used up, with a line for each time.

   So the wrapper is asked first. It hands on to what was asked before it, and where it is asked a second time,
   'abort' has not ended the program: the signal is then left to the system, which ends it, as it ends a program of
   C++ alone, and one of Ada which has tasks. A handler of the signal which the program has of its own, and which
   returns, is called as it would be: 'abort' then ends the program, and the wrapper is not asked a second time. */
static void swig_ada_terminate ();

static std::terminate_handler swig_ada_earlier_terminate = std::set_terminate (swig_ada_terminate);

static void swig_ada_terminate () {
  static bool is_entered = false;

  if (is_entered) {
    std::signal (SIGABRT, SIG_DFL);
    std::abort ();
  }

  is_entered = true;

  if (swig_ada_earlier_terminate)
    swig_ada_earlier_terminate ();

  std::abort ();
}
%}
#else
%insert(runtime) %{static void SWIG_AdaThrowException (SWIG_AdaExceptionCodes code, const char *msg) {
  swig_ada_pending_exception_code = code;
  strncpy (swig_ada_pending_exception_message, msg ? msg : "", sizeof (swig_ada_pending_exception_message) - 1);
  swig_ada_pending_exception_message [sizeof (swig_ada_pending_exception_message) - 1] = 0;
}
%}
#endif

%insert(runtime) %{/* Contracts (%contract): a violated contract is recorded as a pending exception, and the wrapper returns. */
#define SWIG_contract_assert(nullreturn, expr, msg) if (!(expr)) { SWIG_AdaThrowException (SWIG_AdaArgumentOutOfRangeException, msg); return nullreturn; } else

/* Kept so that a wrapper which uses no exception does not draw an 'unused function' warning. */
static void (*swig_ada_throw_exception_reference) (SWIG_AdaExceptionCodes, const char *) = SWIG_AdaThrowException;

/* The type descriptors of the swig runtime. Ada passes a pointer as it is, and its type is checked when the binding is
   compiled, so the Ada runtime has no table of types. A typemap written for another language may still name a descriptor
   ('$descriptor', 'SWIGTYPE_p_Foo') and convert through one: each descriptor which a wrapper names is declared in its
   header, by the Ada module, and a conversion gives the pointer back as it is. */
typedef struct swig_type_info {
  const char *name;
} swig_type_info;

#define SWIG_ConvertPtr(obj, ptr, type, flags)     ((void) (type), *(ptr) = (void *) (obj), 0)
#define SWIG_NewPointerObj(ptr, type, flags)       ((void) (type), (void *) (ptr))

/* What a function which returns a class gives when it has failed, and left an exception pending: bytes of zero, as
   an object of the class may not be one which can be made. (Such a class is one which is copied bit by bit.) */
#ifdef __cplusplus
template <typename T> static T& swig_ada_no_result ()
{
  static char storage [sizeof (T)];
  return *reinterpret_cast< T * > (storage);
}
#endif

/* A container of a given size. Its elements are made by their default constructor, which the element type may not have:
   the container is then empty, and a pending exception says why. (Without this, the wrapper of a container of such a
   type would not compile, whether or not the constructor were ever called.) */
#if defined (__cplusplus) && __cplusplus >= 201103L
#include <stddef.h>
#include <type_traits>
template <typename C> static C* swig_ada_new_sized_as (size_t n, std::true_type)  { return new C (n); }
template <typename C> static C* swig_ada_new_sized_as (size_t,   std::false_type)
{
  SWIG_AdaThrowException (SWIG_AdaException, "a container cannot be given a size, as its element type has no default constructor");
  return new C ();
}
template <typename C> static C* swig_ada_new_sized (size_t n)
{
  return swig_ada_new_sized_as< C > (n, std::is_default_constructible< typename C::value_type > ());
}
#elif defined (__cplusplus)
#include <stddef.h>
template <typename C> static C* swig_ada_new_sized (size_t n) { return new C (n); }
#endif

%}



%pragma(ada) imclasscode=%{ %}

%insert(runtime) 
%{

%}
