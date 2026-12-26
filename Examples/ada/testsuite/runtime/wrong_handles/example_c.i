/* The same in C. */

%module wrong_handles_c

%{
#include "example_c.h"
%}

struct Cell;
struct Pack;
struct Single;
struct Either;
struct Colour;
struct Real;

typedef int    (*cell_reader)  (Cell);
typedef Pack   (*pack_maker)   (int);
typedef int    (*single_taker) (Single);
typedef Colour (*painter)      (int);
typedef int    (*weigher)      (Real);

int read_through (cell_reader reader, Cell cell);

extern Cell   the_cell;
extern Pack   the_pack;
extern Colour the_colour;
extern Either the_either;

typedef struct { int before;  Cell cell;  Single single;  Colour colour; } Holder;
