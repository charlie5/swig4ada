/* The default terminator of the pointers of a type is the zero of that type. C ends an array by a value where it
   does not pass its length, and that value is of zeros: 'struct option' of 'getopt_long', the tables of methods of
   an extension. Each array here is ended so, and is read from Ada with no terminator stated. */

enum shade   { dark = 1, light = 2 };                 /* No literal of it is 0: its first stands for its zero. */
enum balance { owing = -1, even = 0, owed = 1 };      /* 0 is not its first. */

typedef enum { idle, busy } state_t;

typedef int   (*stepper_t) (int);
typedef float   triple_t [3];
typedef short   grid_t [2][2];
typedef char   *label_t;


/* A structure of numbers. */

struct spot { int x;  int y; };

struct spot *spots (void)
{
   static struct spot the_spots [] = { {1, 2}, {0, 4}, {5, 0}, {0, 0} };
   return the_spots;
}


/* One as 'struct option' is: a string, numbers and a pointer. */

struct choice { const char *name;  int has_argument;  int *flag;  int value; };

struct choice *choices (void)
{
   static int           the_flag;
   static struct choice the_choices [] = { {"alpha", 1, 0, 'a'}, {"beta", 0, &the_flag, 'b'}, {0, 0, &the_flag, 0}, {0, 0, 0, 0} };
   return the_choices;
}


/* Structures within a structure, and an array of them. */

struct line  { struct spot from;  struct spot to; };
struct shape { struct line  edges [2];  struct spot centre; };

struct line *lines (void)
{
   static struct line the_lines [] = { {{1, 1}, {2, 2}}, {{0, 0}, {5, 5}}, {{0, 0}, {0, 0}} };
   return the_lines;
}

struct shape *shapes (void)
{
   static struct shape the_shapes [] = { {{{{1, 1}, {2, 2}}, {{3, 3}, {4, 4}}}, {9, 9}}, {{{{0, 0}, {0, 0}}, {{0, 0}, {0, 1}}}, {0, 0}}, {{{{0}}}} };
   return the_shapes;
}


/* An enumeration whose zero is not its first literal, and one which has none. */

struct account { enum balance balance;  int owner; };
struct tinted  { enum shade   shade;    int depth; };

struct account *accounts (void)
{
   static struct account the_accounts [] = { {owing, 0}, {owed, 5}, {even, 7}, {even, 0} };
   return the_accounts;
}
struct tinted  *tinted   (void) { return 0; }


/* A member of each kind. */

int twice (int n) { return 2 * n; }

struct entry
{
   const char    *name;
   label_t        label;
   int            value;
   unsigned       flags : 3;
   signed int     shift : 5;
   unsigned char  small;
   char           letter;
   _Bool          truth;
   double         weight;
   long double    heavy;
   unsigned long  length;
   enum balance   balance;
   state_t        state;
   void          *any;
   int           *numbers;
   stepper_t      step;
   int          (*plain) (int);
   struct entry  *next;
   struct entry **others;
   struct entry  *kids [2];
   const char    *names [2];
   char           code [4];
   int            row [3];
   int            table [2][2];
   triple_t       triple;
   grid_t         grid;
   struct spot    place;
   struct spot    corners [2];
   struct line    line;
};

struct entry *entries (void)
{
   static struct entry the_entries [4];
   static int          the_numbers [2] = {1, 2};

   /* The first has a value in every member, and each of the next two in one alone: its last, and one in the midst. */

   the_entries [0].name    = "first";
   the_entries [0].label   = (char *) "labelled";
   the_entries [0].value   = 1;
   the_entries [0].flags   = 5;
   the_entries [0].shift   = -3;
   the_entries [0].small   = 200;
   the_entries [0].letter  = 'x';
   the_entries [0].truth   = 1;
   the_entries [0].weight  = 1.5;
   the_entries [0].heavy   = 2.5L;
   the_entries [0].length  = 9;
   the_entries [0].balance = owed;
   the_entries [0].state   = busy;
   the_entries [0].any     = the_numbers;
   the_entries [0].numbers = the_numbers;
   the_entries [0].step    = twice;
   the_entries [0].plain   = twice;
   the_entries [0].next    = &the_entries [1];
   the_entries [0].kids [1]     = &the_entries [2];
   the_entries [0].names [0]    = "named";
   the_entries [0].code [0]     = 'c';
   the_entries [0].row [2]      = 3;
   the_entries [0].table [1][1] = 4;
   the_entries [0].triple [1]   = 0.5f;
   the_entries [0].grid [0][1]  = 6;
   the_entries [0].place.y      = 7;
   the_entries [0].corners [1].x = 8;
   the_entries [0].line.to.y    = 9;

   the_entries [1].line.to.y    = 1;
   the_entries [2].kids [1]     = &the_entries [0];

   return the_entries;
}


/* An array of arrays, by a pointer to a typedef of an array. */

triple_t *triples (void)
{
   static triple_t the_triples [] = { {1.0f, 2.0f, 3.0f}, {0.0f, 0.0f, 4.0f}, {0.0f, 0.0f, 0.0f} };
   return the_triples;
}

grid_t *grids (void)
{
   static grid_t the_grids [] = { {{1, 2}, {3, 4}}, {{0, 0}, {0, 5}}, {{0, 0}, {0, 0}} };
   return the_grids;
}


/* A union, and a structure which holds one: Ada does not compare a union, so neither is read to a terminator, and
   the terminator of each names the first member of the union. */

union  amount  { int whole;  float part;  char bytes [8]; };
struct priced  { int tag;  union amount amount; };
struct wrapped { struct priced priced;  struct { enum balance deep;  union amount most; } within; };

union  amount  *amounts (void) { return 0; }
struct priced  *priced  (void) { return 0; }
struct wrapped *wrapped (void) { return 0; }


/* A structure which a packing places where its type is not aligned: Ada has its bytes. */

#pragma pack (push, 1)
struct packed { char kind;  long start;  int ids [2];  struct spot place; };
#pragma pack (pop)

struct packed *packed (void) { return 0; }


/* Arrays of an enumeration, which C ends by 0: the terminator of the pointers of an enumeration is its literal of 0,
   which is not the first of 'balance'. */

enum balance *balances (void)
{
   static enum balance the_balances [] = { owing, owed, owing, even };
   return the_balances;
}

state_t *states (void)
{
   static state_t the_states [] = { busy, busy, idle };
   return the_states;
}
