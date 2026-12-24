/* Declarations which are nested in a class. */

class Engine {
public:
  enum State { Off, Idle = 3, Running };

  typedef int   Speed;
  typedef State Mode;

  static const int Cylinders = 4;

  /* The structure needs the package of the class, for the enumeration, and the class that of the structure, for 'read'. */
  struct Reading {
    Speed speed;
    State state;
  };

  class Gauge {
  public:
    int value;
    Gauge () : value (50)         {}
    int doubled ()                { return value * 2; }
  };

  State   state;
  Speed   speed;
  Gauge   gauge;
  Reading last;                   /* The class holds the structure, which holds an enumeration of the class. */
  union { int raw;  float scaled; }  sensor;      /* A member whose type has no name, where nested classes are flattened. */
  struct { short low;  short high; } range_of;

  Engine () : state (Off), speed (0)   { sensor.raw = 77;  range_of.low = -5;  range_of.high = 5; }

  int     span ()                 { return range_of.high - range_of.low + sensor.raw; }

  void    start ()                { state = Idle; }
  void    run (Speed s)           { state = Running;  speed = s; }
  Mode    mode ()                 { return state; }
  Reading read ()                 { Reading r;  r.speed = speed;  r.state = state;  last = r;  return r; }
  Gauge*  get_gauge ()            { return &gauge; }
};

inline int  as_number (Engine::State s)     { return (int) s; }
inline int  reading_total (Engine::Reading r)  { return r.speed + (int) r.state; }
inline int  gauge_value (Engine::Gauge* g)  { return g->value; }

/* A second class has a nested class of the same name as that of the first, which cannot be the same package. */

class Pump {
public:
  struct Gauge { double pressure;  Gauge () : pressure (2.5) {} };

  Gauge gauge;
  Gauge read_gauge ()            { return gauge; }
};

inline double pressure_of (Pump::Gauge* g)   { return g->pressure; }

/* Nested declarations which are private, and are the types of members: an enumeration, and a structure which a member
   of an anonymous union names by its plain name. The core binds neither, and the records lost those members. */

class Lexeme {
public:
  Lexeme () : kind (word), length (3) {}
  int  size () const    { return length; }
  int  kind_of () const { return (int) kind; }
  void make_number ()   { kind = number; }
private:
  enum Kind { word, number, symbol };
  Kind kind;
  int  length;
};

class Holder {
public:
  Holder () : count (9) { storage.policy = 4;  storage.length = 6; }
  int policy () const { return (int) storage.policy; }
  int count_of () const { return count; }
private:
  struct Storage { unsigned policy; unsigned length; };
  union {
    Storage  storage;
    unsigned index;
  };
  int count;
};

inline int size_of_lexeme ()   { return sizeof (Lexeme); }
inline int size_of_holder ()   { return sizeof (Holder); }


/* A nested class which is not public, and is derived from a class with virtual functions: it is bound for its shape,
   which its base class is part of. And a private nested structure which is written on one line, whose members are
   storage, in the order of their declaration. */

class Gate {
public:
  double width;
  Gate () : width (3.0) {}
  virtual ~Gate () {}
  virtual int kind () { return 1; }
};

class Castle {
protected:
  class Portcullis : public Gate { public: int bars;  Portcullis () : bars (7) {}  virtual int kind () { return 2; } };
  Portcullis entry;
private:
  struct Stores { char grain; double water; char salt; int arrows; };
  Stores stores;
public:
  int towers;
  Castle () : towers (4) { stores.grain = 'g';  stores.water = 1.5;  stores.salt = 's';  stores.arrows = 60; }
  virtual ~Castle () {}
  Gate* gate ()       { return &entry; }
  int   bars () const { return entry.bars; }

  static int size_of_portcullis ()   { return sizeof (Portcullis); }
};

/* A structure which is nested in a class and has a member of an enumeration of that class, to which a function of the
   class takes a pointer: the structure needs the whole of the class, so the class has a limited view of it. */
class Sorter {
public:
  enum Fault { None = 0, Unsorted, Empty };
  struct Report { Fault fault;   int examined; };

  int limit;
  Sorter () : limit (5) {}

  bool examine (int count, Report* report) const
  {
    report->fault    = (count == 0 ? Empty : count > limit ? Unsorted : None);
    report->examined = count;
    return report->fault == None;
  }
};

/* A conversion operator to a type which is written from the outermost scope ('operator ::Reading () const'), as
   FLAC++ has them. It is an operator, which is bound only where the interface file names it: the scanner of the core
   took none of the kind for one, and read a function which is named as the type is, whose wrapper did not compile. */

