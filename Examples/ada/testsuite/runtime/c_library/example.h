/* A small C library. */

#include <string.h>

#define MAX_NAME   16
#define VERSION    3
#define MASK       (0xF0 | 0x0C)

typedef enum { STOPPED, RUNNING = 4, FINISHED } State;

typedef struct {
  int    id;
  double weight;
  char   name [MAX_NAME];
  State  state;
} Record;

typedef union {
  int   as_int;
  float as_float;
} Number;

/* A structure which holds structures with no name, and members which are declared with them. */
typedef struct Shape {
  int kind;
  struct {
    int x;
    int y;
  } origin, corner, *link;
  struct Extent {
    short width;
    short height;
  } size;
  int tag;
} Shape;

typedef struct Node {
  int          value;
  struct Node* next;
} Node;

typedef int (*Visitor) (int value, void* context);

int           counter = 5;
double        ratio   = 2.5;
Record        the_record;
int           samples [4] = { 10, 20, 30, 40 };

static int    square        (int x)                         { return x * x; }
static void   bump          (void)                          { counter++; }
static int    name_length   (const char* text)              { return (int) strlen (text); }
static const char* greeting (void)                          { return "hello from C"; }

static Record make_record   (int id, double weight)         { Record r;  memset (&r, 0, sizeof r);  r.id = id;  r.weight = weight;  strcpy (r.name, "made");  r.state = RUNNING;  return r; }
static double weight_of     (Record r)                      { return r.weight; }
static void   rename_record (Record* r, const char* name)   { strncpy (r->name, name, MAX_NAME - 1); }
static State  advance       (State s)                       { return s == STOPPED ? RUNNING : FINISHED; }

static int    as_int        (Number n)                      { return n.as_int; }

static int    sum_array     (int* values, int count)        { int s = 0;  for (int i = 0; i < count; i++) s += values [i];  return s; }
static void   fill_array    (int* values, int count, int v) { for (int i = 0; i < count; i++) values [i] = v + i; }

static void   fill_shape    (Shape* s)                      { s->kind = 1;  s->origin.x = 2;  s->origin.y = 3;  s->corner.x = 4;  s->corner.y = 5;  s->link = &s->corner;  s->size.width = 6;  s->size.height = 7;  s->tag = 8; }
static int    shape_sum     (Shape* s)                      { return s->kind + s->origin.x + s->origin.y + s->corner.x + s->corner.y + s->size.width + s->size.height + s->tag; }
static int    linked_y      (Shape* s)                      { return s->link ? s->link->y : -1; }

static int    list_length   (Node* n)                       { int c = 0;  while (n) { c++;  n = n->next; }  return c; }
static int    visit         (Node* n, Visitor v, void* ctx) { int s = 0;  while (n) { s += v (n->value, ctx);  n = n->next; }  return s; }


/* An enumeration with literals whose values the tool does not work out: the size of a structure which the interface
   file does not show whole, and a name of a header which is not read. Each has its value from the wrapper, where the
   compiler gives it, and the enumeration is an integer type. (The first ended the run, until 2026-11-28.) */

#include <limits.h>

#ifndef SWIG
struct sealed { long a;  char b; };
#endif

typedef enum { BLOCK = sizeof (struct sealed), AFTER_BLOCK, LIMIT = INT_MAX, FIXED = 3 } Reach;

static int    reach_number  (Reach e)    { return (int) e; }
static Reach  reach_after   (Reach e)    { return (Reach) (e + 1); }
static int    size_of_sealed (void)      { return (int) sizeof (struct sealed); }


/* The integer types of POSIX, which the interface file takes from <sys_types.i>: each is the standard type which the C
   library has it as, and the wrapper asks the compiler whether it is. (FLAC's 'metadata.h' gives the place of a block
   in its file as an 'off_t', which the module did not know, so the function was left out.) */

#include <sys/types.h>
#include <time.h>

struct placed { off_t place;   mode_t mode;   off_t ends [2];   off_t* next;   time_t stamp; };

static off_t    place_after    (off_t at)                   { return at + 1; }
static ssize_t  count_less     (ssize_t count)              { return count - 1; }
static mode_t   mode_with      (mode_t mode, mode_t bits)   { return mode | bits; }
static pid_t    pid_after      (pid_t pid)                  { return pid + 1; }
static off_t    places_sum     (const off_t* places, int n) { off_t sum = 0;   int i;   for (i = 0; i < n; i++) sum += places [i];   return sum; }
static void     placed_fill    (struct placed* p)           { p->place = 5000000000L;   p->mode = 0644;   p->ends [0] = 1;   p->ends [1] = -2;
                                                              p->next  = &p->ends [1];   p->stamp = 86400; }
static int      size_of_placed (void)                       { return (int) sizeof (struct placed); }


/* The integers of the size of an address, of <stdint.h>, which a function takes and returns by value, and which hold an
   address whole. (Until 2026-12-11 the function of the wrapper took a pointer to one, where Ada gives the number.) */

#include <stdint.h>

static intptr_t   address_of  (const int* what)               { return (intptr_t) what; }
static int        read_at     (intptr_t at)                   { return *(const int*) at; }
static intptr_t   moved_by    (intptr_t at, intptr_t by)      { return at + by; }
static uintptr_t  masked      (uintptr_t at, uintptr_t by)    { return at & by; }


/* A table of functions, as a library of C has one: structures which name each other, and whose functions take pointers
   to them, one a pointer to a pointer; a function which is given a function; and one which returns a function, whose
   type is first named further on. (SQLite's 'sqlite3_module', 'sqlite3_vfs' and those of its text search are so: the
   spec of a pointer to a function named the pointer type of a structure through a limited view, and did not compile;
   and a function which is given one, or returns one, could not be bound where the other was named after it.) */

struct ledger;
struct reader;

struct methods
{
  int  (*open)   (struct ledger* book, struct reader** into);
  int  (*close)  (struct reader* from);
  int  (*each)   (struct ledger* book, int (*seen) (int entry, void* context), void* context);
  void (*(*hook) (struct ledger* book, int which)) (void);
};

struct ledger { const struct methods* by;   int entries [3];   int opened; };
struct reader { struct ledger* book;   int place; };

#ifndef SWIG
static struct reader the_reader;
static int           hooks_called = 0;

static void   a_hook        (void)                                       { hooks_called += 1; }
static int    ledger_open   (struct ledger* book, struct reader** into)  { book->opened += 1;   the_reader.book = book;   the_reader.place = 7;   *into = &the_reader;   return 0; }
static int    ledger_close  (struct reader* from)                        { from->book->opened -= 1;   return 0; }
static int    ledger_each   (struct ledger* book, int (*seen) (int, void*), void* context)
                                                                         { int i, sum = 0;   for (i = 0; i < 3; i++) sum += seen (book->entries [i], context);   return sum; }
static void (*ledger_hook   (struct ledger* book, int which)) (void)     { (void) book;   return which ? a_hook : 0; }

static const struct methods the_methods = { ledger_open, ledger_close, ledger_each, ledger_hook };
#endif

static void   ledger_fill   (struct ledger* book)                        { book->by = &the_methods;   book->entries [0] = 1;   book->entries [1] = 20;   book->entries [2] = 300;   book->opened = 0; }
static int    ledger_place  (struct ledger* book)                        { struct reader* from = 0;   book->by->open (book, &from);   return from ? from->place : -1; }
static int    hooks_run     (void)                                       { return hooks_called; }
static void   run_task      (void (*task) (void))                        { task (); }     /* Which first names the type that 'hook' returns. */


/* A list of arguments is no type of Ada: a function which takes one is left out, with a warning, and its function in
   the wrapper compiles all the same. One which takes any number of arguments is bound with those which it names. */

#include <stdarg.h>

static int    sum_list      (int count, va_list list)                    { int sum = 0;   while (count-- > 0) sum += va_arg (list, int);   return sum; }
static int    sum_of        (int count, ...)                             { va_list list;   int sum;   va_start (list, count);   sum = sum_list (count, list);   va_end (list);   return sum; }


/* Pointers to the pointer of a structure whose package the declaration can only see a limited view of: a parameter and
   a result of a pointer to a function which is a member of the structure itself, and a member of a structure which
   another holds by value. Ada has no name for the pointer which each points to there, so each is an address. (The spec
   of each named that pointer through the limited view, and did not compile.) */

struct craft { int (*copy) (struct craft** into);   struct craft** (*berth) (struct craft* of);   int tag; };

struct fleet;
struct pennant { struct fleet** owners;   int rank; };
struct fleet   { struct pennant mark;   int ships; };

#ifndef SWIG
static struct craft   the_craft;
static struct craft*  the_berth = &the_craft;
static struct fleet   the_fleet;
static struct fleet*  the_owner = &the_fleet;

static int            craft_copy   (struct craft** into)   { *into = &the_craft;   return 1; }
static struct craft** craft_berth  (struct craft* of)      { (void) of;   return &the_berth; }
#endif

static void   craft_fill    (struct craft* c)   { c->copy = craft_copy;   c->berth = craft_berth;   c->tag = 9;   the_craft.tag = 77; }
static int    copied_tag    (struct craft* c)   { struct craft* copy = 0;   c->copy (&copy);   return copy ? copy->tag : -1; }
static void   fleet_fill    (struct fleet* f)   { the_fleet.ships = 5;   f->mark.owners = &the_owner;   f->mark.rank = 2;   f->ships = 3; }
static int    owners_ships  (struct fleet* f)   { return (*f->mark.owners)->ships; }
static int    size_of_fleet (void)              { return (int) sizeof (struct fleet); }


/* A typedef of a pointer to a structure, in the profile of a pointer to a function which is the type of a member of a
   structure that the first one holds, as the class records of Xt have it ('typedef struct _WidgetClassRec *WidgetClass;',
   'typedef void (*XtWidgetClassProc) (WidgetClass);', a member of 'CoreClassPart', which '_WidgetClassRec' holds). The
   package of the typedef needs the whole of that of the structure, which needs the whole of that of the pointer to the
   function, so its profile names the structure, through a limited view, and not the typedef. (It named the typedef, and
   no spec of the ring compiled.) A pointer to such a typedef ('typedef Widget *WidgetList;', the 'popup_list' of
   'CorePart', which '_WidgetRec' holds) is an address, as a pointer to the pointer of the structure is. (It was written
   through a limited view of the package of the typedef, which shows no subtype.) */

typedef struct guild_rec *Guild;
typedef Guild            *Guild_list;

typedef int   (*guild_proc) (Guild, int);
typedef Guild (*guild_next) (Guild);

typedef struct { Guild above;   guild_proc rate;   guild_next next;   Guild *peers;   Guild_list members;   int dues; } guild_part;

struct guild_rec { guild_part part;   int rank; };

#ifndef SWIG
static struct guild_rec the_upper_guild;
static Guild            the_peers [2];

static int   guild_rate  (Guild g, int by)   { return g->rank * by; }
static Guild guild_above (Guild g)           { return g->part.above; }
#endif

static void   guild_fill      (Guild g)           { the_upper_guild.rank = 60;   the_peers [0] = &the_upper_guild;   the_peers [1] = g;
                                                    g->part.above   = &the_upper_guild;   g->part.rate    = guild_rate;   g->part.next = guild_above;
                                                    g->part.peers   = the_peers;          g->part.members = the_peers;    g->part.dues = 4;   g->rank = 6; }
static int    guild_rated     (Guild g, int by)   { return g->part.rate (g, by); }
static int    guild_next_rank (Guild g)           { return g->part.next (g)->rank; }
static int    size_of_guild   (void)              { return (int) sizeof (struct guild_rec); }


/* Declarations which have the name of the module, or of a package by which a spec names what it uses ('interfaces',
   'system', 'ada', 'standard'): C tells names apart by their case, and Ada does not, so each would hide that package
   from what follows it. A type, a function, a variable and a literal of such a name are given another, and a member
   and a parameter keep theirs, the types which follow being named from 'Standard'. (libcurl's handle is 'typedef void
   CURL;', which a module 'curl' declared as 'curl.CURL': no spec of the binding compiled.) */

typedef void C_LIBRARY;

enum standing { Ada = 1, Standard = 2 };

struct keeper { int interfaces;   struct Node* system;   int c_library;   enum standing standing;   off_t place; };

int System = 3;

static C_LIBRARY*    library_handle (void)                       { static int held = 5;   return &held; }
static int           handle_value   (C_LIBRARY* handle)          { return * (int*) handle; }
static int           interfaces     (int count)                  { return count + 1; }
static enum standing standing_after (enum standing s)            { return s == Ada ? Standard : Ada; }
static void          keeper_fill    (struct keeper* k, struct Node* n)   { k->interfaces = 1;   k->system = n;   k->c_library = 2;   k->standing = Standard;   k->place = 4; }
static off_t         keeper_take    (int c_library, struct keeper* k, off_t place)   { return c_library + k->c_library + place; }


/* A constant which has the name of a type of 'Standard' hides that type from what follows it, in every spec of the
   binding, as one of the name of a package hides the package. The value of a string constant which has a control
   character, or a byte above 127, names the type of that character, by whose position Ada writes it: from 'Standard'.
   (Until 2026-12-27 it named the type alone, and the spec did not compile: "prefix of 'Val' attribute must be a
   type".) */

#define Character   "c"
#define TABBED      "a\tb"
#define HIGH_BYTE   "caf\xe9"

static int   tabbed_at    (int i)   { return (unsigned char) TABBED    [i]; }
static int   high_byte_at (int i)   { return (unsigned char) HIGH_BYTE [i]; }


/* A string with a nul within it is all of its characters to an array which it is the value of, in C as in C++ (the
   case 'typed_constants'), and in C it may fill its array, which then has no nul after it. (Until 2026-12-27 the
   array was as long as the string up to its first nul.) */

static const char   nul_parts  []    = "ab\0cd";
static const char   nul_filled [5]   = "ab\0cd";

static int   nul_parts_size  (void)    { return (int) sizeof (nul_parts); }
static int   nul_filled_size (void)    { return (int) sizeof (nul_filled); }
static int   nul_part_at     (int i)   { return (unsigned char) nul_parts  [i]; }
static int   nul_filled_at   (int i)   { return (unsigned char) nul_filled [i]; }


/* A '#define' which names a literal of an enumeration is a constant of that enumeration, in C as in C++; one which
   names a function is none. */

#define STATE_AT_START    STOPPED
#define STATE_WHEN_BUSY   RUNNING
#define state_after       advance


/* A handle: a pointer to a structure which a header names by its keyword, and defines further on or nowhere. C takes
   such a type for a declaration of the structure, and so does the binding: the handle is a pointer to that structure,
   and whatever else names the structure names the same one. (zlib names its file so, 'typedef struct gzFile_s
   *gzFile;', ahead of the structure, and libpng the control of an image, 'typedef struct png_control *png_controlp;',
   which no header that a program sees defines: 'png_image', which a program declares, has a member of it.) */

typedef struct reel_s *reel;                   /* Named ahead of its structure. */

struct reel_s { int have;   int place; };

typedef struct vault_s *vault;                 /* Of a structure which the tool is never shown. */

struct holder { vault kept;   int width;   reel first;   struct crate_s *direct;   char text [8]; };     /* And 'crate_s' is named in no typedef. */

#ifndef SWIG
struct vault_s { double weight;   int value; };
struct crate_s { int count; };

static struct reel_s  the_reel  = { 3, 4 };
static struct vault_s the_vault = { 1.5, 6 };
static struct crate_s the_crate = { 5 };
#endif

static reel            reel_at        (void)                     { return &the_reel; }
static int             reel_have      (reel r)                   { return r->have; }
static int             reel_place     (struct reel_s* r)         { return r->place; }
static vault           vault_at       (void)                     { return &the_vault; }
static int             vault_value    (struct vault_s* v)        { return v->value; }
static struct crate_s* crate_at       (void)                     { return &the_crate; }
static int             crate_count    (struct crate_s* c)        { return c->count; }
static void            holder_fill    (struct holder* h)         { h->kept = &the_vault;   h->width = 7;   h->first = &the_reel;   h->direct = &the_crate;   h->text [0] = 'h';   h->text [1] = 0; }
static int             holder_sum     (const struct holder* h)   { return h->kept->value + h->width + h->first->have + h->direct->count; }
static int             size_of_holder (void)                     { return (int) sizeof (struct holder); }
static struct vault_s  vault_copy     (vault v)                  { return *v; }     /* Left out: what it returns is of no size which is known. */


/* A typedef of an enumeration which is named by its keyword, and a typedef of that: each is the enumeration. */

enum tint { PALE, MIDDLING, DEEP };

typedef enum tint tint_t;
typedef tint_t    hue_t;

static tint_t darker      (tint_t t)      { return t == DEEP ? DEEP : (tint_t) (t + 1); }
static hue_t  palest      (void)          { return PALE; }
static int    tint_number (enum tint t)   { return (int) t; }


/* A typedef which names a type that is declared already, with its keyword or with a qualifier, is a typedef of that
   type, and what names the typedef is written with it. (The core leaves the keyword and the qualifier on the type, so
   the module did not find it, and made no type for the typedef: what named it was written with the type itself, and
   the name by which a library gives its principal type, 'XML_Parser' of expat, was no name of its binding.) */

struct probe_s;

typedef struct probe_s *probe;          /* A pointer to a structure which is declared ahead, and defined in no header. */
typedef struct reel_s   reel_t;         /* A structure which is defined above. */
typedef const int       steady_t;       /* A number which is constant. */

#ifndef SWIG
struct probe_s { int depth; };
static struct probe_s the_probe = { 12 };
#endif

static probe    probe_at     (void)                { return &the_probe; }
static int      probe_depth  (probe p)             { return p->depth; }
static int      reel_t_place (const reel_t* r)     { return r->place; }
static reel_t   reel_t_made  (int have, int place) { reel_t r;   r.have = have;   r.place = place;   return r; }
static steady_t steadied     (steady_t s)          { return s + 1; }


/* A macro which casts a number to a typedef of numbers is a constant of that typedef, in C as in C++; one which casts
   to a pointer is none. */

typedef unsigned short mark_t;

#define MARK_LAST     ((mark_t) -1)
#define MARK_OF_NONE  ((struct reel_s*) 0)

static mark_t mark_before (mark_t m)   { return (mark_t) (m - 1); }


/* A number below zero of a type of a fixed width, or of the size of an address, which a cast makes of a '#define'.
   Ada has its sign for an operator of its type, which a spec does not see of a type that 'Interfaces' or 'swig'
   declares, so each is written by its position. */

#define CAST_BELOW       ((int32_t) -7)
#define WIDE_CAST_BELOW  ((int64_t) -70000000000LL)
#define ADDRESS_BEFORE   ((intptr_t) -8)
#define BYTE_BELOW       ((int8_t) -0x10)

static long long value_of_cast_below      (void)   { return CAST_BELOW; }
static long long value_of_wide_cast_below (void)   { return WIDE_CAST_BELOW; }
static long long value_of_address_before  (void)   { return ADDRESS_BEFORE; }
static long long value_of_byte_below      (void)   { return BYTE_BELOW; }


/* Bit-fields of a character type, which hold the characters of the positions that their bits allow. */

struct lettered { char flag : 1;   char kind : 3;   unsigned char level : 4;   int after; };

static void lettered_fill    (struct lettered* l, int kind)    { l->flag = 1;   l->kind = (char) kind;   l->level = 9;   l->after = 4; }
static int  lettered_sum     (const struct lettered* l)        { return (l->flag & 1) + (l->kind & 7) + l->level + l->after; }
static int  size_of_lettered (void)                            { return (int) sizeof (struct lettered); }


/* Constants of a typedef of 'char', each of which is a constant of a 'char'. (Until 2026-12-11 the first was left out,
   the second was no constant, and a '%constant' of the typedef was written with its character bare.) */

typedef char sign_t;

static const sign_t   a_sign = 's';

#define A_CAST_SIGN   ((sign_t) 't')

static int position_of_a_sign      (void)   { return (unsigned char) a_sign; }
static int position_of_a_cast_sign (void)   { return (unsigned char) A_CAST_SIGN; }


/* Four forms of a constant which is a character, or a string, in C. (Until 2026-12-11 each was left out: see the
   case 'typed_constants'.) */

#include <stddef.h>

typedef const char* label_t;

#define A_CAST_WIDE_SIGN   ((wchar_t) L'v')

static const wchar_t   sign_marks [3] = {L'w', L'x'};            /* The third is zero. */
static const label_t   a_label        = "label";

static int         position_of_a_cast_wide_sign (void)     { return (int) A_CAST_WIDE_SIGN; }
static int         sign_mark_at                 (int at)   { return (int) sign_marks [at]; }
static const char* the_label                    (void)     { return a_label; }
static int         number_of_a_signed_sign      (void)     { return (int) (signed char) 'y'; }


/* A literal of an enumeration is, to an expression which names it, of the type which C gives it. Within the braces it
   is an 'int' where that holds its value, and else of the type of its value; one with no value is of the type of the
   literal before it, and of a wider one of the same sign where that does not hold it. After the braces it is an 'int'
   where that holds every literal of its enumeration, and else of the type which the compiler gives the enumeration.
   (Until 2026-12-11 it was of the first type which holds its own value: 'span_none - 1' was -1, 'wide_big * 2' was
   3705032704, and 'next_int' had no sign.) */

enum start_of_none { none_yet = 0u, all_yet = ~none_yet };                         /* -1: 'none_yet' is an 'int' in C, where C++ has it with no sign. */
enum span          { span_none = 0, span_big = 4000000000 };                       /* An 'unsigned' once it is whole. */
enum wide_span     { wide_low = -1, wide_big = 4000000000 };                       /* A 'long' once it is whole. */
enum growth        { growth_big  = 4000000000u, growth_twice = growth_big * 2,     /* Which wraps: 3705032704. */
                     growth_wide = 4000000000,  growth_more  = growth_wide * 2 };  /* Which does not: 8000000000. */
