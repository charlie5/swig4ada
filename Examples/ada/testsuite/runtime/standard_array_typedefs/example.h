#include <array>
#include <cstddef>


//  A typedef of a 'std::array' is a typedef of the array which an object of it is laid out as.

namespace lib
{
   typedef double real;

   struct point { int x;  int y; };

   using   triple = std::array<real, 3>;                      //  An instance which a typedef names,
   typedef triple                               vec;          //  a typedef of that typedef,
   typedef const std::array<int, 2>             fixed;        //  one which is constant,
   typedef std::array<std::array<short, 3>, 2>  grid;         //  one of instances of instances, which has two dimensions,
   typedef triple                               rows [2];     //  an array of the typedef,
   typedef std::array<triple, 2>                pair_of;      //  an instance of the typedef,
   typedef std::array<bool, 4>                  flags;        //  of truth values,
   typedef std::array<point, 2>                 segment;      //  and of structures.

   typedef std::array<double, 0>                none;         //  One of no elements is no array, and is left as it was.
}


//  A typedef of a class, and one of a template instance, whose length is a parameter.

struct colour
{
   using   raw = std::array<double, 6>;
   typedef raw also;

   raw  values  {{0.1, 0.2, 0.3, 0.4, 0.5, 0.6}};
   int  count   = 6;

   const raw&  whole  () const          { return values; }
   double      total  (raw of) const    { double sum = 0.0;   for (double each : of)   sum += each;   of [0] = -1.0;   return sum; }
   raw         halved () const          { raw r = values;     for (double& each : r)   each /= 2.0;   return r; }

   static const raw unit;
};

template <class T, int N>
struct shelf
{
   typedef std::array<T, N> store;

   store  kept;
   int    used;

   const store&  whole () const         { return kept; }
   T             sum   (store of) const { T all = T ();   for (int i = 0;   i < N;   ++i)   all += of [i];   return all; }
};


//  Members which are declared with the typedefs: each is of the type of its typedef.

struct holder
{
   lib::triple                 t;
   lib::vec                    v;
   char                        c;
   lib::grid                   g;
   lib::rows                   r;
   lib::pair_of                p;
   std::array<lib::triple, 2>  q;       //  An instance, with no name of its own, of the typedef.
   lib::flags                  f;
   lib::segment                s;
   char                        last;
};

inline void  fill_holder (holder& h)
{
   h.t = {1.0, 2.0, 3.0};
   h.v = {4.0, 5.0, 6.0};
   h.c = 'c';
   h.g = {{ {{1, 2, 3}}, {{4, 5, 6}} }};
   h.r [0] = {10.0, 11.0, 12.0};
   h.r [1] = {13.0, 14.0, 15.0};
   h.p = {{ {{20.0, 21.0, 22.0}}, {{23.0, 24.0, 25.0}} }};
   h.q = {{ {{30.0, 31.0, 32.0}}, {{33.0, 34.0, 35.0}} }};
   h.f = {true, false, false, true};
   h.s = {{ {1, 2}, {3, 4} }};
   h.last = 'z';
}

inline double  sum_of_holder (const holder& h)
{
   return   h.t [0] + h.t [2] + h.v [1] + h.g [1][2] + h.r [1][0] + h.p [0][2] + h.q [1][1]
          + (h.f [3] ? 100.0 : 0.0) + h.s [1].y + (h.last == 'z' ? 1000.0 : 0.0);
}


//  Variables and constants which are declared with them.

const  lib::triple  origin    = {1.5, 2.5, 3.5};              //  With a value, and no symbol.
const  lib::fixed   limits    = {10, 20};
const  lib::grid    the_grid  = {1, 2, 3, 4, 5, 6};           //  Of two dimensions, in the order of its rows.
extern lib::triple  shared;
extern lib::pair_of shared_pair;

inline double  shared_sum ()                                              { return shared [0] + shared [1] + shared [2] + shared_pair [1][2]; }


//  Functions which take one by a reference or a pointer: a pointer to the typedef, which is the array.

inline lib::real    middle   (const lib::triple& t)                       { return t [1]; }
inline void         scale    (lib::triple& t, lib::real by)               { for (lib::real& each : t)   each *= by; }
inline lib::real    last_of  (const lib::triple* t)                       { return t ? (*t) [2] : -1.0; }
inline short        corner   (const lib::grid& g)                         { return g [1][2]; }
inline int          reach    (const lib::segment& s)                      { return s [1].x - s [0].x; }
inline int          span     (lib::fixed& f)                              { return f [1] - f [0]; }
inline lib::real    of_pair  (const lib::pair_of& p)                      { return p [1][2]; }

//  By value: an array of Ada, which the function of the wrapper is given by its address and copies.

