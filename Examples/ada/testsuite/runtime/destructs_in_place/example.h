/* Classes with a table of virtual functions whose destructor is not virtual: one which C++ gives the class, one which
   the class defines, one of a class with an 'operator delete' of its own, one of a template instance and one of a
   class derived from such a class. 'destruct' of each destructs an object where it is and frees nothing, as
   'destruct_0' does, so it is right of an object which Ada declared; 'delete' frees one which C++ made. Beside them,
   classes whose destructor is virtual, of which 'destruct' frees, and classes with a base class which the interface
   file does not show, of which the compiler says whether the destructor is virtual: those which declare a function
   'virtual', and those which only say 'override' or 'final' of one of that base. */

#include <cstddef>
#include <cstdlib>
#include <new>


/* What is counted: the destructors which have run, and what each allocator has been given back. */

enum counted_t { destructors, by_the_global_operator, by_lodged };

inline int& count_of (counted_t which)   { static int the_Counts [3] = { 0, 0, 0 };   return the_Counts [which]; }
inline int  counted  (counted_t which)   { return count_of (which); }

void* operator new    (std::size_t n)                   { void* p = std::malloc (n ? n : 1);   if (!p) throw std::bad_alloc ();   return p; }
void  operator delete (void* p) noexcept                { if (p) count_of (by_the_global_operator) += 1;   std::free (p); }
void  operator delete (void* p, std::size_t) noexcept   { operator delete (p); }

struct Counted     // A member of it counts the destructor of its class, which the class leaves to the compiler.
{
  ~Counted ()   { count_of (destructors) += 1; }
};


/* The destructor which C++ gives the class. (Until 2026-12-27 'destruct' of each class here was a function of the
   wrapper which destructs and then frees: of an object which Ada declared it gave a place on the stack to
   'operator delete'.) */

class Shape
{
public:
  int     sides = 4;
  Counted mark;

  virtual int area () const   { return 16; }
};


/* One which the class defines. */

class Solid
{
public:
  int faces = 6;

  virtual int volume () const   { return 64; }

  ~Solid ()   { count_of (destructors) += 1; }
};


/* A class which is derived from it, and leaves its own to the compiler. */

class Prism : public Solid
{
public:
  int height = 3;

  int volume () const override   { return 48; }
};


/* One of a class with an 'operator delete' of its own, which 'destruct' must not reach. */

class Lodged
{
public:
  int rooms = 2;

  virtual int rent () const   { return 900; }

  ~Lodged ()   { count_of (destructors) += 1; }

  void* operator new    (std::size_t n)   { return std::malloc (n); }
  void  operator delete (void* p)         { count_of (by_lodged) += 1;   std::free (p); }
};


/* One of a template instance. */

template <class T>
class Boxed
{
public:
  T held = T ();

  virtual T twice () const   { return held + held; }

  ~Boxed ()   { count_of (destructors) += 1; }
};


/* Classes whose destructor is virtual, by its own word and by that of a base: 'destruct' of each frees. */

class Round
{
public:
  int radius = 5;

  virtual int girth () const   { return 31; }

  virtual ~Round ()   { count_of (destructors) += 1; }
};

class Ring : public Round
{
public:
  int hole = 1;

  int girth () const override   { return 25; }
};


/* Classes with a base class which the interface file does not show: the tool does not see whether the destructor is
   virtual by it, and the compiler says, in the wrapper. */

#ifndef SWIG
struct Hidden_virtual
{
  int below = 8;

  virtual ~Hidden_virtual ()   { count_of (destructors) += 1; }
};

struct Hidden_plain
{
  int below = 9;
};
#endif

class Above_virtual : public Hidden_virtual     // Its destructor is virtual, by its base.
{
public:
  virtual int level () const   { return 2; }
};

class Above_plain : public Hidden_plain         // Its destructor is not.
{
public:
  virtual int level () const   { return 3; }

  ~Above_plain ()   { count_of (destructors) += 1; }
};


/* Classes which say of themselves that they have a virtual function by such a base: a function of each, or its
   destructor, is marked 'override' or 'final', which C++ takes of a virtual function alone, and none is declared
   'virtual'. The tool sees no virtual function in one, and until 2026-12-28 'destruct' of each freed nothing, though
   its destructor be virtual. The compiler says whether it is, as of the classes above. */

#ifndef SWIG
struct Hidden_ranked
{
  int below = 10;

  virtual ~Hidden_ranked ()   { count_of (destructors) += 1; }

  virtual int rank () const   { return 0; }
};

struct Hidden_plainly_ranked
{
  int below = 11;

  virtual int rank () const   { return 0; }
};
#endif

class Marked : public Hidden_ranked                 // Its destructor is virtual, by its base.
{
public:
  int rank () const override   { return 4; }
};

class Marked_plain : public Hidden_plainly_ranked   // Its destructor is not.
{
public:
  int rank () const override   { return 5; }

  ~Marked_plain ()   { count_of (destructors) += 1; }
};

class Marked_final : public Hidden_ranked           // 'final' says as much as 'override'.
{
public:
  int rank () const final   { return 6; }
};

class Marked_destructor : public Hidden_ranked      // The destructor itself is marked, and nothing else.
{
public:
  int kept = 7;

  ~Marked_destructor () override   {}
};

class Below_marked : public Marked                  // It says nothing itself: the class which it is derived from does.
{
public:
  Counted mark;

  int twice () const   { return 2 * rank (); }
};

class Unmarked : public Hidden_ranked               // It overrides with no word, which the tool cannot see: 'destruct'
{                                                   // of it frees nothing, as it never did.
public:
  int rank () const   { return 8; }
};


/* What C++ makes with 'new'. */

inline Shape*       make_shape  ()   { return new Shape; }
inline Solid*       make_solid  ()   { return new Solid; }
inline Prism*       make_prism  ()   { return new Prism; }
inline Lodged*      make_lodged ()   { return new Lodged; }
inline Boxed<int>*  make_boxed  ()   { Boxed<int>* b = new Boxed<int>;   b->held = 21;   return b; }
inline Round*       make_round  ()   { return new Round; }
inline Ring*        make_ring   ()   { return new Ring; }

inline Above_virtual* make_above_virtual ()   { return new Above_virtual; }
inline Above_plain*   make_above_plain   ()   { return new Above_plain; }

inline Marked*            make_marked            ()   { return new Marked; }
inline Marked_plain*      make_marked_plain      ()   { return new Marked_plain; }
inline Marked_final*      make_marked_final      ()   { return new Marked_final; }
inline Marked_destructor* make_marked_destructor ()   { return new Marked_destructor; }
inline Below_marked*      make_below_marked      ()   { return new Below_marked; }
inline Unmarked*          make_unmarked          ()   { return new Unmarked; }

inline Marked*            make_below_as_marked   ()   { return new Below_marked; }     // An object of the class below, by a pointer to its base.


/* The storage of an object which is destructed already is given back, with no destructor and nothing counted. */

inline void give_back (Shape*       p)   { std::free (p); }
inline void give_back (Solid*       p)   { std::free (p); }
inline void give_back (Lodged*      p)   { std::free (p); }
inline void give_back (Boxed<int>*  p)   { std::free (p); }
inline void give_back (Above_plain* p)   { std::free (p); }
inline void give_back (Marked*       p)   { std::free (p); }
inline void give_back (Marked_plain* p)   { std::free (p); }
inline void give_back (Unmarked*     p)   { std::free (p); }
