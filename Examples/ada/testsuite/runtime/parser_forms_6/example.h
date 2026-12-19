#ifndef PARSER_FORMS_6_H
#define PARSER_FORMS_6_H

/* Forms which a survey of the headers of a system found (2026-12-20): each was refused, ended or stopped the run, had a wrapper which does not
   compile, or was bound as something else. */

#include <cstdarg>
#include <cstddef>
#include <memory>
#include <new>


/* A header which takes the attributes away for a compiler which is not GCC: they are read all the same, as GCC has them. */

#ifndef __GNUC__
#define __attribute__(x)
#endif

struct tight      { char c;   int n;   short s; } __attribute__ ((packed));
struct tight_head { unsigned char type;   unsigned length;   struct tight next; } __attribute__ ((__packed__));

inline int size_of_tight (tight_head *h)       { return (int) sizeof (*h) * 100 + h->next.n; }


/* 'noexcept' with a condition, ahead of '= 0' and of 'override'. */

class Told
{
public:
   virtual ~Told () {}
   const char         *what () const noexcept (true)       { return "told"; }
   virtual const char *why  () const noexcept (true) = 0;
};

class Told_why : public Told
{
public:
   const char *why () const noexcept (true) override       { return "why"; }
};


/* The size of a member which is written with no brackets. */

struct Nest
{
   enum { SIZE = 32 };
   int           type;
   char          language [4];
   char          script   [5];
   unsigned char before;
   char          base_name [SIZE - sizeof type - sizeof language - sizeof script - sizeof before];
};

inline int size_of_nest (const Nest *n)        { return (int) sizeof (*n) * 100 + n->base_name [17]; }


/* Complex numbers of C, which have no type of Ada and are left out, and what follows them. */

extern "C" { inline float _Complex casing (float _Complex z)     { return z; } }
typedef float _Complex complex_float;

inline int after_the_complex (int n)           { return n + 1; }


/* A class which a class names ahead of defining it, beside one of its name in the class which it is derived from. */

class Point_of
{
public:
   typedef const double *const_iterator;
   typedef double       *iterator;
   Point_of () : p (0) {}
   double *p;
};

class Points_of
{
public:
   class iterator;

   class iterator : public Point_of
   {
   public:
      iterator () {}
      iterator (const iterator &o) : Point_of (o) {}
      iterator (double *c)                                 { p = c; }
      iterator &operator= (const iterator &o)              { p = o.p;   return *this; }
      bool      same      (const iterator &o) const        { return p == o.p; }
   };
};


/* Conversion operators of an abstract class, in a namespace and in none, which the class that makes it for Ada defines. */

namespace conv
{
   struct Id  { int v; };
   struct Two { int a, b; };
   enum   Kind { one_kind, two_kinds };

   class Element
   {
   public:
      Element () {}
      virtual ~Element () {}
      virtual operator const Id &   () const = 0;
      virtual operator const Two *  () const = 0;
      virtual operator Kind         ()       = 0;
      virtual int plain             () const               { return 3; }
   };
}

struct Promised
{
   virtual ~Promised () throw () {}
   virtual const char *what () const throw ()      = 0;
   virtual int         why  () const noexcept      = 0;
   virtual int         out  () noexcept (false)    = 0;
   int                 both ()                             { return why () + out (); }
};

struct Promise_kept : public Promised
{
   const char *what () const throw ()   override           { return "kept"; }
   int         why  () const noexcept   override           { return 4; }
   int         out  () noexcept (false) override           { return 5; }
};


/* A class which is first named within a declaration by its keyword, in a namespace. */

namespace heaps
{
   class Number
   {
   public:
      Number (int n) : v (n) {}
      struct heap_number *take (struct heap_number *p) const    { return p; }
      int v;
   };
   struct heap_number { int a; };
   inline int in_the_heap (heap_number *p)                      { return p->a; }
}


/* A class names a base class by its own name, whatever its scope is. */

namespace base
{
   struct Base
   {
      Base () : v (1) {}
      Base (int i) : v (i) {}
      int v;
   };
}

