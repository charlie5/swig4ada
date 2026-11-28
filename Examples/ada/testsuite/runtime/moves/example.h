/* Objects which can be moved and not copied. */

#include <utility>
#include <memory>
#include <string>
#include <mutex>
#include <atomic>

/* A buffer which owns its storage: it can be moved, and cannot be copied. */
class Buffer {
  int* data;
  int  size;
public:
  static int alive;                                  // the buffers which hold storage

  Buffer (int n) : data (new int [n]), size (n)      { alive++;  for (int i = 0;  i < n;  i++) data [i] = i + 1; }
  Buffer (Buffer&& o) noexcept
    : data (o.data), size (o.size)                   { o.data = 0;  o.size = 0; }
  Buffer& operator= (Buffer&& o) noexcept
  {
    if (this != &o)
    {
      if (data) { delete [] data;  alive--; }
      data = o.data;  size = o.size;
      o.data = 0;     o.size = 0;
    }
    return *this;
  }
  Buffer (const Buffer&)            = delete;
  Buffer& operator= (const Buffer&) = delete;
  ~Buffer ()                                         { if (data) { delete [] data;  alive--; } }

  int  length   () const                             { return size; }
  bool is_empty () const                             { return data == 0; }
  int  sum      () const                             { int s = 0;  for (int i = 0;  i < size;  i++) s += data [i];  return s; }
};

inline int    buffers_alive ()                       { return Buffer::alive; }

inline Buffer make_buffer (int n)                    { return Buffer (n); }            // returned by value, which moves it

inline int    peek    (Buffer&& b)                   { return b.length (); }           // an rvalue reference which is left alone
inline int    take    (Buffer&& b)                   { Buffer mine (std::move (b));  return mine.sum (); }   // and one which is moved from
inline int    consume (Buffer b)                     { return b.sum (); }              // passed by value, which must move it

/* A class which is given a buffer, and keeps it. */
class Holder {
  Buffer held;
public:
  Holder (Buffer b) : held (std::move (b))           {}
  int  length () const                               { return held.length (); }
  void adopt  (Buffer&& b)                           { held = std::move (b); }
};

/* A pointer which owns its buffer. */
inline std::unique_ptr<Buffer> make_owned   (int n)                                { return std::unique_ptr<Buffer> (new Buffer (n)); }
inline int                     owned_length (const std::unique_ptr<Buffer>& p)     { return p ? p->length () : -1; }
inline int                     take_owned   (std::unique_ptr<Buffer> p)            { return p->sum (); }     // which frees the buffer


/* A class which can be neither copied nor moved, which a function returns by value all the same: since C++17 the
   result is constructed where it is wanted. The wrapper has the call construct it in the object of the caller. */

class Fixture {
public:
  int id;
  static int made;
  Fixture ()                 : id (0) { ++made; }
  explicit Fixture (int n)   : id (n) { ++made; }
  Fixture (const Fixture&)             = delete;
  Fixture& operator= (const Fixture&)  = delete;
  ~Fixture ()                { --made; }
};

inline Fixture make_fixture   (int n)   { return Fixture (n); }
inline int     fixtures_made  ()        { return Fixture::made; }


/* A class which can only be moved, which a function takes by value, where the interface file does not say that the
   argument is moved: the class says so itself, and the wrapper moves from the object of the caller. */

class Crate {
public:
  int weight;
  Crate ()                       : weight (5) {}
  Crate (Crate&& other)          : weight (other.weight) { other.weight = 0; }
  Crate (const Crate&)             = delete;
  Crate& operator= (const Crate&)  = delete;
};

inline int weigh (Crate c)          { return c.weight; }
inline int look  (const Crate& c)   { return c.weight; }     // Which leaves it as it is.


/* Classes which cannot be copied for what they hold, and declare nothing of it: one with a member which is a
   'std::unique_ptr', one with a member of that class, one which is derived from it, and one whose pointer the
   interface names. The tool does not see whether such a class can be copied, so the wrapper has the compiler say,
   and moves from the object of the caller where it cannot be. */

class Keeper {
public:
  std::unique_ptr<int> kept;
  Keeper ()                  : kept (new int (5)) {}
  bool is_empty () const     { return !kept; }
};

class Outer {
public:
  Keeper inner;
  int    extra;
  Outer ()                   : extra (2) {}
  bool is_empty () const     { return inner.is_empty (); }
};

class Kin : public Keeper {
public:
  int more;
  Kin ()                     : more (3) {}
};

class Lender {
public:
  std::unique_ptr<Buffer> lent;
  Lender ()                  : lent (new Buffer (2)) {}
  bool is_empty () const     { return !lent; }
};