enum past_int      { last_int = 2147483647, next_int, next_has_a_sign = (0 > next_int - 2147483649u), next_int_size = sizeof (next_int) };
enum past_unsigned { last_unsigned = 4294967295u, next_unsigned, next_has_no_sign = (next_unsigned - 4294967297 > 0), next_unsigned_size = sizeof (next_unsigned) };
enum               { loose_none = 0, loose_big = 4000000000 };

static const long long   none_sum    = all_yet + 1LL;          /* 0. */
static const long long   span_below  = span_none - 1;          /* 4294967295, and not -1. */
static const long long   wide_twice  = wide_big * 2;           /* 8000000000, and not 3705032704. */
static const long long   wide_below  = wide_low - 1;           /* -2. */
static const long long   wide_size   = sizeof (wide_low);      /* 8. */
static const long long   span_size   = sizeof (span_none);     /* 4. */
static const long long   loose_below = loose_none - 1;         /* 4294967295. */

#define LITERAL_OF(NAME)   static long long   literal_of_##NAME (void) { return (long long) (NAME); }

LITERAL_OF (all_yet)        LITERAL_OF (span_big)           LITERAL_OF (wide_big)          LITERAL_OF (growth_twice)       LITERAL_OF (growth_more)
LITERAL_OF (next_int)       LITERAL_OF (next_has_a_sign)    LITERAL_OF (next_int_size)     LITERAL_OF (next_unsigned)      LITERAL_OF (next_has_no_sign)
LITERAL_OF (next_unsigned_size)                             LITERAL_OF (loose_big)

LITERAL_OF (none_sum)       LITERAL_OF (span_below)         LITERAL_OF (wide_twice)        LITERAL_OF (wide_below)         LITERAL_OF (wide_size)
LITERAL_OF (span_size)      LITERAL_OF (loose_below)


/* A structure or a union with no name, which no member declares: its members are those of the structure that holds it,
   and lie where it has them, those of a union upon each other. The binding has a record for each, as in C++, which the
   record of the outer structure holds as 'anonymous_<n>', the n-th of the nested types of that structure which have
   no name. (Until 2026-12-17 its members were given to the outer record one after another. The record of a structure
   with an anonymous union was not laid out as C has it, and the wrapper did not compile; so with an anonymous structure
   which has padding of its own; and the members of an anonymous structure within a union all lay at its start, with
   nothing said. Found by the object of Python 3.14, 'PyObject', which begins with such a union.) */

struct counted { union { long count;   int halves [2]; };   void* kind; };                              /* As 'PyObject' begins. */
union  either  { struct { int low;   int high; };   long both; };                                       /* A structure within a union. */
struct padded  { char first;   struct { int wide;   char narrow; };   char last; };                     /* Which has padding of its own. */
struct split   { union { struct { short lo;   short hi; } parts;   int whole; };   char mark; };        /* One which a member declares, within one which none does. */
struct wrapped { struct { union { int i;   float f; };   int k; } s;   char mark; };                    /* One which none declares, within one which a member does. */
struct shaded  { int n;   union { enum shade { DIM, BRIGHT } shade_of;   long raw; }; };                /* An enumeration which is declared within one. */
struct ordered { union { struct { union { char c;   int i; } u;   short s; } inner;   long whole; };   int after; };     /* One ahead of a member, within one which a member declares. */
struct several { int n;   union { char c;   double d; };   struct { char e; } named;   union { long l; }; };             /* The first and the third of those with no name. */

static void counted_fill   (struct counted* c)         { c->halves [0] = 7;   c->halves [1] = 9;   c->kind = c; }
static long counted_count  (const struct counted* c)   { return c->count; }
static void either_fill    (union either* e)           { e->low = 3;   e->high = 4; }
static int  either_high    (const union either* e)     { return e->high; }
static void padded_fill    (struct padded* p)          { p->first = 'f';   p->wide = 70000;   p->narrow = 'n';   p->last = 'l'; }
static int  padded_sum     (const struct padded* p)    { return p->wide + (p->narrow == 'm' ? 100 : 0) + (p->last == 'z' ? 1000 : 0); }
static void split_fill     (struct split* s)           { s->parts.lo = 11;   s->parts.hi = 12;   s->mark = 'm'; }
static int  split_whole    (const struct split* s)     { return s->whole; }
static void wrapped_fill   (struct wrapped* w)         { w->s.i = 21;   w->s.k = 22;   w->mark = 'w'; }
static int  wrapped_sum    (const struct wrapped* w)   { return w->s.i + w->s.k; }
static void shaded_fill    (struct shaded* s)          { s->n = 5;   s->shade_of = BRIGHT; }
static int  shaded_raw     (const struct shaded* s)    { return (int) s->shade_of; }
static void ordered_fill   (struct ordered* o)         { o->inner.u.i = 31;   o->inner.s = 32;   o->after = 33; }
static int  ordered_sum    (const struct ordered* o)   { return o->inner.u.i + o->inner.s + o->after; }
static void several_fill   (struct several* s)         { s->n = 1;   s->d = 2.5;   s->named.e = 'e';   s->l = 4; }
static long several_last   (const struct several* s)   { return s->l; }

static int  size_of_nameless (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (struct counted);
    case 2:  return (int) sizeof (union  either);
    case 3:  return (int) sizeof (struct padded);
    case 4:  return (int) sizeof (struct split);
    case 5:  return (int) sizeof (struct wrapped);
    case 6:  return (int) sizeof (struct shaded);
    case 7:  return (int) sizeof (struct ordered);
    default: return (int) sizeof (struct several);
  }
}


/* A pointer to an enumeration which has no tag, and which a typedef names. The core knows such a type, once its
   typedefs are followed, as 'enum Fmt', and wrote the cast of an argument so: '(enum Fmt const *)arg1'. C takes that
   for another enumeration, one which is never completed, and GCC 14 refuses the pointer. (Until 2026-12-17 the wrapper
   of each function below which takes a pointer to a constant one did not compile, in upstream too. Found by the
   swig4ada GUI in GStreamer, 32 of 150 drafts, and in Clutter.) */

typedef enum { FMT_PLAIN = 1, FMT_BOLD = 4, FMT_WIDE = 16 } Fmt;
typedef Fmt        Fmt_alias;                                                     /* A typedef of it, */
typedef const Fmt* Fmt_list;                                                      /* and one of a pointer to it. */

struct fmt_set { const Fmt* formats;   int count;   Fmt chosen; };

static int        fmt_contains  (const Fmt* formats, int count, Fmt sought)   { int i;   for (i = 0; i < count; i++) if (formats [i] == sought) return 1;   return 0; }
static int        fmt_sum       (int count, const Fmt formats [])             { int i, sum = 0;   for (i = 0; i < count; i++) sum += (int) formats [i];   return sum; }
static void       fmt_choose    (Fmt* chosen, Fmt wanted)                     { *chosen = wanted; }
static const Fmt* fmt_all       (void)                                        { static const Fmt all [3] = { FMT_PLAIN, FMT_BOLD, FMT_WIDE };   return all; }
static int        fmt_aliased   (const Fmt_alias* one, Fmt_list several)      { return (int) *one + (int) several [2]; }
static int        fmt_second    (const Fmt* const* lists)                     { return (int) lists [1][0]; }
static int        fmt_of_set    (const struct fmt_set* set)                   { return fmt_sum (set->count, set->formats) + (int) set->chosen; }
static int        fmt_visit     (int (*visit) (const Fmt* each), const Fmt* formats, int count)
{
  int i, sum = 0;   for (i = 0; i < count; i++) sum += visit (formats + i);   return sum;
}


/* An enumeration which has no tag and more names than one. It is named after the first of them which declares the
   enumeration itself, and each other is a typedef of that name, or of a pointer to one or an array of them. (Until
   2026-12-18 the parser named it after its first declarator, whatever that declares, and left each further one a
   typedef of a name which nothing declares, as upstream does: 'Tone_too' was a structure which is not shown, the
   wrapper of 'tone_both' did not compile, and 'Pitch_at', a pointer, was bound as the enumeration, with 'Pitch' a
   structure. One with a tag was known by the name of its first declarator, 'Grain_at'.) */

typedef enum { TONE_LOW = 2, TONE_HIGH = 5 }            Tone, Tone_too, *Tone_at, Tone_pair [2];
typedef enum { PITCH_FLAT = 3, PITCH_SHARP = 7 }        *Pitch_at, Pitch;                 /* The first is a pointer. */
typedef enum grain { GRAIN_FINE = 1, GRAIN_COARSE = 6 } *Grain_at, Grain;                 /* One with a tag. */
typedef enum { SOLO_FIRST = 4, SOLO_LAST = 8 }          *Solo_at;                         /* No name declares the enumeration: it has none. */

struct toned { Tone first;   Tone_too second;   Tone_at place;   Tone_pair pair;   Pitch pitch;   Pitch_at pitch_place; };

static int        tone_both     (const Tone* one, const Tone_too* other)      { return (int) *one * 10 + (int) *other; }
static Tone_too   tone_raised   (Tone_too given)                              { return given == TONE_LOW ? TONE_HIGH : TONE_LOW; }
static int        tone_through  (Tone_at place)                               { return (int) *place; }
static int        pitch_through (Pitch_at place, Pitch other)                 { return (int) *place * 10 + (int) other; }
static int        grain_through (Grain_at place, Grain other, enum grain third)   { return (int) *place * 100 + (int) other * 10 + (int) third; }
static Solo_at    solo_given    (void)                                        { static int held = SOLO_LAST;   return (Solo_at) &held; }
static int        solo_through  (Solo_at place)                               { return (int) *place; }
static int        toned_sum     (const struct toned* t)                       { return (int) t->first + (int) t->second + (int) *t->place + (int) t->pair [1] + (int) t->pitch + (int) *t->pitch_place; }


/* An enumeration which is declared within a structure with no name that a member declares. The core gives such a
   structure a name, for which the wrapper must declare it, and wrote its declaration there a second time: that declares
   the literals again, which are names of the file in C. (Until 2026-12-18 the wrapper of each structure below did not
   compile, 'redeclaration of enumerator', in upstream too.) The name is now given to the type of the member itself. */

struct held_within { struct { enum { WITHIN_LOW = 1, WITHIN_HIGH = 4 } level;   int count; } part;   int after; };
typedef struct     { struct { enum stretch { STRETCH_NEAR = 2, STRETCH_FAR = 3 } stretch;   char mark; } *first, plain;   long tail; } Spanning;     /* The first declarator is a pointer. */
struct deep_within { struct { struct { enum { DEEP_LOW, DEEP_HIGH = 6 } depth;   int x; } inner;   int y; } outer;   int z; };          /* Within a second one. */

static int        within_sum      (const struct held_within* h)               { return (int) h->part.level * 100 + h->part.count * 10 + h->after; }
static int        spanning_sum    (const Spanning* s)                         { return (int) s->first->stretch * 100 + (int) s->plain.stretch * 10 + s->plain.mark + (int) s->tail; }
static int        deep_within_sum (const struct deep_within* d)               { return (int) d->outer.inner.depth * 100 + d->outer.inner.x * 10 + d->outer.y + d->z; }


/* A member which is an array of a structure with no name. The core names the structure and places it after the one
   which holds the member, so the array is met ahead of what it holds. (Until 2026-12-18 the array was then a type
   which is not known: the member was left out, with warnings 861 and 862, and C alone made its structure.) */

struct arr_pairs { struct { int a;   char b; } pair [2];   int after; };                                       /* Of 20. */
union  arr_grid  { struct { short x, y; } cell [2][3];   long whole; };                                        /* Of 24. */
struct arr_deep  { struct { struct { int deep; } inner [2];   char c; } outer [2];   char last; };             /* Of 28. */

static void arr_pairs_fill (struct arr_pairs* p)        { p->pair [0].a = 1;   p->pair [0].b = 'x';   p->pair [1].a = 2;   p->pair [1].b = 'y';   p->after = 3; }
static int  arr_pairs_sum  (const struct arr_pairs* p)  { return p->pair [0].a + p->pair [0].b + p->pair [1].a + p->pair [1].b + p->after; }
static int  arr_grid_sum   (const union arr_grid* g)    { int i, j, sum = 0;   for (i = 0; i < 2; i++) for (j = 0; j < 3; j++) sum += g->cell [i][j].x * 10 + g->cell [i][j].y;   return sum; }
static void arr_deep_fill  (struct arr_deep* d)         { d->outer [0].inner [0].deep = 1;   d->outer [0].inner [1].deep = 2;   d->outer [0].c = 'a';   d->outer [1].inner [0].deep = 3;   d->outer [1].inner [1].deep = 4;   d->outer [1].c = 'b';   d->last = 'z'; }
static int  arr_deep_sum   (const struct arr_deep* d)   { return d->outer [0].inner [0].deep + d->outer [0].inner [1].deep + d->outer [0].c + d->outer [1].inner [0].deep + d->outer [1].inner [1].deep + d->outer [1].c + d->last; }
static int  arr_size_of    (int which)                  { return which == 1 ? (int) sizeof (struct arr_pairs) : which == 2 ? (int) sizeof (union arr_grid) : (int) sizeof (struct arr_deep); }


/* A structure which holds a pointer to a function that takes another, or returns one, whose parameter is a typedef of
   a pointer to the structure. The packages of the specs were a ring, through the profile of the first to the package
   of the second, and none of them compiled ('circular unit dependency'): the second now names the structure, through
   a limited view of its package, as it did since 2026-12-17 where the structure holds it.

   So were they where the profile has a pointer to the typedef, or a typedef of that pointer ('Ring_count' and
   'Ring_pick'): the type is of the package of a typedef, which needs the whole of that of the structure. It is an
   address there, as a pointer to the pointer of the structure is which is written with no typedef. */

typedef struct ring_rec *Ring_ref;
typedef Ring_ref   *Ring_list;
typedef int        (*Ring_inner) (Ring_ref);
typedef int        (*Ring_outer) (Ring_inner, Ring_ref);
typedef Ring_inner (*Ring_giver) (int);
typedef int        (*Ring_count) (Ring_list, Ring_ref *, int);
typedef Ring_ref*  (*Ring_pick)  (Ring_list, int);
typedef struct     { Ring_outer run;   Ring_giver give;   Ring_count count;   Ring_pick pick; } Ring_part;
struct ring_rec    { Ring_part part;   int tag; };

static int        ring_tag_of (Ring_ref r)                              { return r->tag; }
static int        ring_twice  (Ring_ref r)                              { return 2 * r->tag; }
static int        ring_apply  (Ring_inner inner, Ring_ref r)            { return inner (r) + 1; }
static Ring_inner ring_choose (int which)                               { return which ? ring_twice : ring_tag_of; }
static int        ring_tags   (Ring_list list, Ring_ref *more, int n)   { int i, sum = 0;   for (i = 0; i < n; i++) sum += list [i]->tag + 10 * more [i]->tag;   return sum; }
static Ring_ref*  ring_nth    (Ring_list list, int which)               { return &list [which]; }
static void       ring_arm    (struct ring_rec* r)                      { r->part.run = ring_apply;   r->part.give = ring_choose;   r->part.count = ring_tags;   r->part.pick = ring_nth; }
static int        ring_run    (struct ring_rec* r, Ring_inner inner)    { return r->part.run (inner, r); }
static int        ring_count  (struct ring_rec* r, Ring_list list, int n)   { return r->part.count (list, list, n); }


/* What is both constant and volatile. The core hands the two qualifiers on as one ('q(const volatile).'), however they
   are written, which the module did not take off as it does either alone, until 2026-12-18: a member of such a type
   was of a type which is not known, and was left out, with warnings 861 and 862, so that C alone made its structure;
   a function which took or returned a pointer to one was not bound. */

struct cv_reg { const volatile int status;   volatile const long count;   const volatile char* name;   int plain; };     /* Of 32. */

static int                 cv_sum     (const volatile struct cv_reg* r)   { return r->status + (int) r->count + r->name [0] + r->plain; }
static const volatile int* cv_place   (struct cv_reg* r)                  { return &r->status; }
static int                 cv_read    (const volatile int* at)            { return *at; }
static int                 cv_size_of (void)                              { return (int) sizeof (struct cv_reg); }


/* An enumeration with a tag which a structure declares. In C a structure is no scope: the enumeration is of the file,
   and is named by its tag alone outside that structure. (Until 2026-12-18 it was known within its structure alone: a
   member of another structure was left out, with warnings 861 and 862, a function which took one was not bound, and
   a typedef of one was a structure of which nothing is known.) */

struct etag_owner  { enum etag_level { ETAG_LOW = 2, ETAG_HIGH = 1000 } level;   char mark; };
struct etag_user   { enum etag_level level;   int after; };                                                    /* Of 8. */
struct etag_row    { enum etag_level cells [3];   enum etag_level* at; };                                       /* Of 24. */
union  etag_either { enum etag_side { ESIDE_LEFT = 3, ESIDE_RIGHT } side;   long whole; };                       /* One which a union declares. */
struct etag_deep   { struct { enum etag_buried { EBURIED_ONE = 5, EBURIED_TWO } b;   int v; } s;   int w; };     /* And a structure with no name. */
typedef enum etag_level etag_level;                                                                            /* The usual second name. */
typedef enum etag_side  Etag_side_too;
struct etag_named  { etag_level first;   Etag_side_too second;   enum etag_buried third;   char c; };            /* Of 16. */

static enum etag_level etag_level_next (enum etag_level l)           { return l == ETAG_LOW ? ETAG_HIGH : ETAG_LOW; }
static etag_level      etag_level_of   (const struct etag_user* u)   { return u->level; }
static void           etag_row_fill   (struct etag_row* r, enum etag_level l)   { r->cells [0] = l;   r->cells [1] = ETAG_LOW;   r->cells [2] = l;   r->at = &r->cells [1]; }
static int            etag_row_sum    (const struct etag_row* r)    { return (int) r->cells [0] + (int) r->cells [1] + (int) r->cells [2] + (int) *r->at; }
static enum etag_side  etag_side_other (enum etag_side s)            { return s == ESIDE_LEFT ? ESIDE_RIGHT : ESIDE_LEFT; }
static void           etag_named_fill (struct etag_named* n)        { n->first = ETAG_HIGH;   n->second = ESIDE_RIGHT;   n->third = EBURIED_TWO;   n->c = 'n'; }
static int            etag_named_sum  (const struct etag_named* n)  { return (int) n->first + (int) n->second + (int) n->third + n->c; }
static int            etag_size_of    (int which)                  { return which == 1 ? (int) sizeof (struct etag_user) : which == 2 ? (int) sizeof (struct etag_row) : (int) sizeof (struct etag_named); }


/* An enumeration which an attribute packs is of the smallest integer type that holds its literals: with a sign where
   one is less than nought, and with none otherwise. (Until 2026-12-18 the attribute was not read of an enumeration,
   which was bound as of the size of an 'int': a structure which held one failed its check of layout, and a function
   which took a pointer to one read and wrote four bytes where C has one.) */

enum tight_small { TIGHT_LOW, TIGHT_HIGH = 200 } __attribute__ ((packed));                  /* Of one byte, with no sign. */
enum __attribute__ ((packed)) tight_signed { TIGHT_UNDER = -3, TIGHT_OVER = 100 };          /* Of one byte, with a sign. */
typedef enum { TIGHT_NEAR = -200, TIGHT_FAR = 300 } __attribute__ ((packed)) Tight_mid;     /* Of two bytes. */
enum tight_wide  { TIGHT_NONE, TIGHT_MUCH = 70000 } __attribute__ ((packed));               /* Of four: it is no smaller. */
typedef enum { TIGHT_NOT, TIGHT_SO } Tight_after __attribute__ ((packed));                  /* Of four: GCC ignores it there. */

struct tight_holder { char c;   enum tight_small s;   char d;   enum tight_signed g;   Tight_mid m;   enum tight_wide w;   Tight_after a; };
struct tight_switch { enum { SWITCH_OFF, SWITCH_ON } __attribute__ ((packed)) state;   char after; };      /* Of two bytes. */
struct tight_row    { enum tight_small cells [5];   char end; };                                           /* Of six. */

static enum tight_small  tight_small_next  (enum tight_small s)                      { return s == TIGHT_LOW ? TIGHT_HIGH : TIGHT_LOW; }
static enum tight_signed tight_signed_next (enum tight_signed g)                     { return g == TIGHT_UNDER ? TIGHT_OVER : TIGHT_UNDER; }
static Tight_mid         tight_mid_next    (Tight_mid m)                             { return m == TIGHT_NEAR ? TIGHT_FAR : TIGHT_NEAR; }
static void              tight_small_set   (enum tight_small* at, enum tight_small s)  { *at = s; }
static int               tight_small_read  (const enum tight_small* at)              { return (int) *at; }
static int               tight_signed_read (const enum tight_signed* at)             { return (int) *at; }
static void              tight_holder_fill (struct tight_holder* h)                  { h->c = 'c';   h->s = TIGHT_HIGH;   h->d = 'd';   h->g = TIGHT_UNDER;   h->m = TIGHT_FAR;   h->w = TIGHT_MUCH;   h->a = TIGHT_SO; }
static long              tight_holder_sum  (const struct tight_holder* h)            { return h->c + (long) h->s + h->d + (long) h->g + (long) h->m + (long) h->w + (long) h->a; }
static int               tight_switch_sum  (const struct tight_switch* s)            { return (int) s->state * 100 + s->after; }
static int               tight_row_sum     (const struct tight_row* r)               { int i;   int sum = r->end;   for (i = 0; i < 5; i++) sum += (int) r->cells [i];   return sum; }

static int tight_size_of (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (enum tight_small);
    case 2:  return (int) sizeof (enum tight_signed);
    case 3:  return (int) sizeof (Tight_mid);
    case 4:  return (int) sizeof (enum tight_wide);
    case 5:  return (int) sizeof (Tight_after);
    case 6:  return (int) sizeof (struct tight_holder);
    case 7:  return (int) sizeof (struct tight_switch);
    default: return (int) sizeof (struct tight_row);
  }
}


