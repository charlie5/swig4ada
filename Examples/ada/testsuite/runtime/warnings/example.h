/* Declarations which the Ada module warns of. */

struct Hidden;
constexpr int twice (int x) { return 2 * x; }              // A function, which no constant expression is worked out through.
template <class T> struct Box { T item; };

struct Base    { int b; };
struct Poly    { virtual ~Poly () {} };
struct Derived : Poly, virtual Base { int d; };            // A parent of the tagged type, and a virtual base: it is laid out, and not warned of.

enum Marks { One = twice (3) };                            // 863: a value which is not worked out, as it calls a function

#define ODD (1 / 0)                                        // 861: a value which C does not define, and Ada cannot state

Box<int>  make_box ();                                     // 861: a type which is not known ...
int       take     (Box<int> b);                           //      ... and the functions which use it
int       quiet    (Box<int> b);                           //      (this one is turned off in the interface file)

inline int kept (int x)   { return x + 1; }                // A function with nothing to warn of.

struct Boxed  { Box<int> box;  int n; };                   // 862: a member of a type which is not known, and the kind of the class a guess
struct Holder : Box<int> { int h; };                       // 862: a base class which is not known, likewise
struct Owner  { Box<int> box;  ~Owner () {} };             // 862: its destructor says that C++ constructs it, so nothing is a guess

struct Keeper  : Poly { Box<int> box;  int k; };           // 862: a type extension which is not laid out, as a member of it is not known
struct Flat    { int f; };
struct Rooted  : virtual Flat  { int r; };
struct Late    : Base, Rooted  { int l; };                 // 862: C++ places the base with the pointer first, which its record does not

/* A wide character beyond those which Ada has: 'interfaces.C.wchar_t' is a wide character of Ada, of which there are
   65,536. It is left out, with a warning, where a 'char32_t' of the same position is bound. */

#define WIDE_FACE L'\x1F600'


/* A variable of which each thread has its own has no one address, so Ada cannot import it by its name: a function of
   its name reaches it, with no warning, as one does a static member which is one (see 'static_members'). */

thread_local int per_thread = 3;

struct Tallied { static thread_local int tally;   int t; };
thread_local int Tallied::tally = 4;

inline int per_thread_sum ()   { return per_thread + Tallied::tally; }


/* A type which the interface does not declare, by the name of a type of a class which it does: it is not that type,
   so what takes it is left out, with a warning. (A type of a class is known to the module by its name alone too, and
   the function was bound as one which takes the enumeration of the class, with no warning.) */

struct Meter { enum Scale { Fine = 1, Coarse = 2 };   Scale scale; };

#ifndef SWIG
struct Scale { double low;   double high; };
#endif

inline double scale_span  (Scale* s)         { return s->high - s->low; }     // 861: the type is not known
inline int    meter_scale (Meter::Scale s)   { return (int) s; }

struct Gauged { struct { Scale* scale;   int n; } held;   int after; };          // 861: a member of a class with no name, which points to that type
inline int size_of_gauged ()   { return (int) sizeof (Gauged); }


/* A class which the interface names by its keyword, and declares nowhere, is declared by that, as C++ declares it: a
   function which takes or returns a pointer to it is bound. One which takes or returns the class itself is left out,
   with a warning: Ada has an address for such a class, and C++ passes the object, of a size which is not known. (Each
   of the four was left out, as one of a type which is not known.) */

#ifndef SWIG
struct Sealed { long a;   long b;   long c; };
#endif

inline struct Sealed* sealed_at    ()                   { static Sealed s = { 1, 2, 3 };   return &s; }
inline long           sealed_first (struct Sealed* s)   { return s->a; }
inline struct Sealed  sealed_made  ()                   { return *sealed_at (); }       // 861: what it returns is of no size which is known
inline long           sealed_sum   (struct Sealed s)    { return s.a + s.b + s.c; }     // 861: nor is what it takes


