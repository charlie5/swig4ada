/* Arrays and pointers, as parameters, results, members and variables. */

struct Vec3  { double v [3]; };
struct Grid  { int cells [2][3];  char label [8];  Vec3 corners [2]; };

inline int    sum3        (int values [3])                  { return values [0] + values [1] + values [2]; }
inline double total       (const double* values, int count) { double s = 0;  for (int i = 0; i < count; i++) s += values [i];  return s; }
inline void   scale       (double* values, int count, double by)   { for (int i = 0; i < count; i++) values [i] *= by; }
inline double length2     (Vec3 a)                          { return a.v [0] * a.v [0] + a.v [1] * a.v [1] + a.v [2] * a.v [2]; }
inline Vec3   unit        (int axis)                        { Vec3 r;  r.v [0] = r.v [1] = r.v [2] = 0;  r.v [axis] = 1;  return r; }
inline int    grid_sum    (const Grid& g)                   { int s = 0;  for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) s += g.cells [i][j];  return s; }
inline void   grid_fill   (Grid* g, int v)                  { for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) g->cells [i][j] = v + i * 3 + j;  g->label [0] = 'g';  g->label [1] = 0;  g->corners [1].v [2] = 9; }
inline double sum_vecs    (Vec3* vecs, int count)           { double s = 0;  for (int i = 0; i < count; i++) s += vecs [i].v [0];  return s; }

/* Results through pointers to pointers, and references to pointers. */
int           table [4] = { 2, 4, 6, 8 };
inline void   get_table   (int** values, int* count)        { *values = table;  *count = 4; }
inline int*   table_start ()                                { return table; }
inline void   next_entry  (int*& entry)                     { entry++; }
inline void   get_name    (const char** name)               { *name = "table"; }

/* Text in a buffer of the caller. */
inline int    write_text  (char* buffer, int size)          { const char* t = "written";  int i = 0;  for (; t [i] && i < size - 1; i++) buffer [i] = t [i];  buffer [i] = 0;  return i; }
inline int    count_char  (const char* text, char c)        { int n = 0;  for (; *text; text++) if (*text == c) n++;  return n; }

/* The other standard types. */
inline bool               negate   (bool b)                 { return !b; }
inline long long          big      (long long a)            { return a * 1000000000LL; }
inline unsigned char      high_bit (unsigned char c)        { return c | 0x80; }
inline float              half     (float f)                { return f / 2; }
inline short              shorten  (int i)                  { return (short) i; }
inline unsigned long      mask     (unsigned long a, unsigned long b)   { return a & b; }
inline void               toggle   (bool& b)                { b = !b; }
inline void               halve    (float* f)               { *f /= 2; }

/* The integer types of POSIX, which the interface file takes from <sys_types.i>. */
#include <sys/types.h>
#include <time.h>

inline off_t              skip     (off_t at, off_t by)     { return at + by; }
inline void               advance  (off_t& at, off_t by)    { at += by; }
inline time_t             a_day_after (time_t then)         { return then + 86400; }
inline uid_t              no_user  ()                       { return (uid_t) -1; }
inline ino_t              node_of  (const ino_t* nodes, int i)   { return nodes [i]; }

/* Those of its sockets, which the interface file takes from <sys_socket.i>, beside the file above. */
#include <sys/socket.h>

inline socklen_t          longer   (socklen_t a, socklen_t b)       { return a > b ? a : b; }
inline void               lengthen (socklen_t& length, socklen_t by)   { length += by; }
inline sa_family_t        no_family ()                      { return (sa_family_t) -1; }

/* Variables. */
int          limit       = 10;
double       weights [3] = { 0.5, 1.5, 2.5 };
Vec3         origin      = { { 1, 2, 3 } };
const int    fixed       = 42;
const char*  title       = "arrays";
int*         cursor      = table;
int          range       = 3;          /* A name which is a reserved word of Ada. */

inline int    read_limit  ()                                { return limit; }
inline int    read_range  ()                                { return range; }
inline double read_weight (int i)                           { return weights [i]; }


/* A pointer to an array is a pointer to the first of its elements: what a parameter which is an array of arrays is,
   and what a function which gives a row returns. (Until 2026-12-18 each of these was left out, with a warning, and
   the member reserved its storage alone.) */

inline int    trace_of    (const int m [3][3])              { return m [0][0] + m [1][1] + m [2][2]; }
inline void   set_rows    (int (*rows) [3], int count, int v)   { for (int i = 0; i < count; i++) for (int j = 0; j < 3; j++) rows [i][j] = v + 10 * i + j; }
inline int    corner_of   (int t [2][3][4])                 { return t [1][2][3]; }
inline int    sum_of_row  (const int (&row) [3])            { return row [0] + row [1] + row [2]; }
inline int  (*row_of (Grid* g, int i)) [3]                  { return &g->cells [i]; }