inline lib::real    summed   (lib::triple t)                              { lib::real sum = t [0] + t [1] + t [2];   t [0] = -1.0;   return sum; }
inline lib::real    of_vec   (lib::vec v)                                 { return v [0] * v [1] * v [2]; }
inline int          counted  (lib::flags f)                               { int n = 0;   for (bool each : f)   n += each ? 1 : 0;   return n; }
inline short        of_grid  (lib::grid g)                                { return g [0][0] + g [1][2]; }
inline lib::real    mixed    (int a, lib::triple t, lib::real b, lib::flags f, char c)
{
   return a + t [0] + t [1] + t [2] + b + (f [0] ? 1000.0 : 0.0) + (c == 'c' ? 10000.0 : 0.0);
}

//  Returned by value: through a last parameter, which is a pointer to the array.

inline lib::triple  tripled  (lib::real of)                               { return {of, of * 2, of * 3}; }
inline lib::grid    a_grid   (short from)                                 { lib::grid g;   for (int i = 0;   i < 2;   ++i)   for (int j = 0;   j < 3;   ++j)   g [i][j] = from++;   return g; }
inline lib::segment a_segment (int x, int y)                              { return {{ {x, y}, {x + 1, y + 1} }}; }
inline lib::triple  swapped  (lib::triple t)                              { return {t [2], t [1], t [0]}; }

//  Returned by a reference and by a pointer: Ada reads and writes what C++ holds.

inline lib::triple& kept     ()                                           { static lib::triple k = {7.0, 8.0, 9.0};   return k; }
inline lib::triple* held     ()                                           { return &kept (); }
inline lib::real    kept_at  (int i)                                      { return kept () [i]; }

//  An array of them is a pointer to the first, as any array is; and the instance as it is written is a pointer to the
//  first of its elements still, each of which may be of the typedef.

inline lib::real    of_rows  (lib::triple rows [2])                       { return rows [1][0]; }
inline lib::real    of_two   (const std::array<lib::triple, 2>& p)        { return p [0][2] + p [1][2]; }
inline lib::real    unnamed  (const std::array<double, 3>& a)             { return a [0] + a [1] + a [2]; }
inline lib::real    of_plain (std::array<double, 3> rows [2])             { return rows [1][1]; }

//  Forms which Ada tells apart by the types of the typedefs.

inline int          form     (lib::triple)                                { return 1; }
inline int          form     (const lib::triple&, int)                    { return 2; }
inline int          form     (lib::flags)                                 { return 3; }
inline int          form     (const lib::pair_of&)                        { return 4; }
inline int          form     (const std::array<double, 4>&)               { return 5; }


//  Virtual functions: one which takes a typedef of an array by value, or returns one, is called through its function
//  of the wrapper, and Ada overrides it through the director.

class gauge
{
public:
   gauge () = default;
   gauge (const lib::triple& place, lib::flags marks) : place (place), marks (marks) {}

   virtual ~gauge () {}

   virtual lib::real    weigh  (lib::triple parts) const                  { return parts [0] + parts [1] + parts [2]; }
   virtual lib::triple  spread (lib::real by) const                       { return {place [0] * by, place [1] * by, place [2] * by}; }
   virtual lib::real    read   (const lib::triple& from) const            { return from [2]; }
   virtual int          after  () const                                   { return 7; }

   static lib::triple   unit;

   lib::triple  place  {{1.0, 2.0, 3.0}};
   lib::flags   marks  {{true, false, true, false}};
};

//  A class which is derived from it: its members are placed by C++, and are reached by pointers to them.

class fine : public gauge
{
public:
   lib::triple                 more   {{0.5, 0.25, 0.125}};
   std::array<lib::triple, 2>  both   {{ {{1.0, 2.0, 3.0}}, {{4.0, 5.0, 6.0}} }};
   int                         extra  = 42;
};

//  Each calls a virtual function from C++, so that what Ada overrides is reached.

inline lib::real  weigh_of  (const gauge& g, lib::real a, lib::real b, lib::real c)   { lib::triple parts = {a, b, c};   return g.weigh (parts); }
inline lib::real  spread_of (const gauge& g, lib::real by)                            { lib::triple s = g.spread (by);   return s [0] + s [1] + s [2]; }
inline lib::real  read_of   (const gauge& g, lib::real a, lib::real b, lib::real c)   { const lib::triple from = {a, b, c};   return g.read (from); }
inline int        after_of  (const gauge& g)                                          { return g.after (); }


//  A function which is given to C++, and takes one by a reference.

typedef lib::real (*measure) (const lib::triple&);

inline lib::real  apply   (measure with, lib::real a, lib::real b, lib::real c)       { const lib::triple to = {a, b, c};   return with (to); }
inline lib::real  longest (const lib::triple& of)                                     { return of [0] > of [1] ? (of [0] > of [2] ? of [0] : of [2])
                                                                                                                : (of [1] > of [2] ? of [1] : of [2]); }


//  What is left out: a function which is given to C++ and takes or returns one by value, which C++ does not pass as
//  Ada would take the array.

typedef lib::real   (*by_value) (lib::triple);
typedef lib::triple (*maker)    ();

inline lib::real  called (by_value with)                                              { lib::triple to = {1.0, 2.0, 3.0};   return with (to); }
inline lib::real  made   (maker with)                                                 { return with () [0]; }
