#include <vector>
#include <list>
#include <deque>
#include <set>
#include <map>
#include <utility>

/* The size which C++ gives each container, for comparison with that of its Ada type. */
inline int size_of_vector () { return sizeof (std::vector<int>);       }
inline int size_of_list   () { return sizeof (std::list<int>);         }
inline int size_of_deque  () { return sizeof (std::deque<int>);        }
inline int size_of_set    () { return sizeof (std::set<int>);          }
inline int size_of_map    () { return sizeof (std::map<int, double>);  }
inline int size_of_pair   () { return sizeof (std::pair<int, double>); }

/* Functions which fill, and read, a container made by Ada. */
inline void fill (std::vector<int>& v, int count) { for (int i = 1; i <= count; i++) v.push_back (i * 10); }
inline int  sum  (std::vector<int>& v)            { int s = 0; for (size_t i = 0; i < v.size (); i++) s += v [i]; return s; }

inline void fill (std::list<int>&  l, int count)  { for (int i = 1; i <= count; i++) l.push_back (i); }
inline int  sum  (std::list<int>&  l)             { int s = 0; for (std::list<int>::iterator i = l.begin (); i != l.end (); ++i) s += *i; return s; }

inline void fill (std::deque<int>& d, int count)  { for (int i = 1; i <= count; i++) d.push_back (i); }
inline void fill (std::set<int>&   s, int count)  { for (int i = 1; i <= count; i++) s.insert (i % 5); }

inline void   fill   (std::map<int, double>& m, int count) { for (int i = 1; i <= count; i++) m [i] = i * 1.5; }
inline double lookup (std::map<int, double>& m, int key)   { return m [key]; }

inline std::pair<int, double> make_pair_of (int i, double d) { return std::pair<int, double> (i, d); }

/* A class with a vector of an enumeration of its own. */
class Palette {
public:
  enum colour { red = 1, green = 5, blue = 9 };

  std::vector<colour> colours;

  Palette ()                { colours.push_back (green);  colours.push_back (blue); }
  int    count  () const    { return (int) colours.size (); }
  colour pick   (int i)     { return colours [i]; }
  void   add    (colour c)  { colours.push_back (c); }
};


/* A container which is named from the outermost scope ('::std::vector<int>', as the headers of some libraries write
   every name) is the instance, and so is a typedef of one. (Until 2026-12-11 the first was a type which is not
   known, so that what named it was left out, and the second a structure which is declared and not defined.) */

typedef ::std::vector<int>   outer_ints_t;

inline int    outer_sum    (const ::std::vector<int>& v)    { int s = 0;  for (size_t i = 0; i < v.size (); i++) s += v [i];  return s; }
inline void   outer_fill   (outer_ints_t& v, int count)     { for (int i = 1; i <= count; i++) v.push_back (i); }
inline int    outer_count  (const outer_ints_t* v)          { return (int) v->size (); }


/* Instances whose argument is written with its keyword, here and in the interface file. (Until 2026-12-20 the instance which
   '%template (spot_Vector) std::vector<struct spot>;' makes was another type than the one which a function names.) */

struct spot   { int x, y; };
class  crate  { public: int weight; };
enum   shade  { DARK, LIGHT = 5 };

template <class T> struct Twin { T one, two; };

inline int    spot_sum      (const std::vector<struct spot>& v)         { int s = 0;  for (const spot& each : v) s += 10 * each.x + each.y;  return s; }
inline int    crate_sum     (const std::vector<class crate*>& v)        { int s = 0;  for (const crate* each : v) s += each->weight;  return s; }
inline int    twin_sum      (const Twin<struct spot>& t)                { return t.one.x * 10 + t.two.y; }
inline int    shade_sum     (const Twin<enum shade>& t)                 { return t.one * 10 + t.two; }
