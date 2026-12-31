/* Vector types of the compiler: 'typedef float v4sf __attribute__ ((vector_size (16)));' is of 16 bytes, aligned to 16, which the
   compiler passes in a register, and is no 'float'. Ada has no type for one, so such a type is one which is not known, and what
   is of it is left out with a warning: a function which takes or returns one, a variable, and a member, with the record of its
   class. What stands beside it is bound as ever. (Until 2027-01-01 the attribute was passed over, and each such typedef was a
   subtype of its element with nothing said: a structure which holds one failed its check of layout, a function which takes one
   had a wrapper which does not compile, and a union whose other member has the size and the alignment passed, wrong. libyuv's
   'row.h' has thirteen such typedefs, and OpenCL's 'cl_platform.h' such unions.) */

#ifndef VECTOR_TYPES_H
#define VECTOR_TYPES_H

/* The attribute after the name, between the type and the name, ahead of the type, and of the first of two names alone; a typedef
   of one, and an alias of C++. */

typedef float vt_v4sf __attribute__ ((vector_size (16)));
typedef int __attribute__ ((vector_size (16))) vt_v4si;
typedef __attribute__ ((__vector_size__ (32))) double vt_v4df;
typedef short vt_v8hi __attribute__ ((vector_size (16))), vt_short;
typedef vt_v4sf vt_also;
using vt_alias = unsigned __attribute__ ((vector_size (16)));
using vt_ahead __attribute__ ((vector_size (16))) = int;
typedef float vt_plain;


/* Classes which hold one: each has no record, as its layout is not known, and C++ alone makes it. A pointer to one keeps its
   storage, and its class its record. The union is of the shape of OpenCL's 'cl_float4', whose other member has the size and
   the alignment, so that no check of layout told of the member. */

struct Vt_holder  { vt_v4sf v;   int after; };
union  Vt_either  { float s [4] __attribute__ ((aligned (16)));   vt_v4sf v; };
struct Vt_pointed { vt_v4sf *p;   int after; };
struct Vt_direct  { int before;   float direct __attribute__ ((vector_size (16))); };
struct Vt_simple  { int before;   float after; };

class Vt_scoped
{
public:
  typedef short s8 __attribute__ ((vector_size (16)));

  s8  inner;
  int n = 5;

  int count  () const   { return n; }
  s8  whole  () const   { return inner; }
};


/* Functions which take or return one, each left out, and those beside them. */

inline float      vt_first            (vt_v4sf x)                   { return x [0]; }
inline vt_v4sf    vt_twice            (const vt_v4sf x)             { return x + x; }
inline float      vt_by_reference     (const vt_v4sf &x)            { return x [1]; }
inline int        vt_first_int        (const vt_v4si *xs, int n)    { return xs [n][0]; }
inline double     vt_wide             (vt_v4df x)                   { return x [3]; }
inline short      vt_eighth           (vt_v8hi x)                   { return x [7]; }
inline float      vt_through          (vt_also x)                   { return x [2]; }
inline unsigned   vt_of_alias         (vt_alias x)                  { return x [0]; }
inline int        vt_of_ahead         (vt_ahead x)                  { return x [0]; }
inline short      vt_of_scoped        (Vt_scoped::s8 x)             { return x [0]; }
inline float      vt_direct_parameter (float x __attribute__ ((vector_size (16))))   { return x [2]; }

inline vt_short   vt_kept             (vt_short x)                  { return x; }
inline vt_plain   vt_sum              (vt_plain a, vt_plain b, vt_plain c, vt_plain d)
{
  vt_v4sf v = { a, b, c, d };

  v = v + v;
  return v [0] + v [1] + v [2] + v [3];
}


/* What the compiler has of the classes. */

inline Vt_holder *vt_new_holder       (int after)                   { Vt_holder *h = new Vt_holder;   h->v = vt_v4sf { 1, 2, 3, 4 };   h->after = after;   return h; }
inline float      vt_holder_sum       (const Vt_holder *h)          { return h->v [0] + h->v [3] + h->after; }
inline void       vt_free_holder      (Vt_holder *h)                { delete h; }
inline int        vt_size_of_pointed  ()                            { return sizeof (Vt_pointed); }
inline int        vt_pointed_after    (const Vt_pointed *p)         { return p->after; }
inline int        vt_size_of_simple   ()                            { return sizeof (Vt_simple); }
inline float      vt_simple_sum       (const Vt_simple *s)          { return s->before + s->after; }
inline int        vt_last             (int n)                       { return n + 1; }


/* A constructor a parameter of which states the attribute itself is left out, and those beside it are bound: the
   member which follows it is not taken for one of a vector. */

class Vt_made
{
public:
  Vt_made (float x __attribute__ ((vector_size (16))))   : n ((int) x [3]) { }
  Vt_made (int from)                                     : n (from)        { }

  int twice () const   { return n + n; }
  int n;
};

#endif
