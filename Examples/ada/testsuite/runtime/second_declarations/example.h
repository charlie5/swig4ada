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
