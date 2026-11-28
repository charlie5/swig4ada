#include <cstdlib>
#include <cstddef>
#include <new>

/* A small class hierarchy with virtual functions. */

class Shape {
public:
  double x, y;
  static int count;

  Shape () : x (0), y (0)  { count++; }
  virtual ~Shape ()        { count--; }

  void           move (double dx, double dy)  { x += dx;  y += dy; }
  virtual double area ()      = 0;
  virtual int    sides ()     { return 0; }
};

class Circle : public Shape {
public:
  double radius;
  Circle (double r) : radius (r) {}
  virtual double area ()      { return 3.0 * radius * radius; }
};

class Square : public Shape {
public:
  double width;
  Square (double w) : width (w) {}
  virtual double area ()      { return width * width; }
  virtual int    sides ()     { return 4; }
};

/* A derived class with members of several kinds, the first of which fits in the unused tail of its base class. */
class Grid : public Shape {
public:
  char     kind;
  int      cells [3];
  unsigned visible : 1;
  unsigned depth   : 4;
  double   scale;

  Grid () : kind ('g'), visible (1), depth (9), scale (1.5), hidden (77)   { cells [0] = 10;  cells [1] = 20;  cells [2] = 30; }
  virtual double area ()   { return 0; }

  int  cell_sum ()         { return cells [0] + cells [1] + cells [2]; }
  int  get_depth ()        { return depth; }
  int  get_hidden ()       { return hidden; }
  char get_kind ()         { return kind; }

protected:
  int      hidden;
};

/* C++ calls the virtual functions of an object which Ada gives it. */
inline double area_of  (Shape* s)  { return s->area ();  }
inline int    sides_of (Shape* s)  { return s->sides (); }

/* C++ makes an object, which Ada uses and then deletes. */
inline Shape* new_square (double w)  { return new Square (w); }
inline void   dispose    (Shape* s)  { delete s; }

inline int    shape_count ()         { return Shape::count; }

/* Virtual functions with a default argument. C++ has one virtual function of each, of all its arguments. */

class Scaler {
public:
  virtual ~Scaler () {}
  virtual int scaled (int a, int factor = 2)   { return a * factor; }
  virtual int after  ()                        { return 7; }
  virtual int offset (int a = 1) = 0;
  virtual int last   ()                        { return 9; }
};

class Tripler : public Scaler {
public:
  virtual int scaled (int a, int factor = 2)   { return a * factor + 1; }
  virtual int after  ()                        { return 70; }
  virtual int offset (int a = 1)               { return a + 100; }
  virtual int last   ()                        { return 90; }
};

inline int call_scaled (Scaler* s)   { return s->scaled (5); }
inline int call_after  (Scaler* s)   { return s->after (); }
inline int call_offset (Scaler* s)   { return s->offset (); }
inline int call_last   (Scaler* s)   { return s->last (); }

/* A virtual function which the interface file ignores, and a virtual destructor which is not public.
   Each has its place in the vtable, though neither is bound. */

class Guarded {
public:
  virtual int first  ()   { return 1; }
  virtual int hidden ()   { return 2; }
  virtual int third  ()   { return 3; }
protected:
  virtual ~Guarded ()     {}
};

class Opened : public Guarded {
public:
  virtual int first  ()   { return 10; }
  virtual int hidden ()   { return 20; }
  virtual int third  ()   { return 30; }
  virtual int fourth ()   { return 40; }
  virtual ~Opened ()      {}
};

inline Guarded* new_opened   ()             { return new Opened; }
inline void     drop_opened  (Guarded* g)   { delete static_cast <Opened*> (g); }
inline int      call_first   (Guarded* g)   { return g->first (); }
inline int      call_third   (Guarded* g)   { return g->third (); }
inline int      call_fourth  (Opened*  o)   { return o->fourth (); }

/* A base class which the interface file ignores. A class which is derived from it has its members and its
   virtual functions all the same. */

class Hidden {
public:
  int    secret;
  double weight;
  Hidden () : secret (41), weight (2.5) {}
  virtual ~Hidden () {}
  virtual int first  ()   { return 1; }
  virtual int second ()   { return 2; }
  int plain ()            { return 99; }
};

class Shown : public Hidden {
public:
  int mine;
  Shown () : mine (7) {}
  virtual int second ()   { return 20; }
  virtual int third  ()   { return 30; }
};