struct Board
{
  int   cells [2][3];
  int (*view) [3];

  int (*second ()) [3]   { return cells + 1; }
};

inline void   point_at    (Board* b)                        { for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) b->cells [i][j] = 100 * i + j;  b->view = b->cells; }


/* Variables which are arrays of more than one dimension. The first dimension may have no length, as where a header
   declares an array which another file defines: such an array is of a type which states its bounds, of which the
   first is every index. (Until 2026-12-18 it was written as the array type of its elements with a bound for each
   dimension, which is of one dimension, and the spec did not compile. Found by 'GifAsciiTable8x8 [][8]' of giflib.)
   The interface file defines them. */

extern const unsigned char font_rows  [][8];
extern double              cube       [][2][3];
extern int                 lattice    [3][4];
extern const char*         name_pairs [][2];

inline double cube_at    (int i, int j, int k)   { return cube [i][j][k]; }
inline int    lattice_at (int i, int j)          { return lattice [i][j]; }


/* A flexible array member of two dimensions, which G++ takes as C has it: it has no elements, and the structure
   ends where it begins. (Until 2026-12-18 it was written with a bound for each dimension too.) */

struct Tail { int count;  int rows [][3]; };

inline int    size_of_tail ()                                 { return (int) sizeof (Tail); }
inline Tail*  tail_made    (int count)                        { Tail* t = (Tail*) ::operator new (sizeof (Tail) + count * sizeof (int [3]));
                                                                t->count = count;
                                                                for (int i = 0; i < count; i++) for (int j = 0; j < 3; j++) t->rows [i][j] = 10 * i + j;
                                                                return t; }
inline int    tail_at      (const Tail* t, int i, int j)      { return t->rows [i][j]; }
inline void   tail_freed   (Tail* t)                          { ::operator delete (t); }


/* A member function which is constant and returns a pointer to an array, or to a function: its qualifier stands
   within the brackets of the declarator ('const int (*last () const) [3]'). (Until 2026-12-18 it was a syntax error,
   which ended the run, in upstream too: the parser had a qualifier after the whole of a declarator alone.) */

struct Rowed
{
  int cells [2][3];

  Rowed ()   { for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) cells [i][j] = 10 * i + j; }

  const int (*last () const) [3]                { return cells + 1; }
  int       (*chosen (int which) const) (int)   { return which ? &twice : &thrice; }

  static int twice  (int v)   { return 2 * v; }
  static int thrice (int v)   { return 3 * v; }
};

inline int rowed_at   (const int (*row) [3], int j)   { return (*row) [j]; }
inline int rowed_call (int (*f) (int), int v)         { return f (v); }


/* A function whose return type follows an arrow ('auto first () -> int*'). The type may be a pointer, a pointer to a
   constant, a reference, a class which is named with its keyword, a pointer to a function or a reference to an
   array, and 'final' may follow it. (Until 2026-12-18 the parser of the core took a name, a reference to one, a type
   of the language or an enumeration there alone, and every other was a syntax error, which ended the run, in
   upstream too.) */

struct Trailed_item { int v; };

struct Trailing
{
  int cells [3];

  Trailing () : cells { 1, 2, 3 } {}

  auto first ()                               -> int*                 { return cells; }
  auto first_constant () const                -> const int*           { return cells; }
  auto title () const                         -> const char*          { return "trailing"; }
  auto whole ()                               -> int (&) [3]          { return cells; }
  auto same () const                          -> Trailing const&      { return *this; }
  auto chosen (int which) const               -> int (*) (int)        { return which ? &twice : &thrice; }
  virtual auto last () const noexcept         -> const int* final     { return cells + 2; }

  static int twice  (int v)   { return 2 * v; }
  static int thrice (int v)   { return 3 * v; }
};

inline auto trailing_item (int v)                  -> struct Trailed_item   { Trailed_item the_item = { v };  return the_item; }
inline auto trailing_same (Trailed_item* the_item) -> Trailed_item*         { return the_item; }
inline auto trailing_count ()                      -> const int             { return 3; }
inline auto trailing_call (int (*f) (int), int v)  -> int                   { return f (v); }


/* A typedef of a reference to an array is a typedef of the pointer to the first of its elements, as a parameter which is such a
   reference is: C++ passes, returns and holds the address of the array. One to an array of a type which the interface does not
   show is an address, as a typedef of a pointer to such a type is. (Until 2026-12-27 each was a structure which is declared and
   not defined, of which the compiler is asked what it is: the wrapper of a pointer to a function which takes one did not compile,
   as its check found no handle, a warning asked for a definition of the type, and a class which holds one had no layout.) */

