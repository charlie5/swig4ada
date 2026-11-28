/* A class which is used through a smart pointer. */

class Engine {
public:
  int power;
  static int alive;

  Engine (int p) : power (p)   { alive++; }
  ~Engine ()                   { alive--; }

  int  get_power ()            { return power; }
  void boost (int amount)      { power += amount; }
  int  scaled (int factor)     { return power * factor; }
};

/* A pointer which owns its engine, and counts the pointers which share it. */
class EnginePtr {
  Engine* engine;
  int*    count;
public:
  EnginePtr (int power)          : engine (new Engine (power)), count (new int (1))  {}
  EnginePtr (const EnginePtr& o) : engine (o.engine), count (o.count)                { ++*count; }
  ~EnginePtr ()                  { if (--*count == 0) { delete engine;  delete count; } }

  Engine* operator-> ()          { return engine; }
  int     use_count ()           { return *count; }
};

inline int       engines_alive ()               { return Engine::alive; }
inline int       power_of      (EnginePtr p)    { return p->get_power (); }     // the pointer is passed by value
inline EnginePtr make_engine   (int power)      { return EnginePtr (power); }   // and returned by value


/* Operators of the class which a smart pointer points to. The assignment which that class declares is reached through
   the pointer, as is a comparison, an instance of a template among them. An assignment which the class inherits is
   not: C++ hides it by that of the class itself, and it is left out with a warning. */

class Amount {
public:
  int v;
  Amount () : v (1) {}
  Amount& operator= (int other)                      { v = other;  return *this; }      /* Which a derived class hides. */
  template <class T> Amount& operator= (const T& t)  { v = (int) t;  return *this; }
  template <class T> bool operator== (T t) const     { return v == (int) t; }
  bool operator== (const Amount& other) const        { return v == other.v; }
};

class Price : public Amount {
public:
  Price& operator= (const Price& other)              { v = other.v + 100;  return *this; }   /* Its own. */
  int    value () const                              { return v; }
};

class PricePtr {
public:
  Price  held;
  Price* operator-> ()   { return &held; }
};

/* A class to which the interface file adds a member variable, and a smart pointer to it. The variable is no data
   member: it is read and set by functions which the interface file defines for the class, and which there are
   none of for the smart pointer. It is left out of the smart pointer with a warning, and is reached through the
   class. */

class Gauge {
public:
  int level;
  Gauge () : level (3) {}
};

class GaugePtr {
public:
  Gauge  held;
  Gauge* operator-> ()   { return &held; }
};