inline int call_second (Shown* s)   { return s->second (); }
inline int call_third  (Shown* s)   { return s->third (); }
inline int secret_of   (Shown* s)   { return s->secret; }
inline int mine_of     (Shown* s)   { return s->mine; }

/* A virtual function which a derived class overloads, beside a 'using' declaration of the one of its base.
   The overload has a place of its own, after those of the destructor, and the function after it follows. */

class Named {
public:
  virtual int label (int i)      { return i; }
  virtual ~Named ()              {}
};

class Renamed : public Named {
public:
  virtual int label (int i)      { return i + 10; }
  virtual ~Renamed ()            {}
};

class Worded : public Renamed {
public:
  virtual ~Worded ()             {}
  using Renamed::label;
  virtual int label (double d)   { return 1000; }
  virtual int tail  ()           { return 5; }
};

class Longer : public Worded {
public:
  virtual int label (int i)      { return i + 20; }
  virtual int label (double d)   { return 2000; }
  virtual int tail  ()           { return 50; }
};

inline Worded* new_longer  ()            { return new Longer; }
inline void    drop_worded (Worded* w)   { delete w; }
inline int     call_label  (Worded* w)   { return w->label (1.5); }
inline int     call_tail   (Worded* w)   { return w->tail (); }

/* Private virtual functions. None is bound, and each has its place among the others: one which overrides
   nothing a place of its own, and one which overrides the place of the function which it overrides. */

typedef int Count;

class Vault {
public:
  virtual ~Vault ()                    {}
  virtual int open  (const Count& c)   { return c + 1; }
  virtual int shown ()                 { return 10; }
  int through_hidden ()                { return hidden (); }
private:
  virtual int hidden ()                { return 20; }
public:
  virtual int last  ()                 { return 30; }
};

class Keeper : public Vault {
public:
  virtual int open  (const int& c)     { return c + 100; }     /* The parameter is written otherwise, and is the same. */
  virtual int last  ()                 { return 300; }
  virtual int more  ()                 { return 400; }
private:
  virtual int shown  ()                { return 1000; }
  virtual int hidden ()                { return 2000; }
};

inline int call_open (Vault*  v)   { return v->open (5); }
inline int call_last (Vault*  v)   { return v->last (); }
inline int call_more (Keeper* k)   { return k->more (); }

/* An abstract class with a pure virtual function of its own and one of its base class. */

class Source {
public:
  virtual ~Source ()        {}
  virtual int produce ()    = 0;
};

class Filter : public Source {
public:
  virtual int refine ()     = 0;
};

inline int call_produce (Source* s)   { return s->produce (); }
inline int call_refine  (Filter* f)   { return f->refine (); }

/* Virtual functions which Ada cannot call through the vtable: one which returns, by value, a class that C++
   constructs, and one which takes a plain structure by value. Each is called through its function of the
   wrapper, and a place holder has its place, so that the virtual function after them is in its own. */

struct Couple { int a; int b; };

class Token {
public:
  int id;
  Token (int i) : id (i)   {}
  ~Token ()                {}
};

class Maker {
public:
  virtual ~Maker ()                 {}
  virtual Token make  (int i)       { return Token (i); }
  virtual int   total (Couple c)    { return c.a + c.b; }
  virtual int   after ()            { return 7; }
};

class Doubler : public Maker {
public:
  virtual Token make  (int i)       { return Token (i * 2); }
  virtual int   total (Couple c)    { return 2 * (c.a + c.b); }
  virtual int   after ()            { return 70; }
};

inline Maker* new_doubler ()            { return new Doubler; }
inline void   drop_maker  (Maker* m)    { delete m; }


/* Functions which take an object of their own class by value. Such a parameter is of the class-wide type in Ada: of
   the type itself it would make a primitive of a function which is not virtual, of one which has no object and of a
   constructor, each with a place in the vtable which C++ has not, so that the virtual functions after it would be
   called through the places of others. */

class Ring {
public:
  int n;
  Ring ()                     : n (1) {}
  Ring (Ring other, int more) : n (other.n + more) {}
  virtual ~Ring ()            {}

  int          plus    (Ring other)   { return n + other.n; }          /* Not virtual. */
  static int   size_of (Ring other)   { return other.n; }              /* With no object. */
  virtual int  first   ()             { return 1; }
  virtual int  joined  (Ring other)   { return 100 + other.n; }        /* Virtual. */
  virtual int  last    ()             { return 9; }
};

class Band : public Ring {
public:
  virtual int  joined  (Ring other)   { return 200 + other.n; }        /* Which overrides, and takes the class of its base. */
  virtual int  last    ()             { return 99; }
};