/* A typedef which states an alignment makes a type of that alignment, which may be less than that of the type which
   it names, and a member of it is placed so. (Until 2026-12-18 nothing was read of the attribute of a typedef: each
   structure below failed its check of layout, so the wrapper did not compile.) */

typedef long   Loose     __attribute__ ((aligned (1)));                     /* Of eight bytes, aligned as a byte is. */
typedef int    Wide_int  __attribute__ ((aligned (16)));                    /* Of four, aligned to sixteen. */
typedef Loose  Loose_too;                                                   /* As 'Loose' is. */
typedef float  Vec4 [4]  __attribute__ ((aligned (16)));                    /* An array, as a library of vectors has them. */
typedef short  Al_first  __attribute__ ((aligned (8))), Al_second;          /* The first alone is aligned to eight. */
typedef struct { char c;   int i; } Al_named __attribute__ ((aligned (16)));   /* Of eight, aligned to sixteen: C makes it. */

struct al_loose  { char c;   Loose l;   char d; };                          /* Of 10. */
struct al_wide   { char c;   Wide_int w;   char d; };                       /* Of 32. */
struct al_too    { char c;   Loose_too l; };                                /* Of 9. */
struct al_row    { char c;   Loose cells [2];   char d; };                  /* Of 18. */
struct al_vec    { char c;   Vec4 v;   char d; };                           /* Of 48. */
struct al_both   { char c;   Al_first f;   char d;   Al_second s; };        /* Of 16. */
struct al_holds  { char c;   struct al_loose h;   int i; };                 /* Of 16: what it holds is aligned as a byte is. */
struct al_named_holder { char c;   Al_named n; };                           /* Of 32: C makes it too. */

static void   al_loose_fill  (struct al_loose* a)              { a->c = 'c';   a->l = 5000000000L;   a->d = 'd'; }
static long   al_loose_sum   (const struct al_loose* a)        { return a->c + a->l + a->d; }
static void   al_wide_fill   (struct al_wide* a)               { a->c = 'c';   a->w = 70000;   a->d = 'd'; }
static long   al_wide_sum    (const struct al_wide* a)         { return a->c + (long) a->w + a->d; }
static long   al_too_sum     (const struct al_too* a)          { return a->c + a->l; }
static long   al_row_sum     (const struct al_row* a)          { return a->c + a->cells [0] + a->cells [1] + a->d; }
static void   al_vec_fill    (struct al_vec* a)                { a->c = 'c';   a->v [0] = 1.5f;   a->v [1] = 2.5f;   a->v [2] = 3.5f;   a->v [3] = 4.5f;   a->d = 'd'; }
static double al_vec_sum     (const struct al_vec* a)          { return a->c + (double) a->v [0] + a->v [1] + a->v [2] + a->v [3] + a->d; }
static int    al_vec_aligned (const Vec4 v)                    { return (size_t) v % 16 == 0; }
static double vec4_sum       (const Vec4 v)                    { return (double) v [0] + v [1] + v [2] + v [3]; }
static long   al_both_sum    (const struct al_both* a)         { return a->c + (long) a->f + a->d + (long) a->s; }
static void   al_holds_fill  (struct al_holds* a)              { a->c = 'c';   a->h.c = 'h';   a->h.l = 77;   a->h.d = 'e';   a->i = 9; }
static long   al_holds_sum   (const struct al_holds* a)        { return a->c + a->h.c + a->h.l + a->h.d + a->i; }
static void   al_named_fill  (Al_named* n)                     { n->c = 'n';   n->i = 31; }
static void   al_holder_fill (struct al_named_holder* h)       { h->c = 'h';   al_named_fill (&h->n); }
static int    al_named_held  (const struct al_named_holder* h) { return h->c + h->n.c + h->n.i; }

static int al_size_of (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (struct al_loose);
    case 2:  return (int) sizeof (struct al_wide);
    case 3:  return (int) sizeof (struct al_too);
    case 4:  return (int) sizeof (struct al_row);
    case 5:  return (int) sizeof (struct al_vec);
    case 6:  return (int) sizeof (struct al_both);
    case 7:  return (int) sizeof (struct al_holds);
    case 8:  return (int) sizeof (Al_named);
    default: return (int) sizeof (struct al_named_holder);
  }
}


/* Structures which are packed ('#pragma pack'). The preprocessor hands the pragma on to the parser, which notes on
   each structure the packing that holds at its closing brace, and the record is laid out as GCC packs the structure:
   no member is aligned to more than the packing. (Until 2026-12-18 the core handed no such pragma on, and the record
   of 'packed_record' was of 24 bytes for a structure of 13, with 'start' at 8 where C has it at 1: the check of the
   wrapper refused it. Found by the swig4ada GUI, in the records of CUPTI's activities.) */

#include <stdlib.h>

struct roomy { char c;   int i; };                     /* Not packed: of eight bytes, aligned to four. */

typedef uint32_t fours_t [4];

#pragma pack(push, 1)

typedef struct { uint8_t kind;   uint64_t start;   uint32_t id; } packed_record;      /* Of 13 bytes. */

struct frame_head { uint8_t kind;   uint32_t length; };                                /* Of 5. */

struct frame
{
  char               tag;
  struct frame_head  head;           /* Packed itself, and so in its place wherever it is. */
  struct roomy       roomy;          /* Not packed, and out of its alignment here: storage. */
  uint32_t           ids  [4];
  double             grid [2][3];
  fours_t            quad;
  struct frame_head  heads [2];
  char               name [5];
  int*               count;
  const char*        text;
  tint_t             tint;
  long double        real;
  short              s;
  unsigned           low  : 3;
  unsigned           wide : 30;       /* Across the unit of its type, as a bit-field of a packed structure may be. */
  char               last;
};

union  packed_either { char bytes [5];   int i;   double d; };               /* Of eight bytes, aligned as a byte is. */
struct holds_either  { char c;   union packed_either e;   char last; };
struct packed_zero   { char c;   int : 0;   char d; };                       /* The bit-field ends its unit, whatever the packing. */

#pragma pack(pop)


#pragma pack(push, 2)
struct by_two { char c;   int i;   double d;   short s;   char e; };
#pragma pack(pop)

#pragma pack(4)                                                              /* With nothing pushed, */
struct by_four { char c;   double d;   int i;   long l;   char e; };
#pragma pack()                                                               /* and none again. */

#pragma pack(push, 8)
struct by_eight   { char c;   long double ld;   char e; };
struct eight_bits { unsigned a : 3;   unsigned b : 7;   unsigned c : 30;   char d; };     /* Of eight bytes, and of twelve with no packing. */
#pragma pack(pop)

#pragma pack(push, outermost, 1)                                             /* Pushed by a name, */
#pragma pack(push, 4)
struct in_four { char c;   long l; };
#pragma pack(pop, outermost)                                                 /* to which both are popped. */

struct after_pop    { char c;   long l; };                                   /* Not packed. */
struct holds_packed { char c;   packed_record held;   int after; };          /* Nor is this, which holds one that is. */

#pragma pack(push, 1)
struct packed_open { uint8_t count;   uint32_t data []; };                   /* Its array is displaced, and has no size: C makes it. */
struct packed_text { uint8_t count;   char     text []; };                   /* Nothing of this one is. */

struct packed_nest                                                           /* The structures within a packed one are packed too: */
{                                                                            /* the core writes a copy of one with no name into    */
  char                               c;                                      /* the wrapper, outside the packing, which is given   */
  struct { char d;   uint64_t m; }   in;                                     /* the packing too.                                   */
  union  { char e;   uint32_t n; };
  uint64_t                           k;
};
#pragma pack(pop)


static packed_record packed_made   (uint8_t kind, uint64_t start, uint32_t id)    { packed_record r;   r.kind = kind;   r.start = start;   r.id = id;   return r; }
static uint64_t      packed_sum    (packed_record r)                              { return r.kind + r.start + r.id; }
static uint64_t      packed_sum_of (const packed_record* r)                       { return r->kind + r->start + r->id; }
static void          packed_fill   (packed_record* records, int count)            { int i;   for (i = 0; i < count; i++) records [i] = packed_made ((uint8_t) (i + 1), 1000000000000ULL * (i + 1), (uint32_t) (7 * (i + 1))); }
static uint64_t      packed_total  (const packed_record* records, int count)      { int i;   uint64_t sum = 0;   for (i = 0; i < count; i++) sum += packed_sum (records [i]);   return sum; }

static void frame_fill (struct frame* f)
{
  static int counted = 41;
  int        i, j;

  memset (f, 0, sizeof (struct frame));
  f->tag = 't';   f->head.kind = 2;   f->head.length = 300000;   f->roomy.c = 'r';   f->roomy.i = 77;

  for (i = 0; i < 4; i++)   { f->ids [i] = 100 + i;   f->quad [i] = 200 + i; }
  for (i = 0; i < 2; i++)   for (j = 0; j < 3; j++)   f->grid [i][j] = i * 10 + j + 0.5;
  for (i = 0; i < 2; i++)   { f->heads [i].kind = (uint8_t) (5 + i);   f->heads [i].length = 600000 + i; }

  strcpy (f->name, "name");
  f->count = &counted;         f->text = "text";   f->tint = DEEP;   f->real = 2.25L;   f->s = -12;
  f->low  = 5;                 f->wide = 1000000000;                 f->last = 'z';
}

static double frame_sum (const struct frame* f)     /* Of what Ada writes. */
{
  return f->tag + f->head.length + f->ids [3] + f->grid [1][2] + f->quad [0] + f->heads [1].length + f->name [0]
       + *f->count + (int) f->tint + (double) f->real + f->s + f->low + f->wide + f->last;
}

static int    frame_roomy  (const struct frame* f)               { return f->roomy.c + f->roomy.i; }

static void   held_fill    (struct holds_either* h)              { h->c = 'c';   h->e.d = 6.5;   h->last = 'l'; }
static int    held_int     (const struct holds_either* h)        { return h->e.i + h->last; }
static void   zero_fill    (struct packed_zero* z)               { z->c = 'c';   z->d = 'd'; }
static void   two_fill     (struct by_two* t)                    { t->c = 'c';   t->i = 2;   t->d = 2.5;   t->s = -2;   t->e = 'e'; }
static double two_sum      (const struct by_two* t)              { return t->c + t->i + t->d + t->s + t->e; }
static void   four_fill    (struct by_four* f)                   { f->c = 'c';   f->d = 4.5;   f->i = 4;   f->l = 4000000000L;   f->e = 'e'; }
static void   eight_fill   (struct by_eight* e)                  { e->c = 'c';   e->ld = 8.5L;   e->e = 'e'; }
static void   bits_fill    (struct eight_bits* b)                { b->a = 5;   b->b = 100;   b->c = 1000000000;   b->d = 'd'; }
static int    bits_sum     (const struct eight_bits* b)          { return b->a + b->b + b->c + b->d; }
static void   holder_set   (struct holds_packed* h)              { h->c = 'c';   h->held = packed_made (9, 9000000000ULL, 90);   h->after = 99; }

static struct packed_open* open_made  (uint8_t count)                 { struct packed_open* o = (struct packed_open*) malloc (sizeof (struct packed_open) + count * sizeof (uint32_t));   int i;   o->count = count;   for (i = 0; i < count; i++) o->data [i] = 10 * (i + 1);   return o; }
static uint32_t            open_sum   (const struct packed_open* o)   { uint32_t sum = 0;   int i;   for (i = 0; i < o->count; i++) sum += o->data [i];   return sum; }
static void                open_freed (struct packed_open* o)         { free (o); }

static int size_of_packed (int which)
{
  switch (which)
  {
    case  1: return (int) sizeof (packed_record);
    case  2: return (int) sizeof (struct frame_head);
    case  3: return (int) sizeof (struct frame);
    case  4: return (int) sizeof (union  packed_either);
    case  5: return (int) sizeof (struct holds_either);
    case  6: return (int) sizeof (struct packed_zero);
    case  7: return (int) sizeof (struct by_two);
    case  8: return (int) sizeof (struct by_four);
    case  9: return (int) sizeof (struct by_eight);
    case 10: return (int) sizeof (struct eight_bits);
    case 11: return (int) sizeof (struct in_four);
    case 12: return (int) sizeof (struct after_pop);
    case 13: return (int) sizeof (struct holds_packed);
    case 14: return (int) sizeof (struct packed_text);
    default: return (int) sizeof (struct packed_nest);
  }
}

static void     nest_fill (struct packed_nest* n)         { n->c = 'c';   n->in.d = 'd';   n->in.m = 6000000000ULL;   n->n = 60;   n->k = 7000000000ULL; }
static uint64_t nest_sum  (const struct packed_nest* n)   { return n->c + n->in.d + n->in.m + n->n + n->k; }


/* The keywords of GNU C and of C11 which the parser did not know: each was a syntax error which ended the run
   (2026-12-18). What is declared with one is bound as it is without it. */

__extension__ typedef long long kw_wide_t;

_Static_assert (sizeof (kw_wide_t) == 8, "a 'long long' is of eight bytes");

static __inline__ int             kw_inline   (int a)                                 { return a + 1; }
static __inline   int             kw_inline_2 (int a)                                 { return a + 2; }
static kw_wide_t                  kw_wide     (__const char* text, __signed__ char c)   { return (kw_wide_t) strlen (text) + c; }
static int                        kw_restrict (const char* __restrict a, const char* __restrict__ b, const char* restrict c)   { return a [0] + b [0] + c [0]; }
static int                        kw_volatile (__volatile__ int* v)                   { return *v + 1; }
static __typeof__ (1L)            kw_typeof   (__typeof__ (2.5) d)                    { return (long) d; }
static _Noreturn void             kw_stop     (void)                                  { exit (3); }

static int                        kw_labelled (int a) __asm__ ("kw_labelled_as");     /* The label of the assembler is no part of the binding. */
static int                        kw_labelled (int a)                                 { return a * 2; }
static int                        kw_pure     (int a) __attribute__ ((const, unused));
static int                        kw_pure     (int a)                                 { return a + 3; }
__attribute__ ((noinline)) static int kw_apart (int a __attribute__ ((unused)), int b)   { return b; }

typedef int (*kw_call_t) (int) __attribute__ ((const));
static int                        kw_called   (kw_call_t call, int a)                 { return call (a); }

struct kw_atomic { _Atomic int count;   _Atomic (long) total;   char last; };

static void                       kw_atomic_fill (struct kw_atomic* a)                { a->count = 3;   a->total = 4000000000L;   a->last = 'l'; }

_Thread_local int                 kw_per_thread = 6;                                  /* Each thread has its own. */
static unsigned __int128          kw_huge     (void)                                  { return 1; }     /* A number of 128 bits, since 2026-12-23. */
static int                        kw_last     (void)                                  { return 99; }    /* What follows them all is read. */


/* The layout which an attribute states (2026-12-18): 'packed', by which the members of a structure are aligned as a
   byte is, and 'aligned', by which the structure is aligned to so many bytes at least. Until then neither was read. */

struct at_packed                       { char c;   long l;   int i; } __attribute__ ((packed));          /* After the closing brace, */
struct __attribute__ ((__packed__)) at_leading { char c;   double d;   short s; };                      /* and after the keyword.   */

typedef struct { uint8_t kind;   uint64_t start;   uint32_t id; } __attribute__ ((packed)) at_named;     /* Ahead of the name of a typedef. */

struct at_aligned { char c;   int i; } __attribute__ ((aligned (16)));                                   /* Of sixteen bytes. */
struct at_both    { char c;   long l;   int i; } __attribute__ ((packed, aligned (8)));                  /* Packed, and of a multiple of eight. */

typedef struct __attribute__ ((__packed__)) __attribute__ ((aligned (8)))                                /* As the records of CUPTI are. */
{
  uint32_t   kind;
  uint64_t   start;
  uint8_t    flag;
} at_activity;

struct at_outer   { char c;   struct { char d;   long m; } in;   long k; } __attribute__ ((packed));    /* The structure within is not packed, */
struct at_inner   { char c;   struct { char d;   long m; } __attribute__ ((packed)) in;   long k; };    /* and here it alone is.               */
struct at_bits    { char c;   int a : 3;   int b : 30;   char d; } __attribute__ ((packed));            /* The bit-fields follow one another.  */
union  at_either  { char c;   long l; } __attribute__ ((packed));
struct at_holds   { char c;   struct at_packed p;   union at_either e;   struct at_aligned a;   char d; };

struct at_member  { char c;   long l __attribute__ ((packed));   int i; };                              /* An attribute which packs a member:   */
struct at_alignas { char c;   _Alignas (8) char d;   char e; };                                         /* C alone makes it. One which aligns one is followed. */

#define AT_PACK     _Pragma ("pack (push, 1)")                                                           /* The pragma as an operator, which a macro may hold. */
#define AT_UNPACK   _Pragma ("pack (pop)")

AT_PACK
struct at_pragma  { char c;   long l; };
AT_UNPACK
struct at_after   { char c;   long l; };

static void   at_packed_fill   (struct at_packed* p)         { p->c = 'c';   p->l = 5000000000L;   p->i = 55; }
static long   at_packed_sum    (const struct at_packed* p)   { return p->c + p->l + p->i; }
static void   at_leading_fill  (struct at_leading* l)        { l->c = 'c';   l->d = 1.5;   l->s = -7; }
static void   at_named_fill    (at_named* n)                 { n->kind = 4;   n->start = 6000000000ULL;   n->id = 66; }
static void   at_aligned_fill  (struct at_aligned* a)        { a->c = 'c';   a->i = 16; }
static void   at_both_fill     (struct at_both* b)           { b->c = 'c';   b->l = 7000000000L;   b->i = 77; }
static void   at_activity_fill (at_activity* a)              { a->kind = 8;   a->start = 8000000000ULL;   a->flag = 1; }
static long   at_activity_sum  (const at_activity* a)        { return (long) (a->kind + a->start + a->flag); }
static void   at_outer_fill    (struct at_outer* o)          { o->c = 'c';   o->in.d = 'd';   o->in.m = 9000000000L;   o->k = 99; }
static void   at_inner_fill    (struct at_inner* i)          { i->c = 'c';   i->in.d = 'd';   i->in.m = 1000000000000L;   i->k = 11; }
static void   at_bits_fill     (struct at_bits* b)           { b->c = 'c';   b->a = -3;   b->b = 500000000;   b->d = 'd'; }
static int    at_bits_sum      (const struct at_bits* b)     { return b->c + b->a + b->b + b->d; }
static void   at_holds_fill    (struct at_holds* h)          { h->c = 'c';   at_packed_fill (&h->p);   h->e.l = 12;   at_aligned_fill (&h->a);   h->d = 'd'; }
static void   at_member_fill   (struct at_member* m)         { m->c = 'c';   m->l = 13000000000L;   m->i = 13; }
static void   at_alignas_fill  (struct at_alignas* a)        { a->c = 'c';   a->d = 'd';   a->e = 'e'; }
static void   at_pragma_fill   (struct at_pragma* p)         { p->c = 'c';   p->l = 14000000000L; }

static int at_size_of (int which)
{
  switch (which)
  {
    case  1: return (int) sizeof (struct at_packed);
    case  2: return (int) sizeof (struct at_leading);
    case  3: return (int) sizeof (at_named);
    case  4: return (int) sizeof (struct at_aligned);
    case  5: return (int) sizeof (struct at_both);
    case  6: return (int) sizeof (at_activity);
    case  7: return (int) sizeof (struct at_outer);
    case  8: return (int) sizeof (struct at_inner);
    case  9: return (int) sizeof (struct at_bits);
    case 10: return (int) sizeof (union  at_either);
    case 11: return (int) sizeof (struct at_holds);
    case 12: return (int) sizeof (struct at_pragma);
    case 13: return (int) sizeof (struct at_after);
    case 14: return (int) sizeof (struct kw_atomic);
    case 15: return (int) sizeof (struct at_member);
    default: return (int) sizeof (struct at_alignas);
  }
}

static int at_alignment_of (int which)
{
  switch (which)
  {
    case  1: return (int) _Alignof (struct at_packed);
    case  4: return (int) _Alignof (struct at_aligned);
    case  5: return (int) _Alignof (struct at_both);
    case  6: return (int) _Alignof (at_activity);
    case 10: return (int) _Alignof (union  at_either);
    default: return (int) _Alignof (struct at_holds);
  }
}


/* Members whose names differ by their case alone, which are one name of Ada: the later of two is prefixed. (Until
   2026-12-18 each was declared by its name, and the spec did not compile: the replies of the X input extension have
   'repType' and 'RepType'.) */

typedef struct { unsigned char repType;   unsigned char RepType;   int length; } cased_reply;

union  cased_either { int word;   float Word;   char WORD [4]; };
struct cased_bits   { unsigned flag : 1;   unsigned Flag : 3;   unsigned FLAG : 4; };
struct cased_words  { int at;   int At;   long abc;   char Abc;   short ABC;   int the_Abc; };     /* A reserved word of Ada among them, and a name which the prefix makes. */
struct cased_lists  { int list [3];   int List [2];   struct { int a; } part;   struct { int b; } Part; };

