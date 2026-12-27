/* What an interface file declares by a name alone, and has by value where no function of the wrapper stands
   between Ada and C++: in what a pointer to a function takes or returns, in a variable and in a member. The binding
   has an address there, which is right for a handle of the size of an address alone. This header, which the
   compiler alone reads, has one such handle, and has every other type as something else, so the wrapper must not
   compile. */

typedef const int *Cell;                    /* A handle of the size of an address: nothing is wrong with it. */

struct Pack   { long first, second, third; };     /* A structure. */
struct Single { void *only; };                    /* One which is of the size of an address, and is passed as one, but is no handle. */
enum   Colour { red, green, blue };               /* A number which is smaller than an address. */
typedef double Real;                              /* A number of that size, which is passed otherwise. */
class  Hidden;                                    /* A class which nothing defines. */
typedef short Unseen;                             /* A smaller number, which the interface file names through typedefs alone. */
struct Lone   { long first, second; };            /* A structure which a member alone holds: Ada has its address, of which nothing is checked. */

typedef Unseen  count_t;
typedef count_t tally_t;

typedef int    (*cell_reader)  (Cell);
typedef Pack   (*pack_maker)   (int);
typedef int    (*single_taker) (Single);
typedef Colour (*painter)      (int);
typedef int    (*weigher)      (Real);
typedef void   (*hider)        (Hidden);
typedef tally_t (*counter)     (count_t);

inline int read_through (cell_reader reader, Cell cell)   { return reader (cell); }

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


/* A type which is no handle, and which the interface file names through references alone: a reference is an address
   whatever it refers to, so nothing is wrong with any use of these. */

struct Veiled { long first, second; };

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
