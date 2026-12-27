/* Types which the interface file alone declares, taken and returned by value: the header, which the compiler
   alone reads, has some as a pointer or a number, a handle, and some as a class. The function of the wrapper
   asks the compiler which, so that Ada has the handle itself, or the address of an object, and each type which a
   function returns has a procedure which frees the copy that Ada is given of an object. */

%module handles

%{
#include "example.h"
%}

class Cell;
class Ticket;
class Colour;
class Pack;
class Small;
class Counted;
class Only_moved;

Cell        cell_of     (int which);
int         held_in     (Cell cell);
const int  *raw_cell    (int which);
const Cell  const_cell  (int which);
int         both_cells  (Cell a, const Cell b);
Cell        no_cell     ();

Ticket      ticket_of   (int number);
int         number_of   (Ticket ticket);
int         free_Ticket (Ticket ticket);     /* The procedure of the tool which frees a copy gives way to it. */

Colour      colour_of   (int index);
int         index_of    (Colour colour);

Pack        pack_of     (int first, int second, int third);
int         sum_of      (Pack pack);
int         sum_of_two  (Pack a, const Pack b);

Small       small_of    (int only);
int         only_of     (Small small);

Counted     counted_of  (int number);
int         count_of    (Counted counted);
int         live_count  ();
int         copy_count  ();

Only_moved  moved_of    (int number);
int         taken_from  (Only_moved moved);
int         left_in     (void *object);

namespace deep
{
  class Mark;
  class Crate;

  Mark   mark_of    (int which);
  int    marked     (Mark mark);
  Crate  crate_of   (int load);
  int    load_of    (Crate crate);
}

void *kept_pack ();

/* Where no function of the wrapper stands between Ada and C++: each of these types is a handle of the size of an
   address, which the wrapper has the compiler hold. */
extern Cell   the_cell;
extern Ticket the_ticket;
extern Cell   some_cells [2];

typedef int    (*cell_reader)    (Cell);
typedef Cell   (*cell_chooser)   (int);
typedef Ticket (*ticket_changer) (Ticket);

int          read_through  (cell_reader reader, int which);
int          chosen_by     (cell_chooser chooser, int which);
Ticket       changed_by    (ticket_changer changer, Ticket ticket);
cell_reader  the_reader    ();
cell_chooser the_chooser   ();

struct Kept
{
  int    before;
  Cell   cell;
  Ticket ticket;

  static Cell shared;
};

Kept *new_kept     ();
int   cell_kept_by (const Kept *kept);

/* A class which is no handle, held by value: its member is reached by its address, of which nothing is checked. */

class Latch;

struct Latched
{
  int   before;
  Latch latch;
  Latch spare [2];
  int   after;
};

Latched *new_latched ();
long     state_of    (const Latch *latch);
void     turn        (Latch *latch);
long     second_of   (const Latch *latches);

class Holder
{
public:
  int offset;

  explicit Holder (Cell first);
  virtual ~Holder ();

  Cell         shifted   (Cell cell)   const;
  int          unpacked  (Pack pack)   const;
  Pack         packed    ()            const;
  static Cell  first     ();

  virtual Cell v_cell     (int which)   const;
  virtual int  v_held     (Cell cell)   const;
  virtual Pack v_packed   ()            const;
  virtual int  v_unpacked (Pack pack)   const;
};

Holder *new_keeper ();

%feature ("director") Watcher;

class Watcher
{
public:
  virtual ~Watcher ();

  virtual int seen  (Cell cell)   const;
  virtual int count ()            const;
};

int seen_by    (const Watcher *watcher, Cell cell);
int counted_by (const Watcher *watcher);

struct Later;

Later later_of (int number);
int   in_later (Later later);

struct Later { int number; };

class Tagged;

%typemap (in) Tagged %{ $1 = *($&1_ltype) $input;     /* By the interface file: the address of a variable which holds one. */ %}

Tagged tagged_of (int which);
int    tag_in    (Tagged tag);

/* A class which a type names by its keyword is no type which the interface file declares: the keyword says that
   the compiler has a class. Its size is not known, so the compiler is not asked, and what returns one is left
   out, with a warning. */
class Sealed make_sealed ();

class Vault
{
public:
  class Sealed opened ();
  int          doors  ();
};
