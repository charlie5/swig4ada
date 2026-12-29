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


/* A virtual operator which the interface file gives no name is not bound, as it has no name which Ada can declare,
   and has its place in the vtable all the same: a conversion, an operator with a symbol, two of one symbol, one
   which is pure, an assignment, and one which is protected or private. (Until 2026-12-12 none had: each virtual
   function which is declared after one, in its class and in those derived from it, was one place early, so that
   'more' called through the vtable was 'last', and 'last' the conversion.) */

class Spoken {
public:
  int n;
  Spoken () : n (7)                           {}
  virtual ~Spoken ()                          {}
  virtual int    first ()                     { return 1; }
  virtual        operator int () const        { return n; }
  virtual int    last ()                      { return 3; }
};

class Voiced : public Spoken {
public:
  virtual int    more ()                      { return 4; }
};

class Totalled {
public:
  int n;
  Totalled () : n (7)                         {}
  virtual ~Totalled ()                        {}
  virtual int    first ()                     { return 1; }
  virtual int    operator+ (int more) const      { return n + more; }
  virtual double operator+ (double more) const   { return n + more; }
  virtual bool   operator== (const Totalled& other) const = 0;      /* The class is abstract. */
  virtual int    last ()                      { return 3; }
};

/* One which defines the operator that is pure, with no name still, is a class which C++ constructs, and is no
   abstract type of Ada: its definition overrides the place. */

class Summed : public Totalled {
public:
  virtual int    operator+ (int more) const   { return n + 2 * more; }
  virtual bool   operator== (const Totalled& other) const   { return n == other.n; }
  virtual int    extra ()                     { return 5; }
};

/* One which is given a name, where the operator of its base has none, has nothing of Ada to override: it is left
   out, with a warning, and has the place of its base. */

class Termed : public Totalled {
public:
  virtual int    operator+ (int more) const   { return n + 3 * more; }
  virtual bool   operator== (const Totalled& other) const   { return n == other.n; }
  virtual int    after ()                     { return 6; }
};

class Reserved {
public:
  int n;
  Reserved () : n (7)                         {}
  virtual ~Reserved ()                        {}
  virtual int    first ()                     { return 1; }
  virtual Reserved& operator= (const Reserved& other)   { n = other.n;  return *this; }
protected:
  virtual int    operator* (int by) const     { return n * by; }
private:
  virtual int    operator/ (int by) const     { return n / by; }
public:
  virtual int    last ()                      { return 3; }
};

/* An operator which is not virtual has no place. */

class Unmoved {
public:
  int n;
  Unmoved () : n (7)                          {}
  virtual ~Unmoved ()                         {}
  virtual int    first ()                     { return 1; }
  int            operator- (int less) const   { return n - less; }
  virtual int    last ()                      { return 3; }
};

template <class T> class Weighed {
public:
  T v;
  Weighed () : v (7)                          {}
  virtual ~Weighed ()                         {}
  virtual T      first ()                     { return v; }
  virtual T      operator* (T by) const       { return v * by; }
  virtual T      last ()                      { return v + 3; }
};

inline int last_of_spoken   (Spoken*   s)     { return s->last (); }
inline int more_of_voiced   (Voiced*   v)     { return v->more (); }
inline int last_of_totalled (Totalled* t)     { return t->last (); }
inline int extra_of_summed  (Summed*   s)     { return s->extra (); }
inline int after_of_termed  (Termed*   t)     { return t->after (); }
inline int last_of_reserved (Reserved* r)     { return r->last (); }
inline int last_of_unmoved  (Unmoved*  u)     { return u->last (); }
inline int converted        (Spoken*   s)     { return (int) *s; }                  /* Through the operator itself. */
inline int summed_with      (Totalled* t, int more)   { return *t + more; }


/* A class which defines a pure virtual function that the interface file ignores is a class which C++ constructs, and
   is no abstract type of Ada. (Until 2026-12-12 it was one, as the place holder which it has from its base stayed
   abstract: Ada could declare no object of it.) */

class Sketch {
public:
  virtual ~Sketch ()                          {}
  virtual int    outline () = 0;
  virtual int    sides ()                     { return 0; }
};

class Drawing : public Sketch {
public:
  virtual int    outline ()                   { return 12; }
  virtual int    sides ()                     { return 4; }
  virtual int    corners ()                   { return 44; }
};

inline int outline_of (Sketch*  s)            { return s->outline (); }
inline int sides_of   (Sketch*  s)            { return s->sides (); }
inline int corners_of (Drawing* d)            { return d->corners (); }


/* A class which defines two pure virtual functions that differ by case alone, and which cannot be bound, is a class
   which C++ constructs. (Until 2026-12-12 the place holder of the second stayed abstract, and the class was an
   abstract type of Ada: so was the painter of PoDoFo, which nothing made.) */