inline int ring_first  (Ring* r)            { return r->first (); }
inline int ring_joined (Ring* r, Ring* o)   { return r->joined (*o); }
inline int ring_last   (Ring* r)            { return r->last (); }


/* A member which is an object of a class that is derived from one with virtual functions, whose own member lies in
   the unused tail of its base. GNAT begins a type extension after the whole of its parent, so the Ada record of such
   a class is larger than the class: a member of it is bytes of the size of the class, reached by a function, and the
   members after it are where C++ has them. */

class Hinge {
public:
  int turns;
  Hinge () : turns (3) {}
  virtual ~Hinge () {}
  virtual int kind () { return 1; }
};

class Door : public Hinge {
public:
  int bars;                         /* At twelve bytes, in the tail of 'Hinge'. */
  Door () : bars (7) {}
  virtual int kind () { return 2; }
};

class House {
public:
  char letter;
  Door front;
  int  rooms;
  House () : letter ('h'), rooms (4) {}
};

inline int size_of_door  ()            { return sizeof (Door); }
inline int size_of_house ()            { return sizeof (House); }
inline int house_rooms   (House* h)    { return h->rooms; }
inline int house_bars    (House* h)    { return h->front.bars; }


/* Several objects of such a class, one after another: the Ada record of the class is of the size of the class, as it
   reserves no more than the class has beyond its parent, so an array of them has the stride which C++ gives it. */

class Street {
public:
  Door doors [3];
  int  number;
  Street () : number (5) { doors [0].bars = 10;  doors [1].bars = 11;  doors [2].bars = 12; }
};

inline Door* three_doors ()
{
  static Door the_doors [3];
  the_doors [0].bars = 20;  the_doors [1].bars = 21;  the_doors [2].bars = 22;
  return the_doors;
}

inline int size_of_street ()            { return sizeof (Street); }
inline int street_number  (Street* s)   { return s->number; }
inline int street_bars    (Street* s, int which)   { return s->doors [which].bars; }


/* A member which is storage alone, as Ada cannot construct its class, after a member of one byte: C++ aligns it as
   its class is aligned, which bytes are not. */

class Locked {
  Locked () : weight (1.5) {}
  friend struct Chest;
public:
  ~Locked () {}
  double weight;
};

struct Chest {
  char   label;
  Locked held;
  int    coins;
  Chest () : label ('c'), coins (7) {}
};

inline int    size_of_chest ()            { return sizeof (Chest); }
inline int    chest_coins   (Chest* c)    { return c->coins; }
inline double chest_weight  (Chest* c)    { return c->held.weight; }


/* Classes of which an object is not deleted: one which declares an 'operator delete' that is not public and never
   defines it, as a class which is made only on the stack does, one which is derived from it, one whose operator is
   protected, and one which is derived from that. The wrapper deletes none of them: a 'delete' of the first two would
   not link, and none of the four would compile where access is not opened. An object is destructed where it is. A
   class which makes the operator public again is deleted as any other is. */

class Staged {
public:
  static int staged;                            /* Those which are constructed and not yet destructed. */
  int marks;
  Staged ()                  : marks (1) { ++staged; }
  ~Staged ()                 { --staged; }
private:
  void operator delete (void*);                 /* Never defined. */
};

class Upstaged : public Staged {                /* Which finds the operator of its base, and may not use it. */
public:
  int more;
  Upstaged ()                : more (2) {}
};

class Pooled {
public:
  int slot;
  Pooled ()                  : slot (3) { ++Staged::staged; }
  virtual ~Pooled ()         { --Staged::staged; }
  virtual int kind ()        { return 1; }
protected:
  static void operator delete (void* p)   { ::operator delete (p); }
};

class Drawn : public Pooled {                   /* Which may use it within itself, where no other may. */
public:
  int taken;
  Drawn ()                   : taken (4) {}
  virtual int kind ()        { return 2; }
};

class Returned : public Pooled {                /* Which has one of its own, that any may use. */
public:
  int given;
  Returned ()                : given (5) {}
  virtual int kind ()        { return 3; }
  static void operator delete (void* p)   { ::operator delete (p); }
};

inline int staged_count ()            { return Staged::staged; }
inline int kind_of      (Pooled& p)   { return p.kind (); }