enum Reading { Cold = 0, Warm = 4 };

class Dial {
public:
  Dial (::Reading reading) : reading_ (reading) {}

  inline operator ::Reading () const   { return reading_; }
  int number () const                  { return (int) reading_; }
protected:
  ::Reading reading_;
};


/* Types which are declared outside any class by the names of types of a class. Each is a type of its own, and so is
   the one of the class: a typedef, an enumeration, a structure by the name of an enumeration, a typedef of an array
   and one of a pointer to a function. (A type of a class is known to the module by its name alone too, and kept that
   name where a type was declared by it afterwards: the second was not bound, and what named it was given the first.) */

class Gearbox {
public:
  typedef int Ratio;
  enum Gear  { Reverse = 10, Top = 20 };
  enum Shift { Manual = 1, Automatic = 2 };
  typedef int Teeth [4];
  typedef int (*Selector) (int);

  Ratio ratio;
  Gear  gear;
  Shift shift;
  Teeth teeth;

  Gearbox () : ratio (3), gear (Top), shift (Automatic)   { teeth [0] = 1;   teeth [1] = 2;   teeth [2] = 3;   teeth [3] = 4; }

  Ratio geared   (Ratio r)      { return r * ratio; }
  int   selected (Selector s)   { return s (ratio); }
};

typedef double Ratio;
enum Gear { Neutral = 0, Crawl = 4 };
struct Shift { double from;   double to; };
typedef double Teeth [2];
typedef double (*Selector) (double);

inline double            halve_it       (double d)                 { return d / 2; }
inline int               triple_it      (int i)                    { return 3 * i; }

inline double            halved_ratio   (Ratio r)                  { return r / 2; }
inline int               doubled_ratio  (Gearbox::Ratio r)         { return 2 * r; }
inline int               gear_number    (::Gear g)                 { return (int) g; }
inline ::Gear            crawling       ()                         { return Crawl; }
inline int               gearbox_gear   (Gearbox::Gear g)          { return (int) g; }
inline Gearbox::Gear     top_gear       ()                         { return Gearbox::Top; }
inline double            shift_sum      (Shift* s)                 { return s->from + s->to; }
inline Shift             shift_of       (double from, double to)   { Shift s = { from, to };   return s; }
inline int               gearbox_shift  (Gearbox::Shift s)         { return (int) s; }
inline double            teeth_sum      (Teeth t)                  { return t [0] + t [1]; }
inline int               gearbox_teeth  (Gearbox::Teeth t)         { return t [0] + t [1] + t [2] + t [3]; }
inline Selector          halver         ()                         { return halve_it; }
inline Gearbox::Selector tripler        ()                         { return triple_it; }
inline double            selected       (Selector s, double d)     { return s (d); }


/* The other order: the types of the class are declared after those of their names. */

typedef double Torque;
enum Fuel { Petrol = 1, Diesel = 2 };
typedef double Levels [2];

class Tank {
public:
  typedef int Torque;
  enum Fuel { Dry = 30, Brimming = 40 };
  typedef int Levels [3];

  Torque torque;
  Fuel   fuel;
  Levels levels;

  Tank () : torque (6), fuel (Brimming)   { levels [0] = 1;   levels [1] = 2;   levels [2] = 3; }
};

inline double halved_torque (::Torque t)       { return t / 2; }
inline int    tank_torque   (Tank::Torque t)   { return 2 * t; }
inline int    fuel_number   (::Fuel f)         { return (int) f; }
inline int    tank_fuel     (Tank::Fuel f)     { return (int) f; }
inline double levels_sum    (::Levels l)       { return l [0] + l [1]; }
inline int    tank_levels   (Tank::Levels l)   { return l [0] + l [1] + l [2]; }


/* A class which is used ahead of its definition, by the name of an enumeration of another class. */

class Pedal {
public:
  enum Clutch { Up = 5, Down = 6 };
  Clutch clutch;
  Pedal () : clutch (Down) {}
};

struct Clutch;

inline double clutch_sum   (Clutch* c);
inline int    pedal_clutch (Pedal::Clutch c)   { return (int) c; }

struct Clutch { double plate;   double spring; };

inline double clutch_sum   (Clutch* c)         { return c->plate + c->spring; }


/* A ring of three packages which closes through an enumeration: a class has functions which take a list of a structure
   that is nested in it, the list holds and takes the structure, and the structure has a member of an enumeration of the
   class ('SynchedEventList' of 'EventTimingCodesFrame', a 'TagLib::List' of its 'SynchedEvent', which has an
   'EventType'). The class has a limited view of the list. */

