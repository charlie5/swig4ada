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
