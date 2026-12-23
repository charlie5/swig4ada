/* Classes and an enumeration whose name another declaration of their scope has: a function, a variable or a member.
   C++ then takes the name alone for that declaration, and the type is named with its keyword ('struct status'), as C
   names 'struct stat' beside the function 'stat'. A header may name the type with no keyword ahead of the declaration
   which hides it. (The core takes the keyword off each type of C++, so the name was written alone in the wrapper,
   which did not compile, in upstream too. Found by 'struct Data Data;' of the 'PdfContent' of PoDoFo 1.1.3.)

   Both are bound: the type is a package of its own, or a type of the package of the module, and the declaration which
   hides it is of the binding package, or a member of its class. (Until 2026-12-18 the core gave the later of the two
   no symbol, with warning 302, and it was not bound: in each section below but the last two that was the function or
   variable which hides the type.) */

#include <vector>
#include <deque>
#include <map>
#include <memory>


/* A structure and a function of one name. */

struct status { int mode;  int links; };

inline int             status      (const char* path, struct status* into)   { into->mode = path ? 7 : 0;  return 0; }

inline struct status   made_status (int mode)                  { struct status s;  s.mode = mode;  s.links = 1;  return s; }
inline int             mode_of     (const struct status& s)    { return s.mode; }
inline void            relink      (struct status* s, int n)   { s->links = n; }


/* A class which C++ constructs, with virtual functions, and one which is derived from it. */

struct shape
{
  shape (int sides) : sides (sides) {}
  virtual ~shape () {}
  virtual int area  () const   { return sides; }
  static  int kinds ()         { return 3; }
  int sides;
};

inline int shape (const struct shape& s)   { return s.area (); }

struct square : shape
{
  square () : shape (4) {}
  int area () const override   { return 16; }
};

inline int area_of (const struct shape& s)   { return s.area (); }


/* An abstract class, from which Ada derives a type. */

struct reader
{
  reader (int from) : place (from) {}
  virtual ~reader () {}
  virtual int next () = 0;
  int place;
};

inline int reader  (struct reader& r)              { return r.next (); }
inline int drained (struct reader& r, int times)   { int total = 0;  while (times-- > 0) total += r.next ();  return total; }


/* A structure which is nested in a class, and hidden there by a member of its own name. The functions which are
   declared ahead of the member name it with no keyword. */

class Content
{
public:
  struct Data { int size;  int kind; };

  Content ()   { Data.size = 10;  Data.kind = 20; }

  const Data&   shown () const   { return Data; }
  Data*         held  ()         { return &Data; }

  struct Data   taken () const                  { return Data; }
  void          give  (const struct Data& d)    { Data = d; }

private:
  struct Data Data;
};


/* A structure of a namespace, and a function of that namespace. */

namespace sys
{
  struct clock { int ticks; };

  inline int            clock ()                           { return 42; }
  inline struct clock   later (struct clock c, int by)     { c.ticks += by;  return c; }
}


/* An enumeration, which is named with no keyword ahead of the variable that hides it. */

enum colour { red, green, blue };

inline int rank_of (colour c)   { return (int) c; }

inline int colour = 4;

inline int colour_now ()   { return colour; }

inline enum colour following (enum colour c)   { return c == blue ? red : (enum colour) ((int) c + 1); }


/* A structure of which an instance of a template of the library is made. */

struct point { int x;  int y; };

inline int point (const struct point& p)                      { return p.x + p.y; }
inline int total (const std::vector<struct point>& all)       { int t = 0;  for (const auto& p : all) t += p.x + p.y;  return t; }


/* A function which is declared ahead of the structure of its name: both are bound, the structure with its members.
   (Until 2026-12-18 the core gave the structure no symbol, and it was one which is declared and not defined.) */

struct gauge;
inline int gauge (const struct gauge* g);

struct gauge { int level; };

inline int             gauge  (const struct gauge* g)   { return g->level; }
inline struct gauge*   raised (int level)               { static struct gauge the;  the.level = level;  return &the; }


/* A structure which a keyword alone declares, the interface being shown no more of it, and a function of its name. */

#ifndef SWIG
struct handle { int number; };
#endif

inline int              handle (const struct handle* h)   { return h->number; }
inline struct handle*   opened (int number)               { static struct handle the;  the.number = number;  return &the; }


/* Two functions of one name which hide a structure: they are overloaded as any two are. */

struct span { int from;  int to; };

inline int span     (int from)                { return from + 1; }
inline int span     (int from, int to)        { return to - from; }
inline int width_of (const struct span& s)    { return s.to - s.from; }


/* A public member of the name of a structure which its class declares, and a member function of the name of another.
   The member is a component of the record, at its place. (Until 2026-12-18 it was left out, and the wrapper did not
   compile: its check of the layout of the class failed.) */

struct Holder
{
  struct Part { int a;  int b; };
  struct Mark { int m; };

  char          first;
  struct Part   Part;
  int           after;

  int           Mark  (int by) const             { return after + by; }
  struct Mark   marked (int m) const             { struct Mark it;  it.m = m + first;  return it; }
};

inline void fill   (Holder& h)         { h.first = 2;  h.Part.a = 10;  h.Part.b = 20;  h.after = 30; }
inline int  sum_of (const Holder& h)   { return h.Part.a + h.Part.b + h.after; }


/* A member which has the name of the tag of its type, which is declared with it. (Until 2026-12-18 it was left out,
   and the check of the layout failed likewise.) */

struct Tinted
{
  enum   shade { dark, light }   shade;
  char                           letter;
  struct inner { int a;  int b; }   inner;
  int                            last;
};

