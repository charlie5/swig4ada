/* A binding to C: structures, a union, arrays, strings, callbacks and variables. */

%module c_library

%{
#include "example.h"
%}

%include <sys_types.i>     // 'off_t', 'ssize_t', 'mode_t' and the like, which the header uses.
%include <sys_socket.i>    // 'socklen_t' and 'sa_family_t', which <sys/socket.h> declares by macros of the C library.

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

/* A library of C names the functions of a structure by the structure ('Tally_add'), and an interface makes them members
   of it by declaring each in an '%extend' with no body: SWIG then takes the function of that name for the member. The
   core gives the member the name of the function, and the two are in two packages: each is bound. A constructor and a
   destructor which are declared so are the functions 'new_<type>' and 'delete_<type>' of the package of the module's
   functions, where those of the library would be too: there is one of each, and a warning for the other. */

%{
#include <stdlib.h>
%}

%inline %{
typedef struct Tally { int count; } Tally;

static Tally* new_Tally    (void)                 { Tally* t = (Tally*) malloc (sizeof (Tally));  t->count = 3;  return t; }
static void   delete_Tally (Tally* t)             { free (t); }
static int    Tally_add    (Tally* t, int more)   { t->count += more;  return t->count; }
%}

%extend Tally {
  Tally ();
  ~Tally ();
  int add (int more);
}

/* Numbers below zero of those types which the interface file gives: a constant, one of a typedef, and the defaults of
   a function, each of which is written by its position too. */

%{
typedef int32_t drop_t;

static long long sunk_by (int16_t n, int64_t far, intptr_t before, drop_t drop)   { return n + far + before + drop; }
%}

typedef int32_t drop_t;

%constant int16_t  SHORT_BELOW = -(3 + 4);
%constant int64_t  FAR_BELOW   = -5000000000LL;
%constant drop_t   DROP_BELOW  = -2;

long long sunk_by (int16_t n = -2, int64_t far = -5000000000LL, intptr_t before = -1, drop_t drop = -3);

%constant sign_t A_CONSTANT_SIGN = 'u';     // A constant of a typedef of 'char' which a directive makes.

%constant signed char A_SIGNED_SIGN = 'y';     // A character which is the value of a constant of a 'char' with a sign.

// Constants of an enumeration whose value no literal has, or which is a character, the size of a structure, or a literal which the
// compiler alone knows: each has its value from the wrapper. (Until 2026-12-20 the spec did not compile for the first four.)

%constant enum tint     TINT_OF_NONE   = (enum tint) 7;
%constant hue_t         HUE_OF_NONE    = 9;
%constant enum tint     TINT_OF_A_CHAR = 'b';
%constant enum tint     TINT_OF_A_SIZE = (enum tint) sizeof (struct keeper);
%constant Reach         A_REACH        = AFTER_BLOCK;

// Constants which are pointers, in C: each of the first four is null, the wrapper defines the next, and the last is left out with a
// warning, as the initial value of an object of C must be a constant.

%constant int*            NO_NUMBER    = 0;
%constant void*           NO_PLACE     = NULL;
%constant char*           NO_NAME      = (char*) 0;
%constant struct keeper*  NO_KEEPER    = ((void*) 0);
%constant void*           LAST_OF_THEM = (void*) -1;
%constant const char*     LATE_NAME    = a_late_name;

// An enumeration which a typedef of the interface file alone declares, and which the compiler is given whole: it is an
// enumeration to Ada, of the one literal which Ada gives one that has none, and is taken and returned as the number which
// it is. (Until 2026-12-26 it was a structure which is declared and not defined, an address, which Ada gave for the number.)

%{
enum ie_level { IE_LOW, IE_HIGH = 7 };
%}

%inline %{
typedef enum ie_level ie_level_t;

static ie_level_t ie_lowest (void)              { return IE_LOW; }
static int        ie_number (ie_level_t l)      { return (int) l + 5; }
static int        ie_tagged (enum ie_level l)   { return (int) l + 6; }
%}

// The text of '%begin' is the first of the wrapper, wherever the interface file has it.

%begin %{
#define _GNU_SOURCE 1      /* Which the headers of the system must see, those which the wrapper itself includes among them. */
%}
