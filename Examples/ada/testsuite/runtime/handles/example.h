/* Types which the interface file alone declares, by a name ('class Cell;'), as an interface file declares a
   handle. This header, which the compiler alone reads, says what each is: a pointer or a number, which is a
   handle, or a class. */

#include <utility>

typedef const int *Cell;                           /* A pointer. */
typedef unsigned long Ticket;                      /* A number of the size of an address. */
enum class Colour : short { red, green, blue };    /* An enumeration which is smaller than one. */

struct Pack  { int first;  int second;  int third; };     /* A structure which C++ returns in registers. */
struct Small { int only; };                                /* One which is smaller than an address. */

/* A class which C++ constructs and destructs: each copy is counted. */
class Counted
{
public:
  static int live;
  static int copied;

  int number;

  explicit Counted (int n)          : number (n)              { ++live; }
  Counted (const Counted &other)    : number (other.number)   { ++live;  ++copied; }
  ~Counted ()                                                 { --live; }
};

int Counted::live   = 0;
int Counted::copied = 0;

/* A class which can only be moved. */
class Only_moved
{
public:
  int number;

  explicit Only_moved (int n)   : number (n)   {}
  Only_moved (Only_moved &&other) noexcept   : number (other.number)   { other.number = -1; }
  Only_moved (const Only_moved &) = delete;
};

static const int the_cells [4] = { 10, 11, 12, 13 };

inline Cell        cell_of     (int which)                         { return &the_cells [which]; }
inline int         held_in     (Cell cell)                         { return *cell; }
inline const int  *raw_cell    (int which)                         { return &the_cells [which]; }
inline const Cell  const_cell  (int which)                         { return &the_cells [which]; }
inline int         both_cells  (Cell a, const Cell b)              { return *a + *b; }
inline Cell        no_cell     ()                                  { return nullptr; }

inline Ticket      ticket_of   (int number)                        { return 1000ul + static_cast<unsigned long> (number); }
inline int         number_of   (Ticket ticket)                     { return static_cast<int> (ticket - 1000ul); }
inline int         free_Ticket (Ticket ticket)                     { return static_cast<int> (ticket % 10ul); }     /* Of the name which the tool would give what frees a copy. */

inline Colour      colour_of   (int index)                         { return static_cast<Colour> (index); }
inline int         index_of    (Colour colour)                     { return static_cast<int> (colour); }

inline Pack        pack_of     (int first, int second, int third)  { return Pack { first, second, third }; }
inline int         sum_of      (Pack pack)                         { return pack.first + pack.second + pack.third; }
inline int         sum_of_two  (Pack a, const Pack b)              { return sum_of (a) + sum_of (b); }

inline Small       small_of    (int only)                          { return Small { only }; }
inline int         only_of     (Small small)                       { return small.only; }

inline Counted     counted_of  (int number)                        { return Counted (number); }
inline int         count_of    (Counted counted)                   { return counted.number; }
inline int         live_count  ()                                  { return Counted::live; }
inline int         copy_count  ()                                  { return Counted::copied; }

inline Only_moved  moved_of    (int number)                        { return Only_moved (number); }
inline int         taken_from  (Only_moved moved)                  { return moved.number; }
inline int         left_in     (void *object)                      { return static_cast<Only_moved *> (object)->number; }

/* In a namespace. */
namespace deep
{
  typedef const int *Mark;
  struct Crate { int load; };

  inline Mark   mark_of    (int which)      { return &the_cells [which]; }
  inline int    marked     (Mark mark)      { return *mark; }
  inline Crate  crate_of   (int load)       { return Crate { load }; }
  inline int    load_of    (Crate crate)    { return crate.load; }
}

/* An object which the header keeps, by its address. */
static Pack the_pack = { 4, 5, 6 };

inline void *kept_pack ()   { return &the_pack; }

/* Where no function of the wrapper stands between Ada and C++, the binding is right for a handle of the size of an
   address alone, which the wrapper has the compiler hold of each type that is used so: variables, an array of
   them, pointers to functions which take and return one, and the members of a class. */
Cell   the_cell       = &the_cells [2];
Ticket the_ticket     = 1042ul;
Cell   some_cells [2] = { &the_cells [0], &the_cells [3] };

typedef int    (*cell_reader)    (Cell);
typedef Cell   (*cell_chooser)   (int);
typedef Ticket (*ticket_changer) (Ticket);

