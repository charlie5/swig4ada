/* A binding to C: structures, a union, arrays, strings, callbacks and variables. */

%module c_library

%{
#include "example.h"
%}

%include <sys_types.i>     // 'off_t', 'ssize_t', 'mode_t' and the like, which the header uses.

%include "example.h"

/* A default argument, which C gives in the interface file alone: in Ada it is the default of the parameter, a literal of
   an enumeration and a number. */

%{
static int state_number (State s, int offset) { return (int) s + offset; }
%}

int state_number (State s = RUNNING, int offset = 0);

/* A structure with a member of a type which the tool is not shown: its layout is not known, so its storage is made
   by the wrapper, and Ada has a pointer to it. A variable of it, and a function which returns one by value, are left
   out. */

%{
struct Missing { double parts [5]; };
%}

%inline %{
struct Info  { char first;   struct Missing hidden;   int count; };
struct Outer { struct Info inner;   int after; };

static int         size_of_info (void)                       { return (int) sizeof (struct Info); }
static void        info_fill    (struct Info* info, int n)   { info->first = 'i';   info->hidden.parts [4] = 1.5;   info->count = n; }
static int         info_count   (const struct Info* info)    { return info->count + (int) (info->hidden.parts [4] * 2.0); }
static struct Info info_made    (void)                       { struct Info info;   info_fill (&info, 0);   return info; }
static void        outer_fill   (struct Outer* outer)        { info_fill (&outer->inner, 4);   outer->after = 6; }
static int         outer_sum    (const struct Outer* outer)  { return info_count (&outer->inner) + outer->after; }
%}
