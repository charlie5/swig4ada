/* The module which is imported. */

#ifndef BASE_H
#define BASE_H

enum Colour { Red, Green, Blue };

struct Vec { double x; double y; };

inline double dot (Vec a, Vec b)   { return a.x * b.x + a.y * b.y; }

typedef int Paces;

class Animal {
public:
  int legs;
  Animal (int l) : legs (l)   {}
  virtual ~Animal ()          {}
  virtual int  speed ()       { return legs; }
  virtual int  stride (const Paces& p)   { return p; }
  virtual Animal* self ()     { return this; }
  int          get_legs ()    { return legs; }
};

class Tag {
public:
  int id;
  Tag ()       : id (0)  {}
  Tag (int i)  : id (i)  {}
  ~Tag ()      {}
};

/* A class whose unused tail a class which is derived from it uses: it is no plain structure, as it has a constructor. */
struct Odd {
  int  i;
  char c;
  Odd () : i (7), c ('a')   {}
};

/* A structure with bit-fields, which another module has as a member. */
struct Flags {
  unsigned ready : 1;
  unsigned level : 4;
  int      count;
};

/* A class with a member which is a pointer and one which is an array, and a tail of two bytes. */
struct Mixed {
  char  tag;
  int*  link;
  short codes [3];
  Mixed () : tag ('m'), link (0)   { codes [0] = 1;  codes [1] = 2;  codes [2] = 3; }
};

/* A class with no virtual function, which is a part of the record of a class derived from it. Its functions are
   named by 'using' declarations of such a class in the other module. */
class Counter {
public:
  int n;
  Counter () : n (0)            {}
  int  add   (int k)            { n += k;      return n; }
  int  add   (int a, int b)     { n += a + b;  return n; }
  int  total () const           { return n; }
};

/* Two classes with virtual functions, each of which names the other: each has a limited view of the package of the
   other, which a function that overrides one of them in the other module must then have too. One function takes an
   object of its own class by value. */

class Parcel;

class Courier {
public:
  int carried;
  Courier () : carried (0)                  {}
  virtual ~Courier ()                       {}
  virtual bool take  (Parcel* p);
  virtual int  share (Courier other)        { return carried + other.carried; }
};

class Parcel {
public:
  int weight;
  Parcel () : weight (2)                    {}
  virtual ~Parcel ()                        {}
  virtual bool hand_to (Courier* c)         { return c->take (this); }
};

inline bool Courier::take (Parcel* p)       { carried += p->weight;  return true; }

/* Two classes with virtual functions which name each other, of which one needs the whole of the package of the
   other, for a function which is not virtual: 'Gate::set_mode' takes an enumeration of 'Guard'. A pointer to a
   'Guard' is then of its named type in 'Gate', where a pointer to a 'Gate' is of the class-wide type in 'Guard'.
   The other module knows it only if it knows every member of the two. */

class Gate;

class Guard {
public:
  enum Mode { Lax, Strict };
  int checked;
  Guard () : checked (0)                    {}
  virtual ~Guard ()                         {}
  virtual bool check (Gate* g);
};

class Gate {
public:
  int  passes;
  bool strict;
  Gate () : passes (0), strict (false)      {}
  virtual ~Gate ()                          {}
  virtual bool admit (Guard* g)             { ++passes;  return g->check (this); }
  void set_mode (Guard::Mode m)             { strict = (m == Guard::Strict); }
};

inline bool Guard::check (Gate* g)          { ++checked;  return !g->strict; }

/* A structure which this module declares, and the module which imports it defines: it is a class of that module,
   whose record is laid out and checked there. */

struct Ledger;

struct Clerk {
  Ledger* book;
  int     desk;
};

/* Constants by which the other module declares its own: the lengths of arrays, and a value. */

#define BASE_SLOTS 6
const int base_rows = 3;
enum { base_columns = 4 };

/* Typedefs of a number of the size of an address and of one of a fixed width, which the other module declares
   constants of. */

#include <stdint.h>

typedef intptr_t  span_t;
typedef int16_t   notch_t;

#endif
