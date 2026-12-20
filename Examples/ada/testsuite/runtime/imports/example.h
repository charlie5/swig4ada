/* The module which imports: it uses the types of the other module, and derives from one of its classes. */

#include "base.h"
#include "plain.h"

class Horse : public Animal {
public:
  Colour coat;
  Tag    tag;
  Horse (Colour c) : Animal (4), coat (c), tag (17)   {}
  virtual int speed ()        { return 60; }
  virtual int stride (const int& p)   { return p * 2; }     /* The parameter is written otherwise than in the base, and is the same. */
  virtual Horse* self ()      { return this; }              /* The result is of the derived class, which C++ allows. */
  Colour      get_coat ()     { return coat; }
};

/* A plain structure which is derived from one of the imported module. */
struct Vec3 : Vec { double z; };

inline void   fill3      (Vec3* v)           { v->x = 1.0;  v->y = 2.0;  v->z = 3.0; }
inline double sum3       (Vec3* v)           { return v->x + v->y + v->z; }

inline Vec    scaled     (Vec v, double k)   { Vec r;  r.x = v.x * k;  r.y = v.y * k;  return r; }
inline Colour brightest  (Colour a, Colour b)  { return a > b ? a : b; }
inline int    speed_of   (Animal* a)         { return a->speed (); }
inline int    id_of      (Tag t)             { return t.id; }
inline Tag    make_tag   (int id)            { return Tag (id); }

/* A class which is derived from a class of the imported module whose tail it uses: 'd' is at 5, not at 8. */
struct More : Odd {
  char d;
  More () : d ('z')   {}
};

inline int  size_of_more ()          { return (int) sizeof (More); }
inline char d_of         (More* m)   { return m->d; }
inline int  i_of         (More* m)   { return m->i; }

/* A structure with a member of a structure of the imported module, which has bit-fields. */
struct Panel {
  char  kind;
  Flags flags;
  int   after;
};

inline void fill_panel  (Panel* p)   { p->kind = 'p';  p->flags.ready = 1;  p->flags.level = 9;  p->flags.count = 44;  p->after = 55; }
inline int  after_of    (Panel* p)   { return p->after; }

inline int stride_of (Animal* a)   { return a->stride (3); }
inline int legs_of_self (Animal* a)   { return a->self ()->legs; }

/* A class which is derived from one of the imported module with a pointer and an array: 'extra' is at 22. */
struct Wider : Mixed {
  char extra;
  Wider () : extra ('w')   {}
};

inline int  size_of_wider ()           { return (int) sizeof (Wider); }
inline char extra_of      (Wider* w)   { return w->extra; }
inline int  codes_of      (Wider* w)   { return w->codes [0] + w->codes [1] + w->codes [2]; }

/* A class derived from one of the imported module which has no virtual function: the functions which its 'using'
   declarations name are functions of this class, as C++ has them, beside one which it adds. */
class Tally : public Counter {
public:
  using Counter::add;
  using Counter::total;
  int add (double d)   { n += (int) (d * 10);  return n; }
};

/* Classes which override the virtual functions of two classes of the imported module that name each other. Each
   override has the parameters of the function which it overrides, as the spec of the other module wrote them. */

class Rider : public Courier {
public:
  int trips;
  Rider () : trips (0)                      {}
  virtual bool take  (Parcel* p)            { ++trips;  carried += 10 * p->weight;  return false; }
  virtual int  share (Courier other)        { return trips + other.carried; }
};

class Crate : public Parcel {
public:
  Crate ()                                  { weight = 5; }
  virtual bool hand_to (Courier* c)         { return !c->take (this); }
};

inline bool give (Parcel& p, Courier& c)    { return p.hand_to (&c); }

/* Classes which override the functions of two classes of the imported module, one of which has the whole of the
   package of the other for a function which is not virtual. */

class Turnstile : public Gate {
public:
  virtual bool admit (Guard* g)             { passes += 10;  return !g->check (this); }
};

class Sentry : public Guard {
public:
  virtual bool check (Gate* g)              { checked += 100;  return g->passes > 5; }
};

inline bool pass (Gate& g, Guard& w)        { return g.admit (&w); }

/* A structure whose arrays are of lengths which constants of the imported module give: a '#define', a constant
   variable and a literal of an enumeration. */

struct Board {
  int   slots [BASE_SLOTS];
  short rows  [base_rows];
  char  cells [base_columns];
  int   after;
};

inline int  size_of_board ()            { return (int) sizeof (Board); }
inline void fill_board    (Board* b)    { for (int i = 0;  i < BASE_SLOTS;  ++i)  b->slots [i] = i + 1;
                                          b->rows [base_rows - 1] = 30;  b->cells [base_columns - 1] = 'z';  b->after = 77; }
inline int  twice_the_slots ()          { return 2 * BASE_SLOTS; }

/* The structure which the imported module declares, defined here. */

struct Ledger {
  char   mark;
  double balance;
  int    pages;
};

inline double balance_of (Ledger l)     { return l.balance + l.pages; }


/* Numbers below zero of typedefs of the imported module, of a type of the size of an address and of one of a fixed
   width. Each is written by its position, of the typedef as this module names it: the spec sees the typedef, and
   need not see the package which declares its type. */

const span_t         a_span_back    = -32;
const notch_t        a_notch_down   = -3;
static const span_t  spans_back [2] = { -1, -2 };

inline span_t  spanned (span_t by = -4, notch_t and_by = -1)   { return by + and_by; }

inline int  value_of_a_span_back  ()        { return (int) a_span_back; }
inline int  value_of_a_notch_down ()        { return (int) a_notch_down; }
inline int  one_of_spans_back     (int i)   { return (int) spans_back [i]; }
inline int  spanned_by_default    ()        { return (int) spanned (); }


/* What uses the types of a header which is imported with no module name: a structure which holds one of its structures
   and one of its enumerations by value, and a class which is derived from one of its classes. (Until 2026-12-18 such a
   structure was bound with no member and such an enumeration with no literal, so 'Logged' failed its check of layout
   in the wrapper, and the class was bound with no function, so 'Dial' overrode nothing.) */

struct Logged { char mark;   Reading reading;   Scale scale;   int after; };

class Dial : public Gauge
{
public:
  int shown () const override       { return level * 10; }
};

inline long logged_sum (const Logged& l)     { return l.mark + l.reading.unit + l.reading.value + (long) l.scale + l.after; }
inline int  shown_by   (const Gauge& g)      { return g.shown (); }


/* Classes which override a function of a class of the imported module by one that their packages do not show: one which is
   private, and one which the interface file ignores. */

class Mule : public Animal {
public:
  Mule () : Animal (4)        {}
private:
  virtual int speed ()        { return 5; }
};

class Donkey : public Animal {
public:
  Donkey () : Animal (4)      {}
  virtual int speed ()        { return 6; }
};
