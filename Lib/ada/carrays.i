/* -----------------------------------------------------------------------------
 * carrays.i
 *
 * SWIG library file containing macros that can be used to manipulate simple
 * pointers as arrays.
 * ----------------------------------------------------------------------------- */

#ifndef __cplusplus
// C uses free/calloc/malloc
%include "swigfragments.swg"
%fragment("<stdlib.h>");
#endif

/* -----------------------------------------------------------------------------
 * %array_functions(TYPE,NAME)
 *
 * Generates functions for creating and accessing elements of a C array
 * (as pointers).  Creates the following functions:
 *
 *        TYPE *new_NAME(size_t nelements)
 *        void delete_NAME(TYPE *);
 *        TYPE NAME_getitem(TYPE *, size_t index);
 *        void NAME_setitem(TYPE *, size_t index, TYPE value);
 *
 * ----------------------------------------------------------------------------- */

%define %array_functions(TYPE,NAME)
%{
static TYPE *new_##NAME(size_t nelements) { %}
#ifdef __cplusplus
%{  return new TYPE[nelements](); %}
#else
%{  return (TYPE *) calloc(nelements,sizeof(TYPE)); %}
#endif
%{}

static void delete_##NAME(TYPE *ary) { %}
#ifdef __cplusplus
%{  delete [] ary; %}
#else
%{  free(ary); %}
#endif
%{}

static TYPE NAME##_getitem(TYPE *ary, size_t index) {
    return ary[index];
}
static void NAME##_setitem(TYPE *ary, size_t index, TYPE value) {
    ary[index] = value;
}
%}

TYPE *new_##NAME(size_t nelements);
void delete_##NAME(TYPE *ary);
TYPE NAME##_getitem(TYPE *ary, size_t index);
void NAME##_setitem(TYPE *ary, size_t index, TYPE value);

%enddef


/* -----------------------------------------------------------------------------
 * %array_class(TYPE,NAME)
 *
 * Generates a class wrapper around a C array.  The class has the following
 * interface:
 *
 *          struct NAME {
 *              NAME(size_t nelements);
 *             ~NAME();
 *              TYPE getitem(size_t index);
 *              void setitem(size_t index, TYPE value);
 *              TYPE * cast();
 *              static NAME *frompointer(TYPE *t);
 *          }
 *
 * ----------------------------------------------------------------------------- */

%define %array_class(TYPE,NAME)
%{
typedef TYPE NAME;
%}

/* For Ada: in C++ the array is made and freed by functions of the module, 'new_NAME' and 'delete_NAME', as in C, where
   the constructor and destructor which '%extend' adds are such functions, and it is used through the pointer which the
   first returns ('doubleArray.setitem (the_Array.all, 2, 2.5)'). A constructor of the class would make an object of Ada by
   copying one which is made in C++, and an array is of a length which is chosen when it is made: the object was the
   first element alone, copied into a record of one byte, and the array was freed by 'delete' and not 'delete []'. The
   functions are declared ahead of the class, whose constructor and destructor the core would else give their names. */

#ifdef __cplusplus
%nodefaultctor NAME;
%nodefaultdtor NAME;

%{
static NAME *new_##NAME(size_t nelements) {
  return new TYPE[nelements]();
}
static void delete_##NAME(NAME *self) {
  delete [] self;
}
%}

NAME *new_##NAME(size_t nelements);
void delete_##NAME(NAME *self);
#endif

typedef struct {
  /* Put language specific enhancements here */
} NAME;

%extend NAME {

#ifndef __cplusplus
NAME(size_t nelements) {
  return (TYPE *) calloc(nelements,sizeof(TYPE));
}
~NAME() {
  free(self);
}
#endif

TYPE getitem(size_t index) {
  return self[index];
}
void setitem(size_t index, TYPE value) {
  self[index] = value;
}
TYPE * cast() {
  return self;
}
static NAME *frompointer(TYPE *t) {
  return (NAME *) t;
}

};

%types(NAME = TYPE);

%enddef