inline int          twice_held    (Cell cell)                               { return *cell * 2; }
inline int          read_through  (cell_reader reader, int which)           { return reader (&the_cells [which]); }
inline int          chosen_by     (cell_chooser chooser, int which)         { return *chooser (which); }
inline Ticket       changed_by    (ticket_changer changer, Ticket ticket)   { return changer (ticket); }
inline cell_reader  the_reader    ()                                        { return &twice_held; }
inline cell_chooser the_chooser   ()                                        { return &cell_of; }

struct Kept
{
  int    before;
  Cell   cell;
  Ticket ticket;

  static Cell shared;
};

Cell Kept::shared = &the_cells [1];

inline Kept *new_kept     ()                   { return new Kept { 7, &the_cells [2], 1009ul }; }
inline int   cell_kept_by (const Kept *kept)   { return *kept->cell; }

/* A class which is no handle, held by value in a structure, as a structure holds a class of another library of
   which the interface file declares the name alone. Ada has the address of the member, which a function of the
   wrapper returns and which is right whatever the class is: no check stands against it, and the wrapper compiles. */
struct Latch { long turns;  long state [3]; };

struct Latched
{
  int   before;
  Latch latch;
  Latch spare [2];
  int   after;
};

inline Latched *new_latched ()                         { return new Latched { 5, { 3, { 1, 2, 3 } }, { { 4, { 4, 5, 6 } }, { 5, { 7, 8, 9 } } }, 8 }; }
inline long     state_of    (const Latch *latch)       { return latch->turns * 100 + latch->state [0] + latch->state [1] + latch->state [2]; }
inline void     turn        (Latch *latch)             { ++latch->turns; }
inline long     second_of   (const Latch *latches)     { return state_of (latches + 1); }

/* A class which the interface file defines, whose members take and return such types: virtual ones too, which
   a class below overrides. */
class Holder
{
public:
  int offset;

  explicit Holder (Cell first)   : offset (*first)   {}
  virtual ~Holder ()   {}

  Cell         shifted   (Cell cell)   const   { return cell + 1; }
  int          unpacked  (Pack pack)   const   { return sum_of (pack) + offset; }
  Pack         packed    ()            const   { return Pack { offset, offset, offset }; }
  static Cell  first     ()                    { return &the_cells [0]; }

  virtual Cell v_cell     (int which)   const   { return &the_cells [which]; }
  virtual int  v_held     (Cell cell)   const   { return *cell + offset; }
  virtual Pack v_packed   ()            const   { return Pack { 1, 1, offset }; }
  virtual int  v_unpacked (Pack pack)   const   { return sum_of (pack); }
};

class Keeper : public Holder
{
public:
  Keeper ()   : Holder (&the_cells [3])   {}

  Cell v_cell     (int which)   const override   { return &the_cells [3 - which]; }
  int  v_held     (Cell cell)   const override   { return *cell * 2; }
  Pack v_packed   ()            const override   { return Pack { 2, 2, 2 }; }
  int  v_unpacked (Pack pack)   const override   { return sum_of (pack) * 10; }
};

inline Holder *new_keeper ()   { return new Keeper; }

/* A class with a director: Ada overrides the function which takes and returns no such type, and the one which
   takes one is C++'s alone, which a warning says. */
class Watcher
{
public:
  virtual ~Watcher ()   {}

  virtual int seen  (Cell cell)   const   { return *cell; }
  virtual int count ()            const   { return 1; }
};

inline int seen_by    (const Watcher *watcher, Cell cell)   { return watcher->seen (cell); }
inline int counted_by (const Watcher *watcher)              { return watcher->count (); }

/* A class which the interface file declares ahead of the functions which take and return it, and defines after
   them: it is a class to the tool, and no such type. */
struct Later { int number; };

inline Later later_of (int number)   { return Later { number }; }
inline int   in_later (Later later)  { return later.number; }

/* A type which the interface file gives a typemap of its own is taken and returned as that file has it. */
typedef const int *Tagged;

inline Tagged tagged_of (int which)   { return &the_cells [which]; }
inline int    tag_in    (Tagged tag)  { return *tag; }

/* A class which a type names by its keyword, and which nothing else declares or defines: the compiler has a class
   of no known size, so what returns one is left out, of a function and of a member function alike. Nothing
   defines either function, as nothing can call it. */
class Sealed make_sealed ();

class Vault
{
public:
  class Sealed opened ();
  int          doors  ()   { return 2; }
};