static void cased_reply_fill  (cased_reply *r)                { r->repType = 1;   r->RepType = 2;   r->length = 3; }
static int  cased_reply_sum   (const cased_reply *r)          { return r->repType * 100 + r->RepType * 10 + r->length; }
static void cased_either_fill (union cased_either *e)         { e->Word = 1.5f; }
static int  cased_either_word (const union cased_either *e)   { return e->word; }
static void cased_bits_fill   (struct cased_bits *b)          { b->flag = 1;   b->Flag = 5;   b->FLAG = 9; }
static int  cased_bits_sum    (const struct cased_bits *b)    { return b->flag * 100 + b->Flag * 10 + b->FLAG; }
static void cased_words_fill  (struct cased_words *w)         { w->at = 1;   w->At = 2;   w->abc = 3;   w->Abc = 'd';   w->ABC = 5;   w->the_Abc = 6; }
static long cased_words_sum   (const struct cased_words *w)   { return w->at * 100000L + w->At * 10000L + w->abc * 1000L + (w->Abc - 'a') * 100L + w->ABC * 10L + w->the_Abc; }
static void cased_lists_fill  (struct cased_lists *l)         { l->list [2] = 1;   l->List [1] = 2;   l->part.a = 3;   l->Part.b = 4; }
static int  cased_lists_sum   (const struct cased_lists *l)   { return l->list [2] * 1000 + l->List [1] * 100 + l->part.a * 10 + l->Part.b; }


/* A structure, a union and an enumeration whose name a function or a variable has too. C keeps the names of tags apart
   from the others: 'struct stat' and the function 'stat' of the C library are two names. In Ada the structure is a
   package of its own, and the function or the variable is declared in the binding package; an enumeration is a type
   of the package of the module, where a variable of its name is prefixed. (Until 2026-12-18 the core gave the later of
   the two no symbol, with warning 302: the function or the variable was left out, or the structure was one which is
   declared and not defined. Found by 'fann_error' of FANN; so are 'sysinfo', 'statfs' and 'mallinfo' of the C
   library.) */

struct tag_status { int size;   int mode; };

static int tag_status (const char *path, struct tag_status *into)   { into->size = path ? 12 : 0;   into->mode = 7;   return path ? 0 : -1; }

struct tag_gauge;                                                   /* The function is declared ahead of its structure. */
static int tag_gauge (const struct tag_gauge *g);
struct tag_gauge { int level;   int limit; };
static int tag_gauge (const struct tag_gauge *g)                    { return g->level * 10 + g->limit; }

union tag_cell { int whole;   float real; };

static int tag_cell (union tag_cell *c)                             { c->whole = 9;   return 1; }

enum tag_mode { tag_mode_off, tag_mode_on };

static int tag_mode (enum tag_mode m)                               { return m == tag_mode_on ? 10 : 20; }

struct tag_config { int level;   int depth; };                      /* A variable of its structure, */
struct tag_config tag_config = { 5, 6 };

union tag_onion { int cheese;   char rind [4]; };                   /* of its union, */
union tag_onion tag_onion = { 11 };

enum tag_action { tag_action_abort, tag_action_exit, tag_action_throw };
enum tag_action tag_action = tag_action_exit;                       /* and of its enumeration. */

int tag_count = 3;                                                  /* A variable of a number, ahead of the structure of its name. */
struct tag_count { int from;   int to; };

static int tag_config_sum (void)                                    { return tag_config.level * 10 + tag_config.depth; }
static int tag_onion_now  (void)                                    { return tag_onion.cheese; }
static int tag_action_now (void)                                    { return (int) tag_action; }
static int tag_count_sum  (const struct tag_count *c)               { return tag_count + c->from + c->to; }

/* A member which has the name of the tag of its type, which is declared with it. (Until 2026-12-18 such a member was
   left out, with the same warning, and the wrapper did not compile: its check of the layout of the structure failed.) */

struct tag_member
{
  enum   tag_shade  { tag_dark, tag_light }   tag_shade;
  char                                        letter;
  struct tag_inner  { int a;   int b; }       tag_inner;
  union  tag_either { int whole;   float real; }   tag_either;
  int                                         last;
};

static void tag_member_fill (struct tag_member *m)         { m->tag_shade = tag_light;   m->letter = 'm';   m->tag_inner.a = 4;   m->tag_inner.b = 3;   m->tag_either.whole = 5;   m->last = 6; }
static int  tag_member_sum  (const struct tag_member *m)   { return (int) m->tag_shade * 10000 + m->tag_inner.a * 1000 + m->tag_inner.b * 100 + m->tag_either.whole * 10 + m->last; }


/* A member which a nested structure with a name declares is in its place among the members. (Until 2026-12-18 it was
   the first of its record: the parser made it a member of the outer structure at once, ahead of the members which it
   had read before it, in upstream too, where the order matters to no language. The checks of the layout failed, and
   the wrapper did not compile. One with no name was in its place.) */

struct nest_outer  { char c;   struct nest_within { char d;   int j; } held;   int k; };

struct nest_deep   { char c;   struct nest_mid { char d;   struct nest_leaf { int x; } leaf;   short e; } mid;   int f; };     /* One within another. */

struct nest_forms  { char c;   struct nest_pt { int x;   int y; } *ptr, arr [3], one;   char z; };                              /* A pointer, an array and an object, of one declaration. */

union  nest_either { int whole;   struct nest_pair { short a, b; } pair;   double real; };

struct nest_bits   { unsigned a : 3;   unsigned : 5;   struct nest_in { char q; } within;   unsigned b : 4;   int last; };      /* Among bit-fields, one of them with no name. */

struct nest_mixed  { char c;   union { int i;   float f; };   struct nest_named { int n; } named;   struct { int u; } unnamed;   int last; };

static void nest_outer_fill  (struct nest_outer *o)          { o->c = 'c';   o->held.d = 'd';   o->held.j = 7;   o->k = 9; }
static int  nest_outer_sum   (const struct nest_outer *o)    { return o->held.j * 10 + o->k; }
static void nest_deep_fill   (struct nest_deep *d)           { d->c = 1;   d->mid.d = 2;   d->mid.leaf.x = 3;   d->mid.e = 4;   d->f = 5; }
static int  nest_deep_sum    (const struct nest_deep *d)     { return d->c * 10000 + d->mid.d * 1000 + d->mid.leaf.x * 100 + d->mid.e * 10 + d->f; }
static void nest_forms_fill  (struct nest_forms *f)          { static struct nest_pt far = { 8, 9 };   f->c = 1;   f->ptr = &far;   f->arr [2].y = 4;   f->one.x = 5;   f->z = 6; }
static int  nest_forms_sum   (const struct nest_forms *f)    { return f->ptr->x * 10000 + f->ptr->y * 1000 + f->arr [2].y * 100 + f->one.x * 10 + f->z; }
static void nest_either_fill (union nest_either *e)          { e->pair.a = 3;   e->pair.b = 4; }
static int  nest_either_sum  (const union nest_either *e)    { return e->pair.a * 10 + e->pair.b; }
static void nest_bits_fill   (struct nest_bits *b)           { b->a = 5;   b->within.q = 'q';   b->b = 9;   b->last = 4; }
static int  nest_bits_sum    (const struct nest_bits *b)     { return b->a * 1000 + (b->within.q - 'a') * 100 + b->b * 10 + b->last; }
static void nest_mixed_fill  (struct nest_mixed *m)          { m->c = 1;   m->i = 2;   m->named.n = 3;   m->unnamed.u = 4;   m->last = 5; }
static int  nest_mixed_sum   (const struct nest_mixed *m)    { return m->i * 1000 + m->named.n * 100 + m->unnamed.u * 10 + m->last; }


/* An enumeration with a literal which has the name of the array type that the module declares beside the enumeration
   ('<name>_array'): the literal keeps its name, which a program of C knows it by, and the array type is suffixed.
   (Until 2026-12-18 both had the name, and the spec did not compile. Found by 'enum json_type', of json-c, whose
   literals are 'json_type_null', 'json_type_array' and five more.) */

enum part_type { part_type_none, part_type_array, part_type_text };

static enum part_type part_type_after  (enum part_type t)   { return t == part_type_text ? part_type_none : (enum part_type) (t + 1); }
static int            part_types_count (const enum part_type *types, int n, enum part_type which)
{
  int i, count = 0;
  for (i = 0; i < n; i++) if (types [i] == which) count++;
  return count;
}


/* A ring of packages which closes through the functions of two structures whose layout is not known, and a pointer to
   a function. The members of such a structure are reached by functions: the one of 'scope_rec' which reaches 'options'
   gives a pointer to a pointer of an 'option_rec', which a limited view does not show, and the one of 'option_rec'
   which reaches 'parse' gives a pointer to an 'option_parse'. Each so needs the whole of the next, and the package of
   'option_parse', whose profile points to a 'scope_rec', has a limited view of that one. (Until 2026-12-18 it had the
   whole of it, as the functions of a package were not followed, and none of the three specs compiled: 'circular unit
   dependency'. Found by libconfuse, whose 'cfg_t' and 'cfg_opt_t' each have a member which is a pointer to a function
   that takes a 'va_list' or a 'FILE', neither of which the tool is shown.) */

#ifndef SWIG
typedef struct { double parts [3]; } hidden_part;     /* A type which the tool is not shown. */
#endif

typedef struct scope_rec  scope_t;
typedef struct option_rec option_t;

typedef int (*option_parse) (scope_t *scope, option_t *option, int value);

struct scope_rec  { int depth;    option_t *options;    hidden_part hidden; };
struct option_rec { int weight;   option_parse parse;   hidden_part hidden; };

static int scope_parsed (scope_t *s, int value)   { return s->options->parse (s, s->options, value); }
static int scope_depth  (const scope_t *s)        { return s->depth + s->options->weight; }


/* A longer ring, which closes through a structure whose layout is not known and which names neither end of it. The
   profile of 'plot_hook' points to a 'plot_t', whose function which reaches 'state' gives a pointer to a pointer of a
   'plot_state'; that one, whose layout is not known either, points to a 'plot_stack', which points to the
   'plot_hooks', two members of which are 'plot_hook's. A structure whose layout is not known has no component, so
   what it is made of was not followed beyond it, and the package of 'plot_hook' had the whole of that of 'plot_t':
   it is made of what the functions which reach its members point to, as another is of its components. (Until
   2026-12-18 none of the specs of the ring compiled. Found by the 'Agraph_t', 'Agclos_t', 'Agcbstack_t',
   'Agcbdisc_t' and 'agobjfn_t' of Graphviz.) */

typedef struct plot_rec   plot_t;
typedef struct plot_state plot_state;

typedef int (*plot_hook) (plot_t *plot, int by);

struct plot_hooks { plot_hook added;   plot_hook removed; };
struct plot_stack { struct plot_hooks *hooks;   int depth; };
struct plot_state { struct plot_stack *stack;   hidden_part hidden; };
struct plot_rec   { plot_state *state;   int points;   hidden_part hidden; };

static int plot_added (plot_t *p, int by)   { return p->state->stack->hooks->added (p, by) + p->state->stack->depth; }


/* A qualifier beside the definition of a structure, a union or an enumeration: ahead of its keyword, as a table
   which is never written is declared, and after its closing brace. Upstream's grammar has a place for neither, so
   each was a syntax error. What a definition with a tag declares so is of the constant type. One with no tag is
   named by what the typedef declares, a name of a constant type, and C has no name for the type less its qualifier:
   a function which takes or returns one by value is left out, as its wrapper function could declare no object of it
   which it then gives a value ('grid_rows', 'step_twice'). (Until 2026-12-18 nothing of a header which has such a
   definition was bound. Found by 'typedef SLCONST struct _pSLang_CStruct_Field_Type { ... }
   SLang_CStruct_Field_Type;' of S-Lang, which has a comment between the tag and the brace too.) */

typedef const struct field_rec   /* A comment between the tag and the brace. */
{
  int         offset;
  const char *name;
}
field_t;

static field_t*   field_at     (int index)       { static field_t the_fields [2] = { { 4, "first" }, { 8, "second" } };   return &the_fields [index]; }
static int        field_offset (field_t *f)      { return f->offset; }

const struct span_rec { int from;   int to; }   whole_span = { 3, 40 },   *the_span = &whole_span;

typedef struct gauge_rec { int low;   int high; }   const gauge_t;

static gauge_t*   gauge_of    (void)             { static gauge_t the_gauge = { 2, 9 };   return &the_gauge; }
static int        gauge_width (gauge_t *g)       { return g->high - g->low; }

typedef const struct { int rows;   int columns; }   grid_t;

static int        grid_cells (grid_t *g)         { return g->rows * g->columns; }
static int        grid_rows  (grid_t  g)         { return g.rows; }                /* Left out. */

typedef const volatile struct port_rec { int status;   int mask; }   port_t;
typedef volatile union word_rec { int whole;   unsigned char parts [4]; }   word_t;

static int        port_ready (port_t *p)         { return p->status & p->mask; }
static int        word_whole (word_t *w)         { return w->whole; }

const enum glaze { glaze_pale = 3, glaze_deep = 7 }   the_glaze = glaze_deep;

typedef const enum { step_up, step_down = 5 }   step_t;
typedef const enum pace { pace_slow, pace_fast = 9 }   pace_t;

static int        step_of    (step_t *s)         { return (int) *s; }
static int        step_twice (step_t  s)         { return 2 * (int) s; }           /* Left out. */
static int        pace_of    (pace_t  p)         { return (int) p; }
static pace_t     pace_after (pace_t  p)         { return p == pace_slow ? pace_fast : pace_slow; }

struct shelf { const struct slot { int place;   int length; } first;   int count; };

static struct shelf*   shelf_of (void)      { static struct shelf the_shelf = { { 11, 6 }, 2 };   return &the_shelf; }


/* A function which returns a constant structure by value: by its own qualifier, by a typedef of a constant structure,
   and by a typedef of such a typedef. The wrapper function holds what it hands back in an object which it then gives
   its value, so that object is of the type less its qualifier. (Until 2026-12-18 it was declared with the type as it
   is written, and the wrapper did not compile, 'assignment of read-only variable 'jresult''; and the core took the
   qualifier off one typedef alone, so that its own 'result' of an 'entry_t' was constant too.) */

typedef field_t   entry_t;

static field_t                 field_made (int offset)     { struct field_rec made = { offset, "made" };       return made; }
static entry_t                 entry_made (int offset)     { struct field_rec made = { offset, "entered" };    return made; }
static const struct span_rec   span_made  (int from)       { struct span_rec  made = { from, from + 10 };      return made; }


/* A parameter which is a function, with its name in brackets. The grammar reads the brackets with the name as a
   function which takes a 'visit_fn', there being no telling a name from a type there, and the parameters which follow
   then make a function which returns that function, which C has not: so the one identifier is the name. (Until
   2026-12-18 the parameter was of that type, and the function was left out; and until earlier that day its wrapper
   function was written all the same, and did not compile. Found by 'int cap_launcher_callback (cap_launch_t attr,
   int (callback_fn) (void *detail));' of libcap.) */

static int   visited (int start, int (visit_fn) (int value), int (*plain_fn) (int value))     { return start + visit_fn (4) + plain_fn (1); }
static int   (bracketed) (int value)                                                           { return value + 1; }


/* A typedef of a type which the compiler has of itself (its list of arguments, as its <stdarg.h> names it) is a type
   which is not known, as the type itself is: what takes or returns one is left out, with a warning, and the wrapper
   compiles. (Until 2026-12-18 such a typedef was an address: the wrapper function of 'sum_own' assigned a list, an
   array, and did not compile, and 'broad_twice' was given an address where C passes its number. Found by <stdio.h>
   of the C library, with the headers which it includes. Since 2026-12-23 the integer of 128 bits is a number, and so
   is a typedef of it: 'broad_twice' takes and gives one, where until then it was left out.) */

typedef __builtin_va_list own_list;
typedef __int128          broad_t;

static int     sum_own     (int count, own_list list)   { return sum_list (count, list); }

/* So is one of the name which the compiler's <stdarg.h> gives it, where that header is not shown, as <stdio.h> has it for GCC. */
typedef __gnuc_va_list    their_list;
static int     sum_theirs  (int count, their_list list)      { return sum_list (count, list); }
static int     sum_gnuc    (int count, __gnuc_va_list list)  { return sum_list (count, list); }
static int     sum_by_own  (int count, ...)             { own_list list;   int sum;   va_start (list, count);   sum = sum_own (count, list);   va_end (list);   return sum; }
static broad_t broad_twice (broad_t value)              { return value + value; }
static int     broad_low   (int value)                  { return (int) broad_twice (value); }


/* A '#define' which stands within the braces of an enumeration. The C library declares the kinds of a real number
   so, each with a macro of its own name, which the preprocessor hands on as a constant where it stands: between the
   '=' and the value of its enumerator. One which has the name of an enumerator is that enumerator, and makes no
   constant of its own; any other is a constant, as it is where it stands outside the braces. (Until 2026-12-18 one
   which stands ahead of a value was a syntax error, which ended the run: <math.h> and <fenv.h> of the C library. One
   which stands between two enumerators was read, in upstream too, and made no constant, with nothing said.) */

enum
  {
    FPC_NAN =
# define FPC_NAN 0
      FPC_NAN,
    FPC_INFINITE =
# define FPC_INFINITE 1
      FPC_INFINITE,
# define FPC_KINDS 3
    FPC_ZERO =
# define FPC_ZERO 2
      FPC_ZERO
  };

enum shade_kind { SHADE_LIGHT,
#define SHADE_USUAL SHADE_DARK
                  SHADE_DARK = 4
#define SHADE_MOST 4
                };

static int within_braces (int which)
{
  static const int the_values [] = { FPC_NAN, FPC_INFINITE, FPC_ZERO, FPC_KINDS, SHADE_USUAL, SHADE_MOST };
  return the_values [which];
}


/* The typedef by which C declares 'wchar_t', as the compiler's <stddef.h> has it. The name is a type of the language
   to the parser, in C too, so the declaration is passed over, and what is declared with the name after it is of the
   wide character as it was. (Until 2026-12-18 the typedef was a syntax error, which ended the run: <stdlib.h> and
   <wchar.h> of the C library, with the headers which they include.) */

#ifndef __WCHAR_TYPE__
#define __WCHAR_TYPE__ int
#endif

typedef __WCHAR_TYPE__ wchar_t;
typedef   __WCHAR_TYPE__   /* Again, as C allows, with a comment within it. */
  wchar_t ;
typedef wchar_t        wide_unit;

static wchar_t   wide_after  (wchar_t   unit)     { return unit + 1; }
static wide_unit wide_before (wide_unit unit)     { return unit - 1; }


/* Structures whose member names are macros by the end of the header, as those of 'siginfo_t' and of 'struct sigaction'
   of the C library are ('#define si_pid _sifields._kill.si_pid'). The wrapper includes the header whole, so wherever
   it names such a member the macro is put aside: in the name which it gives a structure of no name that a member
   declares, and in the checks of layout. (Until 2026-12-18 the wrapper did not compile, or, where the macro names
   another member of the same structure, checked the place of that one.) The functions stand ahead of the macros. */

typedef struct {
  int notice_no;
  union {
    int pad [4];
    struct { int nt_pid;     int nt_uid; }       _sent;
    struct { int nt_timer;   int nt_overrun; }   _timed;
  } _parts;
} notice_t;

struct reaction { union { int (*ra_handler) (int);   long (*ra_action) (int, void *); } handler_of;   int ra_flags; };

struct swapped  { int lead_part;   long follow_part;   char tail_part; };

struct carrier  { struct { int inner_a;   long inner_b; } part_of;   struct { char other_a; } rest_of;   int last_of; };

static void notice_fill   (notice_t *n)                { n->notice_no = 1;   n->_parts._sent.nt_pid = 2;   n->_parts._sent.nt_uid = 3; }
static int  notice_sum    (notice_t *n)                { return n->notice_no + 10 * n->_parts._sent.nt_pid + 100 * n->_parts._sent.nt_uid; }
static int  swapped_sum   (struct swapped *s)          { return s->lead_part + 10 * (int) s->follow_part + 100 * s->tail_part; }
static int  carrier_sum   (struct carrier *c)          { return c->part_of.inner_a + 10 * (int) c->part_of.inner_b + 100 * c->rest_of.other_a + 1000 * c->last_of; }
static int  reaction_less (int value)                  { return value - 1; }
static void reaction_set  (struct reaction *r)         { r->handler_of.ra_handler = reaction_less;   r->ra_flags = 5; }
static int  reaction_of   (struct reaction *r, int v)  { return r->handler_of.ra_handler (v) + r->ra_flags; }

#define nt_pid       _parts._sent.nt_pid
#define nt_uid       _parts._sent.nt_uid
#define ra_handler   handler_of.ra_handler
#define lead_part    follow_part
#define inner_a      inner_b
#define part_of      rest_of


/* The real numbers which C names by their size, and which have the form of a real number that Ada has ('_Float32',
   '_Float64', '_Float32x' and '_Float64x', of C23, by which <math.h> declares a function of each of its own): each is
   the number of C which it is laid out and passed as, 'float', 'double', 'double' and 'long double'. (Until
   2026-12-18 they were types which are not known: what named one was left out, with a warning, and a structure with
   a member of one was made by C alone.) */

typedef _Float64 sized_real_t;

struct sized_reals { char sr_lead;   _Float32 sr_narrow;   char sr_next;   _Float64 sr_broad;   char sr_third;   _Float64x sr_widest;   _Float32x sr_wider;   _Float32 sr_row [2]; };

_Float64 sized_scale = 2.0;

static _Float32       sized_narrowed (_Float64 x)                    { return (_Float32) x; }
static _Float64x      sized_widened  (_Float32x x)                   { return x; }
static sized_real_t   sized_scaled   (sized_real_t x, _Float32 by)   { return x * by * sized_scale; }
static void           sized_halve    (_Float64x* x)                  { *x /= 2; }
static int            sized_size     (void)                          { return (int) sizeof (struct sized_reals); }
static void           sized_fill     (struct sized_reals* s)         { s->sr_lead = 'l';   s->sr_narrow = 0.5f;   s->sr_next = 'n';   s->sr_broad = 1.5;   s->sr_third = 't';   s->sr_widest = 2.5L;   s->sr_wider = 3.5;   s->sr_row [0] = 4;   s->sr_row [1] = 5; }
static _Float64       sized_sum      (const struct sized_reals* s)   { return s->sr_narrow + s->sr_broad + (_Float64) s->sr_widest + s->sr_wider + s->sr_row [0] + s->sr_row [1]; }

