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