inline int  kept_by      (Keeper k)       { return *k.kept; }
inline int  outer_sum    (Outer  o)       { return *o.inner.kept + o.extra; }
inline int  kin_sum      (Kin    k)       { return *k.kept + k.more; }
inline int  lent_sum     (Lender l)       { return l.lent->sum (); }
inline bool kin_is_empty (const Kin& k)   { return !k.kept; }

/* A class which is constructed with one, by value. */
class Safe {
  int sum;
public:
  Safe (Keeper k, int n)     : sum (*k.kept + n) {}
  int total () const         { return sum; }
};

/* A class which declares both a copy and a move constructor: the tool asks the compiler of it too, as it does of any
   class which declares a move of its own, and the compiler says that it can be copied. The object of the caller is
   then copied, and left as it is. */
class Carton {
public:
  int weight;
  Carton ()                              : weight (9) {}
  Carton (const Carton& other)           : weight (other.weight) {}
  Carton (Carton&& other)                : weight (other.weight) { other.weight = 0; }
  Carton& operator= (const Carton& other)   { weight = other.weight;  return *this; }
  Carton& operator= (Carton&& other)        { weight = other.weight;  other.weight = 0;  return *this; }
};

inline int carton_weight (Carton c)   { return c.weight; }

/* A class which holds a string, which the tool knows can be copied: it is copied by the typemap which it has, and the
   object of the caller is left as it is. */
class Labelled {
public:
  std::string label;
  int         count;
  Labelled ()                : label ("a label which is too long for a string to hold within itself"), count (4) {}
  int length () const        { return (int) label.size (); }
};

inline int emptied (Labelled l)   { int n = (int) l.label.size ();  l.label.clear ();  return n + l.count; }

/* An instance of a template of the interface which no '%template' names, passed by value: its function is not bound,
   and its wrapper compiles, as the compiler is asked of it too. */
inline int owned_number (std::unique_ptr<int> p)   { return *p; }

/* A class which the interface does not show at all, and which cannot be copied, passed by value: its function is not
   bound either, and its wrapper compiles, as the compiler is asked of a type which the tool is not shown. (This case
   is built with that wrapper, which is the check.) */
#ifndef SWIG
class Unseen {
public:
  std::unique_ptr<int> owned;
  Unseen ()                  : owned (new int (9)) {}
};
#endif

inline int unseen_number (Unseen u)   { return *u.owned; }


/* Functions which take, by value, an object of a class that can be neither copied nor moved. No object of the caller
   can be given to one: C++ lets a caller give it only by constructing it in the call. Each is left out, with a
   warning, and a virtual one keeps its place among the others, so that those which follow it are still reached. */

inline int fixture_id (Fixture f)   { return f.id; }

class Bench {
public:
  int marks;
  Bench ()                                   : marks (1) {}
  Bench (Fixture f, int n)                   : marks (n) {}
  virtual ~Bench ()                          {}

  static int count (Fixture f)               { return f.id; }
  int        plain (Fixture f)               { return f.id; }

  virtual int first  ()                      { return 10; }
  virtual int held   (Fixture f)             { return 20; }
  virtual int second ()                      { return 30; }
  virtual int spare  (Fixture f, int n = 3)  { return 40 + n; }
  virtual int third  ()                      { return 50; }
};

class Vice : public Bench {
public:
  virtual int held   (Fixture f)             { return 21; }
  virtual int third  ()                      { return 51; }
  virtual int fourth ()                      { return 60; }
};

inline Vice*  new_vice  ()                   { return new Vice; }
inline void   drop_vice (Vice* v)            { delete v; }


/* A class which can be neither copied nor moved for what it holds, and declares nothing of it: a mutex of the
   standard library, or a number which is read and written by several threads at once. The tool is not shown those
   types, and knows them by their names. A class which holds one of these classes, or is derived from one, is so
   too. A function which takes one of them by value is left out, as one of 'Fixture' is; one which takes a pointer
   to it is bound, and so is one which takes by value a class that only points to such a class. */

struct Guarded    { std::mutex lock;   int held;   Guarded () : held (5) {} };
struct Tallied    { std::atomic<int> count;        Tallied () : count (6) {} };
struct Vault      { Guarded inner; };
struct Sealed : Guarded { int more;                Sealed  () : more (7) {} };
struct Borrower   { Guarded* lent;   int held; };

inline int guarded_value  (Guarded g)     { return g.held; }
inline int tallied_value  (Tallied t)     { return t.count; }
inline int vault_value    (Vault v)       { return v.inner.held; }
inline int sealed_value   (Sealed s)      { return s.more; }

inline int guarded_held   (Guarded* g)    { std::lock_guard<std::mutex> the_Lock (g->lock);  return g->held; }
inline int borrowed_value (Borrower b)    { return b.held; }

inline Guarded* new_guarded  ()           { return new Guarded; }
inline void     drop_guarded (Guarded* g) { delete g; }
