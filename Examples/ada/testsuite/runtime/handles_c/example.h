/* Types which the interface file alone declares, by a name ('struct Cell;'), as an interface file declares a
   handle. This header, which the compiler alone reads, says what each is: a pointer or a number, which is a
   handle, or a structure. */

#include <stdlib.h>

typedef const int *Cell;                                        /* A pointer. */
typedef Cell Cell_t;                                            /* And a typedef of it, which the interface file has too. */
typedef unsigned long Ticket;                                   /* A number of the size of an address. */
typedef int Code;                                               /* A number which is smaller than one. */
typedef enum { red, green, blue } Colour;                       /* An enumeration. */
typedef double Real;                                            /* A number which is no integer. */

typedef struct { int first;  int second;  int third; } Pack;    /* A structure which C returns in registers. */
typedef struct { int only; } Small;                             /* One which is smaller than an address. */
typedef struct { double values [8]; } Large;                    /* One which C returns in storage of the caller. */
typedef union  { int whole;  float real; } Either;              /* A union. */

typedef int Hidden;                                             /* Which the interface file names, and never declares. */
typedef Hidden Alias;

static const int the_cells [4] = { 10, 11, 12, 13 };

static inline Cell        cell_of     (int which)                         { return &the_cells [which]; }
static inline int         held_in     (Cell cell)                         { return *cell; }
static inline const int  *raw_cell    (int which)                         { return &the_cells [which]; }
static inline const Cell  const_cell  (int which)                         { return &the_cells [which]; }
static inline int         both_cells  (Cell a, const Cell b)              { return *a + *b; }
static inline int         is_no_cell  (Cell cell)                         { return cell == 0; }
static inline Cell        no_cell     (void)                              { return 0; }

static inline Ticket      ticket_of   (int number)                        { return 1000ul + (unsigned long) number; }
static inline int         number_of   (Ticket ticket)                     { return (int) (ticket - 1000ul); }

static inline Code        code_of     (int value)                         { return value; }
static inline int         value_of    (Code code)                         { return code; }

static inline Colour      colour_of   (int index)                         { return (Colour) index; }
static inline int         index_of    (Colour colour)                     { return (int) colour; }

static inline Real        real_of     (int tenths)                        { return tenths / 10.0; }
static inline int         tenths_of   (Real real)                         { return (int) (real * 10.0 + 0.5); }

static inline Alias       alias_of    (int value)                         { return value; }
static inline int         aliased_by  (Alias alias)                       { return alias; }

static inline Pack        pack_of     (int first, int second, int third)  { Pack p = { first, second, third };  return p; }
static inline int         sum_of      (Pack pack)                         { return pack.first + pack.second + pack.third; }
static inline int         third_of    (const Pack *pack)                  { return pack->third; }
static inline int         sum_of_two  (Pack a, Pack b)                    { return sum_of (a) + sum_of (b); }

static inline Small       small_of    (int only)                          { Small s = { only };  return s; }
static inline int         only_of     (Small small)                       { return small.only; }

static inline Large       large_of    (double each)                       { Large l;  for (int i = 0; i < 8; i++) l.values [i] = each;  return l; }
static inline double      total_of    (Large large)                       { double t = 0.0;  for (int i = 0; i < 8; i++) t += large.values [i];  return t; }

static inline Either      either_of   (int whole)                         { Either e;  e.whole = whole;  return e; }
static inline int         whole_of    (Either either)                     { return either.whole; }

/* A variable of each kind, which Ada has an address for. */
static Cell the_cell  = &the_cells [2];
static Pack the_pack  = { 4, 5, 6 };

static inline Cell  *cell_variable (void)   { return &the_cell; }
static inline Pack  *pack_variable (void)   { return &the_pack; }

/* Where no function of the wrapper stands between Ada and C, the binding is right for a handle of the size of an
   address alone, which the wrapper has the compiler hold of each type that is used so: a variable, pointers to
   functions which take and return one, and the members of a structure. */
Ticket the_ticket = 1042ul;

typedef int    (*cell_reader)    (Cell);
typedef Cell   (*cell_chooser)   (int);
typedef Ticket (*ticket_changer) (Ticket);

static inline int          twice_held    (Cell cell)                               { return *cell * 2; }
static inline int          read_through  (cell_reader reader, int which)           { return reader (&the_cells [which]); }
static inline int          chosen_by     (cell_chooser chooser, int which)         { return *chooser (which); }
static inline Ticket       changed_by    (ticket_changer changer, Ticket ticket)   { return changer (ticket); }
static inline cell_reader  the_reader    (void)                                    { return &twice_held; }
static inline cell_chooser the_chooser   (void)                                    { return &cell_of; }

typedef struct { int before;  Cell cell;  Ticket ticket; } Kept;

static Kept the_kept = { 7, &the_cells [2], 1009ul };

static inline Kept *kept_one     (void)               { return &the_kept; }
static inline int   cell_kept_by (const Kept *kept)   { return *kept->cell; }

/* A structure which is no handle, held by value in another, as a structure holds one of another library of which
   the interface file declares the name alone. Ada has the address of the member, which a function of the wrapper
   returns and which is right whatever the structure is: no check stands against it, and the wrapper compiles. */
typedef struct { long turns;  long state [3]; } Latch;

typedef struct { int before;  Latch latch;  Latch spare [2];  int after; } Latched;

static Latched the_latched = { 5, { 3, { 1, 2, 3 } }, { { 4, { 4, 5, 6 } }, { 5, { 7, 8, 9 } } }, 8 };

static inline Latched *latched_one (void)                    { return &the_latched; }
static inline long     state_of    (const Latch *latch)      { return latch->turns * 100 + latch->state [0] + latch->state [1] + latch->state [2]; }
static inline void     turn        (Latch *latch)            { ++latch->turns; }
static inline long     second_of   (const Latch *latches)    { return state_of (latches + 1); }
