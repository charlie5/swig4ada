/* Objects which can be moved and not copied. */

#include <utility>
#include <memory>
#include <string>
#include <mutex>
#include <vector>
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


/* A class whose copy constructor is declared and cannot be made. A container of the standard library declares its
   copy constructor whatever its elements are, so the compiler takes a vector of pointers which own their objects
   for a type that can be copied, and likewise a class which holds one and declares nothing of how it is copied. The
   tool is not shown the container, and knows it by its name: an object of such a class is moved, as is one of a
   class which holds such a class or is derived from it. A class which holds one and declares a destructor is given
   no move constructor by C++, so it can be neither copied nor moved, and its function is left out. One which
   writes its own copy constructor is copied as it says. */

typedef std::vector<std::unique_ptr<int> > Owned;

inline void fill (Owned& items, int count)   { for (int i = 0;  i < count;  ++i)  items.push_back (std::unique_ptr<int> (new int (i))); }

struct Listed         { Owned items;    int held;   Listed () : held (3) {} };
struct Shelf          { Listed inner; };
struct Rack : Listed  { int more;                   Rack   () : more (8) {} };
struct Ledger         { Owned items;    int held;   Ledger () : held (4) {}   ~Ledger () {} };
struct Copier         { Owned items;    int held;   Copier () : held (6) {}   Copier (const Copier& other) : held (other.held) {} };

inline Listed* new_listed   (int count)   { Listed* l = new Listed;   fill (l->items, count);         return l; }
inline Shelf*  new_shelf    (int count)   { Shelf*  s = new Shelf;    fill (s->inner.items, count);   return s; }
inline Rack*   new_rack     (int count)   { Rack*   r = new Rack;     fill (r->items, count);         return r; }
inline Copier* new_copier   (int count)   { Copier* c = new Copier;   fill (c->items, count);         return c; }

inline int     listed_count (Listed* l)   { return (int) l->items.size (); }
inline int     shelf_count  (Shelf*  s)   { return (int) s->inner.items.size (); }
inline int     rack_count   (Rack*   r)   { return (int) r->items.size (); }
inline int     copier_count (Copier* c)   { return (int) c->items.size (); }

inline void    drop_listed  (Listed* l)   { delete l; }
inline void    drop_shelf   (Shelf*  s)   { delete s; }
inline void    drop_rack    (Rack*   r)   { delete r; }
inline void    drop_copier  (Copier* c)   { delete c; }

inline int     listed_sum   (Listed l)    { return l.held       + (int) l.items.size (); }
inline int     shelf_sum    (Shelf  s)    { return s.inner.held + (int) s.inner.items.size (); }
inline int     rack_sum     (Rack   r)    { return r.more       + (int) r.items.size (); }
inline int     ledger_sum   (Ledger l)    { return l.held; }
inline int     copier_sum   (Copier c)    { return c.held       + (int) c.items.size (); }     // Its copy has no items, as the class says.


/* A class which is moved and to which nothing can be assigned: it declares its move constructor and no assignment,
   and holds a mutex. Its argument is constructed in the wrapper from the object of the caller, and not assigned.
   And a class which leaves its copy constructor to C++ ('= default') and holds a pointer which owns its object:
   C++ deletes that constructor, which is left out, and the class is moved by the other. */

struct Mover   { std::mutex lock;   int held;   Mover () : held (7) {}   Mover (Mover&& other) : held (other.held) { other.held = 0; } };
struct Twin    { std::unique_ptr<int> owned;    Twin  () : owned (new int (2)) {}   Twin (const Twin&) = default;   Twin (Twin&&) = default; };

inline Mover*  new_mover   ()             { return new Mover; }
inline Twin*   new_twin    ()             { return new Twin; }
inline int     mover_held  (Mover* m)     { return m->held; }
inline bool    twin_owns   (Twin*  t)     { return t->owned.get () != 0; }
inline void    drop_mover  (Mover* m)     { delete m; }
inline void    drop_twin   (Twin*  t)     { delete t; }

inline int     mover_sum   (Mover m)      { return m.held; }
inline int     twin_sum    (Twin  t)      { return *t.owned; }


/* A class whose base declares its constructors protected: the base is not to be copied by itself, and a class which
   is derived from it is copied and moved, as its own constructors use those of the base ('qpdf::BaseHandle' and
   'QPDFObjectHandle', of qpdf). */

class Token_base {
protected:
  Token_base ()                  = default;
  Token_base (const Token_base&) = default;
  Token_base (Token_base&&)      = default;
 ~Token_base ()                  = default;

  std::shared_ptr<int> held;
};

class Token : public Token_base {
public:
  Token ()             = default;
  Token (const Token&) = default;
  Token (Token&&)      = default;
  explicit Token (int value)   { held = std::make_shared<int> (value); }

