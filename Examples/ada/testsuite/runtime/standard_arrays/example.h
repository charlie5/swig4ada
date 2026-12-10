//  Objects of 'std::array', which a class or the program holds. The standard has such an object hold its elements
//  and nothing else, and it is laid out as the array 'T [N]', so each is bound as that array is: a member in its
//  place, by which its class keeps its layout, and a variable by its symbol.
//
//  A function which takes or returns one is not bound by this: the interface does not show the type.

#include <array>
#include <cstddef>
#include <string>


namespace lib
{
   struct point { double x;  double y; };

   typedef double real;

   enum class kind : unsigned { first, second, last };

   using triple = std::array<real, 3>;          //  An instance which a typedef names,
   using cells  = std::array<triple, 2>;        //  one whose elements are instances in turn,
   typedef std::array<int, 2> pairs [3];        //  and an array of them.
}


//  A structure of each form of member, with members between them and after, each of which keeps its place.
//
struct plain
{
   char                                                   tag;
   std::array<double, 3>                                  parts;
   lib::triple                                            sides;
   lib::cells                                             grid;
   std::array<lib::point, 2>                              ends;
   std::array<unsigned, (unsigned) lib::kind::last + 1>   counts;      //  Whose length is worked out.
   std::array<short, 3>                                   rows [2];
   lib::pairs                                             every;
   std::array<const char*, 2>                             names;
   std::array<bool, 2>                                    flags;
   int                                                    last;
};

inline plain  made ()
{
   plain  p {};

   p.tag    = 'x';
   p.parts  = {1.0, 2.0, 3.0};
   p.sides  = {4.0, 5.0, 6.0};
   p.grid   = {{{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}}};
   p.ends   = {{{1.5, 2.5}, {3.5, 4.5}}};
   p.counts = {7, 8, 9};

   for (int i = 0;  i < 2;  i++)
      for (int j = 0;  j < 3;  j++)
         p.rows [i][j] = short (10 * i + j);

   for (int i = 0;  i < 3;  i++)
      for (int j = 0;  j < 2;  j++)
         p.every [i][j] = 100 * i + j;

   p.names  = {"first", "second"};
   p.flags  = {true, false};
   p.last   = 42;

   return p;
}

inline double       sum_of_parts  (const plain& p)                 { return p.parts [0] + p.parts [1] + p.parts [2]; }
inline double       cell_of       (const plain& p, int i, int j)   { return p.grid [i][j]; }
inline double       end_of        (const plain& p, int i)          { return p.ends [i].x + p.ends [i].y; }
inline int          pair_of       (const plain& p, int i, int j)   { return p.every [i][j]; }
inline int          last_of       (const plain& p)                 { return p.last; }
inline int          last_by_value (plain p)                        { return p.last + int (p.counts [2]); }
inline std::size_t  size_of_plain ()                               { return sizeof (plain); }


//  Structures which are small enough to be passed and returned in registers, as their numbers are.
//
struct span  { std::array<double, 2>  ends; };
struct pixel { std::array<float,  2>  place;   std::array<unsigned char, 4>  colour; };

inline span    widened (span s, double by)    { return {{s.ends [0] - by, s.ends [1] + by}}; }
inline pixel   moved   (pixel p, float by)    { p.place [0] += by;   p.place [1] -= by;   p.colour [3] = 255;   return p; }
inline double  length  (span s)               { return s.ends [1] - s.ends [0]; }


//  A structure whose elements C++ constructs, and so is constructed by C++ itself.
//
struct named
{
   std::array<std::string, 3>  words;
   int                         count;

   named () : words {{"one", "two", "three"}}, count (3) {}
};

inline const char*  word_of (const named& n, int i)   { return n.words [i].c_str (); }
inline int          count_of (const named& n)         { return n.count; }


//  An instance of a template whose parameter is the length.
//
template <int N>
struct sized
{
   std::array<double, N>  values;
   int                    count;
};

inline sized<3>  three ()   { return {{{0.25, 0.5, 0.75}}, 3}; }


//  A class with virtual functions, which has one that is not public between its members,
//
class shape
{
public:
   shape () {}
   virtual ~shape () {}

   virtual double  area () const   { return sides [0] * sides [1]; }

   std::array<double, 2>  sides  {{2.0, 3.0}};

private:
   std::array<float, 3>   kept   {{1.0f, 2.0f, 3.0f}};

public:
   int                    seen   = 9;

   float  kept_sum () const   { return kept [0] + kept [1] + kept [2]; }
};

inline double  area_of (const shape& s)   { return s.area (); }


//  and a class which is derived from it, whose members C++ places: each is reached by a function, which gives a
//  pointer to the first of its elements.
//
class solid : public shape
{
public:
   std::array<double, 3>      edges    {{1.0, 2.0, 3.0}};
   std::array<lib::point, 2>  corners  {{{1.0, 2.0}, {3.0, 4.0}}};
   int                        faces    = 6;

   double  area () const override   { return 2.0 * (edges [0] * edges [1] + edges [1] * edges [2] + edges [0] * edges [2]); }
};

inline double  edge_of   (const solid& s, int i)   { return s.edges [i]; }
inline double  corner_of (const solid& s, int i)   { return s.corners [i].x + s.corners [i].y; }


//  An array of no elements is not laid out as an array, and is not bound: its class is one which C++ alone makes.
//
struct empty
{
   std::array<int, 0>  none;
   int                 count;
};


//  Variables: of the program, of a namespace, constant ones with a value and with a symbol, and static members.
//
inline std::array<int, 3>                 totals   = {1, 2, 3};
inline std::array<std::array<int, 2>, 2>  table    = {{{1, 2}, {3, 4}}};
const  std::array<int, 2>                 limits   = {10, 20};
extern const std::array<double, 2>        bounds;
inline const std::array<double, 2>        bounds   = {0.5, 1.5};

namespace lib
{
   inline std::array<point, 2>  corners  = {{{1.0, 2.0}, {3.0, 4.0}}};
}

struct holder
{
   static inline std::array<int, 4>  counts  = {4, 3, 2, 1};
   int                               own;
};

inline int     sum_of_totals  ()        { return totals [0] + totals [1] + totals [2]; }
inline double  bound_at       (int i)   { return bounds [i]; }
inline int     table_at       (int i, int j)   { return table [i][j]; }
inline double  corner_x       (int i)   { return lib::corners [i].x; }
inline int     count_at       (int i)   { return holder::counts [i]; }
