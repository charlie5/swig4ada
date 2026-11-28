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

#endif