  int  value   () const        { return held ? *held : -1; }
  long holders () const        { return held.use_count (); }
};

inline int   token_value  (Token t)     { return t.value (); }       // Takes one by value, which is a copy:
inline long  token_shared (Token t)     { return t.holders (); }     // two hold the number while the copy lives.
inline Token token_of     (int value)   { return Token (value); }


/* Members of classes which are not assigned, for what each declares: a move constructor or a move assignment, of whatever value, and
   no copy assignment. 'Assembly' is a type extension, whose members are reached by functions: each has one which reads it, and those
   alone which C++ can assign have one which sets it. (Until 2026-12-20 each had both, and the wrapper did not compile.) */

struct Mv_constructed   { int v = 1;   Mv_constructed () = default;   Mv_constructed (Mv_constructed &&) = default; };
struct Mv_assigned      { int v = 2;   Mv_assigned () = default;      Mv_assigned &operator= (Mv_assigned &&) { return *this; } };
struct Mv_deleted       { int v = 3;   Mv_deleted () = default;       Mv_deleted (Mv_deleted &&) = delete; };
struct Mv_from_a_number { int v = 4;   Mv_from_a_number () = default;
                          Mv_from_a_number (Mv_from_a_number &&) = default;   Mv_from_a_number &operator= (int n) { v = n;   return *this; } };
struct Mv_by_value      { int v = 5;   Mv_by_value () = default;      Mv_by_value (Mv_by_value &&) = default;   Mv_by_value &operator= (Mv_by_value) { return *this; } };
struct Mv_held          { Mv_constructed held; };
struct Mv_below         : Mv_assigned { };
template <class T> struct Mv_made { T v;   Mv_made () : v (6) {}   Mv_made (Mv_made &&) = default;   Mv_made &operator= (Mv_made &&) = default; };
typedef Mv_constructed Mv_named;
#ifdef SWIG
%template (Mv_made_int) Mv_made<int>;
#endif

struct Cp_assigned      { int v = 7;   Cp_assigned () = default;      Cp_assigned (Cp_assigned &&) = default;   Cp_assigned &operator= (const Cp_assigned &) = default; };
struct Cp_by_value      { int v = 8;   Cp_by_value () = default;      Cp_by_value (const Cp_by_value &) = default;   Cp_by_value (Cp_by_value &&) = default;
                          Cp_by_value &operator= (Cp_by_value o) { v = o.v;   return *this; } };
struct Cp_from_a_number { int v = 9;   Cp_from_a_number &operator= (int n) { v = n;   return *this; } };

class Assembly_base     { public:  virtual ~Assembly_base () {}   virtual int parts () = 0; };
class Assembly          : public Assembly_base
{
public:
  int parts () { return 13; }

  Mv_constructed constructed;   Mv_assigned assigned;   Mv_deleted deleted;   Mv_from_a_number from_a_number;   Mv_by_value by_value;
  Mv_held holding;   Mv_below below;   Mv_made<int> made;   Mv_named named;   Mv_constructed several [2];

  Cp_assigned copied;   Cp_by_value copied_by_value;   Cp_from_a_number copied_plainly;
};


/* A class which holds a container of a library which the interface does not show, of what is not copied (grpc's 'XdsMetadataMap', which
   holds an 'absl::flat_hash_map' of 'std::unique_ptr'). The container does not constrain its copy, so the compiler says that it is
   copied and assigned, and neither compiles: the tool takes it to be moved alone, by its arguments. A member of such a class has no
   function which sets it, and a function which takes one by value moves it. One of numbers is copied, as the compiler says. (Until
   2026-12-21 the member had a function which sets it, and the wrapper did not compile.) */

#include "unshown_map.h"

struct Held_map
{
  other::hash_map<int, std::unique_ptr<int>> m;

  Held_map ()                      { m.add (1, std::unique_ptr<int> (new int (21))); }
  int count () const               { return 10 * (int) m.size () + *m.first (); }
};

struct Copied_map     /* It declares its destructor: a class which holds a type that is not shown is a plain record where nothing else says. */
{
  other::hash_map<int, int> m;

  Copied_map (int n = 30)          { m.add (1, n); }
  ~Copied_map ()                   {}
  int value () const               { return m.first (); }
};

class Registry : public Assembly_base
{
public:
  int parts () { return 14; }

  Held_map   held;
  Copied_map copied;
};

inline int held_count (Held_map h)   { return h.count (); }

/* A pure virtual function which returns, by value, a container which the interface does not show, of what is not copied, ahead of one
   which is bound: it is not bound, and an abstract place holder keeps its place in the vtable, as for any other type which is not known.
   (For a day of 2026-12-21 it was taken for a function which is called through its wrapper, whose place holder is not abstract: xla's
   'packed_args' of 'PackableKernelArgs'.) */

