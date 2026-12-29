/* A function which is declared a second time, with a type of it written otherwise than the first time. C++ has one function: it is
   bound once, by its first declaration, and nothing is said of the second. (Until 2026-12-29 the core took the two for two forms of one
   name, and the later was said to be left out, as one which cannot be told from the first: a warning of a function which is bound.) */

namespace n {

struct Plain { int v; };

/* A friend which is declared in its class and defined after it, with its types written from the namespace: the 'swap' of absl's
   'Status'. */
struct Status
{
  int rep;
  friend void swap (Status& a, Status& b) noexcept;
};
inline void swap (n::Status& a, n::Status& b) noexcept   { int t = a.rep;  a.rep = b.rep;  b.rep = t; }

/* No friend: a function which is declared, and defined with its type written from the namespace. */
int        value_of (Plain& p);
inline int value_of (n::Plain& p)                         { return p.v; }

/* Written alike both times, which the core has always taken for one. */
int        twice (Plain& p);
inline int twice (Plain& p)                               { return 2 * p.v; }

/* By a typedef, and by what the typedef names. */
typedef int count_t;
int        bump (count_t c);
inline int bump (int c)                                   { return c + 1; }

/* A parameter which is a constant itself, the second time: that is no part of what the function is. */
int        halve (int n);
inline int halve (const int n)                            { return n / 2; }

/* So with an object which is passed by value. */
int        weigh (Plain p);
inline int weigh (const n::Plain p)                       { return p.v + 1; }

/* Declared first, and defined as a friend within its class. */
class Token;
bool       same (const Token& a, const Token& b);
class Token
{
  int id;
public:
  Token (int i) : id (i) {}
  friend bool same (const Token& a, const Token& b)       { return a.id == b.id; }
};

/* The second declaration gives the default argument: its form of one argument is a function of its own. */
int        scaled (Plain& p, int by);
inline int scaled (n::Plain& p, int by = 3)               { return p.v * by; }

/* The first gives it. */
int        raised (Plain& p, int by = 2);
inline int raised (n::Plain& p, int by)                   { return p.v + by; }

/* A friend of two classes, each of which declares it. */
class Right;
class Left
{
  int l;
public:
  Left ()  : l (1) {}
  friend int sum (const Left& a, const Right& b);
};
class Right
{
  int r;
public:
  Right () : r (2) {}
  friend int sum (const n::Left& a, const n::Right& b);
};
inline int sum (const Left& a, const Right& b)            { return a.l + b.r; }

/* A function which is declared twice beside one which is another: that one is bound too. */
int        grown (Plain& p, int by = 2);
inline int grown (n::Plain& p, int by)                    { return p.v + by; }
inline int grown (Plain& p, long by)                      { return p.v + 100 + (int) by; }

/* A friend in the private part of its class: a friend is no member, and has no access. */
class Sealed
{
  int s;
  friend int peek (Sealed& a);
public:
  Sealed () : s (4) {}
};
inline int peek (n::Sealed& a)                            { return a.s; }

/* A friend which names a type of its class, as the class has it. */
class Outer
{
public:
  struct Inner { int i; };
  friend int inner_value (Inner& i);
};
inline int inner_value (n::Outer::Inner& i)               { return i.i; }

/* A friend of a class which is not bound, a class template with no instance and a class which is private to another: nothing is
   bound by such a declaration, so the function is bound by its other one, as it was. */
template <class T> struct Shelf
{
  T item;
  friend int shelved (Plain& p);
};
inline int shelved (n::Plain& p)                          { return p.v + 20; }

class Holder
{
  class Hidden
  {
    friend int hidden_value (Plain& p);
  };
public:
  int h;
};
inline int hidden_value (n::Plain& p)                     { return p.v + 30; }

/* Two functions which C++ tells apart and Ada does not are two still, and the later is said to be left out. */
inline int pick (Plain& p)                                { return 1; }
inline int pick (const Plain& p)                          { return 2; }
inline int turn (double d)                                { return 1; }
inline int turn (_Float64 d)                              { return 2; }

/* A parameter which is an array the one time and a pointer the other: an array is the pointer to its element to C++, whatever its
   length, so each pair is one function. (Until 2026-12-29 the later of each drew the 516 still.) */
typedef int trio [3];
typedef int grid [2][3];
typedef int taker (int);

int        first_of (int a [3]);
inline int first_of (int* a)                              { return a [0]; }

int        second_of (int a []);                          /* With no length. */
inline int second_of (int* a)                             { return a [1]; }

int        third_of (int a [3]);                          /* With two lengths. */
inline int third_of (int a [4])                           { return a [2]; }

int        sum_of (trio a);                               /* By a typedef of the array. */
inline int sum_of (int* a)                                { return a [0] + a [1] + a [2]; }

int        last_of (int* a);                              /* The pointer first. */
inline int last_of (int a [3])                            { return a [2]; }

int        corner_of (int a [2][3]);                      /* Of two dimensions: the first alone is the pointer. */
inline int corner_of (int (*a) [3])                       { return a [1][2]; }

int        middle_of (grid a);
inline int middle_of (int a [][3])                        { return a [1][1]; }

int        constant_first_of (const int a [3]);           /* An array of constants, and a pointer to a constant. */
inline int constant_first_of (const int* a)               { return a [0] + 100; }

int        constant_sum_of (const trio a);                /* A constant typedef of an array is an array of constants. */
inline int constant_sum_of (const int* a)                 { return a [0] + a [1] + a [2] + 100; }

int        initial_of (const char* words []);             /* An array of pointers. */
inline int initial_of (const char** words)                { return words [1][0]; }

int        value_at (Plain a [2]);                        /* Of a class, which is named otherwise the second time. */
inline int value_at (n::Plain* a)                         { return a [1].v; }

struct Rows                                               /* In a friend. */
{
  int scale;
  friend int scaled_first (Rows& r, int a [3]);
};
inline int scaled_first (n::Rows& r, int* a)              { return r.scale * a [0]; }

/* A parameter which is a function the one time and a pointer to one the other is one parameter too. */
int        applied (int fn (int));
inline int applied (int (*fn) (int))                      { return fn (5); }

int        applied_twice (taker fn);                      /* By a typedef of the function. */
inline int applied_twice (int (*fn) (int))                { return fn (fn (5)); }

/* Two functions still, of which the later is said to be left out: an array of constants beside one of variables, rows of another
   length, and a pointer to pointers beside rows. The last two Ada tells apart. */
inline int told_by_constancy (trio a)                     { return 1; }
inline int told_by_constancy (const trio a)               { return 2; }
inline int told_by_rows (int a [2][3])                    { return 1; }
inline int told_by_rows (int a [2][4])                    { return 2; }
inline int told_by_depth (int a [2][3])                   { return 1; }
inline int told_by_depth (int** a)                        { return 2; }

}

/* A class of an inline namespace, which is named with that namespace and without it, as absl's classes are. */
namespace lib { inline namespace v1 {

struct Cord
{
  int rep;
  friend void swap (Cord& a, Cord& b) noexcept;
};
inline void swap (lib::Cord& a, lib::Cord& b) noexcept    { int t = a.rep;  a.rep = b.rep;  b.rep = t; }

} }