struct Derived_so : public base::Base
{
   Derived_so () {}
   Derived_so (const Base &b) : Base (b) {}
   Base up () const                                        { return *this; }
   int  of (const Base *p) const                           { return p->v; }
   Base inside;
};


/* Typedefs of one name in several scopes, and of a type which no header shown declares, which lead back to their own name. */

typedef unsigned short mode_kind;

namespace sys_kind
{
   typedef mode_kind mode_kind;
   class Tools
   {
   public:
      mode_kind mode;
      mode_kind take (mode_kind m)                         { return (mode_kind) (m + 1); }
   };
}

namespace hacks     { typedef va_list hack; }
namespace hacked
{
   typedef hacks::hack va_list;
   inline int one_more (int n)                             { return n + 1; }
   struct Formatter
   {
      int          m;
      static int   put (int n, va_list)                    { return n; }
   };
}


/* The names of an inline namespace are those of the namespace around it. */

namespace around
{
   inline namespace v1
   {
      enum   index    : unsigned long { first_index, second_index };
      enum   relation { no_relation, some_relation };
      struct plain    { int a; };
   }
   namespace beside
   {
      inline int take (int d, index i, relation r, index /* unnamed */)    { return d + (int) i + (int) r; }
      inline int only (const plain &p, plain q)                            { return p.a * 10 + q.a; }
   }
}


/* What a 'decltype' names: a parameter, ahead of a variable of its name, and what a pointer, an array or a member gives. */

struct Queried { int x;   const char *s; };

inline double   parameter        = 1.5;
inline int      held_number      = 5;
inline int     *held_pointer     = &held_number;
inline int      held_array [3]   = {1, 2, 3};
inline Queried  held_query       = {6, "six"};
inline Queried *held_query_ptr   = &held_query;

inline decltype (*held_pointer)       by_star     = held_number;
inline decltype (held_array [0])      by_index    = held_array [1];
inline decltype (held_query_ptr->x)   by_arrow    = 7;
inline decltype (held_query.s)        by_dot      = "dot";
inline decltype (held_array)          of_its_kind = {4, 5, 6};

inline decltype (held_query_ptr->x)   given_by_arrow (int a)                                  { return a; }
inline auto trailing       (int parameter) -> decltype (parameter)                            { return parameter; }
inline int  listed         (int parameter, decltype (parameter) other)                        { return parameter + other; }
inline int  listed_pointer (int *parameter, decltype (parameter) other)                       { return *parameter + *other; }


/* 'auto' with a value in braces, which has the type of the one value. */

inline auto         auto_braced    {5};
const  auto         auto_constant  {7};
const  auto         auto_real      {2.5f};
inline auto         auto_letter    {'x'};
inline auto         auto_unsigned  {0x80000000};
inline int          after_the_auto (int a)                  { return a + auto_braced; }


/* Numbers whose suffix says their size, and types which C names so, which the C library gives to a compiler that has them not. */

#define SIZED_32    1.5f32
#define SIZED_64X   2.5f64x

const double   sized_constant = 1.25f64;

#ifndef __GNUC__
typedef float  _Float32;
typedef double _Float64;
#endif

inline int      sized_copy  (_Float32 *r, const _Float32 *x)     { *r = *x * 2;   return 1; }
inline _Float64 sized_twice (const _Float64 &x)                  { return x * 2; }


/* Arrays of no length, alone in a structure or in a union, which take no room. */

struct zero_args   { unsigned long args [0]; };
struct zero_head   { int a; };
struct zero_square { long x; };
struct zero_circle { int y; };
struct zero_state  { struct zero_head hdr;   union { struct zero_square squares [0];   struct zero_circle circles [0]; }; };
struct zero_holder { struct zero_head hdr;   struct zero_state data; };

inline int size_of_the_zeros (int which)
{
   return (int) (which == 0 ? sizeof (zero_args) : which == 1 ? sizeof (zero_state) : sizeof (zero_holder));
}

inline int of_the_holder (const zero_holder *h)             { return h->hdr.a * 10 + h->data.hdr.a; }


/* Functions which a class alone declares, as its friends: C++ finds one by the class of an argument, or by a declaration. */

