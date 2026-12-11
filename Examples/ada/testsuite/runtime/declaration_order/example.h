/* Declarations which use a class ahead of its definition, and classes which only the whole of their declaration
   shows to be ones that C++ constructs. What is decided of a class must not depend on where it is declared: each
   function below is declared before the class which it returns or takes by value is defined. */

#include <memory>
#include <string>

struct Detail { int value; Detail () : value (11) {} };

#ifndef SWIG
inline int& counted_alive () { static int alive = 0;  return alive; }
#endif
inline int  alive () { return counted_alive (); }      /* The objects of 'Counted' which exist. */


/* Results by value. */

struct Plain;    struct Counted;   struct Copied;   struct Shape;   struct Grown;
struct Named;    struct Holding;   struct Sharing;  struct Rowed;
typedef Counted Tally;

Plain        make_plain   (int a);
Counted      make_counted (int a);
Tally        make_tally   (int a);
const Copied make_copied  (int a);
Shape        make_shape   (int a);
Grown        make_grown   (int a);
Named        make_named   (int a);
Holding      make_holding (int a);
Sharing      make_sharing (int a);
Rowed        make_rowed   (int a);

struct Plain   { int a, b; };                                                   /* A plain structure, which is returned in registers. */

struct Counted                                                                  /* A destructor and a copy constructor. */
{
   int a;
   Counted ()                 : a (0)   { ++counted_alive (); }
   Counted (const Counted& o) : a (o.a) { ++counted_alive (); }
  ~Counted ()                           { --counted_alive (); }
};

struct Copied                                                                   /* A copy constructor alone. */
{
   int a;
   Copied ()                : a (0)          {}
   Copied (const Copied& o) : a (o.a + 1000) {}
};

struct Shape                                                                    /* A virtual function. */
{
   int a;
   Shape () : a (0) {}
   virtual ~Shape () {}
   virtual int area () const { return a * a; }
};

struct Grown   : Counted           { int b; };                                  /* A base class which C++ constructs. */
struct Named   { std::string name;          int a; };                           /* A member which is a string. */
struct Holding { Copied c;                  int a; };                           /* A member which is a class that C++ constructs. */
struct Sharing { std::shared_ptr<Detail> p; int a;  int detail () const { return p ? p->value : -1; } };     /* A smart pointer. */
struct Rowed   { Counted row [2];           int a; };                           /* An array of a class which C++ constructs. */

inline Plain        make_plain   (int a) { Plain   r;  r.a = a;  r.b = a + 1;                        return r; }
inline Counted      make_counted (int a) { Counted r;  r.a = a;                                      return r; }
inline Tally        make_tally   (int a) { Counted r;  r.a = a + 1;                                  return r; }
inline const Copied make_copied  (int a) { Copied  r;  r.a = a;                                      return r; }
inline Shape        make_shape   (int a) { Shape   r;  r.a = a;                                      return r; }
inline Grown        make_grown   (int a) { Grown   r;  r.a = a;  r.b = a + 1;                        return r; }
inline Named        make_named   (int a) { Named   r;  r.a = a;  r.name = "named";                   return r; }
inline Holding      make_holding (int a) { Holding r;  r.a = a;  r.c.a = a + 1;                      return r; }
inline Sharing      make_sharing (int a) { Sharing r;  r.a = a;  r.p = std::make_shared <Detail> (); return r; }
inline Rowed        make_rowed   (int a) { Rowed   r;  r.a = a;  r.row [0].a = a + 1;  r.row [1].a = a + 2;  return r; }


/* Instances of class templates, which the interface names after these functions. */

template <class T> struct Paired  { std::string name;  T v; };                  /* A member which C++ constructs. */
template <class T> struct Wrapped { T v;  int n; };                             /* Its argument may be a class which C++ constructs. */
template <class T> struct Based   : Counted { T v; };                           /* A base class which C++ constructs. */
template <class T> struct Cloned  { T v;  Cloned () : v () {}  Cloned (const Cloned<T>& o) : v (o.v) {} };     /* A copy constructor. */
template <class T> struct Virtual { T v;  Virtual () : v () {}  virtual ~Virtual () {}  virtual T get () const { return v; } };

