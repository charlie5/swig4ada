/* Types which the interface file alone declares, taken and returned by value: the header, which the compiler
   alone reads, has some as a pointer or a number, a handle, and some as a structure. The function of the wrapper
   asks the compiler which, so that Ada has the handle itself, or the address of an object, and each type which a
   function returns has a procedure which frees the copy that Ada is given of an object. */

%module handles_c

%{
#include "example.h"
%}

struct Cell;
struct Ticket;
struct Code;
struct Colour;
struct Real;
struct Pack;
struct Small;
struct Large;
struct Either;

typedef Hidden Alias;          /* 'Hidden' is declared by nothing which the tool reads. */
typedef Cell   Cell_t;         /* A typedef of such a type is one too. */

Cell        cell_of     (int which);
int         held_in     (Cell cell);
const int  *raw_cell    (int which);
const Cell  const_cell  (int which);
int         both_cells  (Cell a, const Cell b);
int         is_no_cell  (Cell_t cell);
Cell_t      no_cell     (void);

Ticket      ticket_of   (int number);
int         number_of   (Ticket ticket);

Code        code_of     (int value);
int         value_of    (Code code);

Colour      colour_of   (int index);
int         index_of    (Colour colour);

Real        real_of     (int tenths);
int         tenths_of   (Real real);

Alias       alias_of    (int value);
int         aliased_by  (Alias alias);

Pack        pack_of     (int first, int second, int third);
int         sum_of      (Pack pack);
int         third_of    (const Pack *pack);
int         sum_of_two  (Pack a, Pack b);

Small       small_of    (int only);
int         only_of     (Small small);

Large       large_of    (double each);
double      total_of    (Large large);

Either      either_of   (int whole);
int         whole_of    (Either either);

Cell       *cell_variable (void);
Pack       *pack_variable (void);

/* Where no function of the wrapper stands between Ada and C: each of these types is a handle of the size of an
   address, which the wrapper has the compiler hold. */
extern Ticket the_ticket;

typedef int    (*cell_reader)    (Cell);
typedef Cell   (*cell_chooser)   (int);
typedef Ticket (*ticket_changer) (Ticket);

int          read_through  (cell_reader reader, int which);
int          chosen_by     (cell_chooser chooser, int which);
Ticket       changed_by    (ticket_changer changer, Ticket ticket);
cell_reader  the_reader    (void);
cell_chooser the_chooser   (void);

typedef struct { int before;  Cell cell;  Ticket ticket; } Kept;

Kept *kept_one     (void);
int   cell_kept_by (const Kept *kept);

/* A structure which is no handle, held by value: its member is reached by its address, of which nothing is checked. */

struct Latch;

typedef struct { int before;  Latch latch;  Latch spare [2];  int after; } Latched;

Latched *latched_one (void);
long     state_of    (const Latch *latch);
void     turn        (Latch *latch);
long     second_of   (const Latch *latches);