#ifndef SWIG
struct Unshown { int value; };
#endif

typedef int          (&trio_ref)      [3];
typedef const double (&pair_ref)      [2];
typedef char         (&letters_ref)   [4];
typedef int          (&&trio_moved)   [3];
typedef int          (&table_ref)     [2][3];
typedef Vec3         (&vecs_ref)      [2];
typedef int         *(&places_ref)    [2];
typedef trio_ref       trio_again;
typedef Unshown      (&unshown_ref)   [2];
typedef Unshown       &unshown_one;

typedef int       (*trio_summer)    (trio_ref);
typedef trio_ref  (*trio_giver)     (int);
typedef int       (*unshown_summer) (unshown_ref);

inline int         trio_sum       (trio_ref t)                    { return t [0] + t [1] + t [2]; }
inline int         trio_size      (trio_ref t)                    { return (int) sizeof (t); }
inline void        trio_fill      (trio_ref t, int v)             { t [0] = v;   t [1] = v + 1;   t [2] = v + 2; }
inline double      pair_sum       (pair_ref p)                    { return p [0] + p [1]; }
inline int         letters_ends   (letters_ref l)                 { return l [0] + 100 * l [3]; }
inline int         moved_sum      (trio_moved t)                  { return t [0] + t [1] + t [2]; }
inline int         table_corner   (table_ref t)                   { return t [1][2]; }
inline double      vecs_last      (vecs_ref v)                    { return v [1].v [2]; }
inline int         places_sum     (places_ref p)                  { return *p [0] + *p [1]; }
inline int         again_sum      (trio_again t)                  { return t [0] + t [1] + t [2]; }
inline trio_ref    the_trio       ()                              { static int it [3] = { 4, 5, 6 };   return it; }
inline table_ref   the_table      ()                              { static int it [2][3] = { { 1, 2, 3 }, { 4, 5, 60 } };   return it; }
inline unshown_ref the_unshown    ()                              { static Unshown it [2] = { { 7 }, { 8 } };   return it; }
inline int         unshown_sum    (unshown_ref u)                 { return u [0].value + u [1].value; }
inline int         unshown_value  (unshown_one u)                 { return u.value; }
inline unshown_one unshown_second ()                              { return the_unshown () [1]; }
inline int         summed_by      (trio_summer f, trio_ref t)     { return f (t); }
inline int         given_by       (trio_giver f, int which)       { return f (which) [1]; }
inline int         unshown_by     (unshown_summer f)              { return f (the_unshown ()); }
inline trio_summer the_summer     ()                              { return &trio_sum; }
inline int         given_twice    (int (&t) [3])                  { return 2 * t [0]; }     /* The type itself, after its typedef. */

struct Kept_rows
{
  typedef short (&shorts_ref) [2];

  int          before;
  trio_ref     row;
  pair_ref     halves;
  unshown_ref  unshown;
  int          after;

  Kept_rows (trio_ref r, pair_ref h, unshown_ref u) : before (1), row (r), halves (h), unshown (u), after (2)   {}

  int with_shorts (shorts_ref s) const   { return s [0] + s [1] + row [2]; }
};

inline int    kept_sum     (const Kept_rows* k)   { return k->before + 10 * k->after + 100 * k->row [1] + 1000 * k->unshown [1].value; }
inline double kept_halves  (const Kept_rows* k)   { return k->halves [0] + k->halves [1]; }
inline int    kept_size    ()                     { return (int) sizeof (Kept_rows); }


/* An array which C++ ends by an object of zeros, of a class with a base and an enumeration with a type: Ada reads it
   through its pointer up to the default terminator, which is the zero of the class, the base among its members. */

enum class Side : unsigned char { left, right };

struct Marked   { int id;  char tag; };
struct Sided    : Marked { Side side;  short extra; };

inline Sided* the_sided ()
{
  static Sided the_Sided [] = { {{1, 'a'}, Side::right, 2}, {{0, 0}, Side::left, 3}, {{0, 'b'}, Side::left, 0}, {{0, 0}, Side::left, 0} };
  return the_Sided;
}


/* One of a structure which holds pointers to the members of a class. C++ has -1 for the null pointer to a data member,
   as 0 is the first member of the class: the element which points to that member, and is of zeros, does not end the
   array, and the one which C++ gives no value does. */

struct Pointed  { int first;  int second;  int doubled () const { return 2 * first; } };
struct Reaching { int Pointed::*where;  int (Pointed::*how) () const;  int count; };

inline Reaching* the_reaching ()
{
  static Reaching the_Reaching [] = { {&Pointed::second, &Pointed::doubled, 1}, {&Pointed::first, 0, 0}, {} };
  return the_Reaching;
}