#define SIZED_QUARTER   ((_Float32) 0.25)

static _Float32       sized_fourth   (void)                          { return SIZED_QUARTER; }


/* A '#define' which is a string of UTF-16 or of UTF-32 is a pointer to its characters, of the type which its prefix
   says. In C the names of those types are of a header, '<uchar.h>', which this one does not include: the wrapper
   takes the type from a string of the prefix. (Until 2026-12-18 each was a narrow string of the same text.) */

#define SR_TITLE_16   u"title"
#define SR_TITLE_32   U"t\U0001F600" "two"


/* A variable which '__asm__' gives a label has that label for its symbol, by which Ada imports it: one alone, two of
   the names of one declaration with one between them which has none, a label which is joined of two strings, an
   array, a pointer, and the variables which follow the body of a structure and of an enumeration. A function with a
   label is called through the wrapper, and the variable which follows it has no label of it. (Until 2026-12-18 each
   label was passed over, the variable was imported by its own name, and a program which named it did not link.)

   One which is kept in a register has no symbol, as its label names the register, and is left out. */

int             lb_level     __asm__ ("lb_level_as_linked") = 7;
int             lb_first     __asm__ ("lb_first_as_linked") = 1,   lb_second = 2,   lb_third __asm__ ("lb_third" "_as_linked") = 3;
double          lb_rates [3] __asm__ ("lb_rates_as_linked") = { 1.5, 2.5, 3.5 };
int*            lb_place     __asm__ ("lb_place_as_linked") = &lb_second;
struct lb_pair  { int left, right; }   lb_one __asm__ ("lb_one_as_linked") = { 4, 5 },   lb_other = { 6, 7 };
enum   lb_tone  { lb_low, lb_high }    lb_now __asm__ ("lb_now_as_linked") = lb_high;

int             lb_more      (int x) __asm__ ("lb_more_as_linked");
int             lb_plain     = 9;
int             lb_more      (int x)   { return x + 1; }

#if defined (SWIG) || defined (__x86_64__)
register long   lb_held      __asm__ ("r14");
#endif

static int      lb_read_level (void)   { return lb_level; }
static double   lb_rate       (int i)  { return lb_rates [i]; }
static int      lb_sum        (void)   { return   lb_first + lb_second + lb_third + lb_one.left + lb_one.right
                                                + lb_other.left + lb_other.right + (int) lb_now + *lb_place; }


/* A macro whose value is the size of a structure, or is worked out from one, is a constant which the wrapper gives:
   the tool lays a structure out after its constants are made, and the compiler knows the size. The constant is of
   the type which C gives the expression. (Until 2026-12-18 each was left out, with a warning.) The size of an
   enumeration which is written with its keyword is worked out by the tool. A structure which is declared and not
   defined has no size, and a macro of it is left out still. */

struct sz_spot    { int x, y;   char tag; };
typedef struct sz_spot sz_spot_t;
union  sz_either  { int i;   double d;   char c [12]; };
struct sz_unseen;

#define SIZE_OF_SPOT        sizeof (struct sz_spot)
#define SIZE_OF_SPOT_T      sizeof (sz_spot_t)
#define SIZE_OF_TWO_SPOTS   sizeof (struct sz_spot [2])
#define SIZE_OF_EITHER      sizeof (union sz_either)
#define SIZE_AND_FOUR       (sizeof (sz_spot_t) + 4)
#define SIZE_IN_INTS        (sizeof (sz_spot_t) / sizeof (int))
#define SIZE_LESS_TWENTY    ((int) sizeof (sz_spot_t) - 20)
#define SIZE_OF_TONE        sizeof (enum lb_tone)
#define SIZE_OF_UNSEEN      sizeof (struct sz_unseen)

static unsigned long  sz_compiled (int which)
{
  switch (which)
    {
    case 0:    return SIZE_OF_SPOT;
    case 1:    return SIZE_OF_SPOT_T;
    case 2:    return SIZE_OF_TWO_SPOTS;
    case 3:    return SIZE_OF_EITHER;
    case 4:    return SIZE_AND_FOUR;
    case 5:    return SIZE_IN_INTS;
    default:   return SIZE_OF_TONE;
    }
}

static int            sz_less_twenty (void)   { return SIZE_LESS_TWENTY; }


/* A typedef whose alignment is no number: it is worked out as the length of an array is, and the last which is
   stated is the one. (Until 2026-12-18 a number alone was read, and each structure here failed its check of
   layout, so the wrapper did not compile.) */
enum { ax_two = 2 };
#define AX_FOUR 4
typedef long   Ax_sized  __attribute__ ((aligned (sizeof (short))));                     /* Of eight, aligned to two. */
typedef long   Ax_named  __attribute__ ((aligned (ax_two)));                             /* By a literal of an enumeration. */
typedef double Ax_halved __attribute__ ((aligned (AX_FOUR / 2)));                        /* By a macro. */
typedef int    Ax_great  __attribute__ ((aligned (sizeof (long) * 4)));                  /* Of four, aligned to thirty-two. */
typedef long   Ax_last   __attribute__ ((aligned (4), aligned (sizeof (short))));        /* The last is the one: two. */
typedef long   Ax_later  __attribute__ ((aligned (8))) __attribute__ ((aligned (2)));    /* Two again, where the greater had been read. */
typedef short  Ax_first  __attribute__ ((aligned (sizeof (long)))), Ax_second;           /* The first alone is aligned to eight. */
typedef long   Ax_known  __attribute__ ((aligned (__alignof__ (short))));                /* Two, by the word which GCC has in every language. */
struct ax_shorts { short a;   short b; };
typedef long   Ax_asked  __attribute__ ((aligned (__alignof__ (struct ax_shorts))));     /* Which is not worked out: the alignment of a structure. */

struct ax_of_sized  { char c;   Ax_sized  v;   char d; };                                   /* Of 12. */
struct ax_of_named  { char c;   Ax_named  v;   Ax_halved h; };                              /* Of 18. */
struct ax_of_great  { char c;   Ax_great  v;   char d; };                                   /* Of 64, aligned to thirty-two. */
struct ax_of_last   { char c;   Ax_last   v;   char d;   Ax_later w; };                     /* Of 20. */
struct ax_of_pair   { char c;   Ax_first  a;   char d;   Ax_second b; };                    /* Of 16. */
struct ax_of_known  { char c;   Ax_known  v; };                                             /* Of 10. */
struct ax_of_asked  { char c;   Ax_asked  v; };                                             /* Of 10: C makes it. */

static void   ax_sized_fill (struct ax_of_sized* a)          { a->c = 'c';   a->v = 5000000000L;   a->d = 'd'; }
static long   ax_sized_sum  (const struct ax_of_sized* a)    { return a->c + a->v + a->d; }
static double ax_named_sum  (const struct ax_of_named* a)    { return a->c + a->v + a->h; }
static void   ax_great_fill (struct ax_of_great* a)          { a->c = 'c';   a->v = 70000;   a->d = 'd'; }
static long   ax_last_sum   (const struct ax_of_last* a)     { return a->c + a->v + a->d + a->w; }
static long   ax_pair_sum   (const struct ax_of_pair* a)     { return a->c + a->a + a->d + a->b; }
static long   ax_known_sum  (const struct ax_of_known* a)    { return a->c + a->v; }
static void   ax_asked_fill (struct ax_of_asked* a)          { a->c = 'c';   a->v = 41; }
static long   ax_asked_sum  (const struct ax_of_asked* a)    { return a->c + a->v; }

static int ax_size_of (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (struct ax_of_sized);
    case 2:  return (int) sizeof (struct ax_of_named);
    case 3:  return (int) sizeof (struct ax_of_great);
    case 4:  return (int) sizeof (struct ax_of_last);
    case 5:  return (int) sizeof (struct ax_of_pair);
    case 7:  return (int) sizeof (struct ax_of_known);
    default: return (int) sizeof (struct ax_of_asked);
  }
}


/* An enumeration which an attribute packs, with a literal whose value is not worked out, is of a size which is not
   known: a structure which holds one is made by C. (Until 2026-12-18 it was laid out as an 'int' is, and its
   structure failed its check of layout, so the wrapper did not compile.) */
enum ek_opened { ek_first = sizeof (struct sz_spot), ek_second } __attribute__ ((packed));     /* Of one byte: 12 and 13. */
typedef enum ek_opened ek_opened_t;

struct ek_holds { char c;   enum ek_opened e;   short s;   int n; };          /* Of 8, and of 16 were the enumeration an 'int'. */
struct ek_typed { char c;   ek_opened_t    e;   short s; };                   /* Of 4. */
struct ek_outer { struct ek_holds h;   int m; };                              /* Of 12: it holds one which C makes. */

static void           ek_holds_fill (struct ek_holds* h)          { h->c = 'c';   h->e = ek_second;   h->s = 300;   h->n = 70000; }
static enum ek_opened ek_held       (const struct ek_holds* h)    { return h->e; }
static long           ek_holds_sum  (const struct ek_holds* h)    { return h->c + h->e + h->s + h->n; }
static void           ek_typed_fill (struct ek_typed* t)          { t->c = 'c';   t->e = ek_first;   t->s = 31; }
static long           ek_typed_sum  (const struct ek_typed* t)    { return t->c + t->e + t->s; }
static void           ek_outer_fill (struct ek_outer* o)          { ek_holds_fill (&o->h);   o->m = 9; }
static long           ek_outer_sum  (const struct ek_outer* o)    { return ek_holds_sum (&o->h) + o->m; }
static int            ek_size_of    (int which)                   { return which == 1 ? (int) sizeof (struct ek_holds) : which == 2 ? (int) sizeof (struct ek_typed) : (int) sizeof (struct ek_outer); }


/* An atomic structure of 2, 4, 8 or 16 bytes is aligned by GCC as the number of that size is, and not as the
   structure: C makes a structure which holds one. An atomic number is as the number is. (Until 2026-12-18 nothing
   was noted of '_Atomic', and each of the first three structures here failed its check of layout, so the wrapper
   did not compile.) */
struct am_eight { char a [8]; };
typedef _Atomic struct am_eight Am_eight_t;
typedef _Atomic long            Am_long_t;

struct am_holds   { char c;   _Atomic struct am_eight t;   int n; };                 /* Of 24, and of 16 with no '_Atomic'. */
struct am_typed   { char c;   Am_eight_t t;   int n; };                              /* Of 24 too. */
struct am_inner   { char c;   _Atomic struct { char a [8]; } t;   int n; };          /* Of 24: the structure has no name. */
struct am_numbers { char c;   _Atomic long n;   _Atomic (int) i;   Am_long_t l;   _Atomic struct am_eight* p; };     /* Of 40: a record. */
struct am_plain   { char c;   struct am_eight t;   int n; };                         /* Of 16: a record. */

static void am_holds_fill (struct am_holds* h)             { struct am_eight v;   memset (v.a, 'h', sizeof v.a);   h->c = 'c';   h->t = v;   h->n = 70000; }
static long am_holds_sum  (const struct am_holds* h)       { struct am_eight v = ((struct am_holds*) h)->t;   return h->c + v.a [0] + v.a [7] + h->n; }
static void am_typed_fill (struct am_typed* h)             { struct am_eight v;   memset (v.a, 't', sizeof v.a);   h->c = 'c';   h->t = v;   h->n = 31; }
static long am_typed_sum  (const struct am_typed* h)       { struct am_eight v = ((struct am_typed*) h)->t;   return h->c + v.a [0] + v.a [7] + h->n; }
static void am_inner_fill (struct am_inner* h)             { h->c = 'c';   h->n = 9; }
static long am_numbers_sum (const struct am_numbers* h)    { return h->c + h->n + h->i + h->l; }
static long am_plain_sum  (const struct am_plain* h)       { return h->c + h->t.a [0] + h->t.a [7] + h->n; }

static int am_size_of (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (struct am_holds);
    case 2:  return (int) sizeof (struct am_typed);
    case 3:  return (int) sizeof (struct am_inner);
    case 4:  return (int) sizeof (struct am_numbers);
    default: return (int) sizeof (struct am_plain);
  }
}


/* A pointer to a type which is written with '_Atomic' is another type to C than the pointer which the wrapper
   holds: the wrapper hands such an argument on as a 'void *'. (Until 2026-12-18 it handed on a pointer to the type
   with no '_Atomic', which GCC 14 and later refuse, and the wrapper did not compile.) */
static int          am_read    (const _Atomic int* p)                               { return (int) *p; }
static void         am_add     (_Atomic (long)* total, long more)                   { *total += more; }
static int          am_first   (_Atomic struct am_eight* p, const char* unused)     { struct am_eight v = *p;   (void) unused;   return v.a [0]; }
static long         am_row_sum (_Atomic long values [3], int count)                 { long sum = 0;   int i;   for (i = 0; i < count; i++) sum += values [i];   return sum; }
static int          am_double  (_Atomic int* p)                                     { return 2 * *p; }
static int          am_apply   (int (*step) (_Atomic int* p), _Atomic int* start)   { return step (start); }
static _Atomic int* am_place   (int* unused)                                        { static _Atomic int counter = 40;   (void) unused;   return &counter; }


/* An object of an enumeration whose size is not known is one which Ada does not reach: the type of Ada is of the size
   of an 'int', and this enumeration is of one byte. A variable of it, an array of them and what takes or returns a
   pointer to one are left out, each with a warning, and a member which is a pointer to one only reserves its storage.
   A value which a function takes or returns is converted by the wrapper, as it was. (Until 2026-12-18 each was
   bound, and Ada read and wrote four bytes of it.) */
enum ek_opened  ek_current   = ek_second;
ek_opened_t     ek_typed_now = ek_first;
enum ek_opened  ek_row [3]   = { ek_first, ek_second, ek_first };
enum ek_opened* ek_place     = &ek_current;

typedef enum ek_opened* ek_pointer_t;
typedef void          (*ek_step_t) (enum ek_opened* where);

struct ek_points { char c;   enum ek_opened* p;   int n; };                                /* Of 24: a record, whose pointer is storage. */
struct ek_steps  { void (*step) (enum ek_opened* where);   enum ek_opened (*give) (void);   int n; };     /* Of 24 likewise. */

static void            ek_set          (enum ek_opened* where, enum ek_opened v)   { *where = v; }
static enum ek_opened* ek_give_place   (void)                                      { return &ek_current; }
static int             ek_row_sum      (const enum ek_opened values [], int count) { int sum = 0;   int i;   for (i = 0; i < count; i++) sum += values [i];   return sum; }
static void            ek_by_typed     (ek_pointer_t where)                        { *where = ek_first; }
static void            ek_walk         (ek_step_t step)                            { step (&ek_current); }
static int             ek_ask          (enum ek_opened (*give) (void))             { return give (); }

static enum ek_opened  ek_now          (void)                                      { return ek_current; }
static void            ek_now_is       (enum ek_opened v)                          { ek_current = v; }
static void            ek_points_fill  (struct ek_points* p)                       { p->c = 'p';   p->p = &ek_current;   p->n = 77; }
static int             ek_points_value (const struct ek_points* p)                 { return p->c + *p->p + p->n; }
static int             ek_steps_n      (const struct ek_steps* s)                  { return s->n; }
static int             ek_more_size_of (int which)                                 { return which == 1 ? (int) sizeof (struct ek_points) : (int) sizeof (struct ek_steps); }


/* An enumerator and a structure of one name are two declarations, as C keeps the names of tags apart ('struct
   en_token' beside 'enum en_lexeme { en_token, en_gap };'): both are bound, the structure as a package of its own and
   the enumerator as a literal of its enumeration, one of the two told apart from the other in Ada. (Until 2026-12-18
   the core gave the later of the two no symbol, with warning 302: the enumeration lacked the literal, so that a value
   which C returned could be none of its type, or the structure was one which is declared and not defined.) */
struct en_token { int length; };                                                    /* The structure first, */
enum   en_lexeme { en_token, en_gap };

enum   en_stage { en_curtain = 4, en_wings };                                       /* the enumeration first, */
struct en_curtain { int folds; };

enum   en_ember { en_ember, en_ash };                                               /* an enumerator of the name of its own enumeration, */

union  en_both { int i;   float f; };                                               /* and a union. */
enum   en_picks { en_both = 3, en_neither };

enum   en_more { en_more_first = en_token + 10, en_more_second = en_curtain * 2 };  /* Such an enumerator is a value still. */
#define EN_COUNT (en_gap + 1)

static enum en_lexeme  en_lexeme_of (const struct en_token* t)           { return t->length ? en_token : en_gap; }
static struct en_token en_token_of  (enum en_lexeme l)                   { struct en_token t;   t.length = l == en_token ? 1 : 0;   return t; }
static enum en_stage   en_stage_of  (const struct en_curtain* c)         { return c->folds ? en_wings : en_curtain; }
static enum en_ember   en_cooled    (enum en_ember e)                    { return e == en_ember ? en_ash : en_ember; }
static int             en_pick      (enum en_picks p)                    { union en_both b;   b.i = 41;   return p == en_both ? b.i : -1; }
static int             en_number    (int which)                          { return which == 1 ? (int) en_more_first : which == 2 ? (int) en_more_second : EN_COUNT; }


/* A structure which ends in an array of no length ('double data [];', and 'data [0]') is checked against the compiler
   as any other is: the array takes no room, and is placed as its element is aligned. (Until 2026-12-18 the tool did
   not lay such a structure out, as its model did not tell the array from one whose length is not worked out: the
   record was left to GNAT, and the wrapper held no check of it.) Where the record is given its places (a bit-field,
   a packing), the array is given its own too, as GNAT does not place a member of no size where C has it. */
struct fa_open   { int count;   double data []; };
struct fa_zero   { int count;   double data [0]; };
struct fa_text   { short length;   char text []; };
struct fa_grid   { char c;   short rows [][4]; };
struct fa_mid    { int n;   char pad [0];   long x; };                              /* One which is not the last member, as GCC allows. */
struct fa_bits   { unsigned a : 3;   unsigned b : 7;   int values []; };
#pragma pack (push, 1)
struct fa_packet { unsigned char kind;   unsigned int length;   unsigned char payload []; };
#pragma pack (pop)
#pragma pack (push, 2)
struct fa_two    { char c;   int n;   short values []; };
#pragma pack (pop)

static size_t fa_place (int which)
{
  switch (which)
    {
    case 1:  return offsetof (struct fa_open,   data);
    case 2:  return offsetof (struct fa_zero,   data);
    case 3:  return offsetof (struct fa_text,   text);
    case 4:  return offsetof (struct fa_grid,   rows);
    case 5:  return offsetof (struct fa_mid,    pad);
    case 6:  return offsetof (struct fa_mid,    x);
    case 7:  return offsetof (struct fa_bits,   values);
    case 8:  return offsetof (struct fa_packet, payload);
    default: return offsetof (struct fa_two,    values);
    }
}

static size_t fa_size (int which)
{
  switch (which)
    {
    case 1:  return sizeof (struct fa_open);
    case 2:  return sizeof (struct fa_zero);
    case 3:  return sizeof (struct fa_text);
    case 4:  return sizeof (struct fa_grid);
    case 5:  return sizeof (struct fa_mid);
    case 7:  return sizeof (struct fa_bits);
    case 8:  return sizeof (struct fa_packet);
    default: return sizeof (struct fa_two);
    }
}

static struct fa_open*   fa_open_made    (int count)             { struct fa_open* o = (struct fa_open*) malloc (sizeof (struct fa_open) + count * sizeof (double));   int i;   o->count = count;   for (i = 0; i < count; i++) o->data [i] = 1.5 * (i + 1);   return o; }
static struct fa_bits*   fa_bits_made    (int count)             { struct fa_bits* b = (struct fa_bits*) malloc (sizeof (struct fa_bits) + count * sizeof (int));   int i;   b->a = 5;   b->b = 100;   for (i = 0; i < count; i++) b->values [i] = 100 * (i + 1);   return b; }
static struct fa_packet* fa_packet_made  (unsigned int length)   { struct fa_packet* p = (struct fa_packet*) malloc (sizeof (struct fa_packet) + length);   unsigned int i;   p->kind = 'k';   p->length = length;   for (i = 0; i < length; i++) p->payload [i] = (unsigned char) (i + 1);   return p; }
static struct fa_two*    fa_two_made     (int n)                 { struct fa_two* t = (struct fa_two*) malloc (sizeof (struct fa_two) + n * sizeof (short));   int i;   t->c = 't';   t->n = n;   for (i = 0; i < n; i++) t->values [i] = (short) -(i + 1);   return t; }
static void              fa_open_freed   (struct fa_open* o)     { free (o); }
static void              fa_bits_freed   (struct fa_bits* b)     { free (b); }
static void              fa_packet_freed (struct fa_packet* p)   { free (p); }
static void              fa_two_freed    (struct fa_two* t)      { free (t); }


/* An array of which a dimension is not worked out by the tool is of no known size, so the structure which holds one
   is made by C alone, and Ada reaches its other members by functions. (Until 2026-12-18 such a member was an array
   of no elements, in a record which was left to GNAT and which nothing checked: an object which Ada declared was
   smaller than the structure, and a member after the array was not where C has it.) */
struct fa_head   { int a;   int b; };
#define FA_PAD (64 - sizeof (struct fa_head))
struct fa_padded { int count;   char pad [FA_PAD];   int after; };
typedef char fa_pad_t [FA_PAD];
struct fa_typed  { int count;   fa_pad_t pad;   int after; };

static void   fa_padded_fill (struct fa_padded* p)         { p->count = 3;   p->pad [FA_PAD - 1] = 'p';   p->after = 9; }
static int    fa_padded_sum  (const struct fa_padded* p)   { return p->count + p->pad [FA_PAD - 1] + p->after; }
static void   fa_typed_fill  (struct fa_typed* t)          { t->count = 4;   t->pad [FA_PAD - 1] = 't';   t->after = 11; }
static int    fa_typed_sum   (const struct fa_typed* t)    { return t->count + t->pad [FA_PAD - 1] + t->after; }
static size_t fa_more_size   (int which)                   { return which == 1 ? sizeof (struct fa_padded) : sizeof (struct fa_typed); }


