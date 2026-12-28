/* Classes whose own 'operator new' or 'operator delete' a wrapper may not use, each taken and returned by value: the
   operator is deleted, as that of a class which is made only in a pool is, declared in forms of its own alone, or
   not public and never defined, as that of a class which is made only on the stack is. The wrapper holds an argument
   or a result of such a class in a holder which makes its object in its own storage, where the core's value wrapper
   makes it by 'new' and frees it by 'delete'. (Until 2026-12-28 the core's held each, and the wrapper did not
   compile, or did not link.) Beside them, classes which are held as they were. */

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <new>


/* What is counted: the objects which are made and which are gone, what the global 'operator new' and the operators of
   the classes have been asked for, and the objects which were made where their class is not aligned. */

enum counted_t { made, gone, by_the_global_operator, by_an_own_operator, by_a_hidden_operator, misplaced };

inline int& count_of (counted_t which)   { static int the_Counts [6] = { 0, 0, 0, 0, 0, 0 };   return the_Counts [which]; }
inline int  counted  (counted_t which)   { return count_of (which); }
inline int  alive    ()                  { return counted (made) - counted (gone); }

void* operator new    (std::size_t n)                   { count_of (by_the_global_operator) += 1;   void* p = std::malloc (n ? n : 1);   if (!p) throw std::bad_alloc ();   return p; }
void  operator delete (void* p) noexcept                { std::free (p); }
void  operator delete (void* p, std::size_t) noexcept   { std::free (p); }

struct Tally     // A member of it counts the objects of its class.
{
  Tally ()               { count_of (made) += 1; }
  Tally (const Tally&)   { count_of (made) += 1; }
  ~Tally ()              { count_of (gone) += 1; }
};


/* A class which deletes the form of 'operator delete' which 'delete' calls, and one which is derived from it. */

struct No_delete
{
  int   value;
  Tally mark;

  No_delete (int v) : value (v)   {}

  void operator delete (void*) = delete;
};

struct Below : No_delete
{
  int more;

  Below (int v) : No_delete (v), more (v + 1)   {}
};

inline int       take_no_delete (No_delete d)   { return d.value; }
inline No_delete give_no_delete (int v)         { return No_delete (v); }
inline int       take_below     (Below d)       { return d.value + d.more; }
inline Below     give_below     (int v)         { return Below (v); }


/* One which deletes the 'operator new' which 'new' calls. */

struct No_new
{
  int   value;
  Tally mark;

  No_new (int v) : value (v)   {}

  void* operator new (std::size_t) = delete;
};

inline int    take_no_new (No_new d)   { return d.value; }
inline No_new give_no_new (int v)      { return No_new (v); }


/* One which declares both in forms of its own alone, which neither 'new' nor 'delete' calls. */

struct Placed
{
  int   value;
  Tally mark;

  Placed (int v) : value (v)   {}

  void* operator new    (std::size_t n, int)   { count_of (by_an_own_operator) += 1;   return std::malloc (n); }
  void  operator delete (void* p, int)         { std::free (p); }
};

inline int    take_placed (Placed d)   { return d.value; }
inline Placed give_placed (int v)      { return Placed (v); }


/* One which is made only on the stack: its operators are not public, and are never defined, so a wrapper which named
   either would not link, with access opened as this case is compiled. */

class Stack_only
{
public:
  int   value;
  Tally mark;

  Stack_only (int v) : value (v)   {}

private:
  void* operator new    (std::size_t);
  void  operator delete (void*);
};

inline int        take_stack_only (Stack_only d)   { return d.value; }
inline Stack_only give_stack_only (int v)          { return Stack_only (v); }


/* One which is aligned to more than any 'operator new' gives before C++17: the holder is aligned as its class is.
   Each object notes whether it is where its class may be. */

inline void note_the_place (const void* the_Object)   { if ((std::uintptr_t) the_Object % 64 != 0) count_of (misplaced) += 1; }

struct alignas (64) Wide
{
  int   value;
  Tally mark;
  char  room [40];

  Wide (int v)         : value (v)                        { note_the_place (this); }
  Wide (const Wide& o) : value (o.value), mark (o.mark)   { note_the_place (this); }

  void operator delete (void*) = delete;
};

inline int  take_wide (Wide d)   { return d.value; }
inline Wide give_wide (int v)    { return Wide (v); }


/* One which is moved and never copied. */

struct Mover
{
  int   value;
  Tally mark;

  Mover (int v)    : value (v)         {}
  Mover (Mover&& o) : value (o.value)  { o.value = -1; }
  Mover (const Mover&) = delete;

  void operator delete (void*) = delete;
};

inline int   take_mover (Mover d)   { return d.value; }
inline Mover give_mover (int v)     { return Mover (v); }


/* An instance of a template. */

template <typename T>
struct Boxed
{
  T     value;
  Tally mark;

  Boxed (T v) : value (v)   {}

  void operator delete (void*) = delete;
};

inline int         take_boxed (Boxed <int> d)   { return d.value; }
inline Boxed <int> give_boxed (int v)           { return Boxed <int> (v); }


/* Classes which C++ copies as it copies their bytes, and returns in a register or by its own place: the wrapper holds
   the result of such a class too, and returns it by value, where it builds that of each class above in the place of
   the caller's object. The last is held as it was. */

struct Plain_no_delete
{
  int value;

  Plain_no_delete (int v) : value (v)   {}

  void operator delete (void*) = delete;
};

struct Plain_no_new
{
  int value;

  Plain_no_new (int v) : value (v)   {}

  void* operator new (std::size_t) = delete;
};

struct Plain_placed
{
  int value;

