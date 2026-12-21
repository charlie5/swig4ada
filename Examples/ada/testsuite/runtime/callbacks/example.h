/* Functions of Ada which C++ calls: through pointer types, structure members and classes. */

struct Sample { int id;  double value; };

class Listener {
public:
  int heard;
  Listener () : heard (0) {}
  virtual ~Listener () {}
  virtual void hear (int what)   { heard += what; }
};

typedef double (*Measure)   (const Sample* sample);
typedef void   (*Visitor)   (int value, void* context);
typedef int    (*Namer)     (const char* name);
typedef Sample (*Maker)     (int id);
typedef void   (*Notifier)  (Listener* listener, int what);
typedef void   (*Updater)   (Sample& sample);

/* A structure which holds functions. */
struct Handlers {
  Measure measure;
  Namer   namer;
};

inline double measure_all (Measure m, Sample* samples, int count)  { double s = 0;  for (int i = 0; i < count; i++) s += m (&samples [i]);  return s; }
inline void   visit_range (Visitor v, int first, int last, void* context)  { for (int i = first; i <= last; i++) v (i, context); }
inline int    name_it     (Namer n)                         { return n ("callback"); }

// A constant pointer to a function which is null, which has no symbol: in Ada it is 'null'.
const Namer no_namer = nullptr;
inline int    is_no_namer (Namer n)                         { return n == nullptr; }

// A parameter which has the name of the module, ahead of one whose type is of the module: the parameter hides the
// package from its own declaration on, so the type of the second is named from 'Standard'.
//
inline int    name_some   (int callbacks, Namer n)          { return callbacks * n ("callback"); }
inline double made_value  (Maker m, int id)                 { Sample s = m (id);  return s.value + s.id; }
inline void   notify      (Notifier n, Listener* l, int w)  { n (l, w); }
inline void   update      (Updater u, Sample& s)            { u (s); }
inline double use_handlers (Handlers* h, Sample* s)         { return h->measure (s) + h->namer ("four"); }

/* C++ functions which are given back as pointers. */
inline double twice_value (const Sample* s)                 { return s->value * 2; }
inline Measure doubler ()                                   { return twice_value; }

/* A class which keeps a function, and calls it later. */
class Button {
public:
  Button () : on_press (0), context (0), presses (0) {}
  void connect (Visitor v, void* c)   { on_press = v;  context = c; }
  void press   ()                     { presses++;  if (on_press) on_press (presses, context); }
  int  presses;
private:
  Visitor on_press;
  void*   context;
};

/* Pointers to class members: one to a member variable, which is its offset, and one to a member function, which is
   two words. Ada takes them from C++ and gives them back. */
struct Pair {
  int first;
  int second;
  int sum () const   { return first + second; }
};

typedef int Pair::* PairMember;

inline PairMember pick      (bool second)                { return second ? &Pair::second : &Pair::first; }
inline int        read      (const Pair* p, PairMember m) { return p->*m; }
inline int        (Pair::*  summer ()) () const           { return &Pair::sum; }
inline int        call_on   (const Pair* p, int (Pair::*f) () const)   { return (p->*f) (); }

// A constructor which takes such pointers: Ada passes each by its address, as it does to any other function. (Until
// 2026-12-19 the function which the wrapper constructs the object with took them by value.)
//
struct Pair_view
{
  PairMember  which;
  int (Pair::*how) () const;

  Pair_view (PairMember w, int (Pair::*h) () const, int Pair::* const fallback = &Pair::first)  : which (w), how (h)  { if (!which) which = fallback; }

  int picked (const Pair* p) const   { return p->*which; }
  int worked (const Pair* p) const   { return (p->*how) (); }
};

/* A virtual function which takes a pointer to a class member, which C++ takes by value: Ada calls it through its
   function of the wrapper, as it cannot through the vtable. */
class Reader {
public:
  virtual ~Reader () {}
  virtual int apply (const Pair* p, PairMember m)   { return (p->*m) * 10; }
};

// Two structures whose types form a ring, and a callback which only points to one of them. The package of the
// callback has nothing which the ring leads back to, so it has the whole of the package of the structure, and its
// parameter is of the pointer type of the structure, as that of any other callback is.
//
struct Link;
struct Chain { Link*  first;   int   length; };
struct Link  { Chain* owner;   Link* next;     int weight; };