/* What is declared of a typedef of an array of no length: a member, the last of its structure, is an array of no
   elements, as one which is written as the array itself is, and a variable has every index of its first dimension.
   The type has no bounds, of one dimension or of several, and nor has a second name of it. (Until 2026-12-19 a member
   and a variable were declared with none, and the type of several dimensions had those of all but the first: the
   specs did not compile.) */
typedef char      ub_name_t [];
typedef ub_name_t ub_again_t;
typedef int       ub_rows_t [][3];
typedef short     ub_shorts_t [];
struct ub_point { int x;   int y; };
typedef struct ub_point ub_points_t [];

struct ub_named { int count;   ub_name_t name; };
struct ub_again { char c;   ub_again_t name; };
struct ub_rowed { char c;   ub_rows_t rows; };
struct ub_bits  { unsigned a : 3;   unsigned b : 7;   ub_shorts_t values; };                 /* Whose record is given its places. */
struct ub_path  { short count;   ub_points_t points; };

extern ub_name_t ub_text;
extern ub_rows_t ub_table;
#ifndef SWIG
ub_name_t ub_text  = "text";
ub_rows_t ub_table = { {1, 2, 3}, {4, 5, 6}, {7, 8, 9} };
#endif

static size_t ub_place (int which)
{
  switch (which)
  {
    case 1:  return offsetof (struct ub_named, name);
    case 2:  return offsetof (struct ub_again, name);
    case 3:  return offsetof (struct ub_rowed, rows);
    case 4:  return offsetof (struct ub_bits,  values);
    default: return offsetof (struct ub_path,  points);
  }
}

static size_t ub_size (int which)
{
  switch (which)
  {
    case 1:  return sizeof (struct ub_named);
    case 2:  return sizeof (struct ub_again);
    case 3:  return sizeof (struct ub_rowed);
    case 4:  return sizeof (struct ub_bits);
    default: return sizeof (struct ub_path);
  }
}

static struct ub_named* ub_named_made  (int count)               { struct ub_named* n = (struct ub_named*) malloc (sizeof (struct ub_named) + count);   int i;   n->count = count;   for (i = 0; i < count; i++) n->name [i] = (char) ('a' + i);   return n; }
static struct ub_rowed* ub_rowed_made  (int rows)                { struct ub_rowed* r = (struct ub_rowed*) malloc (sizeof (struct ub_rowed) + rows * 3 * sizeof (int));   int i;   r->c = 'r';   for (i = 0; i < rows * 3; i++) r->rows [i / 3][i % 3] = 10 * (i / 3) + i % 3;   return r; }
static struct ub_path*  ub_path_made   (short count)             { struct ub_path* p = (struct ub_path*) malloc (sizeof (struct ub_path) + count * sizeof (struct ub_point));   int i;   p->count = count;   for (i = 0; i < count; i++) { p->points [i].x = i;   p->points [i].y = -i; }   return p; }
static void             ub_named_freed (struct ub_named* n)      { free (n); }
static void             ub_rowed_freed (struct ub_rowed* r)      { free (r); }
static void             ub_path_freed  (struct ub_path* p)       { free (p); }
static int              ub_weighed     (ub_rows_t rows, int count)   { int i, total = 0;   for (i = 0; i < count * 3; i++) total = 2 * total + rows [i / 3][i % 3];   return total; }
static int              ub_spelt       (ub_name_t name, int count)   { int i, total = 0;   for (i = 0; i < count; i++) total = 2 * total + name [i];   return total; }


/* A structure with an array of pointers to itself, or to a structure which holds it, however the array is written: by a
   typedef, by a second name of one, of a typedef of the pointer, of pointers to pointers, of several dimensions, and an
   array of such arrays. Its type is declared with the pointer, after the record, or in a package which has the whole of
   this one, so the member has an array type of its own. (Until 2026-12-19 only an array of one dimension which the member
   itself states had: the spec of any other did not compile.) */
struct ow_node;
typedef struct ow_node  *ow_links_t [2];
typedef ow_links_t       ow_second_t;
typedef struct ow_node  *ow_ref;
typedef ow_ref           ow_refs_t [2];
typedef struct ow_node **ow_deep_t [2];
struct ow_node
{
  int             value;
  ow_links_t      links;
  ow_second_t     second;
  ow_refs_t       refs;
  ow_deep_t       deep;
  struct ow_node *grid [2][3];
  ow_links_t      pair [2];
};

struct ow_tail;
typedef struct ow_tail *ow_tails_t [];
struct ow_tail { char c;   ow_tails_t open; };

struct ow_tight;
typedef struct ow_tight *ow_tights_t [2];
#pragma pack (push, 1)
struct ow_tight { char c;   ow_tights_t links; };
#pragma pack (pop)

struct ow_leaf;
typedef struct ow_leaf  *ow_leaves_t [2];
typedef struct ow_leaf **ow_deeper_t [2];
struct ow_stem { int count;   ow_leaves_t leaves;   struct ow_leaf *grid [2][2];   ow_deeper_t deeper; };
struct ow_leaf { int value;   struct ow_stem stem; };

static size_t ow_place (int which)
{
  switch (which)
  {
    case 1:  return offsetof (struct ow_node,  second);
    case 2:  return offsetof (struct ow_node,  refs);
    case 3:  return offsetof (struct ow_node,  deep);
    case 4:  return offsetof (struct ow_node,  grid);
    case 5:  return offsetof (struct ow_node,  pair);
    case 6:  return offsetof (struct ow_tail,  open);
    case 7:  return offsetof (struct ow_tight, links);
    case 8:  return offsetof (struct ow_stem,  grid);
    default: return offsetof (struct ow_stem,  deeper);
  }
}

static size_t ow_size (int which)
{
  switch (which)
  {
    case 1:  return sizeof (struct ow_node);
    case 2:  return sizeof (struct ow_tail);
    case 3:  return sizeof (struct ow_tight);
    case 4:  return sizeof (struct ow_stem);
    default: return sizeof (struct ow_leaf);
  }
}

static struct ow_node* ow_node_at (int which)
{
  static struct ow_node  nodes [4];
  static struct ow_node *last = &nodes [3];

  if (nodes [0].value == 0)
  {
    int i;
    for (i = 0; i < 4; i++)   nodes [i].value = 10 * (i + 1);

    nodes [0].links  [1]    = &nodes [1];
    nodes [0].second [0]    = &nodes [2];
    nodes [0].refs   [1]    = &nodes [3];
    nodes [0].deep   [1]    = &last;
    nodes [0].grid   [1][2] = &nodes [1];
    nodes [0].pair   [1][0] = &nodes [2];
  }

  return &nodes [which];
}

static int ow_weighed (const struct ow_node* n)   { return n->links [0]->value + 2 * n->grid [0][1]->value + 3 * n->pair [0][1]->value; }

static struct ow_stem* ow_stem_made (void)
{
  static struct ow_leaf  leaves [2];
  static struct ow_leaf *last = &leaves [1];
  static struct ow_stem  stem;

  leaves [0].value = 5;
  leaves [1].value = 7;
  stem.count       = 2;
  stem.leaves [1]    = &leaves [1];
  stem.grid   [1][0] = &leaves [0];
  stem.deeper [0]    = &last;

  return &stem;
}

static int ow_stem_sum (const struct ow_stem* s)   { return s->leaves [0]->value + 10 * s->grid [0][1]->value; }


/* An array of pointers to pointers, of any type, is one of addresses, as a pointer of three levels is an address. (Until
   2026-12-19 its type was not known: a structure with a member which is one was made by C alone, and a variable was left
   out.) One of 'char' has a type of its own. */
struct pp_spot { int x; };
typedef int pp_count_t;
struct pp_table
{
  char                tag;
  int               **rows   [2];
  struct pp_spot    **spots  [2];
  void              **any    [2];
  const double      **fixed  [2];
  pp_count_t        **counts [2];
  struct pp_table   **tables [2];
  int               **grid   [2][3];
  char              **texts  [2];
  int                 after;
};

extern int **pp_rows [2];
#ifndef SWIG
static int  pp_numbers [2] = {11, 22};
static int *pp_lines   [2] = {&pp_numbers [0], &pp_numbers [1]};
int       **pp_rows    [2] = {&pp_lines   [0], &pp_lines   [1]};
#endif

static size_t pp_place (int which)
{
  switch (which)
  {
    case 1:  return offsetof (struct pp_table, rows);
    case 2:  return offsetof (struct pp_table, spots);
    case 3:  return offsetof (struct pp_table, any);
    case 4:  return offsetof (struct pp_table, fixed);
    case 5:  return offsetof (struct pp_table, counts);
    case 6:  return offsetof (struct pp_table, tables);
    case 7:  return offsetof (struct pp_table, grid);
    case 8:  return offsetof (struct pp_table, texts);
    case 9:  return offsetof (struct pp_table, after);
    default: return sizeof   (struct pp_table);
  }
}

static struct pp_table* pp_table_made (void)
{
  static struct pp_spot   spot   = {33};
  static struct pp_spot  *a_spot = &spot;
  static struct pp_table  table;

  table.tag          = 't';
  table.rows  [1]    = &pp_lines [1];
  table.spots [0]    = &a_spot;
  table.grid  [1][2] = &pp_lines [0];
  table.after        = 44;

  return &table;
}

static int pp_sum (const struct pp_table* t)   { return **t->rows [0] + 10 * **t->grid [0][1] + 100 * (*t->spots [1])->x + t->after; }


/* A pointer to a typedef of an array of no length, or to a second name of one, is a pointer to the first element of that
   array, as a pointer to an array which is written as one is. (Until 2026-12-19 a function which took or returned one was
   of a type which was not declared, and a member was an access to an array with no bounds, which is of two addresses: it
   and each member after it were not where C has them, and nothing said so.) */
typedef int        pn_nums_t [];
typedef pn_nums_t  pn_more_t;
typedef pn_nums_t *pn_nums_p;
typedef char       pn_text_t [];
typedef int        pn_rows_t [][3];
struct pn_spot { int x; };
typedef struct pn_spot pn_spots_t [];
typedef int      (*pn_adder_t) (pn_nums_t *nums, int count);

struct pn_holds
{
  char              tag;
  pn_text_t        *text;
  pn_nums_t        *nums;
  const pn_more_t  *more;
  pn_rows_t        *rows;
  pn_spots_t       *spots;
  pn_nums_p         again;
  pn_nums_t       **deeper;
  pn_nums_t        *pair [2];
  pn_adder_t        adder;
  int               after;
};

extern pn_nums_t *pn_current;
#ifndef SWIG
static int            pn_numbers [3]    = {11, 22, 33};
static int            pn_table   [2][3] = { {1, 2, 3}, {4, 5, 6} };
static struct pn_spot pn_places  [2]    = { {7}, {8} };
static char           pn_word    []     = "word";
pn_nums_t            *pn_current        = &pn_numbers;
#endif

static size_t pn_place (int which)
{
  switch (which)
  {
    case 1:  return offsetof (struct pn_holds, text);
    case 2:  return offsetof (struct pn_holds, nums);
    case 3:  return offsetof (struct pn_holds, more);
    case 4:  return offsetof (struct pn_holds, rows);
    case 5:  return offsetof (struct pn_holds, spots);
    case 6:  return offsetof (struct pn_holds, again);
    case 7:  return offsetof (struct pn_holds, deeper);
    case 8:  return offsetof (struct pn_holds, pair);
    case 9:  return offsetof (struct pn_holds, adder);
    case 10: return offsetof (struct pn_holds, after);
    default: return sizeof   (struct pn_holds);
  }
}

static int pn_sum (pn_nums_t *nums, int count)   { int i, total = 0;   for (i = 0; i < count; i++) total += (*nums) [i];   return total; }

static struct pn_holds* pn_holds_made (void)
{
  static struct pn_holds holds;

  holds.tag      = 'h';
  holds.text     = &pn_word;
  holds.nums     = &pn_numbers;
  holds.more     = &pn_numbers;
  holds.rows     = &pn_table;
  holds.spots    = &pn_places;
  holds.again    = &pn_numbers;
  holds.deeper   = &pn_current;
  holds.pair [1] = &pn_numbers;
  holds.adder    = pn_sum;
  holds.after    = 44;

  return &holds;
}

static pn_text_t*  pn_text_given  (void)                               { return &pn_word; }
static pn_nums_t*  pn_nums_given  (void)                               { return &pn_numbers; }
static pn_rows_t*  pn_rows_given  (void)                               { return &pn_table; }
static pn_spots_t* pn_spots_given (void)                               { return &pn_places; }
static int         pn_rows_sum    (const pn_rows_t *rows, int count)   { int i, total = 0;   for (i = 0; i < count * 3; i++) total += (*rows) [i / 3][i % 3];   return total; }
static int         pn_spots_sum   (pn_spots_t *spots, int count)       { int i, total = 0;   for (i = 0; i < count; i++) total += (*spots) [i].x;   return total; }
static int         pn_added       (pn_adder_t adder)                   { return adder (&pn_numbers, 3); }
static int         pn_held_sum    (const struct pn_holds *h)           { return (*h->nums) [1] + 10 * (*h->spots) [1].x + 100 * (**h->deeper) [0] + 1000 * (*h->pair [0]) [2] + h->after; }


/* C keeps the names of tags apart from those of typedefs, so one name may be two types: an enumeration and a number, as
   libpathrs has them, a structure and the pointer to it, as popt has them, a union and a number; either declared first;
   and a structure which is never shown. Each is a type of its own. (Until 2026-12-19 the two were one type, that which
   came first: a member of the other was not of its size, a function took the one for the other, and 'typedef struct
   tg_later *tg_later;' ahead of its structure ended the run.) */
enum tg_mode { TG_SLOW, TG_FAST = 7 };
typedef unsigned long long tg_mode;

struct tg_option { const char *name;   int value;   struct tg_option *next; };
typedef struct tg_option *tg_option;

typedef struct tg_later *tg_later;
struct tg_later { int depth;   tg_later below;   struct tg_later *above; };

union tg_word { double whole;   char parts [8]; };
typedef short tg_word;

typedef long tg_ahead;
enum tg_ahead { TG_NEAR = 3, TG_FAR };

typedef struct tg_hidden *tg_hidden;
#ifndef SWIG
struct tg_hidden { int kept; };
#endif

struct tg_node { long first;   long second; };     /* And a structure with no tag, whose typedef has the name of a tag. */
typedef struct { int number; } tg_node;

typedef tg_mode (*tg_hook_t) (tg_mode bits, enum tg_mode mode);

struct tg_all
{
  char              c;
  enum tg_mode      mode;
  tg_mode           bits;
  struct tg_option  option;
  tg_option         first;
  tg_word           number;
  union tg_word     word;
  enum tg_ahead     ahead;
  tg_ahead          span;
  tg_hidden         hidden;
  enum tg_mode      modes [3];
  tg_mode           masks [2];
  int               after;
};

#define TG_TAG_BYTES    sizeof (enum tg_mode)
#define TG_TYPE_BYTES   sizeof (tg_mode)

static size_t tg_place (int which)
{
  switch (which)
  {
    case 1:  return offsetof (struct tg_all, mode);
    case 2:  return offsetof (struct tg_all, bits);
    case 3:  return offsetof (struct tg_all, option);
    case 4:  return offsetof (struct tg_all, first);
    case 5:  return offsetof (struct tg_all, number);
    case 6:  return offsetof (struct tg_all, word);
    case 7:  return offsetof (struct tg_all, ahead);
    case 8:  return offsetof (struct tg_all, span);
    case 9:  return offsetof (struct tg_all, hidden);
    case 10: return offsetof (struct tg_all, modes);
    case 11: return offsetof (struct tg_all, masks);
    case 12: return offsetof (struct tg_all, after);
    default: return sizeof   (struct tg_all);
  }
}

static tg_mode          tg_mixed       (tg_mode bits, enum tg_mode mode)               { return bits * 2 + (tg_mode) mode; }
static enum tg_mode     tg_other_mode  (enum tg_mode mode)                             { return mode == TG_FAST ? TG_SLOW : TG_FAST; }
static void             tg_mode_set    (enum tg_mode *mode, tg_mode *bits)             { *mode = TG_FAST;   *bits = 0x500000001ULL; }
static int              tg_option_sum  (tg_option first, const struct tg_option *last) { return first->value * 10 + last->value; }
static struct tg_option tg_option_copy (tg_option from)                                { struct tg_option o = *from;   o.value++;   o.next = from;   return o; }
static int              tg_depth_below (tg_later from)                                 { return from->below->depth * 10 + from->below->above->depth; }
static tg_ahead         tg_span_of     (enum tg_ahead ahead, tg_ahead span)            { return span * 10 + ahead; }
static tg_word          tg_word_half   (tg_word number, const union tg_word *word)     { return (tg_word) (number / 2 + (int) word->whole); }
static tg_hidden        tg_hidden_made (int kept)                                      { static struct tg_hidden h;   h.kept = kept;   return &h; }
static int              tg_hidden_kept (tg_hidden hidden)                              { return hidden->kept; }
static int              tg_node_sum    (struct tg_node one, const tg_node *other)      { return (int) (one.first * 100 + one.second * 10) + other->number; }
static tg_mode          tg_called      (tg_hook_t hook)                                { return hook (0x700000000ULL, TG_FAST); }

static int tg_all_sum (const struct tg_all *a)
{
  return (int) (a->bits >> 32) + 10 * (int) a->mode + 100 * a->first->value + 1000 * a->number + 10000 * (int) a->ahead + 100000 * (int) (a->masks [1] >> 40) + a->after;
}


/* GNU C allows a typedef of an enumeration ahead of its definition, by the name of its tag or by another, and a pointer to
   one. Each is the enumeration. (Until 2026-12-19 it was taken for a structure which is never defined: a structure with a
   member of one was made by C alone, the literals of the first were lost, and the pointer was an address.) */
typedef enum fw_shade fw_shade;
typedef enum fw_tone  fw_tone_t, *fw_tone_at;
typedef enum fw_tone  (*fw_turn_t) (enum fw_tone tone, const enum fw_tone *by);

struct fw_early { fw_shade *shade;   enum fw_tone *tone; };     /* Which are named ahead of their definitions too. */

enum fw_shade { FW_DARK = 2, FW_LIGHT = 9 };
enum fw_tone  { FW_LOW = -3, FW_MID, FW_HIGH = 70000 };

struct fw_all
{
  char            c;
  fw_shade        shade;
  enum fw_shade   same;
  fw_tone_t       tone;
  fw_tone_at      tone_at;
  fw_shade        shades [3];
  char            room [sizeof (fw_tone_t)];
  fw_turn_t       turn;
  int             after;
};

static size_t fw_place (int which)
{
  switch (which)
  {
    case 1:  return offsetof (struct fw_all, shade);
    case 2:  return offsetof (struct fw_all, same);
    case 3:  return offsetof (struct fw_all, tone);
    case 4:  return offsetof (struct fw_all, tone_at);
    case 5:  return offsetof (struct fw_all, shades);
    case 6:  return offsetof (struct fw_all, room);
    case 7:  return offsetof (struct fw_all, turn);
    case 8:  return offsetof (struct fw_all, after);
    default: return sizeof   (struct fw_all);
  }
}

static fw_shade     fw_other     (enum fw_shade shade)                         { return shade == FW_DARK ? FW_LIGHT : FW_DARK; }
static enum fw_tone fw_tone_next (fw_tone_t tone, fw_tone_at kept)             { *kept = tone;   return tone == FW_LOW ? FW_MID : FW_HIGH; }
static int          fw_early_sum (const struct fw_early *e)                    { return (int) *e->shade * 10 + (int) *e->tone; }
static fw_tone_t    fw_turned    (fw_turn_t turn, fw_tone_t tone)              { const fw_tone_t by = FW_HIGH;   return turn (tone, &by); }
static int          fw_all_sum   (const struct fw_all *a)                      { return (int) a->shade + 10 * (int) a->same + 100 * (int) a->shades [2] + (int) a->tone + (int) *a->tone_at + a->after; }


/* A constant of a typedef of an array of no length takes the length of its value, as one which is written as the array
   itself does. (Until 2026-12-19 each was left out, with warning 861.) */
typedef int             nl_nums_t [];
typedef nl_nums_t       nl_again_t;
typedef const nl_nums_t nl_fixed_t;
typedef char            nl_text_t [];
typedef unsigned char   nl_bytes_t [];
typedef double          nl_reals_t [];
typedef int             nl_rows_t [][3];
typedef int             nl_three_t [3];
typedef nl_three_t      nl_threes_t [];
enum nl_hue { NL_RED = 1, NL_BLUE = 5 };
typedef enum nl_hue     nl_hues_t [];

static const nl_nums_t   nl_nums   = {1, -2, 3};
static const nl_nums_t   nl_one    = {9};
static const nl_again_t  nl_again  = {4, 5};
static nl_fixed_t        nl_fixed  = {6, 7, 8, 9};
static const nl_text_t   nl_text   = "hello";
static const nl_text_t   nl_blank  = "";
static const nl_bytes_t  nl_bytes  = {0xff, 'a'};
static const nl_reals_t  nl_reals  = {1.5, -2.25};
static const nl_rows_t   nl_rows   = {{1, 2, 3}, {4}};
static const nl_threes_t nl_threes = {{5, 6, 7}, {8}, {9, 10}};
static const nl_hues_t   nl_hues   = {NL_BLUE, NL_RED, NL_BLUE};

