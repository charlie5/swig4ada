/* Types which the interface file alone declares, each by value where no function of the wrapper asks the compiler
   what it is. The header has one of them as a handle of the size of an address, and the others as something which
   the binding would pass or read wrongly: the wrapper must not compile, and must say of each what is wrong. */

%module wrong_handles

%{
#include "example.h"
%}

class Cell;
class Pack;
class Single;
class Colour;
class Real;
class Hidden;
class Lone;

typedef int    (*cell_reader)  (Cell);
typedef Pack   (*pack_maker)   (int);
typedef int    (*single_taker) (Single);
typedef Colour (*painter)      (int);
typedef int    (*weigher)      (Real);
typedef void   (*hider)        (Hidden);

/* A typedef of a name which nothing declares, a typedef of that one, and the name itself: each is 'Unseen' to a
   check and to the warning of the tool, as that is the type whose definition is wanted, and the two typedefs which
   one pointer to a function names are one use of it. */

typedef Unseen  count_t;
typedef count_t tally_t;

typedef tally_t (*counter) (count_t);

int read_through (cell_reader reader, Cell cell);

extern Cell   the_cell;
extern Pack   the_pack;
extern Colour the_colour;
extern Real   the_real;
extern Hidden the_hidden;
extern Colour some_colours [3];

extern count_t the_count;
extern tally_t the_tally;
extern Unseen  the_unseen;

struct Holder
{
  int     before;
  Cell    cell;
  Single  single;
  Colour  colour;
  tally_t tally;
  Lone    lone;

  static Pack shared;
};

/* A member is reached by its address, which a function of the wrapper returns and which is right whatever the type
   is: no check stands against a member of 'Holder', whatever it holds, and the tool warns of 'Lone', which nothing
   else has, in words of its own, which are the same where the checks are left out. (Until 2026-12-27 a member was
   checked as a variable is.) The static member is a variable, and is checked. */

/* A reference is an address whatever it refers to, so a typedef of a reference to a type which nothing declares, and
   of one to an array of such a type, is asked nothing: no check stands against a use of either, and the tool gives no
   warning of it. (Until 2026-12-27 each was a type of which the compiler was asked, as the others here are.) */

typedef Veiled   &veiled_ref;
typedef Veiled  (&veiled_row) [2];

typedef int         (*veiled_reader) (veiled_ref);
typedef veiled_row  (*veiled_giver)  (int);

extern veiled_ref the_veiled;

struct Referrer
{
  veiled_ref one;
  veiled_row row;
};