template <class T> struct Span { T* at; };      /* Of which the interface file names no instance. */

class Inked {
public:
  virtual ~Inked ()                           {}
  virtual int    first ()                     { return 1; }
  virtual void   sc (const Span<double>&) = 0;
  virtual void   SC (const Span<double>&) = 0;
  virtual int    last ()                      { return 3; }
};

class Penned final : public Inked {
public:
  int strokes;
  Penned () : strokes (0)                     {}
  virtual void   sc (const Span<double>&)     { strokes += 1; }
  virtual void   SC (const Span<double>&)     { strokes += 10; }
  virtual int    extra ()                     { return 5; }
};

inline int last_of_inked   (Inked*  i)        { return i->last (); }
inline int extra_of_penned (Penned* p)        { return p->extra (); }
inline void stroke_twice   (Inked*  i)        { Span<double> s = { 0 };   i->sc (s);   i->SC (s); }


/* A virtual function which is not handed on (an operator with no name, or one which is ignored) and which overrides
   a function of a base. Where that base is the parent of the Ada type, it has the place of the function which it
   overrides, whatever the access of either; where it is the second base, it has a place of its own among those of
   its class. (Until 2026-12-12 the core was asked whether it overrides, which says so of any base, and only where
   both are public: one which overrides a protected function was given a place too many, and one which overrides a
   function of the second base none, so that 'more' of each class below was called a place late, or early.) */

class Keyed {
public:
  virtual ~Keyed ()                           {}
  virtual int    first ()                     { return 1; }
protected:
  virtual int    operator* (int by) const     { return by; }
  virtual int    turned (int by) const        { return by; }
public:
  virtual int    last ()                      { return 3; }
  int            times (int by) const         { return *this * by; }
  int            turn (int by) const          { return turned (by); }
};

class Latched : public Keyed {
protected:
  virtual int    operator* (int by) const     { return 2 * by; }      /* Protected, as the one which it overrides. */
public:
  virtual int    more ()                      { return 4; }
};

class Bolted : public Keyed {
public:
  virtual int    operator* (int by) const     { return 3 * by; }      /* Public, where the one which it overrides is not. */
  virtual int    turned (int by) const        { return 4 * by; }      /* Ignored. */
  virtual int    more ()                      { return 4; }
};

class Sided {
public:
  virtual ~Sided ()                           {}
  virtual int    flank ()                     { return 7; }
  virtual int    operator- (int less) const   { return 70 - less; }
};

class Hinged : public Keyed, public Sided {
public:
  virtual int    flank ()                     { return 8; }           /* Ignored: of the second base. */
  virtual int    operator- (int less) const   { return 80 - less; }   /* Of the second base too. */
  virtual int    more ()                      { return 4; }
};

inline int more_of_latched (Latched* l)       { return l->more (); }
inline int more_of_bolted  (Bolted*  b)       { return b->more (); }
inline int more_of_hinged  (Hinged*  h)       { return h->more (); }
inline int times_of (Keyed* k, int by)        { return k->times (by); }
inline int turn_of  (Keyed* k, int by)        { return k->turn (by); }
inline int flank_of (Sided* s)                { return s->flank (); }
inline int taken_from (Sided* s, int less)    { return *s - less; }


/* A class which defines a pure virtual function that is bound, by one which the interface file ignores, is a class
   which C++ constructs, and is no abstract type of Ada. The function is overridden there by one which imports what
   the pure function is given in the wrapper, the virtual call, and so calls the definition of the class. (Until
   2026-12-12 nothing overrode it, and the class was an abstract type, of which Ada could declare no object.) */

class Gauged {
public:
  virtual ~Gauged ()                          {}
  virtual int    reading () = 0;
  virtual double ranged (double by, int times) const = 0;
  virtual int    steady ()                    { return 1; }
};

class Metered : public Gauged {
public:
  virtual int    reading ()                   { return 2; }                        /* Ignored. */
  virtual double ranged (double by, int times) const   { return by * times; }      /* Ignored. */
  virtual int    ticks ()                     { return 3; }
};

class Halfway : public Gauged {                 /* Which defines neither, and is abstract. */
public:
  virtual int    half ()                      { return 6; }
};

class Finished : public Halfway {
public:
  virtual int    reading ()                   { return 7; }                        /* Ignored. */
  virtual double ranged (double by, int times) const   { return by + times; }      /* Ignored. */
  virtual int    done ()                      { return 8; }
};

inline int    reading_of (Gauged*   g)        { return g->reading (); }
inline double ranged_of  (Gauged*   g)        { return g->ranged (2.0, 3); }
inline int    ticks_of   (Metered*  m)        { return m->ticks (); }
inline int    done_of    (Finished* f)        { return f->done (); }