static int nl_count (int which)     /* The elements of each. */
{
  switch (which)
  {
    case 0:  return (int) (sizeof (nl_nums)   / sizeof (int));
    case 1:  return (int) (sizeof (nl_one)    / sizeof (int));
    case 2:  return (int) (sizeof (nl_again)  / sizeof (int));
    case 3:  return (int) (sizeof (nl_fixed)  / sizeof (int));
    case 4:  return (int)  sizeof (nl_text);
    case 5:  return (int)  sizeof (nl_blank);
    case 6:  return (int)  sizeof (nl_bytes);
    case 7:  return (int) (sizeof (nl_reals)  / sizeof (double));
    case 8:  return (int) (sizeof (nl_rows)   / sizeof (int));
    case 9:  return (int) (sizeof (nl_threes) / sizeof (int));
    default: return (int) (sizeof (nl_hues)   / sizeof (enum nl_hue));
  }
}

static double nl_item (int which, int at)     /* An element of one, the rows of those of two dimensions one after another. */
{
  switch (which)
  {
    case 0:  return nl_nums  [at];
    case 1:  return nl_one   [at];
    case 2:  return nl_again [at];
    case 3:  return nl_fixed [at];
    case 4:  return nl_text  [at];
    case 5:  return nl_blank [at];
    case 6:  return nl_bytes [at];
    case 7:  return nl_reals [at];
    case 8:  return nl_rows   [at / 3] [at % 3];
    case 9:  return nl_threes [at / 3] [at % 3];
    default: return nl_hues  [at];
  }
}


/* An array whose typedef has its elements constant is a constant, as one which is written with them constant is. (Until
   2026-12-19 each which is 'static' was left out, with warning 861.) */
typedef const int       ce_pair_t [2];
typedef ce_pair_t       ce_again_t;
typedef const int       ce_open_t [];
typedef const char      ce_text_t [8];
typedef const int       ce_row_t [3];
enum ce_hue { CE_RED = 1, CE_BLUE = 5 };
typedef const enum ce_hue ce_hues_t [2];

static ce_pair_t  ce_pair     = {1, -2};
static ce_again_t ce_again    = {3, 4};
static ce_open_t  ce_open     = {5, 6, 7};
static ce_text_t  ce_text     = "hello";
static ce_row_t   ce_rows [2] = {{1, 2, 3}, {4}};
static ce_hues_t  ce_hues     = {CE_BLUE, CE_RED};
ce_pair_t         ce_shared   = {8, 9};     /* Which has a symbol in C, and is imported. */

static int ce_count (int which)
{
  switch (which)
  {
    case 0:  return (int) (sizeof (ce_pair)  / sizeof (int));
    case 1:  return (int) (sizeof (ce_again) / sizeof (int));
    case 2:  return (int) (sizeof (ce_open)  / sizeof (int));
    case 3:  return (int)  sizeof (ce_text);
    case 4:  return (int) (sizeof (ce_rows)  / sizeof (int));
    case 5:  return (int) (sizeof (ce_hues)  / sizeof (enum ce_hue));
    default: return (int) (sizeof (ce_shared) / sizeof (int));
  }
}

static int ce_item (int which, int at)
{
  switch (which)
  {
    case 0:  return ce_pair   [at];
    case 1:  return ce_again  [at];
    case 2:  return ce_open   [at];
    case 3:  return ce_text   [at];
    case 4:  return ce_rows   [at / 3] [at % 3];
    case 5:  return ce_hues   [at];
    default: return ce_shared [at];
  }
}


/* A structure which has no name at all, as the first which its typedef gives is that of a pointer ('typedef struct { ... } *_XPrivDisplay;',
   of Xlib), and one which holds another such: each ended the run. Neither is bound, as nothing names it, nor is what takes a pointer to it,
   and what follows them is. */

typedef struct { int first;   int last; }                  *nt_pointer;
typedef struct { struct { int inner; } *in;   int after; } *nt_nested;

static int nt_last    (nt_pointer which)   { return which ? which->last  : -1; }
static int nt_after   (nt_nested  which)   { return which ? which->after : -2; }
static int nt_follows (int value)          { return value + 1; }


/* A constant of each typedef of the enumeration 'tint', which has no symbol in C, being 'static', and has its value. (Until 2026-12-20
   both were left out, with a warning, as the type of neither was seen to be an enumeration.) */

static const tint_t   fixed_tint = MIDDLING;
static const hue_t    fixed_hue  = DEEP;

static int fixed_number (int which)        { return (int) (which ? fixed_hue : fixed_tint); }
static int size_of_a_keeper (void)         { return (int) sizeof (struct keeper); }


/* What a '%constant' which is a pointer is given to, in C. */

static int is_the_last_of_them (const void *p)      { return p == (const void *) -1; }
static int is_no_keeper (const struct keeper *k)    { return k == 0; }
static const char *a_late_name = "late";


/* Constant pointers which are null and have no symbol, being 'static'. (Until 2026-12-20 each to a 'char', and each whose null is cast,
   was left out with a warning.) */

typedef const char *late_text_t;

static const char *const   no_late_name    = NULL;
static const char *const   no_late_cast    = (void *) 0;
static const late_text_t   no_late_label   = 0;
static const int *const    no_late_number  = (const int *) 0;

static int is_no_name (const char *name)            { return name == 0; }


/* A structure with no tag which a typedef names by a pointer alone: Ada has its address. And sizes of what is no type. */

typedef struct { int left;   int right; } *no_tag_ptr, **no_tag_ptr_ptr;

static no_tag_ptr make_no_tag (int left, int right)   { static __typeof__ (*(no_tag_ptr) 0) it;   it.left = left;   it.right = right;   return &it; }
static int        sum_no_tag  (no_tag_ptr p)          { return p->left + p->right; }
static int        sum_through (no_tag_ptr_ptr p)      { return (*p)->left + (*p)->right; }

#define SIZE_OF_A_LONG   sizeof (1L)
#define SIZE_OF_A_TEXT   sizeof "abc"
#define NAMED_LEFT       "sec."
#define NAMED_RIGHT      "b\x41\101\n"
#define LENGTH_OF_BOTH   (sizeof (NAMED_LEFT NAMED_RIGHT) - 1)


/* An enumeration which is named ahead of its definition, and is of eight bytes: each function takes and returns it whole. (Until 2026-12-20 a
   function which is declared ahead of the definition took the half of it.) */

enum far_span;
static enum far_span widest_of (enum far_span given);
enum far_span { NEAR_SPAN, FAR_OFF_SPAN = 5000000000 };

static enum far_span widest_of  (enum far_span given)     { return given == FAR_OFF_SPAN ? NEAR_SPAN : FAR_OFF_SPAN; }
static int            is_far_off (enum far_span given)     { return given == FAR_OFF_SPAN; }


/* A structure with no tag whose typedef has the name of the tag of another, with a typedef of a pointer beside it. */

struct peg { int a; };
typedef struct { long b;   int c; } peg, *peg_ptr;

static long b_of_peg (peg_ptr p)                            { return p->b + p->c; }
static int  a_of_peg (struct peg *p)                        { return p->a; }


/* Sizes of elements and of members of objects. */

struct sized_cell { double width;   char label [12];   struct sized_cell *next;   unsigned short flags [3]; };

static const struct sized_cell  sized_cells [2]  = { { 1.0, "a", 0, { 1, 2, 3 } }, { 2.0, "b", 0, { 1, 2, 3 } } };
static struct sized_cell       *first_cell       = 0;
static float                    sized_rows [5][7];

#define SIZE_OF_A_WIDTH    sizeof (sized_cells [0].width)
#define SIZE_OF_A_LABEL    sizeof (sized_cells [0].label)
#define SIZE_OF_A_NEXT     sizeof (first_cell->next)
#define SIZE_OF_A_FLAG     sizeof (first_cell->flags [0])
#define SIZE_OF_THE_FLAGS  sizeof (first_cell->next->flags)
#define SIZE_OF_A_ROW      sizeof (sized_rows) [0]
#define COUNT_OF_ROWS      (sizeof (sized_rows) / sizeof ((sized_rows) [0]))

static int sizes_agree (int width, int label, int next, int flag, int flags, int row, int rows)
{
   return    width == SIZE_OF_A_WIDTH && label == SIZE_OF_A_LABEL   && next == SIZE_OF_A_NEXT
          && flag  == SIZE_OF_A_FLAG  && flags == SIZE_OF_THE_FLAGS && row  == SIZE_OF_A_ROW && rows == COUNT_OF_ROWS;
}


/* The same with an operator ahead of the operand, and with no brackets, in a macro and as the length of a member. */

#define SIZE_BEHIND_A_STAR  sizeof *sized_rows
#define SIZE_OF_AN_ADDRESS  sizeof &sized_rows
#define SIZE_OF_A_TRUTH     sizeof !first_cell
#define SIZE_OF_THE_ROWS    (COUNT_OF_ROWS * sizeof *sized_rows)
#define SAYS_SIZEOF         "the sizeof sized_rows"

struct sized_members
{
   char behind_a_star [sizeof *sized_rows];
   char of_an_element [sizeof (sized_rows) [0]];
   char of_a_member   [sizeof (sized_cells [0]).label];
   char in_brackets   [sizeof *(sized_rows [0])];
   int  after;
};

static int more_sizes_agree (int star, int address, int truth, int rows)
{
   return star == SIZE_BEHIND_A_STAR && address == SIZE_OF_AN_ADDRESS && truth == SIZE_OF_A_TRUTH && rows == SIZE_OF_THE_ROWS;
}

static int after_of_the_sized (const struct sized_members *m)   { return m->after; }


/* A structure, and an enumeration, whose tag is the name of a macro which takes no arguments. */

struct sound_info { int rate;   int channels; };
enum   sound_kind { NO_SOUND, SOME_SOUND };

static struct sound_info *give_sound_info  (void)                        { static struct sound_info the_info = { 44100, 2 };   return &the_info; }
static int                channels_of      (const struct sound_info *i)  { return i->channels; }
static enum sound_kind    kind_of_channels (int channels)                { return channels > 0 ? SOME_SOUND : NO_SOUND; }

#define sound_info  (give_sound_info ())
#define sound_kind  (kind_of_channels (2))


/* An array of pointers to functions whose name stands in brackets of its own, as a member and as a variable; and a macro which is defined
   within a declaration, between its structure and the name which it declares. */

struct table_holder
{
   int  before;
   int  (*(steps [3])) (int);
   void (*(reserved [4])) (void);
   int  after;
};

static int add_one  (int n)                                  { return n + 1; }
static int add_two  (int n)                                  { return n + 2; }

static struct table_holder a_table_holder (void)             { struct table_holder h = {3, {add_one, add_two, 0}, {0, 0, 0, 0}, 4};   return h; }
static int                 by_the_table   (const struct table_holder *h, int which, int n)   { return h->steps [which] (n); }

struct common_block
{
   int before;
   struct common_method
   {
      int kind;
#define COMMON_METHODS 9
   } method [COMMON_METHODS + 1];
   int after;
}
#define COMMON_ORDER 2
#define COMMON_PAIRS (COMMON_ORDER + 1)
the_common_block;

static int set_common    (void)                              { the_common_block.before = 1;   the_common_block.method [9].kind = 5;   the_common_block.after = 8;   return COMMON_PAIRS; }


/* Bit fields with no name within a list of others. */

struct status_word
{
   unsigned short invalid : 1, denorm : 1, : 3, precision : 2, rounding : 2, : 1, : 3;
   int      low : 3, : 0, high : 4;
};

static struct status_word a_status_word (void)               { struct status_word s = {1, 0, 2, 3, -2, 5};   return s; }
static int                status_sum    (const struct status_word *s)   { return s->invalid + 10 * s->precision + 100 * s->rounding + 1000 * s->low + 10000 * s->high; }


/* Rings of packages which are closed by the members of structures whose layout is not known, each of which a function
   reaches: the handle of a library whose members are its functions, each of which takes the handle, and one of which
   takes a function that does; a structure which points to the next by a typedef of its pointer; two which point to
   each other by such typedefs; and a pointer to a function which a structure holds, that another holds a pointer to,
   which the function takes. */

typedef struct rg_env RG_ENV;

struct rg_env
{
   hidden_part hidden;
   int         held;
   RG_ENV     *parent;
   int       (*set_hook) (RG_ENV *env, int (*hook) (RG_ENV *env, const char *text, int *count));
   int       (*close)    (RG_ENV *env, unsigned flags);
};

typedef struct rg_sig *rg_sig_t;

struct rg_sig { hidden_part hidden;   int key;   rg_sig_t next; };

typedef struct rg_request *rg_request_t;
typedef struct rg_select  *rg_select_t;

struct rg_request { hidden_part hidden;   int id;      rg_select_t  owner; };
struct rg_select  { hidden_part hidden;   int count;   rg_request_t request; };

typedef struct rg_task       *rg_task_t;
typedef const struct rg_step *rg_step_t;
typedef int (*rg_transform) (rg_task_t task, unsigned by);

struct rg_step { int cost;   rg_transform run; };
struct rg_task { hidden_part hidden;   int total;   rg_step_t step; };

#ifndef SWIG
static int rg_env_hook    (RG_ENV *env, int (*hook) (RG_ENV *env, const char *text, int *count))   { int n = 3;   env->held = hook (env, "four", &n);   return n; }
static int rg_env_close   (RG_ENV *env, unsigned flags)    { env->held = -1;   return (int) flags + 1; }
static int rg_task_run    (rg_task_t task, unsigned by)    { return task->total += (int) by * task->step->cost; }
#endif

static RG_ENV *rg_an_env (void)
{
   static RG_ENV the_parent = {{{0}}, 1, 0, rg_env_hook, rg_env_close}, the_env = {{{0}}, 2, &the_parent, rg_env_hook, rg_env_close};
   return &the_env;
}

static rg_sig_t     rg_a_sig     (void)                    { static struct rg_sig last = {{{0}}, 22, 0}, first = {{{0}}, 11, &last};   return &first; }
static rg_request_t rg_a_request (void)
{
   static struct rg_request the_request = {{{0}}, 5, 0};
   static struct rg_select  the_select  = {{{0}}, 6, &the_request};
   the_request.owner = &the_select;
   return &the_request;
}
static rg_task_t    rg_a_task    (void)                    { static const struct rg_step the_step = {4, rg_task_run};   static struct rg_task the_task = {{{0}}, 100, &the_step};   return &the_task; }


/* A function which is declared again with nothing said of its parameters, after a declaration which states them and
   ahead of one: C has one function. */

static int rd_add  (int by)                                { return by + 1; }
static int rd_add  ();
static int rd_late ();
static int rd_late (int by, int more)                      { return by * 10 + more; }
static int rd_bare ()                                      { return 8; }


/* A parameter and a member whose name is that of the package 'Standard', alone and beside one which has the name of a
   package by which the types are named. */

static int st_less  (const char *text, int standard, int flags)           { return text [0] + standard * flags; }
static int st_both  (int interfaces, int standard, unsigned swig)         { return interfaces + 10 * standard + 100 * (int) swig; }

struct st_alone { int standard;   unsigned flags;        void *place; };
struct st_both  { int standard;   unsigned interfaces;   void *place; };

static struct st_both st_made    (int standard, unsigned interfaces)      { struct st_both s = {standard, interfaces, 0};   return s; }
static int            st_summed  (const struct st_both *s, const struct st_alone *a)   { return s->standard + 10 * (int) s->interfaces + 100 * a->standard; }


/* Enumerations which structures declare. C has each beside the structure and not within it, so a typedef may name one ahead of
   the structure, and a function names it by its tag alone. */

typedef enum ne_kind  ne_kind_t;
typedef enum ne_same  ne_same;
typedef enum ne_deep  ne_deep_t, *ne_deep_ptr;
typedef ne_deep_t     ne_again_t;
typedef ne_kind_t   (*ne_step_t) (ne_kind_t from);

struct ne_holds { enum ne_kind { NE_A, NE_B, NE_C = 7 } which;   int n; };
struct ne_outer { enum ne_same { NE_S0, NE_S1 = 4 } same;
                  struct { enum ne_deep   { NE_D0, NE_D1 = 9 } d; } un;
                  union  { enum ne_shared { NE_U0, NE_U1 = 3 } s;   int raw; }; };

static ne_kind_t       ne_next    (ne_kind_t k)                    { return k == NE_A ? NE_B : NE_C; }
static ne_kind_t       ne_stepped (ne_step_t by, ne_kind_t k)      { return by (k); }
static int             ne_which   (const struct ne_holds *h)       { return (int) h->which * 10 + h->n; }
static ne_same         ne_other   (ne_same s)                      { return s == NE_S0 ? NE_S1 : NE_S0; }
static ne_deep_t       ne_deepest (void)                           { return NE_D1; }
static int             ne_deep_at (ne_deep_ptr p, ne_again_t a)    { return (int) *p * 10 + (int) a; }
static enum ne_shared  ne_sharing (int n)                          { return n ? NE_U1 : NE_U0; }
static int             ne_all     (const struct ne_outer *o)       { return (int) o->same * 100 + (int) o->un.d * 10 + (int) o->s; }


/* A literal of an enumeration whose value is a wide character. */

enum ne_wide { NE_BROAD = L'w', NE_BROADER };

static int             ne_wide_is (enum ne_wide w)                 { return (int) w; }


/* Bit-fields of an enumeration which is defined with them, and members of a structure which C alone makes that are arrays or
   bit-fields. */

struct be_many  { enum be_colour { BE_RED, BE_GREEN, BE_BLUE, BE_GREY } first : 2, : 3, second : 3, : 0, third : 2;   int after; };
struct be_one   { enum { BE_NONE, BE_SOME } x : 2;   unsigned rest : 6; };

static int be_many_sum (const struct be_many *b)   { return (int) b->first + 10 * (int) b->second + 100 * (int) b->third + 1000 * b->after; }
static int be_one_sum  (const struct be_one *b)    { return (int) b->x + 10 * (int) b->rest; }

typedef unsigned char br_byte_t;

struct br_reached
{
   hidden_part    hidden;
   int            counts [4];
   enum be_colour hues   [2];
   unsigned       low   : 3;
   signed         high  : 5;
   br_byte_t      tiny  : 4;
   const int      stuck : 3;
   enum br_shade { BR_DARK, BR_LIGHT = 3 } shade : 2;
   enum { BR_OFF, BR_ON } state : 1;
   const char   **texts;                       /* For which Ada has no pointer type to point with. */
   char           flag;
};

static void br_fill  (struct br_reached *r)   { static const char *text = "text";   int i;   for (i = 0; i < 4; i++) r->counts [i] = i + 1;   r->hues [1] = BE_BLUE;   r->low = 5;
                                                r->high = -6;   r->tiny = 9;   r->shade = BR_LIGHT;   r->state = BR_ON;   r->texts = &text; }
static int  br_bits  (const struct br_reached *r)   { return (int) r->low + 10 * r->high + 1000 * r->tiny + 100000 * (int) r->shade + 1000000 * (int) r->state; }
static int  br_count (const struct br_reached *r)   { return r->counts [0] + 10 * r->counts [3]; }


/* 'memrchr' is declared by <string.h> only where '_GNU_SOURCE' is defined ahead of it, as the '%begin' of the interface file does. */

static int last_place_of (const char *text, int c)   { const char *found = (const char *) memrchr (text, c, strlen (text));   return found ? (int) (found - text) : -1; }


/* '__typeof__' and 'typeof' of a type, and not of an expression: the type itself. (Until 2026-12-20 C alone had such a type taken for
   one which is not known, with warning 344, and what names one was left out. 'SPA_DEFINE_AUTO_CLEANUP' of PipeWire has them.) */

typedef struct ty_pair { int a, b; } ty_pair;
typedef enum ty_mode   { TY_OFF, TY_ON = 4 } ty_mode;
typedef __typeof__ (char **)        ty_texts;
typedef __typeof__ (const ty_pair)  ty_fixed;

struct ty_made
{
   __typeof__ (unsigned char)        byte;
   __typeof__ (int [3])              list;
   __typeof__ (int (*) (int))        call;
   __typeof__ (struct ty_pair)       pair;
   __typeof__ (ty_pair *)            further;
   __typeof__ (unsigned long long)   wide;
   __typeof__ (int)                 *ptr;
   __typeof__ (enum ty_mode)         mode;
   __typeof__ (ty_mode)              again;
};

static int          ty_two       (int n)                                                        { return 2 * n; }
static int          ty_letters   (ty_texts t, __typeof__ (char **) *u)                          { return t [0][0] + (*u) [0][0]; }
static unsigned     ty_number    (__typeof__ (unsigned int) n, __typeof__ (short) m)            { return n + m; }
static __typeof__ (struct ty_pair *) ty_second (__typeof__ (struct ty_pair) *p, const ty_fixed *q)   { p->a = q->b;   return p; }
static void         ty_fill      (struct ty_made *m)   { memset (m, 0, sizeof *m);   m->byte = 200;   m->list [2] = 6;   m->call = ty_two;   m->pair.b = 9;   m->wide = 5000000000ULL;   m->again = TY_ON; }
static unsigned     ty_size      (void)                { return sizeof (struct ty_made); }
static __typeof__ (ty_two (1))       ty_called (int n)                                          { return n + 4; }      /* Of an expression, as before. */


/* '__typeof__' and '__typeof' of an expression which is an lvalue give its type, and no reference to it (2026-12-23): the parser
   read each as 'decltype', which gives one, so that a parameter so declared was bound as a pointer, where C passes the number. */

extern int   ty_count;
extern int  *ty_where;
#ifndef SWIG
int          ty_count = 40;
int         *ty_where = &ty_count;
#endif

static int          ty_deref     (__typeof__ (*ty_where) v)                                     { return v + 1; }
static int          ty_paren     (__typeof__ ((ty_count)) v)                                    { return v + 2; }
static int          ty_element   (__typeof (ty_where [0]) v)                                    { return v + 3; }


/* What a 'typeof' names among the parameters of its own declaration (2026-12-23): the parser sought those of C++ alone, so that in C
   each of the first three was left out (warnings 344 and 861), and the parameter of the fourth, which hides the variable 'ty_where',
   was taken for that variable, a pointer. */

