/* Classes of which C++ refuses a 'delete', by the 'operator delete' which each declares or inherits: the form which
   'delete' calls is deleted, as that of a class which is made only in a pool is (LLVM's 'yaml::Node'), or the class
   declares the operator in forms of its own alone, which 'delete' never calls. Nothing frees an object of such a class
   but what made it. Beside them, classes which declare a form that 'delete' does call, and may be deleted. */

#include <cstddef>
#include <cstdlib>
#include <new>


/* What is counted: the destructors which have run, and what each allocator has been given back. */

enum counted_t { destructors, by_the_global_operator, by_mixed, by_sized, by_lent, by_kept, by_hidden, by_shown, by_its_own };

inline int& count_of (counted_t which)   { static int the_Counts [9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };   return the_Counts [which]; }
inline int  counted  (counted_t which)   { return count_of (which); }

void* operator new    (std::size_t n)                   { void* p = std::malloc (n ? n : 1);   if (!p) throw std::bad_alloc ();   return p; }
void  operator delete (void* p) noexcept                { if (p) count_of (by_the_global_operator) += 1;   std::free (p); }
void  operator delete (void* p, std::size_t) noexcept   { operator delete (p); }

struct Counted     // A member of it counts the destructor of its class, which the class leaves to the compiler.
{
  ~Counted ()   { count_of (destructors) += 1; }
};


/* The pool, which gives storage and takes none back. */

struct Pool
{
  double      store [256];
  std::size_t used;
};

inline Pool& the_pool ()   { static Pool the_Pool = {};   return the_Pool; }

inline void* pool_take (Pool& p, std::size_t n)
{
  void* taken = (char*) p.store + p.used;

  p.used += (n + 15) & ~std::size_t (15);
  return taken;
}

inline int pool_used ()   { return (int) the_pool ().used; }


/* A class which is made only in a pool, as LLVM's 'yaml::Node' is: it deletes the form which 'delete' calls, and its
   destructor is not public. 'Leaf' is derived from it, has a table of virtual functions and leaves its destructor to
   the compiler, which is not virtual. (Until 2026-12-27 the wrapper wrote for 'Leaf' the function which destructs and
   frees an object, by the operator of its class, and did not compile.) */

class Node
{
public:
  void* operator new    (std::size_t n, Pool& p) noexcept      { return pool_take (p, n); }
  void  operator delete (void*, Pool&, std::size_t) noexcept   {}
  void  operator delete (void*) noexcept = delete;

  virtual int kind () const   { return 0; }

protected:
  ~Node () = default;
};

class Leaf final : public Node
{
public:
  int     weight = 7;
  Counted mark;

  int kind () const override   { return 1; }
};

inline Leaf* make_leaf ()   { return new (the_pool ()) Leaf; }


/* A class which declares the operator in a form of its own alone: the one which is given what its 'new' was given,
   and which C++ calls where a constructor throws. */

class Slab
{
public:
  void* operator new    (std::size_t n, Pool& p)   { return pool_take (p, n); }
  void  operator delete (void*, Pool&)             {}

  virtual int kind () const   { return 2; }

  Counted mark;
};

inline Slab* make_slab ()   { return new (the_pool ()) Slab; }


/* One with no table of virtual functions, whose function is said to give a new object ('%newobject'): nothing frees
   that either. */

struct Chip
{
  int     value;
  Counted mark;

  Chip () : value (3)   {}

  void* operator new    (std::size_t n, Pool& p)   { return pool_take (p, n); }
  void  operator delete (void*, Pool&)             {}
  void  operator delete (void*) = delete;
};

inline Chip* make_chip ()   { return new (the_pool ()) Chip; }


/* One whose form of its own takes a number, which is no size: 'delete' calls that no more than the others. */

struct Stamped
{
  int     value;
  Counted mark;

  Stamped () : value (4)   {}

  void* operator new    (std::size_t n, int)   { return pool_take (the_pool (), n); }
  void  operator delete (void*, int)           {}
};

inline Stamped* make_stamped ()   { return new (0) Stamped; }


/* One which has the operator from a template of which no '%template' names an instance. */

template <typename T>
struct Pooled
{
  void* operator new    (std::size_t n, Pool& p)   { return pool_take (p, n); }
  void  operator delete (void*, Pool&)             {}
  void  operator delete (void*) = delete;
};

struct Crumb : Pooled <Crumb>
{
  int     value;
  Counted mark;

  Crumb () : value (5)   {}
};

inline Crumb* make_crumb ()   { return new (the_pool ()) Crumb; }


/* One which C++ refuses to delete, and whose interface file says what gives an object of it back ('%extend'). */

struct Lent
{
  int     value;
  Counted mark;

  Lent () : value (8)   {}

  void* operator new    (std::size_t n)   { return std::malloc (n); }
  void  operator delete (void*) = delete;
};

inline Lent* make_lent ()          { return ::new (std::malloc (sizeof (Lent))) Lent; }     // In its place: Clang refuses a 'new' of the class too.
inline void  lent_back (Lent* l)   { l->~Lent ();   count_of (by_lent) += 1;   std::free (l); }


/* And one whose operator is not public, which no code outside it may call, with such a destructor too. */

struct Kept
{
  int     value;
  Counted mark;

  Kept () : value (9)   {}

  void* operator new (std::size_t n)   { return std::malloc (n); }

private:
  void  operator delete (void* p)      { count_of (by_kept) += 100;   std::free (p); }     // Which the binding must not call.
};