/* A typedef of an integer type of the C library which a file of SWIG's library declares, where the interface file
   does not include that file: it is a number, and no class, so it is a type which is not known, as it is where a
   function names it with no typedef, and what names the typedef is left out with it, with the warning which names
   the file. (Until 2026-12-18 the typedef was a class which is declared and not defined, with nothing said, and so
   was the type itself from then on: a function which returns one gave the number where Ada took an address. Found
   by './check_arguments', in 25 functions of TagLib.) A function which uses them and names neither is bound. */

#include <sys/types.h>

typedef off_t place_t;

inline place_t place_after (place_t at)   { return at + 1; }             // 861: the typedef is of a type which is not known ...
inline off_t   place_ahead (off_t at)     { return at - 1; }             //      ... as the type itself is
inline long    place_twice (long at)      { return (long) (place_after (at) + place_ahead (at)); }


/* A declaration which brings into a namespace a name that the core knows no symbol of (the interface file has not
   the library file of the vector) is warned of once, by the core (315). (Until 2026-12-18 it was warned of at each
   lookup of the name: four times here.) One of a name of 'std' which the Ada module binds with no library file, as
   the string is, draws none. */

#include <string>
#include <vector>

namespace texts
{
  using std::vector;                                       // 315: once.
  using std::string;                                       // No warning.

  typedef vector<int>          numbers;
  typedef const vector<int>*   numbers_at;
  typedef string               text;
}


/* A typedef of a function type which has a parameter of a type that is not known is left out, with a warning, and so
   is what points to it and the function which takes such a pointer. One which waits for a type that is declared after
   it is bound. (Until 2026-12-18 the first ended the run, 'key not in map': it was not asked whether each of its types
   has an Ada type, as it is asked of a pointer to a function. Found by 'typedef void __gmp_randinit_default_t
   (gmp_randstate_t);' of 'gmpxx.h', where the interface file has not 'gmp.h'.) */

#ifndef SWIG
struct unshown_state { int seed; };                                         // A type which the tool is not shown.

struct later_seed;
inline int later_plain (later_seed* seed, int by);
#endif

typedef int seeded_fn (unshown_state, int);                                 // 861: the function type, and the pointer to it ...
typedef int later_fn  (struct later_seed* seed, int by);                    // Bound: 'later_seed' follows.

struct later_seed { int seed; };

inline int       seeded_by     (seeded_fn* f, int by)                    { unshown_state s = { 5 };   return f (s, by); }     // ... and 861: left out.
inline later_fn* later_default ()                                        { return later_plain; }
inline int       later_by      (later_fn* f, later_seed* seed, int by)   { return f (seed, by) + 1; }

#ifndef SWIG
inline int later_plain (later_seed* seed, int by)   { return seed->seed * by; }
#endif


/* A function which is left out has no wrapper function, nor has a constructor which is left out a construction
   function: each was written as the walk met its declaration, and nothing called it. (Until 2026-12-18 it stayed in
   the wrapper file, which then did not compile where it could not name its types: a type of the namespace of the
   library which the tool is not shown is written as the header writes it, 'sample_t', which names nothing outside
   that namespace, and a type which is an array in truth was taken for a class which is passed by value. Found by
   SoundTouch, MediaInfo, ZenLib and Tesseract, and by MPFR.) */

namespace sound
{
#ifndef SWIG
  typedef float sample_t;                                                   // A type of the namespace which the tool is not shown ...
  typedef struct { int seed; } state_t [1];                                 // ... and one which is an array.
#endif

  inline int sampled   (const sample_t* samples, int count)   { return samples ? count : 0; }     // 861: left out, with its wrapper function.
  inline int seeded    (state_t state, int by)                { return state [0].seed * by; }     // 861: likewise.
  inline int unsampled (int count)                            { return count + 1; }

  class Sampler {
  public:
    Sampler ()                : held (2) {}
    Sampler (sample_t first)  : held ((int) first) {}                       // 861: left out, with its construction function.
    int put   (const sample_t* samples, int count)            { held += count;  return samples ? held : 0; }     // 861.
    int count () const                                        { return held; }
  private:
    int held;
  };
}