inline void tint    (Tinted& t)         { t.shade = Tinted::light;  t.letter = 't';  t.inner.a = 4;  t.inner.b = 3;  t.last = 6; }
inline int  tint_of (const Tinted& t)   { return (int) t.shade * 1000 + t.inner.a * 100 + t.inner.b * 10 + t.last; }


/* A template of a function hides a structure or an enumeration of its name as a function does, whichever of the two
   is declared first, and so do two templates which are overloaded. (Until 2026-12-18 the core gave the later of the
   two no symbol, with warning 302. A structure which is declared first was named alone in the wrapper, which did not
   compile, and no instance of the template could be named: "No matching function template" ended the run. One which
   is declared after its template was not bound.) */

struct scale { int factor; };

template <class T>          T   scale (T value)          { return value * 2; }
template <class T, class U> int scale (T value, U by)    { return (int) (value * by); }

inline int          factor_of  (const struct scale& s)   { return s.factor; }
inline struct scale scale_made (int factor)              { struct scale s;  s.factor = factor;  return s; }

template <class T> int depth (T value)                   { return (int) value + 1; }     // Declared ahead of its structure.

struct depth { int fathoms; };

inline int deepen (struct depth* d, int by)              { d->fathoms += by;  return d->fathoms; }

enum grade { low, high };                                                                // An enumeration,

template <class T> int grade (T value)                   { return (int) value * 3; }

inline enum grade upgraded (enum grade g)                { return g == low ? high : low; }

namespace trade                                                                          // a structure of a namespace,
{
  struct rate { double per_cent; };

  template <class T> T rate (T amount)                   { return amount + amount / 10; }

  inline double per_cent_of (const struct rate& r)       { return r.per_cent; }
}

struct Works                                                                             // and one of a class.
{
  struct Piece { int size; };

  template <class T> int Piece (T value) const           { return (int) value + bias; }

  struct Piece made (int size) const                     { struct Piece p;  p.size = size + bias;  return p; }

  int bias = 1;
};


// An enumerator hides a structure of its name and its scope as a function or a variable does ('struct token' beside
// 'enum lexeme { token, gap };'): both are bound, the structure as a package of its own and the enumerator as a literal
// of its enumeration, one of the two told apart from the other in Ada. (Until 2026-12-18 the core gave the later of
// the two no symbol, with warning 302: the enumeration lacked the literal, so that a value which C++ returned could
// be none of its type, or the structure was one which is declared and not defined.)
struct token { int length;   token () : length (3) {} };                                 // The structure first,

enum lexeme { token, gap };

inline lexeme       lexeme_of (const struct token& t)    { return t.length ? token : gap; }
inline struct token token_of  (lexeme l)                 { struct token t;   t.length = l == token ? 1 : 0;   return t; }
inline int          as_number (lexeme l)                 { return (int) l; }

enum stage { curtain = 4, wings };                                                       // the enumeration first,

struct curtain { int folds; };

inline stage        stage_of (const struct curtain& c)   { return c.folds ? wings : curtain; }

enum ember { ember, ash };                                                               // an enumerator of the name of its own enumeration,

inline enum ember   cooled (enum ember e)                { return e == ember ? ash : ember; }

namespace craft                                                                          // a structure of a namespace,
{
  struct hull { int planks; };

  enum parts { hull = 2, mast };

  inline parts fitted (const struct hull& h)             { return h.planks ? mast : hull; }
}

struct Loom                                                                              // and one of a class.
{
  struct Reed { int dents; };

  enum Frame { Reed, Beam };

  Frame frame_of (const struct Reed& r) const            { return r.dents ? Beam : Reed; }

  int warps = 2;
};


/* An instance whose argument is a structure which a function hides: it takes the keyword here, and in the interface file. */

template <class T> struct Crowd { T one;   T* other;   T first () const { return one; } };

inline int crowd_sum (const Crowd<struct point>& c)      { return c.one.x * 10 + c.other->y; }

/* Instances of the templates of the library whose argument is a structure which the tool is shown declared alone, and whose name
   a function hides (2026-12-24; 'types-and-templates-2.md'). The code which a library file adds to an instance named the
   structure alone, as the interface was parsed, ahead of the walk which notes what is hidden, and the wrapper did not compile:
   it names the instance by '$parentclassname' now, which the core writes as the instance is wrapped. The definitions are the
   compiler's alone. */
struct spot;
int          spot           (const struct spot* s);
struct spot* spot_at        (int x);
int          spots_sum      (const std::vector<struct spot*>& all);
int          spot_deque_sum (const std::deque<struct spot*>& all);
int          spot_map_x     (const std::map<int, struct spot*>& m, int key);
int          spot_multi_sum (const std::multimap<int, struct spot*>& m);
int          spot_shared_x  (const std::shared_ptr<struct spot>& p);

#ifndef SWIG
struct spot { int x; };
inline int          spot           (const struct spot* s)                        { return s->x; }
inline struct spot* spot_at        (int x)                                       { static struct spot spots [8];   spots [x % 8].x = x;   return &spots [x % 8]; }
inline int          spots_sum      (const std::vector<struct spot*>& all)        { int t = 0;   for (auto p : all) t += p->x;   return t; }
inline int          spot_deque_sum (const std::deque<struct spot*>& all)         { int t = 0;   for (auto p : all) t += p->x;   return t; }
inline int          spot_map_x     (const std::map<int, struct spot*>& m, int key) { auto i = m.find (key);   return i == m.end () ? -1 : i->second->x; }
inline int          spot_multi_sum (const std::multimap<int, struct spot*>& m)   { int t = 0;   for (auto& e : m) t += e.first * e.second->x;   return t; }
inline int          spot_shared_x  (const std::shared_ptr<struct spot>& p)       { return p ? p->x : -1; }
#endif