/* A class which has the definition of a pure virtual function of a virtual base from its second base, as 'E' of
   upstream's 'abstract_virtual' has, is a class which C++ constructs. Its parent, the first base, leaves the function
   undefined, so its type of Ada is given the function, which makes the virtual call. (Until 2026-12-12 it was an
   abstract type of Ada.) */

class Stemmed {
public:
  virtual ~Stemmed ()                         {}
  virtual int    sap () = 0;
  virtual int    stem ()                      { return 1; }
};

class Grafted : public virtual Stemmed {
public:
  int            sap ()                       { return 5; }
  virtual int    graft ()                     { return 2; }
};

class Budded : public virtual Stemmed {
public:
  virtual int    bud ()                       { return 3; }
protected:
  Budded ()                                   {}
};

class Twined : public Budded, public Grafted {
public:
  Twined ()                                   {}
  virtual int    twine ()                     { return 4; }
};

inline int sap_of   (Stemmed* s)              { return s->sap (); }
inline int twine_of (Twined*  t)              { return t->twine (); }


/* A class whose base has a pure virtual destructor, and whose own destructor is ignored, is a class which C++
   constructs: the places of its destructor are held, as they are where no base has a virtual destructor. (Until
   2026-12-12 they were not, and the class was an abstract type of Ada.) */

inline int closings (int more)                { static int made = 0;   made += more;   return made; }

class Ended {
public:
  virtual ~Ended () = 0;
  virtual int    first ()                     { return 1; }
};

inline Ended::~Ended ()                       {}

class Closed : public Ended {
public:
  virtual ~Closed ()                          { closings (1); }       /* Ignored. */
  virtual int    more ()                      { return 4; }
};

inline int more_of_closed (Closed* c)         { return c->more (); }


/* A class which C++ takes for an abstract one is an abstract type of Ada, whatever is bound of it. (Until 2026-12-12 it
   was one only where it had an abstract function of Ada: a class whose pure functions have place holders which are not
   abstract was a type which a program could declare an object of, whose pure function ended the program.) The compiler
   is asked of each class of the case, after the tester ('./check_calls'). The classes which define such a function are
   no abstract types, and are made and called here. */

class Sounded {                               /* Its one pure function is an overload which Ada cannot tell from another. */
public:
  virtual ~Sounded ()                         {}
  virtual int    fathoms () const             { return 1; }
  virtual int    fathoms () = 0;
  virtual int    cord ()                      { return 3; }
};

class Plumbed : public Sounded {
public:
  virtual int    fathoms ()                   { return 2; }
  virtual int    lead ()                      { return 4; }
};

class Charted : public Sounded {              /* Abstract still, as it defines nothing. */
public:
  virtual int    chart ()                     { return 5; }
};

class Fathomed : public Charted {
public:
  virtual int    fathoms ()                   { return 6; }
};

inline int fathoms_of (Sounded* s)            { return s->fathoms (); }
inline int lead_of    (Plumbed* p)            { return p->lead (); }

class Scribed {                               /* Its one pure function is private. */
public:
  virtual ~Scribed ()                         {}
  int            scribe ()                    { return do_scribe (); }
  virtual int    margin ()                    { return 3; }
private:
  virtual int    do_scribe () = 0;
};

class Etched : public Scribed {
public:
  virtual int    burr ()                      { return 4; }
private:
  virtual int    do_scribe ()                 { return 7; }
};

inline int scribe_of (Scribed* s)             { return s->scribe (); }

class Tuned {                                 /* Its one pure function differs from another by its case alone. */
public:
  virtual ~Tuned ()                           {}
  virtual int    pitch ()                     { return 1; }
  virtual int    Pitch () = 0;
};

class Tempered : public Tuned {
public:
  virtual int    Pitch ()                     { return 2; }
  virtual int    temper ()                    { return 3; }
};

inline int upper_pitch_of (Tuned* t)          { return t->Pitch (); }


/* A class whose definition of a pure function the interface file does not show is taken for an abstract one by the
   core, which says that it 'might be abstract'. One which the interface file says to be none ('notabstract') is no
   abstract type of Ada, and has the function, which makes the virtual call. (Until 2026-12-12 it was abstract.) */

class Hollowed {
public:
  virtual ~Hollowed ()                        {}
  virtual int    fill () = 0;
  virtual int    rim ()                       { return 1; }
};

class Brimmed : public Hollowed {
public:
  Brimmed ()                                  {}
#ifndef SWIG
  int            fill ()                      { return 9; }
#endif
  virtual int    brim ()                      { return 2; }
};

inline int fill_of (Hollowed* h)              { return h->fill (); }