  Plain_placed (int v) : value (v)   {}

  void* operator new    (std::size_t n, int)   { count_of (by_an_own_operator) += 1;   return std::malloc (n); }
  void  operator delete (void* p, int)         { std::free (p); }
};

class Plain_stack_only
{
public:
  int value;

  Plain_stack_only (int v) : value (v)   {}

private:
  void* operator new    (std::size_t);
  void  operator delete (void*);
};

struct Plain_usual
{
  int value;

  Plain_usual (int v) : value (v)   {}
};

inline int              take_plain_no_delete  (Plain_no_delete d)    { return d.value; }
inline Plain_no_delete  give_plain_no_delete  (int v)                { return Plain_no_delete (v); }
inline int              take_plain_no_new     (Plain_no_new d)       { return d.value; }
inline Plain_no_new     give_plain_no_new     (int v)                { return Plain_no_new (v); }
inline int              take_plain_placed     (Plain_placed d)       { return d.value; }
inline Plain_placed     give_plain_placed     (int v)                { return Plain_placed (v); }
inline int              take_plain_stack_only (Plain_stack_only d)   { return d.value; }
inline Plain_stack_only give_plain_stack_only (int v)                { return Plain_stack_only (v); }
inline int              take_plain_usual      (Plain_usual d)        { return d.value; }
inline Plain_usual      give_plain_usual      (int v)                { return Plain_usual (v); }


/* Classes which are held as they were, by the core's value wrapper: one with operators of its own which 'new' and
   'delete' call, which that holder is given its storage by, and one with none, which the global operator gives it. */

struct Own
{
  int   value;
  Tally mark;

  Own (int v) : value (v)   {}

  void* operator new    (std::size_t n)   { count_of (by_an_own_operator) += 1;   return std::malloc (n); }
  void  operator delete (void* p)         { std::free (p); }
};

struct Usual
{
  int   value;
  Tally mark;

  Usual (int v) : value (v)   {}
};

inline int   take_own   (Own d)     { return d.value; }
inline Own   give_own   (int v)     { return Own (v); }
inline int   take_usual (Usual d)   { return d.value; }
inline Usual give_usual (int v)     { return Usual (v); }


/* Classes with a base class which the interface file does not show. The tool does not see what such a base declares
   of either operator, so each is held in its place, whatever the base declares: where it deletes one, closes it, has
   operators of its own (which are then asked for nothing), or declares none. */

#ifndef SWIG
struct Hidden_no_delete    { void  operator delete (void*) = delete; };
struct Hidden_no_new       { void* operator new    (std::size_t) = delete; };

class  Hidden_stack_only   { void* operator new    (std::size_t);
                             void  operator delete (void*); };          // Not public, and never defined.

struct Hidden_own          { void* operator new    (std::size_t n)   { count_of (by_a_hidden_operator) += 1;   return std::malloc (n); }
                             void  operator delete (void* p)         { std::free (p); } };

struct Hidden_plain        { int below = 7; };
#endif

struct Under_no_delete  : Hidden_no_delete    { int value;   Tally mark;   Under_no_delete  (int v) : value (v)   {} };
struct Under_no_new     : Hidden_no_new       { int value;   Tally mark;   Under_no_new     (int v) : value (v)   {} };
struct Under_stack_only : Hidden_stack_only   { int value;   Tally mark;   Under_stack_only (int v) : value (v)   {} };
struct Under_own        : Hidden_own          { int value;   Tally mark;   Under_own        (int v) : value (v)   {} };
struct Under_plain      : Hidden_plain        { int value;   Tally mark;   Under_plain      (int v) : value (v)   {} };

/* An object of each, which the header holds: 'new' of some of them is refused. */

inline Under_no_delete*  the_under_no_delete  ()   { static Under_no_delete  the_Object (21);   return &the_Object; }
inline Under_no_new*     the_under_no_new     ()   { static Under_no_new     the_Object (22);   return &the_Object; }
inline Under_stack_only* the_under_stack_only ()   { static Under_stack_only the_Object (23);   return &the_Object; }
inline Under_own*        the_under_own        ()   { static Under_own        the_Object (24);   return &the_Object; }
inline Under_plain*      the_under_plain      ()   { static Under_plain      the_Object (25);   return &the_Object; }

inline int              take_under_no_delete  (Under_no_delete d)    { return d.value; }
inline Under_no_delete  give_under_no_delete  (int v)                { return Under_no_delete (v); }
inline int              take_under_no_new     (Under_no_new d)       { return d.value; }
inline Under_no_new     give_under_no_new     (int v)                { return Under_no_new (v); }
inline int              take_under_stack_only (Under_stack_only d)   { return d.value; }
inline Under_stack_only give_under_stack_only (int v)                { return Under_stack_only (v); }
inline int              take_under_own        (Under_own d)          { return d.value; }
inline Under_own        give_under_own        (int v)                { return Under_own (v); }
inline int              take_under_plain      (Under_plain d)        { return d.value; }
inline Under_plain      give_under_plain      (int v)                { return Under_plain (v); }


/* The functions of a class: a member, a static and a virtual one, each way. */

struct Desk
{
  int base;

  Desk () : base (100)   {}

  int                    weigh (No_delete d) const   { return base + d.value; }
  No_new                 issue (int v) const         { return No_new (base + v); }

  static int             count (Under_no_new d)      { return d.value; }
  static Under_no_delete lend  (int v)               { return Under_no_delete (v); }

  virtual int            judge (Placed d)            { return base + d.value; }
  virtual Stack_only     stamp (int v)               { return Stack_only (base + v); }
};