inline Kept* make_kept ()          { return new Kept; }
inline void  kept_back (Kept* k)   { k->~Kept ();   count_of (by_kept) += 1;   std::free (k); }


/* Classes which may be deleted. 'Mixed' has the form which 'delete' calls beside forms of its own which are deleted:
   those keep it from nothing. (Until 2026-12-27 any form which was deleted did, and the class had no 'delete'.)
   'Sized' has only the form which is given the size of the object. */

class Mixed
{
public:
  void* operator new    (std::size_t n)   { return std::malloc (n); }
  void  operator delete (void* p)         { count_of (by_mixed) += 1;   std::free (p); }

  void* operator new    (std::size_t, Pool&) = delete;
  void  operator delete (void*, Pool&)       = delete;

  virtual int kind () const   { return 5; }

  Counted mark;
};

inline Mixed* make_mixed ()   { return new Mixed; }


inline std::size_t& size_given ()   { static std::size_t the_Size = 0;   return the_Size; }

class Sized
{
public:
  void* operator new    (std::size_t n)            { return std::malloc (n); }
  void  operator delete (void* p, std::size_t n)   { count_of (by_sized) += 1;   size_given () = n;   std::free (p); }

  virtual int kind () const   { return 6; }

  Counted mark;
};

inline Sized* make_sized ()         { return new Sized; }
inline int    sized_size ()         { return (int) sizeof (Sized); }
inline int    size_given_last ()    { return (int) size_given (); }


/* Classes with a base class which the interface file does not show. The tool does not see what such a base declares
   of the operator, so each has a 'delete', and the wrapper has the compiler say whether C++ lets an object of the
   class be deleted: where it does not, the object is neither destructed nor freed, and an exception is pending.
   (Until 2026-12-28 the 'delete' was written as it is of any class, and the wrapper did not compile for 'Below_pooled',
   'Below_stamped' and 'Deeper', nor for what frees the new object of the first.) */

#ifndef SWIG
struct Hidden_pooled      // It deletes the form which 'delete' calls.
{
  void* operator new    (std::size_t n, Pool& p)   { return pool_take (p, n); }
  void  operator delete (void*, Pool&)             {}
  void  operator delete (void*) = delete;
};

struct Hidden_stamped     // It declares the operator in a form of its own alone.
{
  void* operator new    (std::size_t n, int)   { return pool_take (the_pool (), n); }
  void  operator delete (void*, int)           {}
};

struct Hidden_counted     // It declares the form which 'delete' calls.
{
  void* operator new    (std::size_t n)   { return std::malloc (n); }
  void  operator delete (void* p)         { count_of (by_hidden) += 1;   std::free (p); }
};

struct Hidden_plain       // It declares none.
{
  int below = 7;
};
#endif

struct Below_pooled : Hidden_pooled
{
  int     value;
  Counted mark;

  Below_pooled () : value (11)   {}
};

struct Below_stamped : Hidden_stamped
{
  int     value;
  Counted mark;

  Below_stamped () : value (12)   {}
};

struct Below_counted : Hidden_counted
{
  int     value;
  Counted mark;

  Below_counted () : value (13)   {}
};

struct Below_plain : Hidden_plain
{
  int     value;
  Counted mark;

  Below_plain () : value (14)   {}
};

struct Deeper : Below_pooled     // By a base of its base, which is shown.
{
  int more;

  Deeper () : more (15)   {}
};

inline Below_pooled*  make_below_pooled  ()   { return new (the_pool ()) Below_pooled; }
inline Below_stamped* make_below_stamped ()   { return new (0) Below_stamped; }
inline Below_counted* make_below_counted ()   { return new Below_counted; }
inline Below_plain*   make_below_plain   ()   { return new Below_plain; }
inline Deeper*        make_deeper        ()   { return new (the_pool ()) Deeper; }


/* C++ seeks the operator in the class, and then in each of its bases: a class which declares it hides that of a base
   which is not shown, and the tool then knows what 'delete' finds; and a base which is shown and declares it, beside
   one which is not shown, leaves it to the compiler, as C++ takes neither where both declare one. */

struct Shown_counted
{
  void* operator new    (std::size_t n)   { return std::malloc (n); }
  void  operator delete (void* p)         { count_of (by_shown) += 1;   std::free (p); }
};

struct Beside_plain : Shown_counted, Hidden_plain          // The operator of the base which is shown frees one.
{
  int     value;
  Counted mark;

  Beside_plain () : value (16)   {}
};

struct Beside_counted : Shown_counted, Hidden_counted      // Each base declares one, so neither 'new' nor 'delete' is allowed.
{
  int     value;
  Counted mark;

  Beside_counted () : value (17)   {}
};

struct Hider : Hidden_pooled                               // Its own hides the deleted one of its base.
{
  int     value;
  Counted mark;

  Hider () : value (18)   {}

  void* operator new    (std::size_t n)   { return std::malloc (n); }
  void  operator delete (void* p)         { count_of (by_its_own) += 1;   std::free (p); }
};

inline Beside_plain*   make_beside_plain   ()   { return new Beside_plain; }
inline Beside_counted* make_beside_counted ()   { return ::new Beside_counted; }     // By the global operator, which alone C++ allows.
inline Hider*          make_hider          ()   { return new Hider; }

inline void release_beside (Beside_counted* the_Object)   { the_Object->~Beside_counted ();   ::operator delete (the_Object); }