/* A class which defines a pure function that is declared with a default argument is no abstract class. The core makes
   a form of fewer arguments for a default argument, and listed it among the pure functions of the class, where the
   class which defines the function of all its arguments does not define it: such a class was taken for an abstract
   one. (Until 2026-12-12; the wrapper of one which is 'final' did not compile, as the class which stands for an
   abstract one was derived from it.) So it is of an instance of a template. */

class Posted {
public:
  virtual ~Posted ()                          {}
  virtual int    post (int piece, unsigned grade = 3) = 0;
  virtual int    tray ()                      { return 1; }
};

class Sorted final : public Posted {
public:
  int            post (int piece, unsigned grade) override   { return piece + int (grade); }
  virtual int    bin ()                       { return 2; }
};

inline int post_of (Posted* p)                { return p->post (4); }

template <class T> class Relayed {
public:
  virtual ~Relayed ()                         {}
  virtual T      relay (T by, int times = 2) = 0;
};

#ifdef SWIG
%template (Relayed_int) Relayed<int>;
#endif

class Carried : public Relayed<int> {
public:
  int            relay (int by, int times) override          { return by * times; }
};

inline int relay_of (Relayed<int>* r)         { return r->relay (4); }


/* A function which is no primitive of the type of its class is a function of the class-wide type, and Ada cannot tell
   a call of it from a call of a primitive which the type inherits, where the two have one name, as Ada reads it, and
   the same parameters. One which differs so by its case alone is prefixed. (Until 2026-12-12 it kept its name, and
   GNAT refused a call of either by it, as ambiguous.) 'Tempered', above, has one: its 'Pitch' is 'the_Pitch', beside
   the 'pitch' which it inherits. */

class Retuned : public Tempered {             /* Which defines both: its 'pitch' overrides the primitive. (It was left out.) */
public:
  virtual int    Pitch ()                     { return 4; }
  virtual int    pitch ()                     { return 5; }
};

inline int lower_pitch_of (Tuned* t)          { return t->pitch (); }

class Girded {
public:
  virtual ~Girded ()                          {}
  virtual int    girth ()                     { return 1; }
};

class Belted : public Girded {                /* A function which is not virtual, and one with no object, of the name of a virtual one. */
public:
  int            Girth ()                     { return 2; }
  static int     GIRTH ()                     { return 3; }
};

inline int girth_of (Girded* g)               { return g->girth (); }


/* A function which hides a virtual one that its class inherits, and does not override it, has the very name of the
   primitive and its parameters, and is prefixed likewise: one which differs by 'const', and one which the interface
   file adds to the class. (Until 2026-12-18 it kept its name, and GNAT refused a call of either as ambiguous. A
   function of a class below, which overrides the virtual one past the one which hides it, was taken to override
   that one, which it does not.) */

class Probed {
public:
  virtual ~Probed ()                          {}
  virtual int    probe ()                     { return 1; }
  virtual int    reach ()                     { return 10; }
};

class Masked : public Probed {                /* Whose 'probe' is constant: another function, which hides that of the base. */
public:
  int            probe () const               { return 2; }
};

class Unmasked : public Masked {              /* Which overrides the virtual one, past the function which hides it. */
public:
  int            probe () override            { return 3; }
};

class Spanned : public Probed {               /* To which the interface file adds a 'reach'. */
public:
  int            width;
  Spanned () : width (4)                      {}
};

inline int probe_of (Probed* p)               { return p->probe (); }
inline int reach_of (Probed* p)               { return p->reach (); }


/* The destructor of a class is virtual where that of a base class is, whatever the class declares and whatever the
   access of its own. A class whose destructor is not handed on (it is not public, or is ignored) has the two places
   which its type inherits, and the destructor of a class below it overrides them. (Until 2026-12-12 that one was
   taken for a destructor which is not virtual, as its base was not noted to have a virtual one: it was two procedures
   of the class-wide type beside the two which the type inherits, and GNAT refused a call of either as ambiguous, so
   an object of the class was not destructed by name, and had no guard.) */

inline int cast_off (int which, int more)     { static int made [5] = {0, 0, 0, 0, 0};   made [which] += more;   return made [which]; }

class Anchored {
public:
  virtual ~Anchored ()                        { cast_off (0, 1); }
  virtual int    anchor ()                    { return 1; }
};

class Moored : public Anchored {              /* Its destructor is not public, and is not declared virtual. */
public:
  virtual int    moor ()                      { return 2; }
protected:
  Moored ()                                   {}
  ~Moored ()                                  { cast_off (1, 1); }
};

class Berthed : public Moored {               /* Whose destructor overrides the places which its type inherits. */
public:
  Berthed ()                                  {}
  ~Berthed ()                                 { cast_off (2, 1); }
  virtual int    berth ()                     { return 3; }
};