inline Paired<int>          make_paired  (int v) { Paired<int>          r;  r.v = v;  r.name = "paired";   return r; }
inline Wrapped<std::string> make_wrapped (int n) { Wrapped<std::string> r;  r.n = n;  r.v    = "wrapped";  return r; }
inline Wrapped<int>         make_simple  (int n) { Wrapped<int>         r;  r.n = n;  r.v    = n + 1;      return r; }
inline Based<int>           make_based   (int v) { Based<int>           r;  r.v = v;  r.a    = v + 1;      return r; }
inline Cloned<int>          make_cloned  (int v) { Cloned<int>          r;  r.v = v;                       return r; }
inline Virtual<int>         make_virtual (int v) { Virtual<int>         r;  r.v = v;                       return r; }


/* Virtual functions which take, by value, a structure that is defined after their class, or within it. Ada cannot
   call such a function through the vtable, so each is called through the wrapper and its place is held: 'scale',
   which follows them, is then in its place. */

struct Size;

struct Box
{
   struct Inset { int left, right; };
   typedef Size Extent;

   virtual ~Box () {}
   virtual int area   (Size   s);
   virtual int extent (Extent e);
   virtual int inner  (Inset  i)  { return i.left + i.right; }
   virtual int scale  (int   by)  { return by; }
};

struct Size { int w, h; };

inline int Box::area   (Size   s) { return s.w * s.h; }
inline int Box::extent (Extent e) { return e.w + e.h; }

struct Crate : Box
{
   int area   (Size   s) override { return 2 * s.w * s.h; }
   int extent (Extent e) override { return 2 * (e.w + e.h); }
   int inner  (Inset  i) override { return 2 * (i.left + i.right); }
   int scale  (int   by) override { return 10 * by; }
};

inline Box* new_crate  ()       { return new Crate; }
inline void delete_box (Box* b) { delete b; }


/* Smart pointers which are not written 'std::unique_ptr<X>', and a class which declares a move assignment alone:
   each is a class which C++ constructs. */

namespace hidden
{
   using namespace std;

   struct Owner                                         /* With no 'std::'. */
   {
      int a;  unique_ptr<Detail> d;  int z;
      Owner () : a (1), d (new Detail), z (2) {}
      int detail () const { return d->value; }
   };
}

struct Freer { void operator() (Detail* d) const { delete d; } };
typedef void (*Release) (Detail*);
inline void release (Detail* d) { delete d; }

struct Freed                                            /* With a deleter which is a class of no members. */
{
   int a;  std::unique_ptr<Detail, Freer> d;  int z;
   Freed () : a (3), d (new Detail), z (4) {}
   int detail () const { return d->value; }
};

struct Released                                         /* With a deleter which is a pointer to a function. */
{
   int a;  std::unique_ptr<Detail, Release> d;  int z;
   Released () : a (5), d (new Detail, release), z (6) {}
   int detail () const { return d->value; }
};

struct Moved                                            /* Which can be neither copied nor moved. */
{
   int v;
   Moved () : v (7) {}
   Moved& operator= (Moved&& o) { v = o.v;  return *this; }
};


/* An instance which a typedef names through the typedef of its argument ('typedef Span<Pointf> Spanf;'), ahead of
   the '%template' of the interface file, which writes the argument out ('Span<Point<float> >'). The two are one
   class, and a function which takes the typedef takes that class. Imath names its boxes so. */

namespace space
{
  template <class T> class Point { public: T x, y;   Point () : x (0), y (0) {} };
  typedef Point<float> Pointf;

  template <class P> class Span { public: P lower, upper;   Span () {} };
  typedef Span<Pointf> Spanf;

