/* Functions of Ada which C++ calls: through pointer types, structure members and classes. */

%module callbacks

%include <std_function.i>

%{
#include "example.h"

static int by_length  (const char* name)   { int n = 0;  while (name [n]) ++n;  return n; }
static int by_initial (const char* name)   { return name [0]; }
%}

%include "example.h"

/* A 'std::function', which is made of a function of Ada. */

%template (Teller) std::function<void (int)>;
%template (Adder)  std::function<int (int, int)>;

%inline %{
inline int told   (std::function<void (int)> tell, int times)                   { for (int each = 1;  each <= times;  ++each)  tell (each);  return times; }
inline int summed (const std::function<int (int, int)>& add, int a, int b)      { return add (a, b); }
%}

/* A structure which holds a 'std::function' of which the interface names no instance ('PdfContentReaderArgs', of
   PoDoFo). The member reserves its storage, and its structure is one which C++ constructs: it is copied where a
   function takes it by value, and returned into an object of the caller. */

%inline %{
struct Trigger
{
   int                      level = 2;
   std::function<int (int)> fire;
};

inline Trigger armed         (int level)                  { Trigger t;  t.level = level;  t.fire = [] (int x) { return x * 2; };  return t; }
inline int     fired         (const Trigger& t, int x)    { return t.fire ? t.fire (x) : -1; }
inline int     trigger_level (Trigger t)                  { return t.level + (t.fire ? 100 : 0); }
inline int     size_of_trigger ()                         { return (int) sizeof (Trigger); }
%}

/* Functions which the interface declares by constants alone, as upstream's callbacks are: one by its own name, which
   is then a function of the binding, and one by another, which is a constant of the access of its function. */

%constant int by_length (const char* name);
%constant int (*BY_INITIAL) (const char* name) = by_initial;
