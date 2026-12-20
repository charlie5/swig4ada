/* A class which is used through a smart pointer. */

#include <memory>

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


/* A class with virtual functions, some of which the tool does not bind, or differ by case alone, or are private, and smart
   pointers to it. A function of the class which a smart pointer points to is no virtual function of the smart pointer, and
   has no place there: one with no virtual function of its own has no table, and the places of one which has are its own
   alone. A pure function is called through the pointer as any other is. */

class Crewman {
public:
  virtual ~Crewman () {}
  virtual int rank (int by) = 0;
  virtual int pay  ()                                { return 100; }
};

class Pilot : public Crewman {
public:
  int hours;
  Pilot (int h) : hours (h) {}
  virtual std::unique_ptr<Pilot> clone () const      { return std::unique_ptr<Pilot> (new Pilot (hours)); }    /* Of a type which is not shown. */
  virtual int rank (int by)                          { return hours * by; }
  virtual int skipped ()                             { return 1; }                                             /* Which the interface file ignores. */
  virtual int flown ()                               { return hours; }
  virtual int Flown ()                               { return 3; }                                             /* Which is 'the_Flown', beside 'flown'. */
private:
  virtual int secret ()                              { return 2; }
};

class PilotPtr {                                                                                               /* With no table. */
public:
  PilotPtr (Pilot* p) : mark (7), pilot (p) {}
  Pilot* operator-> ()                               { return pilot; }
  int    marked ()                                   { return mark; }
private:
  unsigned char mark;
  Pilot*        pilot;
};

class CrewmanPtr {
public:
  CrewmanPtr (Crewman* c) : crewman (c) {}
  Crewman* operator-> ()                             { return crewman; }
private:
  Crewman* crewman;
};

class WatchedPtr {                                                                                             /* With a table of its own. */
public:
  WatchedPtr (Pilot* p) : pilot (p) {}
  virtual ~WatchedPtr () {}
  Pilot* operator-> ()                               { return pilot; }
  virtual int watches ()                             { return 10; }
  virtual int hidden  ()                             { return 11; }                                            /* Which the interface file ignores. */
  virtual int watched ()                             { return 12; }
private:
  Pilot* pilot;
};

class LoggedPtr : public WatchedPtr {                                                                          /* Whose places follow those. */
public:
  LoggedPtr (Pilot* p) : WatchedPtr (p) {}
  virtual int watched ()                             { return 13; }
  virtual int logged  ()                             { return 14; }
  virtual int closed  ()                             { return 15; }
};

/* A smart pointer which has a base class. (Until 2026-12-20 it was given no function of the class which it points to that
   overrides another there, as it was sought among those of the base class of the smart pointer.) */

class Holder {
public:
  virtual ~Holder () {}
  virtual int held ()                                { return 16; }
};

class HeldPtr : public Holder {
  Pilot* p;
public:
  HeldPtr (Pilot* p) : p (p) {}
  Pilot* operator-> ()                               { return p; }
  virtual int own ()                                 { return 17; }
};

inline int size_of_pilot_ptr ()                      { return (int) sizeof (PilotPtr); }