  inline float width (const Spanf& span)   { return span.upper.x - span.lower.x; }
}


/* An instance which a header names by two typedefs, which spell its argument differently, each ahead of the
   '%template' of the interface file ('typedef aiVector3t<ai_real> aiVector3D;' and 'typedef aiVector3t<float>
   aiVector3f;', of Assimp). The two are one class, and a function which takes either takes that class.

   And an instance which a typedef names and the interface never makes ('using rectf = rectangle<double>;', of
   Poppler, with no '%template' of it). Nothing is known of it: a function which takes or returns one as it is, is
   left out, with a warning, and one which takes a pointer or a reference to it is bound. */

typedef float real;

template <class T> struct Triple
{
   T x, y, z;
   Triple ()              : x (),  y (),  z ()  {}
   Triple (T a, T b, T c) : x (a), y (b), z (c) {}
   T sum () const { return x + y + z; }
};

typedef Triple<real>   Tripled;      /* The instance as the interface names it. */
typedef Triple<float>  Triplef;      /* The same instance, spelt otherwise. */
typedef Triple<double> Triplex;      /* An instance which the interface does not make. */

inline Triplef  twice_of     (Triplef t)        { return Triplef (t.x * 2, t.y * 2, t.z * 2); }
inline Triplex  widened      (Triplef t)        { return Triplex (t.x, t.y, t.z); }      /* Left out. */
inline double   narrowed     (Triplex t)        { return t.sum (); }                     /* Left out. */
inline Triplex* new_widened  (double a)         { return new Triplex (a, a + 1, a + 2); }
inline double   sum_of       (const Triplex& t) { return t.sum (); }
inline void     free_widened (Triplex* t)       { delete t; }


/* An instance which the interface names ahead of the header, by the name of the typedef which the header has for
   it ('%template (byte_array) std::vector<char>;', ahead of Poppler's 'using byte_array = std::vector<char>;').
   The typedef declares nothing more: there is one package of that name. */

#include <vector>

typedef std::vector<int> Counts;

inline Counts counted_to (int last)
{
   Counts the_counts;
   for (int each = 1;  each <= last;  ++each)  the_counts.push_back (each);
   return the_counts;
}


/* An instance whose argument is named from the outermost scope ('Wrapped< ::std::string>') is the instance which the
   interface names with no such mark. (Until 2026-12-11 it was a type which is not known, and the function was left
   out.) */

inline Wrapped< ::std::string>   make_outer_wrapped (int n)   { Wrapped< ::std::string> r;  r.n = n;  r.v = "outer";  return r; }


/* An instance is one however its argument and its own name are written, from the outermost scope or not, in the line
   of the interface which names it and where it is used, ahead of that line and after it. Each of these four is used
   here, ahead of its line, and otherwise in the interface, after it. (Until 2026-12-11 an instance was known only
   where the two were written alike, or differed by the mark of its own name alone: of these eight functions four were
   bound.) */

struct Seat_1 { int v; };
struct Seat_2 { int v; };
struct Seat_3 { int v; };
struct Seat_4 { int v; };

template <class T> struct Held { T v;  int n; };

inline Held< ::Seat_1 >     held_1 (int n)   { Held< ::Seat_1 > r;  r.n = n;  r.v.v = n + 10;  return r; }     /* Named with a mark, as it is used here.     */
inline Held< ::Seat_2 >     held_2 (int n)   { Held< ::Seat_2 > r;  r.n = n;  r.v.v = n + 20;  return r; }     /* Named with none, and used here with one.   */
inline Held<Seat_3>         held_3 (int n)   { Held<Seat_3>     r;  r.n = n;  r.v.v = n + 30;  return r; }     /* Named with one, and used here with none.   */
inline ::Held< ::Seat_4 >   held_4 (int n)   { Held< ::Seat_4 > r;  r.n = n;  r.v.v = n + 40;  return r; }     /* Named with one, and used here with two.    */
