/* Pure virtual functions whose place among those of their class is held, as Ada cannot define them: one which is
   called through its wrapper, one to which no object of the caller can be given, an overload which Ada cannot
   tell from another, a private one, one which the interface file ignores and one which cannot be bound. Below each
   class is one which defines the function and is abstract still, by another which it leaves pure. */

#ifndef SWIG                                /* The compiler alone reads these. */
typedef const int *Cell;                    /* The interface file declares it alone ('class Cell;'): a handle. */
struct Report { int code; };                /* And this ('class Report;'): a class. */

template <class T> struct Span { T *first; };     /* Nothing shows the tool this. */

static const int the_cells [3] = { 10, 11, 12 };
#endif

struct Fixed                                /* Neither copied nor moved: no caller can give one by value. */
{
  int number;

  explicit Fixed (int n)   : number (n)   {}
  Fixed (const Fixed &) = delete;
};

inline Cell cell_of (int which)   { return &the_cells [which]; }

/* Called through its wrapper: it takes or returns a type which the interface file alone declares. */
class Judge
{
public:
  virtual ~Judge ()   {}

  virtual int    judged (Cell cell)   const = 0;
  virtual Report report ()            const = 0;
  virtual int    grade  ()            const = 0;
};

class Fair : public Judge                   /* Abstract still: it defines the two, and leaves 'grade'. */
{
public:
  int    judged (Cell cell)   const override   { return *cell + 100; }
  Report report ()            const override   { return Report { 7 }; }
};

class Firm : public Fair                    /* C++ constructs it. */
{
public:
  int grade ()   const override   { return 5; }
};

class Unsure : public Fair                  /* Pure again. */
{
public:
  int judged (Cell cell)   const override = 0;
};

class Sure : public Unsure                  /* And defined again. */
{
public:
  int judged (Cell cell)   const override   { return *cell + 200; }
};

/* No object of the caller can be given to it. */
class Giver
{
public:
  virtual ~Giver ()   {}

  virtual int give (Fixed fixed)   = 0;
  virtual int size ()              const = 0;
};

class Half_giver : public Giver
{
public:
  int give (Fixed fixed)   override   { return fixed.number + 20; }
};

/* Ada cannot tell the second from the first. */
class Twins
{
public:
  virtual ~Twins ()   {}

  virtual int       *pool ()         = 0;
  virtual const int *pool ()   const = 0;
  virtual int        size ()   const = 0;
};

class Half_twins : public Twins
{
public:
  int first  = 31;
  int second = 32;

  int       *pool ()         override   { return &first; }
  const int *pool ()   const override   { return &second; }
};

/* Private: a function which is not virtual calls it. */
class Keeper
{
public:
  virtual ~Keeper ()   {}

  int         twice ()   const   { return 2 * once (); }
  virtual int size  ()   const = 0;

private:
  virtual int once ()   const = 0;
};

class Half_keeper : public Keeper
{
private:
  int once ()   const override   { return 21; }
};

/* The interface file ignores it. */
class Hider
{
public:
  virtual ~Hider ()   {}

  virtual int hidden ()   const = 0;
  virtual int size   ()   const = 0;
};

class Half_hider : public Hider             /* Its definition is shown. */
{
public:
  int hidden ()   const override   { return 51; }
};

class Half_unseen : public Hider            /* And this one's is ignored too. */
{
public:
  int hidden ()   const override   { return 52; }
};

/* It cannot be bound: it takes a type which nothing declares. */
class Runner
{
public:
  virtual ~Runner ()   {}

  virtual int run  (Span<int> ids)   = 0;
  virtual int size ()                const = 0;
};

class Half_runner : public Runner
{
public:
  int run (Span<int> ids)   override   { return *ids.first + 60; }
};

/* A class with a director, which defines in C++ each function that it lets Ada override: one which takes a plain
   structure by value. One which takes a type that the interface file alone declares it leaves out. */
struct Pair { int first;  int second; };

class Scale
{
public:
  virtual ~Scale ()   {}

  virtual int weigh (Pair pair)   const = 0;
  virtual int unit  ()            const = 0;
};

class Gauge
{
public:
  virtual ~Gauge ()   {}

  virtual int weigh (Pair pair)   const = 0;
  virtual int read  (Cell cell)   const = 0;     /* No director lets Ada override it. */
};

/* A pure function which C++ calls by the table of a base class that is not the parent of the Ada type. No type of
   Ada replaces that table, so none can define the function where the class has no place for it among its own, and
   the class which is abstract by it has no construction function: the compiler then refuses a type which is derived
   from it in Ada ('underivable'). Where the class declares the function again it has such a place, and the class
   which the wrapper makes for it hands the call of the second base on to what that place holds. */
class Lead                                  /* The first base, with whose table a type of Ada is made. */
{
public:
  virtual ~Lead ()   {}

  virtual int lead ()   const = 0;
};

class Side                                  /* The second, which has a table of its own in each class below. */
{
public:
  int kept = 5;