class Docked : public Berthed {               /* One further below, whose destructor is the compiler's. */
public:
  virtual int    dock ()                      { return 4; }
};

class Lashed : public Anchored {              /* Its destructor is ignored. */
public:
  ~Lashed ()                                  { cast_off (3, 1); }
  virtual int    lash ()                      { return 5; }
};

class Towed : public Lashed {
public:
  ~Towed ()                                   { cast_off (4, 1); }
  virtual int    tow ()                       { return 6; }
};

inline void     scuttle (Anchored* a)         { delete a; }
inline Berthed* new_berthed ()                { return new Berthed; }


/* A destructor is virtual where that of any base class is. Where the parent of the Ada type has none, it has two
   places of its own among the functions of its class, in the order of their declaration, and after them where the
   class declares none: whether or not it is handed on. (Until 2026-12-12 the places were held of a destructor which
   is declared virtual alone. One which is not public, or is ignored, and is virtual by a second base or by a virtual
   one, had none: each virtual function which a class below adds was called two places early, which gave a number
   that is no result of the function, or ended the program.) */

inline int sunk (int more)                    { static int count = 0;   count += more;   return count; }

class Keeled {                                /* The parent of each type below: it has no destructor of its own. */
public:
  virtual int    keel ()                      { return 1; }
};

class Rigged {                                /* The second base, whose destructor is virtual. */
public:
  virtual ~Rigged ()                          { sunk (1); }
  virtual int    rig ()                       { return 2; }
};

class Decked : public Keeled, public Rigged { /* Its destructor is not public, and is not declared virtual. */
public:
  Decked ()                                   {}
  virtual int    deck ()                      { return 3; }
protected:
  ~Decked ()                                  {}
};

class Hulled : public Decked {
public:
  Hulled ()                                   {}
  ~Hulled ()                                  {}
  virtual int    hull ()                      { return 4; }
};

class Planked : public Keeled, public Rigged {   /* Its destructor is ignored, and is declared ahead of its function. */
public:
  ~Planked ()                                 {}
  virtual int    plank ()                     { return 5; }
};

class Caulked : public Planked {
public:
  ~Caulked ()                                 {}
  virtual int    caulk ()                     { return 6; }
};

class Ribbed : public Keeled, public Rigged { /* It declares none, and is given none ('%nodefaultdtor'). */
public:
  virtual int    rib ()                       { return 7; }
};

class Braced : public Ribbed {
public:
  ~Braced ()                                  {}
  virtual int    brace ()                     { return 8; }
};

class Ballasted {                             /* A virtual base which is not nearly empty: a class below has no parent. */
public:
  Ballasted () : ballast (3)                  {}
  virtual ~Ballasted ()                       { sunk (1); }
  int            ballast;
};

class Stowed : public virtual Ballasted {     /* Its destructor is virtual by a virtual base, and is not public. */
public:
  Stowed ()                                   {}
  virtual int    stow ()                      { return 9; }
protected:
  ~Stowed ()                                  {}
};

class Heeled : public Stowed {
public:
  Heeled ()                                   {}
  ~Heeled ()                                  {}
  virtual int    heel ()                      { return 10; }
};


/* A function which overrides a virtual one of a base class that the interface file ignores is virtual, declared so
   or not, and overrides the place which its type inherits: the core passes such a base over where it notes what
   overrides, and the base is bound for its shape all the same. (Until 2026-12-17 one which is not declared virtual
   was a function of the class-wide type beside the primitive of its name, so that GNAT refused a call of either as
   ambiguous, and a call of it for an object of a class below was not dispatched. One which is declared virtual, and
   which Ada cannot tell from another of its name, was given a place of its own, so that each virtual function after
   it was one place late, which ended the program.) */

class Screened {                              /* Ignored. */
public:
  virtual ~Screened ()                        {}
  virtual int    sift ()                      { return 1; }
  virtual int    strain () const              { return 2; }
  virtual int    strain ()                    { return 3; }
};

class Riddled : public Screened {             /* 'sift' is not declared virtual. Ada cannot tell its second 'strain' from the first. */
public:
  int            sift ()                      { return 4; }
  virtual int    strain () const              { return 5; }
  virtual int    strain ()                    { return 6; }
  virtual int    mesh ()                      { return 7; }
};

class Meshed : public Riddled {               /* Which overrides in turn. */
public:
  int            sift ()                      { return 8; }
  virtual int    weave ()                     { return 9; }
};

inline int sift_of (Riddled* r)               { return r->sift (); }

class Warped {
public:
  virtual ~Warped ()                          {}
  virtual int    warp ()                      { return 1; }
};

class Wefted {                                /* Ignored: the second base of the class below. */
public:
  virtual ~Wefted ()                          {}
  virtual int    weft ()                      { return 2; }
};

