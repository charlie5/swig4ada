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
struct Lone;

typedef int    (*cell_reader)  (Cell);
typedef Pack   (*pack_maker)   (int);
typedef int    (*single_taker) (Single);
typedef Colour (*painter)      (int);
typedef int    (*weigher)      (Real);

/* A typedef of a name which nothing declares, a typedef of that one, and the name itself: each is 'Unseen' to a
   check and to the warning of the tool. */

typedef Unseen  count_t;
typedef count_t tally_t;

typedef tally_t (*counter) (count_t);

int read_through (cell_reader reader, Cell cell);

extern Cell   the_cell;
extern Pack   the_pack;
extern Colour the_colour;
extern Either the_either;

extern count_t the_count;
extern tally_t the_tally;
extern Unseen  the_unseen;

/* A member is reached by its address, which is right whatever the type is: no check stands against a member of
   'Holder', and the tool warns of 'Lone', which nothing else has, in words of its own. */

typedef struct { int before;  Cell cell;  Single single;  Colour colour;  tally_t tally;  Lone lone; } Holder;
