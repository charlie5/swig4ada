/* Classes which C++ constructs, in a binding whose wrapper is compiled as C++11 (the tool is told so, '-std=c++11').

   The function of the wrapper by which Ada constructs an object is given the place of that object, and makes it there, as
   a constructor of C++ is. (Until 2026-12-25 it returned the object, 'return Sealed (l);'. Nothing copies what is so
   returned, but before C++17 its class must have a copy or a move constructor which could, and the wrapper of a class
   which has neither did not compile: Qt 5's 'QMessageLogger', by its 'Q_DISABLE_COPY', under '-std=c++11'.) */

class Sealed                                    // It says itself that it can be neither copied nor moved.
{
public:
   Sealed ()        : line (0)   {}
   Sealed (int l)   : line (l)   {}

   int get () const   { return line; }

private:
   Sealed (const Sealed &)            = delete;
   Sealed &operator= (const Sealed &) = delete;

   int line;
};

class Watched                                   // One with virtual functions.
{
public:
   Watched ()                 : seen (1)   {}
   explicit Watched (int s)   : seen (s)   {}
   virtual ~Watched ()                     {}

   virtual int watch () const   { return seen; }

private:
   Watched (const Watched &)            = delete;
   Watched &operator= (const Watched &) = delete;

   int seen;
};

inline int watch_of (const Watched &w)   { return w.watch () + 100; }

class Keeper                                    // One which holds one, and says nothing itself,
{
public:
   Keeper ()                         {}
   Keeper (int l,   int extra = 3)   : kept (l + extra)   {}      // by a constructor with a default argument too.

   int held () const   { return kept.get (); }

   Sealed kept;
};

class Heir : public Sealed                      // One which is derived from one.
{
public:
   Heir ()                 : Sealed (5)       {}
   Heir (int a,   int b)   : Sealed (a + b)   {}

   int twice () const   { return get () * 2; }
};

class Old_style                                 // As it was said before C++11: declared private, and never defined.
{
public:
   Old_style ()        : n (3)   {}
   Old_style (int a)   : n (a)   {}

   int number () const   { return n; }

private:
   Old_style (const Old_style &);
   Old_style &operator= (const Old_style &);

   int n;
};

struct lock_like                                // One whose name a function hides, which is written with its keyword.
{
   lock_like ()        : v (9)   {}
   lock_like (int a)   : v (a)   {}

   int v;

private:
   lock_like (const lock_like &) = delete;
};

inline int lock_like (int a)   { return a + 1; }

namespace vault                                 // One of a namespace,
{
   class Safe
   {
   public:
      Safe (int c)   : code (c)   {}

      int code_of () const   { return code; }

   private:
      Safe (const Safe &) = delete;

      int code;
   };
}

class Outer                                     // one which is nested in a class, and the class which holds it,
{
public:
   class Inner
   {
   public:
      Inner (int a)   : v (a)   {}

      int v;

   private:
      Inner (const Inner &) = delete;
   };

   Outer ()   : inner (9)   {}

   Inner inner;
};

template <typename T>                           // and an instance of a template.
class Box
{
public:
   Box (T v)   : value (v)   {}

   T value;

private:
   Box (const Box &) = delete;
};

struct Named                                    // A constructor whose parameter has the name which the place of an object had
{                                               // in the functions of the wrapper before.
   Named (int self)   : n (self)   {}
   ~Named ()                       {}

   int n;
};

/* The other classes which C++ constructs are made in the same way: one which can only be moved, and one which is copied.
   Each object is made once. */

class Moved
{
public:
   Moved ()                 : m (4)     {}
   explicit Moved (int a)   : m (a)     {}
   Moved (Moved &&o)        : m (o.m)   { o.m = -1; }

   int m;
};

class Counted
{
public:
   Counted ()                   : value (6)         { ++made; }
   Counted (int a)              : value (a)         { ++made; }
   Counted (const Counted &o)   : value (o.value)   { ++copied; }
   ~Counted ()                                      {}

   int value;

   static int made;
   static int copied;
};

int Counted::made   = 0;
int Counted::copied = 0;

/* A class which C++ does not construct is returned as it was, as a structure of C is. */

struct Plain
{
   Plain ()        : a (1),   b (2)       {}
   Plain (int x)   : a (x),   b (x + 1)   {}

   int a, b;
};

/* A function may return, by value, a class which can be moved or copied: the wrapper builds the result in the object of the
   caller, by the means of C++11. */

inline Moved   moved_of   (int a)   { return Moved   (a * 2); }
inline Counted counted_of (int a)   { return Counted (a + 1); }

/* A function which returns, by value, a class which can be neither copied nor moved is one which C++11 allows ('return
   {3};'), and whose result nothing can put in another place before C++17. It is left out, with a warning, where the tool is
   told that the wrapper is compiled as an earlier standard, and a virtual one keeps its place among the virtual functions.
   (It was bound, and the wrapper did not compile.) */

inline Sealed sealed_of (int a)   { return {a}; }

class Maker
{
public:
   Maker ()            {}
   virtual ~Maker ()   {}

   Sealed         make  (int a) const   { return {a + 1}; }
   static Sealed  build ()              { return {}; }
   virtual Sealed shape () const        { return {7}; }
   virtual int    after () const        { return 23; }           // Whose place follows that of 'shape'.
};

inline int after_of (const Maker &m)   { return m.after () + 100; }