class Packable_map
{
public:
  virtual ~Packable_map () {}
  virtual other::hash_map<int, std::unique_ptr<int>> packed () const = 0;
  virtual int count () const = 0;
};

class Packed_map : public Packable_map
{
public:
  other::hash_map<int, std::unique_ptr<int>> packed () const override   { return other::hash_map<int, std::unique_ptr<int>> (); }
  int count () const override                                          { return 23; }
};

inline int counted_by_its_base (const Packable_map &p)   { return p.count (); }


/* A class which declares its move constructor ahead of its copy constructor. Ada gives either an object by its address, so the two are
   one profile and one of them is left out: the move constructor, as what is made of an object which has a name is a copy of it, and
   that object is left as it is. (Until 2026-12-29 the later of the two was left out, whichever it was, so 'construct' of such a class
   moved from the object which it was given.) Each class notes which of its constructors made an object: 1 for the copy constructor,
   2 for the move constructor, 3 for another. */

struct Parcel
{
  int weight;
  int made_by;
  Parcel ()                                : weight (7), made_by (0)                         {}
  Parcel (Parcel&& other)                  : weight (other.weight), made_by (2)              { other.weight = 0; }
  Parcel (const Parcel& other)             : weight (other.weight), made_by (1)              {}
};

/* Its copy constructor takes an object which is no constant. */
struct Packet
{
  int weight;
  int made_by;
  Packet ()                                : weight (8), made_by (0)                         {}
  Packet (Packet&& other)                  : weight (other.weight), made_by (2)              { other.weight = 0; }
  Packet (Packet& other)                   : weight (other.weight), made_by (1)              {}
};

/* Its move constructor has a default argument: the form of one argument gives way, and that of two is bound. */
struct Pallet
{
  int weight;
  int made_by;
  Pallet ()                                : weight (9), made_by (0)                         {}
  Pallet (Pallet&& other, int more = 0)    : weight (other.weight + more), made_by (2)       { other.weight = 0; }
  Pallet (const Pallet& other)             : weight (other.weight), made_by (1)              {}
};

/* An instance of a template. */
template <class T> struct Bale
{
  T   weight;
  int made_by;
  Bale ()                                  : weight (10), made_by (0)                        {}
  Bale (Bale&& other)                      : weight (other.weight), made_by (2)              { other.weight = 0; }
  Bale (const Bale& other)                 : weight (other.weight), made_by (1)              {}
};

/* An abstract class, from which a type is derived in Ada. */
struct Freight
{
  int weight;
  int made_by;
  Freight ()                               : weight (11), made_by (0)                        {}
  Freight (Freight&& other)                : weight (other.weight), made_by (2)              { other.weight = 0; }
  Freight (const Freight& other)           : weight (other.weight), made_by (1)              {}
  virtual ~Freight ()                      {}
  virtual int load () const = 0;
};

inline int load_of (const Freight& f)      { return f.load (); }

/* A private constructor which takes a pointer to an object of the class stands ahead of the two: it is no constructor of the binding,
   and takes the place of neither. */
class Casket
{
  Casket (Casket* other)                   : weight (other->weight), made_by (3)             {}
public:
  int weight;
  int made_by;
  Casket ()                                : weight (12), made_by (0)                        {}
  Casket (Casket&& other)                  : weight (other.weight), made_by (2)              { other.weight = 0; }
  Casket (const Casket& other)             : weight (other.weight), made_by (1)              {}
  static Casket* from (Casket* other)      { return new Casket (other); }
};

/* The move constructor is bound where no copy constructor takes its place: where the copy constructor is protected and it is public
   (a protected one is for a class which is derived, and no constructor which a caller is given), and where a constructor which takes a
   pointer follows it ahead of the copy constructor, as that one is bound and the copy constructor is not. 'Crate', above, deletes its
   copy constructor. */
class Chest
{
public:
  int weight;
  int made_by;
  Chest ()                                 : weight (13), made_by (0)                        {}
  Chest (Chest&& other)                    : weight (other.weight), made_by (2)              { other.weight = 0; }
protected:
  Chest (const Chest& other)               : weight (other.weight), made_by (1)              {}
};

struct Trunk
{
  int weight;
  int made_by;
  Trunk ()                                 : weight (14), made_by (0)                        {}
  Trunk (Trunk&& other)                    : weight (other.weight), made_by (2)              { other.weight = 0; }
  Trunk (Trunk* other)                     : weight (other->weight), made_by (3)             {}
  Trunk (const Trunk& other)               : weight (other.weight), made_by (1)              {}
};