  virtual ~Side ()   {}

  virtual int side  ()   const = 0;
  virtual int aside ()   const   { return 90; }
};

class Sided : public Lead, public Side      /* Abstract by 'side' alone, which has no place among its own. */
{
public:
  int lead ()   const override   { return 81; }
};

class Sided_again : public Lead, public Side     /* It declares 'side' pure again, which then has a place there too: */
                                                 /* a type of Ada defines it for both tables.                       */
{
public:
  int lead ()   const override   { return 82; }
  int side ()   const override = 0;
};

class Sided_below : public Sided            /* Abstract still, by nothing of its own. */
{
public:
  virtual int below ()   const   { return 85; }
};

class Whole_sided : public Sided            /* It defines the function: a type of Ada is derived from it. */
{
public:
  int         side ()   const override   { return 83; }
  virtual int more ()   const            { return 84; }
};

class Apart                                 /* A second base none of whose functions is pure. */
{
public:
  virtual ~Apart ()   {}

  virtual int apart ()   const   { return 91; }
};

class Led : public Lead, public Apart       /* Abstract by 'lead', of its parent alone: a type of Ada defines it. */
{
public:
  int drawn = 6;
};

/* A base class which is inherited virtually beside one which is not has a table of its own too, as the other is the
   first of the object: 'Device' is of the shape of PoDoFo's 'InputStreamDevice', and has no construction function. */
class Ended                                 /* The virtual base. */
{
public:
  virtual ~Ended ()   {}

  virtual int ended ()   const = 0;
};

class Feed                                  /* The base which is not virtual, and so the first of the object. */
{
public:
  virtual ~Feed ()   {}

  virtual int fed ()   const = 0;
};

class Device : public virtual Ended, public Feed     /* Abstract by both; 'ended' is called by the table of 'Ended'. */
{
};

/* A virtual base which the first table is shared with is of that table wherever it is met, and C++ calls its
   functions by that one table from every class of the object: 'Joined' is abstract by 'root', which the table of
   'Right' has an empty place for, and keeps its construction function. */
class Root
{
public:
  virtual ~Root ()   {}

  virtual int root ()   const = 0;
};

class Left : public virtual Root
{
public:
  virtual int left ()   const   { return 86; }
};

class Right : public virtual Root
{
public:
  virtual int right ()   const   { return 87; }
};

class Joined : public Left, public Right
{
};

/* A class of the shape of 'Sided' whose layout is not known, as it holds what the tool is not shown. C++ alone makes
   an object of it, so it has no construction function whatever its functions are, and the warning of 'side' is not
   given beside that of its layout: it would tell of nothing which is lost by what it names ('FreestandingActivity'
   of grpc, which holds a mutex). The class below defines the function, and 'new_Item' makes an object of it. */
class Sided_unseen : public Lead, public Side
{
public:
  Span<int> held { nullptr };

  int lead ()   const override   { return 88; }
};

class Whole_unseen : public Sided_unseen
{
public:
  int side ()   const override   { return 89; }
};

inline int led_by   (const Lead        *lead)    { return lead ->lead  (); }
inline int sided_by (const Side        *side)    { return side ->side  (); }
inline int aside_by (const Side        *side)    { return side ->aside (); }
inline int apart_by (const Apart       *apart)   { return apart->apart (); }
inline int more_by  (const Whole_sided *whole)   { return whole->more  (); }

inline int weighed_by (const Scale *scale, int first, int second)   { return scale->weigh (Pair { first, second }); }
inline int unit_of    (const Scale *scale)                          { return scale->unit (); }

/* C++ calls each function, of an object which Ada may have made. */
inline int judged_by       (const Judge  *judge, Cell cell)   { return judge->judged (cell); }
inline int reported_by     (const Judge  *judge)              { return judge->report ().code; }
inline int graded_by       (const Judge  *judge)              { return judge->grade (); }
inline int given_by        (Giver        *giver)              { return giver->give (Fixed (3)); }
inline int pooled_by       (Twins        *twins)              { return *twins->pool (); }
inline int const_pooled_by (const Twins  *twins)              { return *twins->pool (); }
inline int twice_by        (const Keeper *keeper)             { return keeper->twice (); }
inline int hidden_by       (const Hider  *hider)              { return hider->hidden (); }
inline int run_by          (Runner       *runner)             { int id = 4;  Span<int> ids { &id };  return runner->run (ids); }

inline int size_of_giver   (const Giver  *giver)              { return giver ->size (); }
inline int size_of_twins   (const Twins  *twins)              { return twins ->size (); }
inline int size_of_keeper  (const Keeper *keeper)             { return keeper->size (); }
inline int size_of_hider   (const Hider  *hider)              { return hider ->size (); }
inline int size_of_runner  (const Runner *runner)             { return runner->size (); }

inline Judge *new_firm ()   { return new Firm; }
inline Judge *new_sure ()   { struct Made : Sure { int grade () const override { return 6; } };   return new Made; }