template <class T>
class Listing {
  T   items [4];
  int count;
public:
  Listing () : count (0) {}
  void     add  (const T& item)     { if (count < 4) items [count++] = item; }
  const T& item (int index) const   { return items [index]; }
  int      size () const            { return count; }
};

class Timeline {
public:
  enum Kind { Start = 1, Stop = 2 };
  struct Event { int time;   Kind kind; };
  typedef Listing<Event> Events;

  int offset;
  Timeline () : offset (5) {}

  void fill (Events* events) const
  {
    Event stop = { offset, Stop };
    events->add (stop);
  }

  int stops (const Events& events) const
  {
    int found = 0;
    for (int i = 0; i < events.size (); ++i)   if (events.item (i).kind == Stop) ++found;
    return found;
  }
};


/* Two classes which each declare typedefs of the same names. Those of the second are not made (the first has their
   names), and a typedef which names one of them is the type which that stands for: the enumeration of the second
   class, and its number. (Until 2026-12-18 such a typedef found nothing, as the core gives what it stands for with
   its keyword, 'enum Elm::fibre', and with 'const', where the model has the type by its name: it was a structure
   which is declared and not defined, with nothing said, and a function which took one took an address where C++
   passes a number.) */

class Oak
{
public:
  enum fibre { straight, spiral = 4 };

  typedef fibre cut_t;
  typedef int   rings_t;
};

class Elm
{
public:
  enum fibre { wavy = 2, crossed = 8 };

  typedef fibre cut_t;
  typedef long  rings_t;
  typedef cut_t sawn_t;

  sawn_t  sawn;
  rings_t rings;

  Elm () : sawn (crossed), rings (70)   {}
};

typedef Elm::cut_t          elm_cut_t;
typedef const Elm::rings_t  elm_rings_t;
typedef Elm::cut_t*         elm_cut_p;

inline int               elm_cut_of     (elm_cut_t c)             { return (int) c + 1; }
inline long              elm_rings_of   (elm_rings_t r)           { return r + 1; }
inline Elm::sawn_t       elm_sawn       (const Elm& e)            { return e.sawn; }
inline void              elm_turn       (elm_cut_p c)             { *c = (*c == Elm::wavy) ? Elm::crossed : Elm::wavy; }


/* Types which are declared within a nested structure that has no name: each is bound, named after the member which declares the
   structure, as two of one name may stand in two such structures. */

struct Watched
{
   struct { enum state_t { IDLE, BUSY = 4 } state;   typedef short count_t;   count_t count;   const count_t limit = 12; } now;
   struct { enum state_t { OFF, ON = 7 }    state;   long since; } before;
   struct { struct { typedef unsigned char grade_t;   grade_t grades [3];   enum { POOR, GOOD = 2 } mark; } inner;   int more; } outer;

   static struct { int low, high; } bounds;     // Held by no object.

   int after;
};

inline int state_now    (const Watched *w)   { return w->now.state; }
inline int state_before (const Watched *w)   { return w->before.state; }
inline int grade_of     (const Watched *w)   { return w->outer.inner.grades [2] * 10 + w->outer.inner.mark; }
inline int after_all    (const Watched *w)   { return w->after; }


/* An enumeration with no tag in a part of the class which is not public. */

class Kept_to_itself
{
   enum { RAW, COOKED = 3 } how;
   struct { enum { SLOW, FAST = 9 } speed;   int value; } inner;

public:
   int after;

   Kept_to_itself () : how (COOKED), after (5) { inner.speed = decltype (inner)::FAST;   inner.value = 1; }
   int told () const   { return how * 100 + inner.speed * 10 + inner.value; }
};


/* Classes with a name which nested classes with no name declare, and an array of a class with no name which holds another. */

struct Panel
{
   struct
   {
      struct Cell { int level;   enum Tone { DARK, LIGHT = 6 } tone;   Cell *next;   struct { char c;   double r; } parts; } first, rows [2];
      union  Word { int whole;   unsigned char bytes [4]; }                                                                  word;
      struct Leaf { struct Vein { short n; } veins [3]; };

      Leaf               leaf;
      const struct Cell *held;
   } now;

   struct { struct Cell { char c; } one; }                          before;        // Of the name of another.
   struct { struct { int a;   short b; } in;   int c; }             slots [2];

   int last;
};