/* Classes with an allocator of their own. An object which C++ makes is made by the 'operator new' of its class, and
   is freed by the 'operator delete' which its class has, its own or that of a base class, whether Ada destructs it
   by a call which dispatches or by one which does not: the destructor of each is defined in its class, so the
   wrapper makes the function which destructs and frees. */

struct Arena {
  static int given;                             /* The objects which the classes have given out and not yet taken back. */
  static int sized;                             /* The size which the last operator that takes one was told. */
  static int lined;                             /* The alignment which the last operator that takes one was told. */

  static void* take (std::size_t size)          { ++given;  return std::malloc (size); }
  static void  give (void* p)                   { --given;  std::free (p); }
};

class Slotted {                                 /* An operator of its own. */
public:
  int slot;
  Slotted ()                 : slot (1) {}
  virtual ~Slotted ()        {}
  virtual int kind ()        { return 1; }
  static void* operator new    (std::size_t size)   { return Arena::take (size); }
  static void  operator delete (void* p)            { Arena::give (p); }
};

class Racked : public Slotted {                 /* That of its base class. */
public:
  int rack;
  Racked ()                  : rack (2) {}
  virtual int kind ()        { return 2; }
};

class Measured {                                /* One which is told the size of the object. */
public:
  int a, b, c;
  Measured ()                : a (1), b (2), c (3) {}
  virtual ~Measured ()       {}
  static void* operator new    (std::size_t size)            { return Arena::take (size); }
  static void  operator delete (void* p, std::size_t size)   { Arena::sized = (int) size;  Arena::give (p); }
};

class Lined {                                   /* One which is told the alignment of the class, and no other. */
public:
  int line;
  Lined ()                   : line (7) {}
  virtual ~Lined ()          {}
  static void* operator new    (std::size_t size)                      { return Arena::take (size); }
  static void  operator delete (void* p, std::align_val_t alignment)   { Arena::lined = (int) alignment;  Arena::give (p); }
};

class Sealed {                                  /* One which is protected, as that of a class which frees itself is. */
public:
  int seal;
  virtual ~Sealed ()         {}
  static Sealed* make ()     { return new Sealed; }
protected:
  Sealed ()                  : seal (4) {}
  static void* operator new    (std::size_t size)   { return Arena::take (size); }
  static void  operator delete (void* p)            { Arena::give (p); }
};

#ifndef SWIG
class Unshown {                                 /* A base class which the interface does not show, and its operator. */
public:
  int unshown;
  Unshown ()                 : unshown (5) {}
  virtual ~Unshown ()        {}
  static void* operator new    (std::size_t size)   { return Arena::take (size); }
  static void  operator delete (void* p)            { Arena::give (p); }
};
#endif

class Fronted : public Unshown {
public:
  int front;
  Fronted ()                 : front (6) {}
  virtual ~Fronted ()        {}
};

template <typename T>
class Crated {                                  /* An instance of a template. */
public:
  T item;
  Crated ()                  : item () {}
  virtual ~Crated ()         {}
  static void* operator new    (std::size_t size)   { return Arena::take (size); }
  static void  operator delete (void* p)            { Arena::give (p); }
};

inline Slotted*      new_slotted  ()   { return new Slotted; }
inline Slotted*      new_racked   ()   { return new Racked; }
inline Racked*       a_new_racked ()   { return new Racked; }
inline Measured*     new_measured ()   { return new Measured; }
inline Lined*        new_lined    ()   { return new Lined; }
inline Fronted*      new_fronted  ()   { return new Fronted; }
inline Crated<int>*  new_crated   ()   { return new Crated<int>; }

inline int arena_given        ()   { return Arena::given; }
inline int arena_sized        ()   { return Arena::sized; }
inline int size_of_measured   ()   { return (int) sizeof (Measured); }
inline int arena_lined        ()   { return Arena::lined; }
inline int alignment_of_lined ()   { return (int) alignof (Lined); }

/* A class with an enumeration, and a virtual function which has its name in another case: Ada cannot tell the two
   apart, so the function is 'the_mode'. A class which is derived from it has no such enumeration, and overrides the
   function under the name which it has in the base. */

class Dial {
public:
  enum Mode { Coarse, Fine };
  virtual ~Dial ()            {}
  virtual int first ()        { return 1; }
  virtual int mode ()         { return 2; }
  virtual int last ()         { return 3; }
};

class Knob : public Dial {
public:
  virtual int mode ()         { return 20; }
  virtual int extra ()        { return 40; }
};

inline int mode_of (Dial* d)   { return d->mode (); }
inline int last_of (Dial* d)   { return d->last (); }