static int          ty_of_deref  (int *p, __typeof__ (*p) v)                                     { return *p + v; }
static int          ty_of_paren  (int n, __typeof__ ((n)) v)                                     { return n * v; }
static int          ty_of_member (ty_pair *t, __typeof__ (t->b) v)                               { return t->a + t->b + v; }
static int          ty_hidden    (int ty_where, __typeof__ (ty_where) v)                         { return ty_where + v; }


/* 'typeof_unqual' gives its type less its qualifiers, and those of the element of an array (2026-12-23): it was read as a 'typeof',
   which keeps them, and the spellings of GNU C, '__typeof_unqual__' and '__typeof_unqual', were a syntax error. A typedef which has
   them is the type which it names, less them. */

typedef int *const       tu_fixed_pointer;
typedef const double     tu_fixed_row [3];

static int          tu_sum       (__typeof_unqual__ (const int) n, __typeof_unqual (tu_fixed_pointer) p)   { return n + *p; }
static double       tu_first     (__typeof_unqual__ (tu_fixed_row) *r)                                    { return (*r) [0] + (*r) [2]; }


/* A parameter whose type has a length which names a parameter ahead of it, where it is not evaluated (2026-12-23): the wrapper
   declared an object of that type, where the parameter is no name ('char (*arg2)[sizeof (n)]'), and did not compile, with nothing
   said. (An array of variable length is in the case 'variable_lengths', as GCC's '-aux-info', by which the check of the arguments
   asks the compiler of a wrapper of C, ends on one.) */

static int          vl_sized     (long n, char (*q) [sizeof (n)])                                 { return (int) sizeof *q; }


/* A structure whose layout is not known, as a member of it is of a structure which the tool is shown by its keyword
   alone, and a function which returns it by value: the function gives it in a structure which the wrapper made,
   through a function of the wrapper which calls the one that returns it. (Until 2026-12-22 such a function was left
   out.) */

#ifndef SWIG
struct unseen_mark { int code; };
#endif

struct marked { struct unseen_mark mark;   int value; };

static struct marked make_marked  (int value)              { struct marked m;   m.mark.code = 7;   m.value = value;   return m; }
static int           marked_value (const struct marked* m) { return m->value * 10 + m->mark.code; }


/* A member whose alignment an attribute states ('__attribute__ ((aligned (n)))', or '_Alignas (n)'): it is aligned so
   at least, and its structure with it, as GCC has it. An attribute which packs the structure does not lower it, and a
   pragma which packs it does. One of a bit field, and one of a member which a structure declares with its body, are
   not followed: C makes such a structure. (Until 2026-12-22 a structure with any such member was not followed.) */

struct ma_raised  { char c;   _Alignas (16) int x;   char d; };                             /* Of 32, aligned to 16: 'x' at 16. */
struct ma_after   { char c;   int x __attribute__ ((aligned (16))),   y; };                 /* Of 32: 'x' at 16, 'y' at 20. */
struct ma_each    { char c;   _Alignas (16) int x,   y; };                                  /* Of 48: 'x' at 16, 'y' at 32. */
struct ma_last    { char c;   int x,   y __attribute__ ((aligned (16))); };                 /* Of 32: 'x' at 4, 'y' at 16. */
struct ma_map     { unsigned long long opaque [16] __attribute__ ((aligned (64))); };       /* As CUDA's 'CUtensorMap': of 128, aligned to 64. */
struct __attribute__ ((packed)) ma_packed { char c;   int x __attribute__ ((aligned (4)));   char e; };   /* Of 12: 'x' at 4. */
#pragma pack (push, 1)
struct ma_capped  { char c;   int x __attribute__ ((aligned (8)));   char e; };             /* Of 6: 'x' at 1. */
#pragma pack (pop)
union  ma_either  { char c;   int x __attribute__ ((aligned (32))); };                      /* Of 32, aligned to 32. */
struct ma_holds   { char c;   struct ma_raised r; };                                        /* Of 48: 'r' at 16. */
struct ma_bits    { char c;   int b : 3 __attribute__ ((aligned (8)));   char e; };         /* Of 16: C makes it. */
struct ma_inner   { char c;   struct { int a;   char b; } in __attribute__ ((aligned (16))); };   /* Of 32: C makes it. */

static int    ma_raised_sum  (const struct ma_raised* a)       { return a->c + a->x + a->d; }
static int    ma_last_sum    (const struct ma_last* a)         { return a->c + a->x + a->y; }
static int    ma_map_aligned (const struct ma_map* m)          { return (size_t) m % 64 == 0; }
static long long ma_map_sum  (const struct ma_map* m)          { return (long long) (m->opaque [0] + m->opaque [15]); }
static int    ma_packed_sum  (const struct ma_packed* a)       { return a->c + a->x + a->e; }
static int    ma_capped_sum  (const struct ma_capped* a)       { return a->c + a->x + a->e; }
static int    ma_holds_sum   (const struct ma_holds* a)        { return a->c + ma_raised_sum (&a->r); }
static void   ma_either_set  (union ma_either* a, int x)       { a->x = x; }
static int    ma_inner_set   (struct ma_inner* a)              { a->c = 1;   a->in.a = 20;   a->in.b = 3;   return (int) ((size_t) &a->in % 16); }

static int ma_size_of (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (struct ma_raised);
    case 2:  return (int) sizeof (struct ma_after);
    case 3:  return (int) sizeof (struct ma_each);
    case 4:  return (int) sizeof (struct ma_last);
    case 5:  return (int) sizeof (struct ma_map);
    case 6:  return (int) sizeof (struct ma_packed);
    case 7:  return (int) sizeof (struct ma_capped);
    case 8:  return (int) sizeof (union  ma_either);
    case 9:  return (int) sizeof (struct ma_holds);
    case 10: return (int) sizeof (struct ma_bits);
    default: return (int) sizeof (struct ma_inner);
  }
}

static int ma_align_of (int which)
{
  switch (which)
  {
    case 1:  return (int) _Alignof (struct ma_raised);
    case 2:  return (int) _Alignof (struct ma_after);
    case 3:  return (int) _Alignof (struct ma_each);
    case 4:  return (int) _Alignof (struct ma_last);
    case 5:  return (int) _Alignof (struct ma_map);
    case 6:  return (int) _Alignof (struct ma_packed);
    case 7:  return (int) _Alignof (struct ma_capped);
    case 8:  return (int) _Alignof (union  ma_either);
    default: return (int) _Alignof (struct ma_holds);
  }
}

static int ma_offset_of (int which)
{
  switch (which)
  {
    case 1:  return (int) offsetof (struct ma_raised, x);
    case 2:  return (int) offsetof (struct ma_raised, d);
    case 3:  return (int) offsetof (struct ma_after,  x);
    case 4:  return (int) offsetof (struct ma_after,  y);
    case 5:  return (int) offsetof (struct ma_each,   x);
    case 6:  return (int) offsetof (struct ma_each,   y);
    case 7:  return (int) offsetof (struct ma_last,   x);
    case 8:  return (int) offsetof (struct ma_last,   y);
    case 9:  return (int) offsetof (struct ma_packed, x);
    case 10: return (int) offsetof (struct ma_packed, e);
    case 11: return (int) offsetof (struct ma_capped, x);
    case 12: return (int) offsetof (struct ma_capped, e);
    default: return (int) offsetof (struct ma_holds,  r);
  }
}

/* Arrays of pointers to functions (2026-12-24; 'types-and-templates-4.md'): variables of one and of two dimensions, of constant
   pointers and of functions with no parameter, and a member, each of which was a type which is not known. A variable was left
   out with warning 861, and the class of a member was one which C alone makes. */
static int fp_double (int x)   { return 2 * x; }
static int fp_square (int x)   { return x * x; }
static int fp_seven  (void)    { return 7; }

int (*fp_steps [2]) (int)           = { fp_double, fp_square };
int (* const fp_fixed [2]) (int)    = { fp_square, fp_double };
int (*fp_grid [2][2]) (int)         = { { fp_double, fp_square }, { fp_square, fp_double } };
int (*fp_plain [1]) (void)          = { fp_seven };

struct fp_ops { int (*steps [2]) (int);   int count; };

static void fp_fill (struct fp_ops* ops)                    { ops->steps [0] = fp_double;   ops->steps [1] = fp_square;   ops->count = 100; }
static int  fp_run  (struct fp_ops* ops, int which, int x)  { return ops->steps [which] (x) + ops->count; }
static int  fp_call (int which, int x)                      { return fp_steps [which] (x); }


/* What no compiler takes, and the tool reads all the same (2026-12-26; until then each ended the run, at a
   'PROGRAM_ERROR'). A structure which would hold an object of itself, as it is written, through a typedef, in an array
   or through a member of another structure: the member is left out (862), and the structure is one which C alone
   makes. And a structure which is defined again by its tag, where a typedef names each definition: the later one is
   left out (861), and what is declared with it is of the first, as a pointer and a variable are here. A header comes
   to that where a macro which stands between 'struct' and the brace of each of its structures is not defined, and so
   is the tag of them all ('cupti_activity_deprecated.h' of CUDA, bound alone). The compiler is shown each without what
   the tool leaves out. */

#ifdef SWIG
struct loop_self                                          { struct loop_self  inner;     int count; };
typedef struct loop_named loop_named_t;
struct loop_named                                         { loop_named_t      inner;     int count; };
struct loop_row                                           { struct loop_row   row [2];   int count; };
struct loop_near                                          { struct loop_far   far;       int count; };
struct loop_far                                           { struct loop_near  near;      int count; };

typedef struct again_tag { int a; }                       again_first;
typedef struct again_tag { again_first inner;   int b; }  again_second, *again_second_ptr;
struct again_tag { double c; }                            again_held;
#else
struct loop_self                                          { int count; };
struct loop_named                                         { int count; };     typedef struct loop_named loop_named_t;
struct loop_row                                           { int count; };
struct loop_far                                           { int count; };
struct loop_near                                          { struct loop_far   far;       int count; };

typedef struct again_tag { int a; }                       again_first;
typedef again_first                                       again_second, *again_second_ptr;
struct again_tag                                          again_held = { 23 };
#endif

static int loop_count_of_self   (struct loop_self*  l)    { return l->count; }
static int loop_count_of_named  (loop_named_t*      l)    { return l->count + 1; }
static int loop_count_of_row    (struct loop_row*   l)    { return l->count + 2; }
static int loop_count_of_near   (struct loop_near*  l)    { return l->count + l->far.count; }
static int loop_count_of_far    (struct loop_far*   l)    { return l->count + 3; }
static int again_of_first       (again_first*       t)    { return t->a; }
static int again_of_second      (again_second_ptr   t)    { return t->a + 1; }
static int again_after_those    (void)                    { return 17; }


/* An enumeration which is declared and never defined ('enum fe_level;', which GNU C takes): the compiler has no
   size for it, so a function which takes or returns one as it is, or by a typedef of it, is left out (861) with its
   function of the wrapper, and what stands beside them is bound. (Until 2026-12-26 the three were bound, and the
   wrapper did not compile: it declared an object of the enumeration. Found by 'credentials.h' of Samba, whose 'enum
   smb_signing_setting;' no header defines.) Each is declared alone here, as nothing can define a function of such a
   parameter.

   A pointer to one needs no size of what it points to, and is bound, as one to a structure which is only declared:
   as a parameter, a result, a member, a variable, and the parameter of a function which a pointer names. (For some
   hours of 2026-12-26 each was left out.)

   One which only its typedef declares ('typedef enum fe_only fe_only_t;') is such an enumeration too. (Until
   2026-12-26 it was a structure which is declared and not defined, and the wrapper of what takes one did not
   compile.) */

enum fe_level;
typedef enum fe_level fe_level_t;

int                    fe_set       (int* held, enum fe_level l);
enum fe_level          fe_get       (int* held);
int                    fe_set_t     (fe_level_t l);
static int             fe_other     (int x)                              { return x + 40; }

extern int             fe_stored;                                        /* What the pointers of this part point to. */
extern enum fe_level*  fe_current;

int                    fe_stored  = 7;
enum fe_level*         fe_current = (enum fe_level*) &fe_stored;

typedef int          (*fe_reader)   (enum fe_level* l);
struct fe_holder     { enum fe_level* where;   int n; };

static enum fe_level*  fe_where     (void)                               { return (enum fe_level*) &fe_stored; }
static int             fe_at        (enum fe_level* l)                   { return l == 0 ? -1 : *(int*) l; }
static int             fe_read_by   (fe_reader r, enum fe_level* l)      { return r (l) + 1; }
static int             fe_held_in   (struct fe_holder* h)                { return fe_at (h->where) + h->n; }

typedef enum fe_only fe_only_t;

int                    fe_put       (fe_only_t l);
int                    fe_put_tag   (enum fe_only l);


/* The integer types of the sockets of POSIX ('socklen_t', 'sa_family_t'), which the interface file takes from
   <sys_socket.i>: <sys/socket.h> declares each by macros of the C library, which an interface file cannot show the
   tool. Each is the standard type which the C library has it as, and the wrapper asks the compiler whether it is.
   (Until 2026-12-27 the tool had no such file. What named a 'socklen_t' was left out; and a typedef which was the
   first to name it, as that of c-ares is, 'typedef CARES_TYPEOF_ARES_SOCKLEN_T ares_socklen_t;', was a structure
   which is declared and not defined, an address, at which the wrapper of a pointer to a function did not compile.) */

#include <sys/socket.h>
#include <unistd.h>

#define REACH_TYPEOF_LENGTH socklen_t

typedef REACH_TYPEOF_LENGTH reach_length_t;                        /* As c-ares has its own. */
typedef int (*reach_teller) (int fd, reach_length_t length);       /* Which C calls with one, by value. */

struct reached { char tag;   sa_family_t family;   socklen_t length;   reach_length_t lengths [2];   socklen_t* next; };

static socklen_t       length_doubled   (socklen_t length)          { return 2 * length; }
static sa_family_t     family_after     (sa_family_t family)        { return (sa_family_t) (family + 1); }
static reach_length_t  length_less      (reach_length_t length)     { return length - 1; }     /* Which has no sign, so that zero gives its greatest. */
static void            length_of_an_int (socklen_t* length)         { *length = (socklen_t) sizeof (int); }
static socklen_t       lengths_sum      (const socklen_t* lengths, int n)   { socklen_t sum = 0;   int i;   for (i = 0; i < n; i++) sum += lengths [i];   return sum; }
static int             told_by          (reach_teller teller, int fd, reach_length_t length)   { return teller (fd, length); }
static void            reached_fill     (struct reached* r)         { r->tag = 'r';   r->family = 65000;   r->length = 4000000000u;   r->lengths [0] = 1;
                                                                      r->lengths [1] = 4294967295u;   r->next = &r->lengths [1]; }
static int             size_of_reached  (void)                      { return (int) sizeof (struct reached); }

/* A socket of the system itself. The library writes the length of what it gives through a pointer to a 'socklen_t',
   and the family of the address of a socket is a 'sa_family_t'. */

static int             a_local_socket   (void)                      { return socket (AF_UNIX, SOCK_STREAM, 0); }
static int             kind_of_socket   (int fd, int* kind, socklen_t* length)   { return getsockopt (fd, SOL_SOCKET, SO_TYPE, kind, length); }
static sa_family_t     family_of_socket (int fd)                    { struct sockaddr_storage at;   socklen_t length = sizeof (at);   at.ss_family = 0;
                                                                      return getsockname (fd, (struct sockaddr*) &at, &length) == 0 ? at.ss_family : 0; }
static void            close_the_socket (int fd)                    { close (fd); }
static int             a_stream_kind    (void)                      { return SOCK_STREAM; }
static sa_family_t     the_local_family (void)                      { return AF_UNIX; }


/* A structure with no members, which GNU C gives no size, where C++ gives an empty class a byte: what follows a
   member of one is where that member is. (Until 2026-12-27 the layout engine had it as a byte in C too. The record of
   a structure which holds one was right, as GNAT gives a null record no size either, and the checks of the wrapper
   took it to be larger: the wrapper file of this case would not have compiled.) */

struct es_none   { };
union  es_nil    { };

struct es_holder { int before;   struct es_none nothing;   int after; };
struct es_tail   { char c;   struct es_none e; };
struct es_lead   { struct es_none e;   char c; };
struct es_twice  { struct es_none a;   struct es_none b; };
struct es_deep   { struct es_twice t;   int n; };
struct es_both   { struct es_none a;   struct es_none b;   int n;   union es_nil u;   char last; };
struct es_bits   { unsigned low : 3;   struct es_none e;   unsigned high : 5;   char c; };     /* Which is given its places, and the member its own. */
#pragma pack (push, 1)
struct es_packed { char c;   struct es_none e;   int n; };
#pragma pack (pop)
union  es_either { struct es_none e;   int n; };
struct es_gap    { struct { } gap;   int n; };                                                  /* One with no name. */

/* A structure of nothing but an array of no length has no size either, in C as in C++, and a member of one which no
   clause placed GNAT put after the others (at 8 of 'es_fbits', where C has it at 4). And an array, of a length, of
   structures of no size takes no room in C, where GNAT gives each element of an array room: a structure which holds
   one is one which C alone makes. (Until 2026-12-27 the record of 'es_frows' was of 20 bytes where C has 8, with
   nothing said.) */

struct es_flex   { int data [0]; };
struct es_fbits  { unsigned low : 3;   struct es_flex f;   unsigned high : 5;   char c; };
struct es_rows   { char c;   struct es_none many [3];   short s; };
struct es_frows  { char c;   struct es_flex many [3];   int n; };

static size_t es_place (int which)
{
  switch (which)
    {
    case 1:  return offsetof (struct es_holder, nothing);
    case 2:  return offsetof (struct es_holder, after);
    case 3:  return offsetof (struct es_tail,   e);
    case 4:  return offsetof (struct es_lead,   c);
    case 5:  return offsetof (struct es_twice,  b);
    case 6:  return offsetof (struct es_deep,   n);
    case 7:  return offsetof (struct es_both,   n);
    case 8:  return offsetof (struct es_both,   u);
    case 9:  return offsetof (struct es_both,   last);
    case 10: return offsetof (struct es_bits,   e);
    case 11: return offsetof (struct es_bits,   c);
    case 12: return offsetof (struct es_packed, e);
    case 13: return offsetof (struct es_packed, n);
    case 14: return offsetof (struct es_gap,    n);
    case 15: return offsetof (struct es_fbits,  f);
    default: return offsetof (struct es_fbits,  c);
    }
}

static size_t es_size (int which)
{
  switch (which)
    {
    case 1:  return sizeof (struct es_holder);
    case 2:  return sizeof (struct es_tail);
    case 3:  return sizeof (struct es_lead);
    case 4:  return sizeof (struct es_twice);
    case 5:  return sizeof (struct es_deep);
    case 6:  return sizeof (struct es_both);
    case 7:  return sizeof (struct es_bits);
    case 8:  return sizeof (struct es_packed);
    case 9:  return sizeof (union  es_either);
    case 10: return sizeof (struct es_gap);
    case 11: return sizeof (union  es_nil);
    case 12: return sizeof (struct es_flex);
    case 13: return sizeof (struct es_fbits);
    case 14: return sizeof (struct es_rows);
    case 15: return sizeof (struct es_frows);
    default: return sizeof (struct es_none);
    }
}

static void es_fill        (struct es_holder* h)         { h->before = 11;   h->after = 22; }
static int  es_after       (const struct es_holder* h)   { return h->after; }
static void es_bits_fill   (struct es_bits* b)           { b->low = 5;   b->high = 21;   b->c = 'z'; }
static int  es_packed_n    (const struct es_packed* p)   { return p->n; }
static int  es_both_sum    (const struct es_both* b)     { return b->n + b->last; }
static void es_rows_fill   (struct es_rows* r)           { r->c = 'r';   r->s = 1234; }
static int  es_rows_s      (const struct es_rows* r)     { return r->s; }
static int  es_rows_gap    (const struct es_rows* r)     { return (int) ((const char*) r->many - (const char*) r); }
static void es_frows_fill  (struct es_frows* r)          { r->c = 'f';   r->n = 4321; }
static int  es_frows_n     (const struct es_frows* r)    { return r->n; }


/* A function which is declared twice, with a type of it written otherwise the second time: by a typedef and by what that names, by
   the tag of a structure and by its typedef, and with a parameter which is a constant itself. C has one function of a name: it is
   bound once, by its first declaration, and nothing is said of the second. (Until 2026-12-29 the core took the two for two forms of
   one name, and the later was said to be left out, as one which cannot be told from the first: a warning of a function which is
   bound.) */

typedef int sd_count_t;
struct sd_plain { int v; };
typedef struct sd_plain sd_plain_t;

static int  sd_bump  (sd_count_t c);
static int  sd_bump  (int c)                             { return c + 1; }
static int  sd_value (struct sd_plain* p);
static int  sd_value (sd_plain_t* p)                     { return p->v; }
static int  sd_halve (int n);
static int  sd_halve (const int n)                       { return n / 2; }

/* So with a parameter which is an array the one time and a pointer the other, and with one which is a function and a pointer to one:
   each is the pointer, to C. */

typedef int sd_trio [3];
typedef int sd_taker (int);

static int  sd_first  (int a [3]);
static int  sd_first  (int* a)                           { return a [0]; }
static int  sd_sum    (sd_trio a);
static int  sd_sum    (int* a)                           { return a [0] + a [1] + a [2]; }
static int  sd_corner (int a [2][3]);
static int  sd_corner (int (*a) [3])                     { return a [1][2]; }
static int  sd_apply  (int fn (int));
static int  sd_apply  (int (*fn) (int))                  { return fn (5); }
static int  sd_again  (sd_taker fn);
static int  sd_again  (int (*fn) (int))                  { return fn (fn (5)); }
