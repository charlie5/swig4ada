#ifndef EXAMPLE_H
#define EXAMPLE_H

#include "templates.h"
#include "unseen.h"


/* What a function takes and returns. */

inline int        look      (Crate<int> *it)                             { return it->held; }
inline int        look_in   (const Case<int> &it)                        { return it.held + 1; }
inline Crate<int> *pick     (Crate<int> *one, Crate<int> *, int)         { return one; }
inline int        next      (Next<1> *it, Next<1 * 2> *other)            { return it->get () * 10 + other->get (); }
inline int        swapped   (Swapped<int, char> *it)                     { return int (it->first) * 100 + it->second; }     /* A 'Pair<char, int>' */
inline int        beside    (Beside<int> *it)                            { return it->first + *it->second; }
inline int        row       (Row<int> *it, Row<int, 1> *other)           { return it->item [5] * 10 + other->item [1]; }
inline int        raised    (Raised<1, 2> *it)                           { return it->shown (); }
inline int        raised    (Raised<> *it)                               { return it->shown () - 1; }
inline int        places    (Places<char, double> *it)                   { return it->shown (); }
inline int        rotated   (Rotated<int, char, short> *it)              { return it->shown (); }
inline int        within    (Pair<Crate<int>, Twin<short> > *it)         { return it->first.held * 100 + it->second.first * 10 + it->second.second; }
inline int        crate_of  (Crate<Crate<short> > *it)                   { return it->held.held; }

inline Same<int>        same      (Same<int> a, Same<short> b = 4)       { return a * 10 + b; }
inline Address<int>     where     (Address<int> it)                      { return it; }
inline int              through   (Pointer<int> it)                      { return *it; }
inline void             add_to    (Reference<int> it, Constant<int> by)  { it += by; }
inline int              last_of   (List<int, 3> it)                      { return it [2]; }
inline int              ask       (Call<int, int, short> it)             { return it (3, 4); }
inline int              ask_too   (Function<int, int, short> *it)        { return it (5, 6); }
inline int              by_member (Crate<int>::item it = Crate<int>::width)  { return it * 2; }


/* What is declared with one. */

struct Store
{
  char               code;
  Crate<int>         crate;
  Same<short>        number;
  List<int, 3>       list;
  Swapped<int, char> pair;
  Address<int>       place;
  Call<int, int>     call;
  Crate<int>         *other;
  unsigned           low  : Next<2>::value;
  unsigned           rest : 32 - Next<2>::value;
  int                last;

  int                shown ()                { return int (low) * 100 + last; }
  Crate<int>         *inner ()               { return &crate; }
  static int         size  ()                { return sizeof (Store); }
};

const int THREE = Next<2>::value;
extern Crate<int>  a_crate;
extern Same<int>   a_number;


/* What is derived from one. */

struct Parcel : Crate<int>
{
  int weight;
  Parcel ()                        : Crate<int> (8), weight (2) {}
  using Crate<int>::get;
  int both ()                      { return held * 10 + weight; }
};

struct Letter : Crate<short>
{
  using Crate<short>::Crate;
  int stamp = 7;
};

struct Square : Figure<int>
{
  int side = 3;
  int area ()                      { return side * side; }
};

inline int area_of (Figure<int> *it)   { return it->area (); }


/* Those of a template, which are known once it has its arguments. */

template <class T, int N> struct Stack
{
  Crate<T>       top;
  List<T, N>     items;
  Next<N>        *next;
  Address<T>     place;
  enum { above = Next<N>::value, spelt = Number<N + 1>::value + 10 };
  static const int beyond = Next<N>::value * 10;

  Address<T>     first ()                                        { return items; }
  Crate<T>       *peek (Constant<T> to)                          { top.put (to);  return &top; }
  int            take (const Crate<T> &it, Reference<T> by)      { return int (it.held) * 10 + int (by); }
  int            next_one (Next<N> *it)                          { return it->get (); }
  int            reach (int by = Next<N>::value)                 { return by * 2; }
  static int     size ()                                         { return sizeof (Stack); }
};

template <int N>    struct Follows : Next<N>                     { int own;  int both () { return this->get () * 10 + own; } };
template <int... N> struct Steps   : Raised<N...>                { int own; };

template <class T> Crate<T> *fill (Crate<T> *it, Constant<T> by) { it->put (by);  return it; }

template <class T>  struct Is_a_crate                            { int says () { return 0; } };
template <class T>  struct Is_a_crate<Crate<T> >                 { int says () { return sizeof (T); } };

