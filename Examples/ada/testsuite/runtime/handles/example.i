/* Types which the interface file alone declares, taken and returned by value: the header, which the compiler
   alone reads, has some as a pointer or a number, a handle, and some as a class. The function of the wrapper
   asks the compiler which, so that Ada has the handle itself, or the address of an object. */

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

Colour      colour_of   (int index);
int         index_of    (Colour colour);

Pack        pack_of     (int first, int second, int third);
int         sum_of      (Pack pack);
int         sum_of_two  (Pack a, const Pack b);
void        drop_pack   (void *copy);

Small       small_of    (int only);
int         only_of     (Small small);
void        drop_small  (void *copy);

Counted     counted_of  (int number);
int         count_of    (Counted counted);
void        drop_counted (void *copy);
int         live_count  ();
int         copy_count  ();

Only_moved  moved_of    (int number);
int         taken_from  (Only_moved moved);
int         left_in     (void *object);
void        drop_moved  (void *copy);

namespace deep
{
  class Mark;
  class Crate;

  Mark   mark_of    (int which);
  int    marked     (Mark mark);
  Crate  crate_of   (int load);
  int    load_of    (Crate crate);
  void   drop_crate (void *copy);
}

extern Cell the_cell;
extern Pack the_pack;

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