typedef int (*Weigher) (Link* link);

inline int weigh_all (Chain* chain, Weigher weigher)
{
  int sum = 0;

  for (Link* each = chain->first;  each;  each = each->next)
    sum += weigher (each);

  return sum;
}

// A callback which is declared by an alias of a function type, and not of a pointer to one, as the hooks of RE2 are:
// a function takes and returns a pointer to it.
//
struct Budget { long room;   int states; };

using Spender = void (const Budget&);

inline Spender*& the_spender ()                { static Spender* held = 0;   return held; }
inline void      set_spender (Spender* s)      { the_spender () = s; }
inline Spender*  get_spender ()                { return the_spender (); }

inline void spend (long room, int states)
{
  Budget b = { room, states };

  if (the_spender ())
    the_spender () (b);
}

// A constructor with a parameter whose type is written around its name: a pointer to a function which is given no
// typedef, and a pointer to an array ('const float cells [3][3]', which is 'float (*cells) [3]'). The second is
// a pointer to the first of the elements. (Until 2026-12-18 it was not bound, as Ada has no type for it, and its
// function of the wrapper was written all the same.)
//
struct Grid
{
  float cells [3][3];

  Grid ()                                 { fill (0.0f); }
  Grid (const float from [3][3])          { for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) cells [i][j] = from [i][j]; }
  Grid (int (*chooser) (int), int seed)   { for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) cells [i][j] = (float) chooser (seed + i + j); }

  void  fill   (float with)   { for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) cells [i][j] = with; }
  float corner () const       { return cells [2][2]; }
};

// A pointer to a function which returns a pointer to the class that holds it, within a member: the package of the
// pointer to a function has a limited view of the class, and its result names the pointer type which is declared
// beside the class. (Until 2026-12-18 the package of that pointer type was not withed for it, as it is for the
// result of a function, and the spec did not compile.)
//
struct Hop;

typedef Hop* (*Hop_step) (Hop*, int);
typedef Hop& (*Hop_same) (Hop&);

struct Hop_part { Hop_step step;   Hop_same same; };

struct Hop
{
  Hop_part part;
  int        tag;
  Hop*     next;

  Hop ()  : tag (1), next (0)   { part.step = 0;   part.same = 0; }
  ~Hop () {}
};

inline Hop* hop_advance (Hop* c, int by)   { c->tag += by;   return c->next ? c->next : c; }
inline Hop& hop_itself  (Hop& c)           { return c; }
inline void   hop_arm     (Hop& c)           { c.part.step = hop_advance;   c.part.same = hop_itself; }
inline int    hop_run     (Hop& c, int by)   { return c.part.step ? c.part.step (&c, by)->tag : -1; }


/* A class which holds pointers to functions that take and return enumerations of the class. The package of the class needs the whole
   of that of each pointer, whose profile names the enumerations through a limited view of the class. (Until 2026-12-20 each package
   had the whole of the other, and no spec of them compiled.) The enumerations are of one, of four and of eight bytes. */

struct Operation
{
   enum status                      { not_done, done, exhausted };
   enum class speed : unsigned char { slow, fast = 200 };

   enum wide                        { low = -5, big = 5000000000 };

   typedef status state_t;

   typedef state_t (*perform_t) (Operation *, speed, int);
   typedef speed   (*choose_t)  (wide, const status);
   typedef wide    (*widen_t)   (speed);

   perform_t perform;
   choose_t  choose;
   widen_t   widen;
   int       times;

   Operation () : perform (0), choose (0), widen (0), times (0) {}

   status run         (speed how, int by)    { return perform (this, how, by); }
   bool   is_hurried  (wide a, status b)     { return choose (a, b) == speed::fast; }
   bool   widens      (speed how)            { return widen (how) == big; }
};

inline Operation::status operation_step (Operation *o, Operation::speed how, int by)
{
   o->times += how == Operation::speed::fast ? 2 * by : by;
   return o->times > 5 ? Operation::exhausted : Operation::done;
}

inline Operation::speed operation_choice (Operation::wide a, Operation::status b)
{
   return a == Operation::big && b == Operation::exhausted ? Operation::speed::fast : Operation::speed::slow;
}