template <template <class> class Kind> struct Held               { Kind<int> it;  int get () { return it.held; } };


/* Those which a class declares, and which a template reaches through its parameter. */

struct Depot { template <class T> using Unit = Box<T>;  Unit<int> one;  int get (Unit<int> *it) { return one.held * 10 + it->held; } };

template <class T> struct Allocator { template <class U> using rebind = Box<U>;  T t; };
template <class A> struct Owner     { typename A::template rebind<short> of_short;  int get () { return of_short.held; } };


/* One is read in the scope which declares it: 'Point' is 'plane::Point', and 'OFFSET' is five. */

struct Point { char c; };
const int OFFSET = 1;

namespace plane
{
  struct Point { int x, y; };
  const int OFFSET = 5;
  template <class T> using Marked  = Pair<Point, T>;
  template <int N>   using Shifted = Number<(N + OFFSET)>;
  inline int see (Marked< ::Point> *it)                          { return it->first.x * 100 + it->first.y * 10 + (it->second.c == 'c'); }
}

namespace far
{
  template <class T> struct Box { double d; };
  inline int look_far (Crate<int> *it)                           { return it->held + 2; }     /* And not 'far::Box<int>'. */
}

/* An alias in a namespace of a type of which the interface is shown nothing, and whose name is of that namespace: the wrapper, which is
   outside it, can name the alias alone. */

namespace plane
{
  using   Leaf  = within::Node;
  typedef Leaf    Twig;
  using   Elder = Other;
  using   Roost = within::Node *;

  inline Leaf *a_leaf    (int n)                                 { static Leaf leaf (0);  leaf.v = n;  return &leaf; }
  inline Twig *a_twig    ()                                      { return a_leaf (4); }
  inline int   see_leaf  (const Leaf &it)                        { return it.v; }
  inline int   see_twig  (const Twig &it, int by = 2)            { return it.v * by; }
  inline int   see_elder (const Elder *it, const Elder &other)   { return it == &other; }
  inline int   see_roost (const Roost &it)                       { return it->v + 1; }
  inline int   move_leaf (Leaf &&it)                             { return it.v + 5; }

  struct Tree { static int see (const Leaf &it) { return it.v + 7; }  int grow (const Leaf &it) { return it.v + 8; } };

  namespace below { inline int see_there (const Leaf &it)        { return it.v + 6; } }
}

inline int see_outside (const plane::Leaf &it)                   { return it.v + 9; }


inline int marked  (plane::Marked<Point> *it)                    { return plane::see (it) + 1; }
inline int shifted (plane::Shifted<2> *it)                       { return it->get (); }


/* An alias in a namespace which is a reference, an array or a constant of a type of which the interface is shown nothing: the
   wrapper, which is outside the namespace, cannot name what the alias stands for, and its local is named through the alias
   ('swig_ada_element< plane::Leaf_ref >::type *', of the fragment 'swig_ada_ltype'). (Until 2026-12-23 the local and the cast
   of the call named 'within::Node', and the wrapper did not compile, in every language.) A function which takes an array of
   such a class is left out, as Ada has an address for each element, and its wrapper is compiled. */

namespace plane
{
  using   Leaf_ref   = within::Node &;
  using   Leaf_cref  = const within::Node &;
  using   Leaf_moved = within::Node &&;
  using   Leaf_ref2  = Leaf_ref;
  using   Leaf_const = const within::Node;
  typedef within::Node        Leaf_row  [3];
  typedef within::Node        Leaf_grid [2][3];
  typedef const within::Node  Leaf_crow [3];

  inline int       by_ref    (Leaf_ref   it)                     { it.v += 1;   return it.v; }
  inline int       by_cref   (Leaf_cref  it)                     { return it.v + 10; }
  inline int       by_moved  (Leaf_moved it)                     { return it.v + 20; }
  inline int       by_ref2   (Leaf_ref2  it)                     { return it.v + 30; }
  inline int       by_const  (Leaf_const &it)                    { return it.v + 40; }
  inline int       by_row    (Leaf_row   row)                    { return row [0].v + row [2].v; }
  inline int       by_grid   (Leaf_grid  grid)                   { return grid [1][2].v * 10 + grid [0][1].v; }
  inline int       by_crow   (Leaf_crow  row)                    { return row [1].v; }
  inline Leaf_ref  the_ref   (Leaf_ref   it)                     { return it; }
}

#endif