class Woven : public Warped, public Wefted {  /* Its 'weft' has a place of its own, as one of a second base has. */
public:
  int            weft ()                      { return 3; }
  virtual int    cloth ()                     { return 4; }
};

class Felted : public Woven {
public:
  int            weft ()                      { return 5; }
  virtual int    felt ()                      { return 6; }
};

class Carded {                                /* Ignored. */
public:
  virtual ~Carded ()                          {}
  virtual int    card ()                      { return 1; }
};

class Combed : public Carded {                /* Ignored too: its 'card' overrides that of an ignored base. */
public:
  int            card ()                      { return 2; }
  virtual int    comb ()                      { return 3; }
};

class Spun : public Combed {
public:
  int            card ()                      { return 4; }
  int            comb ()                      { return 5; }
  virtual int    spin ()                      { return 6; }
};


/* The class which an object is of makes each of its virtual bases itself, whatever the classes between do: a class
   below one whose virtual base cannot be made with no argument has no default constructor, though its own base has
   one. (Until 2026-12-18 the bases which a class names were asked, and no other: 'Shoot', 'Twig', 'Potted' and
   'Forked' were each given a constructor which the wrapper could not call.) A class below, which names the virtual
   base in a constructor of its own, is made as that says, and so is one whose virtual base can be made with no
   argument: by the class itself, and not by the class between. */

struct Seeded                   { Seeded (int v) : seed (v) {}   virtual ~Seeded () {}   virtual int grown () { return seed; }   int seed; };
struct Sprout  : virtual Seeded { Sprout () : Seeded (3), sprout (1) {}   int sprout; };
struct Shoot   : Sprout         { int shoot; };                    /* No default constructor: 'Seeded' takes an argument. */
struct Twig    : Shoot          { int twig; };                     /* Nor has this, two classes below, */
struct Potted                   { Shoot held; };                   /* nor a class which holds one. */
struct Planted : Sprout         { Planted () : Seeded (5), planted (2) {}   int grown () { return seed * 10 + planted; }   int planted; };
struct Limb_a  : virtual Seeded { Limb_a () : Seeded (1) {}   int a; };
struct Limb_b  : virtual Seeded { Limb_b () : Seeded (2) {}   int b; };
struct Forked  : Limb_a, Limb_b { int forked; };                   /* None, by either base. */

struct Bulbed                   { Bulbed (int v = 7) : bulb (v) {}   virtual ~Bulbed () {}   virtual int depth () { return bulb; }   int bulb; };
struct Stalked : virtual Bulbed { Stalked () : Bulbed (4), stalk (1) {}   int stalk; };
struct Bloomed : Stalked        { int depth () { return bulb * 10 + bloom; }   int bloom = 6; };     /* 'Bulbed' is made by 'Bloomed', with no argument: 7, not 4. */

inline int               sprout_grown      (Sprout* s)                    { return s->grown (); }
inline int               planted_grown     (Planted* p)                   { return p->grown (); }
inline int               stalked_depth     (Stalked* s)                   { return s->depth (); }
inline int               bloomed_depth     (Bloomed* b)                   { return b->depth (); }


/* An abstract class which declares its copy constructor protected and leaves it to C++, as a base which is not to
   be copied by itself does ('Value (const Value&) = default;', of Exiv2): a class which is derived from it, in C++
   or in Ada, copies its parent by it. (Until 2026-12-18 the constructor was left out, with a warning that the class
   holds what cannot be copied, which it does not.) */

class Reading
{
public:
  Reading (int level) : level (level) {}
  virtual ~Reading () {}

  virtual int scaled () = 0;

  int level;

protected:
  Reading (const Reading&) = default;
};

inline int   scaled_of (Reading* r)   { return r->scaled (); }


/* Virtual functions which C++ has beside one of a base class, and which Ada would take for an override of that one: one
   whose name is another by its case alone, one which is constant where the other is not, and one whose parameter is of a
   type which is the same type of Ada. Each has a place of its own among those of its class, and a name of its own in Ada,
   by which a class below overrides it. (Until 2026-12-20 each was declared by its name: it had the place of the other, and
   each virtual function after it was called one place early. Until 2026-12-28 the two types were 'bool' and 'unsigned
   char', which were one in Ada: 'swig.bool' is a Boolean since, and such a pair is 'Flagged', below. Until 2026-12-29 they
   were 'wchar_t' and 'char16_t', which the tool had as one type and Ada has as two: 'owed (char16_t)' is a function of its
   own by its own name since, which Ada tells from the inherited one, and the pair is a 'double' and a '_Float64', which
   G++ has as a type of its own and which is a 'double' to Ada.) */