inline Operation::wide operation_width (Operation::speed how)   { return how == Operation::speed::fast ? Operation::big : Operation::low; }

inline void operation_arm (Operation &o)   { o.perform = operation_step;   o.choose = operation_choice;   o.widen = operation_width; }


/* A pointer to a function which takes, and one which returns, by value a class that is made of such a pointer: the
   package of each needs the whole of the other, so the pointer is bound as an address. */

class Tristate;

typedef bool     (*tristate_keyword_t) (Tristate, int);
typedef Tristate (*tristate_maker_t)   (int);

class Tristate
{
public:
   int state;

   Tristate ()                          : state (0)         {}
   Tristate (tristate_keyword_t)        : state (2)         {}
   Tristate (tristate_maker_t make, int n) : state (make (n).state) {}

   bool              is     (tristate_keyword_t what, int n) const   { return what (*this, n); }
   tristate_maker_t  maker  () const;
};

inline bool     tristate_indeterminate (Tristate t, int n)     { return t.state == n; }
inline Tristate tristate_made          (int n)                 { Tristate t;   t.state = n + 1;   return t; }

inline tristate_maker_t   Tristate::maker () const             { return tristate_made; }
inline tristate_keyword_t tristate_keyword ()                  { return tristate_indeterminate; }
inline int                tristate_of (tristate_maker_t make = 0)    { return make ? make (6).state : -1; }


/* References to functions, each of which is the pointer to the function in Ada: a typedef of one, and a member which is one, written
   as one or through a typedef of a function. Such a member has its place in each object, and cannot be assigned; a function which is
   of an lvalue alone ('go') is a function still. (Until 2026-12-20 such a typedef, and a member through a typedef, ended the run on
   an assertion, and the record of a class with a member which is written as one had no room for it.) */

typedef int   step_fn   (int n);
typedef int (&step_ref) (int n);

struct Stepper
{
   int       before;
   step_fn  &step;
   int     (&also) (int);
   int       after;

   Stepper (step_fn &f, step_ref g) : before (1), step (f), also (g), after (2)   {}

   int go (int n) &   { return also (step (n)); }
};

struct Stepper_below : Stepper      /* Its member is in the tail of its base, as a class with a reference is no plain structure. */
{
   int last;
   Stepper_below (step_fn &f) : Stepper (f, f), last (3)   {}
};

struct Counted_ref              { int &counted;   int after; };
struct Counted_below : Counted_ref   { int last; };

struct Stepped_base             { virtual ~Stepped_base () {}   virtual int kind () { return 7; } };
struct Stepped : Stepped_base   { int before;   step_fn &step;   Stepped (step_fn &f) : before (4), step (f) {} };      /* A type extension, whose members are reached by functions. */
struct Stepper_within           { struct { int (&step) (int);   int after; } in; };                                        /* Within a class with no name. */

inline int             step_twice      (int n)                   { return 2 * n; }
inline int             step_on         (int n)                   { return n + 1; }
inline int             stepped_by      (step_ref f, int n)       { return f (n); }
inline step_ref        step_of         (int which)               { return which ? step_twice : step_on; }
inline int             stepper_sum     (const Stepper *s)        { return s->before + 10 * s->after + 100 * s->step (1) + 1000 * s->also (1); }
inline int             below_last      (const Stepper_below *s)  { return s->last + 10 * stepper_sum (s); }
inline Counted_below  *counted_below   ()                        { static int n = 5;   static Counted_below it = {{n, 6}, 7};   return &it; }
inline Stepper_within *stepper_within  ()                        { static Stepper_within it = {{step_twice, 8}};   return &it; }


/* An alias of 'using' for a reference to a function, at file scope and in a class (oneDNN's 'primitive_cache_iface_t'), which is the
   typedef that it stands for. (Until 2026-12-21 the parser made it an alias of a function, and lost the reference: the wrapper declared
   a pointer to the alias, which did not compile.) */

using step_alias = int (&) (int n);

struct Step_cache
{
   using make_t = int (&) (int);

   int by_alias (make_t make, int n)   { return make (n) + 100; }
};

inline int        stepped_by_alias (step_alias f, int n)    { return f (n); }
inline step_alias step_alias_of    (int which)              { return which ? step_twice : step_on; }
