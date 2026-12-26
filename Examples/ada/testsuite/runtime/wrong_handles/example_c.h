/* The same in C: what an interface file declares by a name alone, and has by value where no function of the
   wrapper stands between Ada and C. One is a handle of the size of an address; the others are not, so the wrapper
   must not compile. */

typedef const int *Cell;                                 /* A handle of the size of an address: nothing is wrong with it. */

typedef struct { long first, second, third; } Pack;      /* A structure. */
typedef struct { void *only; } Single;                   /* One which is of the size of an address, and is no handle. */
typedef union  { long whole;  void *place; } Either;     /* A union of that size. */
typedef enum   { red, green, blue } Colour;              /* A number which is smaller than an address. */
typedef double Real;                                     /* A number of that size, which is passed otherwise. */

typedef int    (*cell_reader)  (Cell);
typedef Pack   (*pack_maker)   (int);
typedef int    (*single_taker) (Single);
typedef Colour (*painter)      (int);
typedef int    (*weigher)      (Real);

static inline int read_through (cell_reader reader, Cell cell)   { return reader (cell); }

extern Cell   the_cell;
extern Pack   the_pack;
extern Colour the_colour;
extern Either the_either;

typedef struct { int before;  Cell cell;  Single single;  Colour colour; } Holder;