struct Paid                     { virtual ~Paid () {}   virtual int pay () { return 1; }   virtual int rate () const { return 2; }
                                  virtual int owed (wchar_t b) { return b ? 3 : 4; }   virtual int cost (double x) { return x > 0 ? 7 : 8; } };
struct Waged     : Paid         { virtual int Pay () { return 10; }                 /* Another case, */
                                  virtual int rate () { return 20; }                /* not constant, */
                                  virtual int owed (char16_t n) { return 30 + n; }          /* a type which Ada tells from 'wchar_t', by its own name, */
                                  virtual int cost (_Float64 n) { return 90 + (int) n; }    /* and a type which is a 'double' to Ada. */
                                  virtual int wage () { return 40; } };
struct Salaried  : Waged        { int Pay () { return 11; }   int rate () { return 21; }   int owed (wchar_t b) { return b ? 5 : 6; }
                                  int cost (_Float64 n) { return 190 + (int) n; }
                                  virtual int salary () { return 50; } };
struct Due       : Paid         { virtual int Pay () = 0;   virtual int due () { return 60 + Pay (); } };          /* One which is pure, */
struct Met       : Due          { int Pay () { return 5; }   virtual int met () { return 70; } };                  /* and what defines it. */
struct Tipped    : Paid         { protected: virtual int tip () { return 80; }   public: virtual int tips () { return tip (); } };
struct Rounded   : Tipped       { protected: int tip () { return 81; }   public: virtual int round () { return 82; } };     /* An override which is protected. */
struct Wrecked                  { Wrecked () : wrecks (0) {}   virtual ~Wrecked () {}   virtual void destruct () { ++wrecks; }     /* The name which the binding gives a destructor. */
                                  virtual int wreck () { return 90 + wrecks; }   int wrecks; };
struct Salvaged  : Wrecked      { void destruct () { wrecks += 2; }   virtual int salvage () { return 95; } };

inline int               paid_pay          (Paid* p)                      { return p->pay (); }
inline int               waged_Pay         (Waged* w)                     { return w->Pay (); }
inline int               waged_wage        (Waged* w)                     { return w->wage (); }
inline int               wrecked_by        (Wrecked* w)                   { w->destruct ();   return w->wreck (); }


/* A virtual function which takes a 'bool' beside one of its name which takes an 'unsigned char': Ada tells the two apart, as
   'swig.bool' is a Boolean. Each is a primitive of the one name, at its own place, and a class below overrides either.
   (Until 2026-12-28 'swig.bool' was a number of the type of an 'unsigned char': the later of the two was left out, with a
   warning, and a place holder held its place.) */

struct Flagged                  { virtual ~Flagged () {}   virtual int mark (bool b) { return b ? 1 : 2; }   virtual int mark (unsigned char n) { return 10 + n; }
                                  virtual int marked () { return 3; } };
struct Reflagged : Flagged      { int mark (unsigned char n) { return 20 + n; }   virtual int remarked () { return 4; } };

inline int               flagged_marks     (Flagged* f)                   { return 1000 * f->mark (true) + 100 * f->mark (false) + f->mark ((unsigned char) 5); }


/* A virtual function which follows, in its own class, another of its name but for the case: it is a primitive of a name and a
   place of its own too, and what a class below declares overrides it. (Until 2026-12-20 it had a place holder, and what
   overrides it was no primitive. Where Ada can tell the two apart, by their results, or as the first is private and so is not
   bound, the function below was no primitive all the same: a call of the 'peek' which 'Gaze' inherits reached that of
   'Glance'. One whose parameter the two classes name otherwise was left out.) */

typedef int weight_t;

struct Glance                   { Glance () : peeks (0) {}   virtual ~Glance () {}   int Peek () { return peeks; }   virtual void peek () { ++peeks; }
                                  virtual int seen () { return 10 + peeks; }   int peeks; };
struct Gaze      : Glance       { void peek () { peeks += 5; }   virtual int gazed () { return 20; } };
struct Muted                    { virtual ~Muted () {}   private: int Tone () { return 1; }   public: virtual int tone () { return Tone () + 1; }   virtual int hum () { return 3; } };
struct Loud      : Muted        { int tone () { return 4; }   virtual int boom () { return 5; } };
struct Weighty                  { virtual ~Weighty () {}   int Weigh (weight_t n) { return n; }   virtual int weigh (int n) { return 10 * n; }   virtual int mass () { return 6; } };
struct Heavy     : Weighty      { int weigh (int n) { return 100 * n; }   virtual int bulk () { return 7; } };


/* A class may override a function by one which its package does not declare: one which is private, or which the interface
   file ignores. Ada inherits the function of the base, and a call of it with no dispatching reaches the one which overrides
   it, as the package overrides it in its private part. (Until 2026-12-20 such a call reached the function of the base, with
   nothing said, and one of a private definition of a pure function did not link.) */

