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

typedef int    (*cell_reader)  (Cell);
typedef Pack   (*pack_maker)   (int);
typedef int    (*single_taker) (Single);
typedef Colour (*painter)      (int);
typedef int    (*weigher)      (Real);
typedef void   (*hider)        (Hidden);

int read_through (cell_reader reader, Cell cell);

extern Cell   the_cell;
extern Pack   the_pack;
extern Colour the_colour;
extern Real   the_real;
extern Hidden the_hidden;
extern Colour some_colours [3];

struct Holder
{
  int    before;
  Cell   cell;
  Single single;
  Colour colour;

  static Pack shared;
};