inline int panel_first (const Panel *p)   { return p->now.first.level * 100 + p->now.first.tone * 10 + (int) p->now.first.parts.r; }
inline int panel_next  (const Panel *p)   { return p->now.first.next->level + p->now.held->level; }
inline int panel_rest  (const Panel *p)   { return p->now.word.bytes [0] * 100 + p->now.leaf.veins [2].n * 10 + p->last; }
inline int panel_slots (const Panel *p)   { return p->slots [1].in.a * 100 + p->slots [1].in.b * 10 + p->slots [1].c + p->before.one.c; }


class Panel_kept                                                                   // The wrapper may not name what is private here,
{
   struct { struct Inner { int n; } in; } own;

public:
   struct { struct Guard { Guard () : v (3) {}   int v; } one; } other;            // and one which is more than its members is left out.

   int after;

   Panel_kept () : after (5) { own.in.n = 4; }
   int told () const   { return own.in.n * 10 + other.one.v; }
};


/* Nested classes of one name, of two classes in two namespaces which the interface ignores (2026-12-25, boost hana's 'make_partial_t'
   and 'placeholder', each with a 'struct secret'): each is bound, the second named after the class which holds it, as it is where that
   class is bound. (The second kept its name, and the core ended the run: "'secret' is multiply defined".) */

namespace geo
{
   struct Hidden_a { struct secret { int a = 1; };   int a; };

   namespace d
   {
      struct Hidden_b { struct secret { int b = 2; };   int b; };
   }
}

inline int secret_of_a (const geo::Hidden_a::secret &s)      { return s.a; }
inline int secret_of_b (const geo::d::Hidden_b::secret &s)   { return s.b; }


/* An enumeration of a class which is declared in the top package, as the class leads back to it through what it holds, has its
   literals in the package of the class by a renaming of each, which is a function of that package. A member whose name is that
   of a literal but for its case is one name with it to Ada (2026-12-25, Qt 5's 'QMetaObject', with 'IndexOfMethod' of its 'Call'
   beside its 'indexOfMethod'): a function is a further form of the name, a static variable is prefixed, and a literal of the name
   of a type which the package of each class has ('Item', 'Pointer') is prefixed itself. (The function was imported by a pragma,
   which names the renaming too, and GNAT did not end on the spec, nor on a unit which had a limited view of it; the variable and
   the literal were declared beside what has their names.) */

class Catalogue
{
public:
   enum Call { InvokeMethod, IndexOfMethod, ReadProperty, Item, Pointer };

   struct Above
   {
      const Catalogue *direct;
      int metacall (Call c) const   { return (int) c + 100; }
   };

   Above superdata;
   int   added;

   Catalogue () : added (7)   { superdata.direct = this; }

   int        indexOfMethod (const char *method) const   { return method ? added + method [0] : -1; }
   static int invokeMethod  (int a)                      { return a * 2; }
   static int readProperty;
   Call       chosen (int which) const                   { return which == 0 ? Item : which == 1 ? Pointer : IndexOfMethod; }
};

int Catalogue::readProperty = 31;

class Registry                                           // So it is in a class with virtual functions,
{
public:
   enum Step { CreateInstance, ResetProperty };

   struct Over
   {
      const Registry *direct;
      int metacall (Step s) const   { return (int) s + 200; }
   };

   Over superdata;

   virtual ~Registry () {}

   virtual int createInstance (int a) const   { return a + 1; }      // of a virtual function,
   int         resetProperty  (int a) const   { return a + 2; }      // and of one which is none.
};

/* A literal of an enumeration whose values the compiler alone knows is a constant, which a function cannot have the name of,
   whatever its types: the function is prefixed, in the package which declares the enumeration, and in the package of its class,
   which has a renaming of each constant, where the enumeration is declared in the top package. (The function kept its name, and
   the spec did not compile.) */

constexpr int stock_base (int a)   { return a * 3; }

class Stock
{
public:
   enum Rank { Reorder = stock_base (2), Surplus };      // 6 and 7.

   struct Shelf
   {
      const Stock *direct;
      int ranked (Rank r) const   { return (int) r; }
   };

   Shelf shelf;

   int        reorder (int a) const   { return a + 10; }
   static int surplus;                                     // And so is a static member.
};

int Stock::surplus = 41;

class Depot
{
public:
   enum Grade { Scarce = stock_base (3), Ample };        // 9 and 10.

   int        scarce (int a) const     { return a + 20; }
   int        graded (Grade g) const   { return (int) g; }
   static int ample;
};

int Depot::ample = 43;