namespace pals
{
   class View { public:   int n;   View (int n) : n (n) {} };

   class Code
   {
      int v;
   public:
      Code () : v (4) {}
      friend int read_codes (const View &v);
      friend int of_code    (const Code &c)                 { return c.v; }
      friend int all_alone  ();
      friend int said_later (int n);
   };

   int        said_later (int n);
   inline int read_codes (const View &v)                    { return v.n + 1; }
   inline int all_alone  ()                                 { return 8; }
   inline int said_later (int n)                            { return n * 2; }
}

class Chunk
{
   int v;
public:
   Chunk () : v (1) {}
   friend int           chunk_tester (void);
   friend int           of_chunk     (Chunk *c)             { return c->v + 1; }
   friend constexpr int never_used   ()                     { return 6; }
};

inline int chunk_tester (void)                              { return Chunk ().v + 8; }


/* A result of a class which can only be moved, by a function and by a friend. */

namespace moved
{
   class Picture
   {
      std::unique_ptr<int []> data;
   public:
      int width;
      Picture ()                : width (0) {}
      Picture (int w)           : data (new int [4]), width (w) {}
   };

   class Fault
   {
   public:
      int code;
      Fault (int c)             : code (c) {}
      Fault (const Fault &)     = delete;
      Fault (Fault &&o)         : code (o.code) {}
   };

   class Viewer
   {
   public:
      int n;
      Viewer (int n) : n (n) {}
      friend Picture picture_of (const Viewer &v)           { return Picture (v.n); }
      friend Fault   fault_of   (const Viewer &v)           { return Fault (v.n + 1); }
   };

   inline Fault make_fault (int c)                          { return Fault (c); }
}


/* A character of a string, in a constant. */

enum { is_utf_8 = "\u00A7"[1] == '\xA7',   second_letter = "abc"[1] };


/* A macro which takes arguments and has the name of a function, of a member function or of a class. */

inline int read_so (const char *file, int line, int id)     { return (file != 0 && line > 0) ? id : -1; }
#define read_so(...)     read_so (__FILE__, __LINE__, __VA_ARGS__)

struct log_params { int level;   int deep; };
#define log_params(...)  (&(struct log_params) { __VA_ARGS__ })

inline int level_of (const struct log_params *p)            { return p->level * 10 + p->deep; }

struct Span_of
{
   int low;
   int high;
   Span_of () : low (1), high (2) {}
   Span_of (int l, int h) : low (l), high (h) {}
   int        least    () const                             { return low; }
   static int greatest (int a, int b)                       { return a > b ? a : b; }
};
#define least(a, b)      ((a) < (b) ? (a) : (b))
#define greatest(a, b)   ((a) > (b) ? (a) : (b))
#define Span_of(a)       Span_of (a, a)


/* A member function which is qualified and returns a reference to a pointer to a function. */

struct Holder_of_a_function
{
   int (*held) (int);
   int n;
   Holder_of_a_function () : held (0), n (3) {}
   int (*const& get () const) (int)                         { return held; }
   int (*&      ref ())       (int)                         { return held; }
   int after_both () const                                  { return n; }
};


/* A function which is overloaded for an array and for a pointer to what it is an array of: C++ finds a call with the array
   ambiguous, and one with the pointer not. */

typedef struct { int size;   int limb; } big_struct;
typedef big_struct        big_t [1];
typedef const big_struct *big_srcptr;

struct Big_number
{
   int n;
   Big_number () : n (0) {}
   void set (const big_t &z)                                { n = 100 + z [0].size; }
   void set (big_srcptr z)                                  { n = 200 + z->size; }
   void set (double v)                                      { n = (int) v; }
   void put (big_t &z)                                      { n = 300 + z [0].size; }
   void put (big_srcptr z)                                  { n = 400 + z->size; }
};


/* The size of a pointer, in an argument of a template. */

template <int N>   struct Room_of  { char room [N];   int after; };
template <class T> struct Pointers { Room_of<sizeof (T *)> *pointed; };

inline int after_of (Room_of<sizeof (int *)> *r)            { return r->after; }

#endif