#ifndef SWIG
struct Ember;
#endif

struct Flame                    { virtual ~Flame () {}   virtual int hue () { return 7; } };
struct Lantern                  { virtual ~Lantern () {}   virtual int glow () { return 1; }   virtual int glow (int n) const { return n; }
                                  virtual int spread (int a, int b = 2) { return a + b; }   virtual Flame *lit () { return &flame; }
                                  virtual int wick () { return 10; }   Flame flame; };
struct Shaded    : Lantern      { virtual int shade () { return 20; }                     /* Private, the overload which is constant too, */
                                  private: int glow () { return 2; }   int glow (int n) const { return 10 * n; } };
struct Dimmed    : Shaded       { virtual int dim () { return 30; } };                    /* inherited further below, */
struct Hooded    : Lantern      { int glow () { return 3; }   int spread (int a, int b) { return 10 * (a + b); }   virtual int hood () { return 40; } };     /* ignored, */
struct Capped    : Hooded       { int glow () { return 9; } };                            /* as that of a class below is with it, */
struct Relit     : Hooded       { int glow () { return 4; } };                            /* unless it is shown again. */
struct Snuffed   : Lantern      { int glow () = 0;   virtual int snuff () { return 50; } };    /* Pure again, and ignored. */
struct Rekindled : Snuffed      { int glow () { return 5; } };
struct Hearth                   { virtual ~Hearth () {}   virtual int warm () = 0;   virtual int soot () { return 60; } };
struct Stoked    : Hearth       { private: int warm () { return 6; } };                   /* The definition of a pure one. */
#ifndef SWIG
struct Ember     : Flame        { int hue () { return 8; } };
#endif
struct Smoky     : Lantern      { Ember *lit () { return &ember (); }   static Ember &ember () { static Ember it;   return it; } };     /* It returns a class which is not known here. */

#ifdef SWIG
struct Unnamed_one : Lantern    { int glow ();   virtual int ash () { return 70; } };     /* Ignored, and the wrapper must not name it: */
#else
struct Unnamed_one : Lantern    { __attribute__ ((error ("the wrapper calls an ignored function by its name"))) int glow () { return 12; }
                                  virtual int ash () { return 70; } };                    /* a library may not export it. */
#endif

inline int               lantern_glow      (Lantern* l)                  { return l->glow (); }


/* An abstract class whose base is an instance of a template which no '%template' names. The base has a pure function of its own, of
   which the tool knows nothing, so the concrete class of the wrapper, which defines the pure functions of the class, is abstract too.
   No constructor of the class is bound, as its layout is not known, so the wrapper has no such class. (Until 2026-12-20 it had one,
   for no use, and did not compile.) */

template <class T> struct Orphaned       { virtual ~Orphaned () {}   virtual int orphans () = 0; };
struct Destination  : Orphaned<Destination>   { virtual int start (int at) = 0;   int twice (int n) { return 2 * n; } };
#ifndef SWIG
struct Arrival      : Destination        { int orphans () { return 1; }   int start (int at) { return at + 3; } };
#endif

inline Destination *a_destination    ()  { static Arrival it;   return &it; }


/* An abstract class whose pure functions take and return what the interface does not show, each named as the header names it, within its
   namespace. The concrete class of the wrapper, which stands in no namespace, defines those functions too. (Until 2026-12-21 it named
   each such type as the header does, and the wrapper did not compile. Found by gRPC.) */

#ifndef SWIG
namespace plugs { namespace inner { struct Scope { int n; };   enum class Kind { few, many };   template <class T> struct Box { T t; }; }
                  struct Plain { int p; }; }
#endif

namespace plugs
{
   struct Plugin  { virtual ~Plugin () {}
                    virtual int          enabled (const inner::Scope &scope) const = 0;
                    virtual inner::Scope widened (Plain *by, inner::Kind kind) = 0;
                    virtual const Plain *listed  (inner::Box<inner::Scope> (&all) [2], void (*told) (const inner::Scope &, Plain)) const = 0;
                    virtual int          after   (int v) = 0;     /* Whose place is the fourth of them. */
                    int                  twice   (int v) { return 2 * after (v); } };
#ifndef SWIG
   struct Plugged : Plugin
                  { int          enabled (const inner::Scope &scope) const { return scope.n; }
                    inner::Scope widened (Plain *by, inner::Kind)          { return inner::Scope {by->p}; }
                    const Plain *listed  (inner::Box<inner::Scope> (&) [2], void (*) (const inner::Scope &, Plain)) const { return nullptr; }
                    int          after   (int v)                           { return v + 4; } };
#endif

   inline Plugin *a_plugin ()  { static Plugged it;   return &it; }
}