/* What no compiler takes, and the tool reads all the same (2026-12-26; until then each ended the run, at a
   'PROGRAM_ERROR'). A class which would hold an object of itself, as it is written, through a typedef, in an array or
   through a member of another class: the member is left out (862), and the class is one which C++ alone makes. And a
   structure which is defined again by its tag, where a typedef names each definition: the later one is left out
   (861), and what is declared with it is of the first. A header comes to that where a macro which stands between
   'struct' and the brace of each of its structures is not defined, and so is the tag of them all
   ('cupti_activity_deprecated.h' of CUDA, bound alone). The compiler is shown each without what the tool leaves out. */

#ifdef SWIG
struct Looped                                         { Looped       inner;     int count; };
struct Looped_named;     typedef Looped_named looped_t;
struct Looped_named                                   { looped_t     inner;     int count; };
struct Looped_row                                     { Looped_row   row [2];   int count; };
struct Looped_far;
struct Looped_near                                    { Looped_far   far;       int count; };
struct Looped_far                                     { Looped_near  near;      int count; };

typedef struct Twice { int a; }                       Twice_first;
typedef struct Twice { Twice_first inner;   int b; }  Twice_second;
#else
struct Looped                                         { int count; };
struct Looped_named                                   { int count; };     typedef Looped_named looped_t;
struct Looped_row                                     { int count; };
struct Looped_far                                     { int count; };
struct Looped_near                                    { Looped_far   far;       int count; };

typedef struct Twice { int a; }                       Twice_first;
typedef Twice_first                                   Twice_second;
#endif

inline int count_of_looped  (const Looped&       l)   { return l.count; }
inline int count_of_named   (const looped_t&     l)   { return l.count + 1; }
inline int count_of_row     (const Looped_row&   l)   { return l.count + 2; }
inline int count_of_near    (const Looped_near&  l)   { return l.count + l.far.count; }
inline int count_of_far     (const Looped_far&   l)   { return l.count + 3; }
inline int first_of_twice   (const Twice_first&  t)   { return t.a; }
inline int second_of_twice  (const Twice_second& t)   { return t.a + 1; }
inline int after_those      ()                        { return 17; }


/* An enumeration which is declared and never defined, and names no underlying type, which C++ does not take and GNU C
   does: a function and a member function which take or return one as it is are left out (861), with their functions
   of the wrapper, and what stands beside them is bound. One which names its type ('enum class Made;') is whole but
   for its literals, and what takes it is bound. (Until 2026-12-26 each was bound, and the wrapper did not compile.) */

enum class Made;

#ifdef SWIG
enum Unmade;
int      take_unmade (Unmade u);
Unmade   give_unmade ();
#endif

struct Maker
{
#ifdef SWIG
  int    put   (Unmade u);
#endif
  int    kept  ()                     { return 3; }
  Made   same  (Made m)               { return m; }
};

inline int beside_unmade ()           { return 29; }


/* A type of the sockets of POSIX which a file of the tool's library declares ('socklen_t', of <sys_socket.i>) is a
   type which is not known where the interface file does not include that file, and so is a typedef of it which is
   the first to name it, as that of c-ares is: what names either is left out, and the warning of the type names the
   file. (Until 2026-12-27 the tool had no such file and named none. The typedef was a class which is declared and
   not defined, an address: a function gave the address of a copy of the number, and the wrapper of a pointer to a
   function which takes one did not compile.) A function which uses them and names neither is bound. */

#include <sys/socket.h>

typedef socklen_t reach_t;

typedef int (*reach_fn) (reach_t length);                                // 861: the pointer to a function, with its array and its pointer
inline reach_t   reach_after (reach_t length)     { return length + 1; }      // 861: the typedef is of a type which is not known ...
inline socklen_t reach_ahead (socklen_t length)   { return length - 1; }      //      ... as the type itself is
inline int       reach_twice (int length)         { return (int) (reach_after (length) + reach_ahead (length)); }
