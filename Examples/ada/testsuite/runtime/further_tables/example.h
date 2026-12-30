/* Virtual functions which C++ calls by the table of a further base class.

   A class with two base classes that each have virtual functions has two tables: its own, which it shares with its
   first base, and one of the second base, by which C++ calls a function of that base wherever it has the object as
   that base. A type of Ada which is derived from the class replaces the first alone. So the wrapper makes, in the
   place of such a class, a class of its own which is derived from it, and which overrides each function that a
   further table calls by one which hands the call on to what the first table of the object holds for it: the
   override of Ada, where a type of Ada has one, and the function of the class otherwise.

   Each function below says what it is by the number which it returns; a type of Ada returns another. */

struct Pair   { int first;  int second; };
enum   Tone   { low, middle, high };

typedef int (*Chooser) (int);

inline int chosen_by_cpp (int n)   { return n + 1; }


class First                                 /* The first base, whose table each class below shares. */
{
public:
  int a = 1;

  virtual ~First ()   {}

  virtual int first ()   const   { return 10; }
};

class Second                                /* A second base, which has a table of its own in each class below. */
{
public:
  int b = 2;

  virtual ~Second ()   {}

  virtual int other ()   const   { return 20; }
  virtual int both  ()   const   { return 22; }
};

class Third                                 /* A third, whose functions are of each shape. */
{
public:
  int t = 3;

  virtual ~Third ()   {}

  virtual int          third   (int n)                               const            { return n + 1; }
  virtual double       scaled  (double by)                                            { return by * 2.0; }
  virtual void         noted   (int &into)                           const            { into = 3; }
  virtual const char  *named   (const char *as)                      const            { return as; }
  virtual Pair        *paired  (Pair *pair,   const Pair &with)                       { pair->first += with.first;   return pair; }
  virtual bool         toned   (Tone tone)                           const            { return tone == high; }
  virtual int          quiet   ()                                    const noexcept   { return 4; }
  virtual int          over    (int n)                               const            { return n; }
  virtual int          over    (double x)                            const            { return (int) x + 1; }
  virtual int          padded  (int n = 7)                           const            { return n; }
  virtual long long    wide    (long long a,   short b,   float c)   const            { return a + b + (long long) c; }
  virtual Chooser      chosen  ()                                    const            { return chosen_by_cpp; }

protected:
  virtual int          guarded ()                                    const            { return 5; }

public:
  int guarded_of ()   const   { return guarded (); }
};

class Left                                  /* A first base which declares a function of the name of one of 'Second'. */
{
public:
  virtual ~Left ()   {}

  virtual int both ()   const   { return 23; }
};


/* The classes which are given a class of the wrapper's in their place. */

class Whole : public First, public Second             /* It overrides a function of its second base. */
{
public:
  Whole ()   : made_by (0)   {}

  int other ()   const override   { return 31; }

  int made_by;                                        /* What the constructor of the interface file was given, and else 0. */
};

class Triple : public First, public Second, public Third     /* Two further bases, and a constructor with arguments. */
{
public:
  int seed;

  Triple ()                                           : seed (0)                            {}
  Triple (int seed, const Pair &pair, Pair by_value)  : seed (seed + pair.first + by_value.second)   {}
  Triple (const Triple &from)                         : First (from), Second (from), Third (from), seed (from.seed + 1000)   {}

  int          other   ()                                    const override            { return 30; }
  int          third   (int n)                               const override            { return n + 100; }
  double       scaled  (double by)                                 override            { return by * 3.0; }
  void         noted   (int &into)                           const override            { into = 33; }
  const char  *named   (const char *)                        const override            { return "Triple"; }
  Pair        *paired  (Pair *pair,   const Pair &with)            override            { pair->second += with.second;   return pair; }
  bool         toned   (Tone tone)                           const override            { return tone == middle; }
  int          quiet   ()                                    const noexcept override   { return 34; }
  int          over    (int n)                               const override            { return n + 300; }
  int          over    (double x)                            const override            { return (int) x + 400; }
  int          padded  (int n = 7)                           const override            { return n + 500; }
  long long    wide    (long long a,   short b,   float c)   const override            { return a * 100 + b * 10 + (long long) c; }
  Chooser      chosen  ()                                    const override            { return nullptr; }

protected:
  int          guarded ()                                    const override            { return 35; }
};

class Deeper : public Whole                 /* It inherits the override, and so the class of the wrapper's. */
{
public:
  virtual int deep ()   const   { return 40; }
};

class Root                                  /* The base of a second base. */
{
public:
  virtual ~Root ()   {}

  virtual int root ()   const   { return 50; }
};

class Below : public Root
{
public:
  virtual int below ()   const   { return 51; }
};

class Rooted : public First, public Below   /* It overrides a function of the base of its second base. */
{
public:
  int root ()   const override   { return 52; }
};

class Twice : public Left, public Second    /* One function which overrides that of each base. */
{
public:
  int both ()   const override   { return 60; }
};

class Lead                                  /* An abstract first base. */
{
public:
  virtual ~Lead ()   {}

  virtual int lead ()   const = 0;
};

class Side                                  /* An abstract second base. */
{
public:
  int kept = 5;

  virtual ~Side ()   {}

  virtual int side ()   const = 0;
  virtual int more ()   const   { return 70; }
};

class Again : public Lead, public Side      /* Abstract: it declares the function of its second base pure again, */
{                                           /* which a type of Ada then defines for both tables.                  */
public:
  int seed;

  Again (int seed = 0)   : seed (seed)   {}

  int lead ()   const override       { return 71; }
  int side ()   const override = 0;
  int more ()   const override       { return 72; }
};

class Hiding : public Whole                 /* It hides the function by one of its name which takes more: the function */
{                                           /* is handed on all the same.                                               */
public:
  virtual int other (int n)   const   { return n + 73; }
};

class Guided : public First, public Second  /* A class with a director, which is derived from the class of the wrapper's. */
{
public:
  int seed;

  Guided (int seed = 0)   : seed (seed)   {}

  int         other  ()            const override   { return 80; }
  virtual int summed (Pair pair)   const            { return pair.first + pair.second; }
};


/* The shapes which are left as they were: C++ calls each by the table of its second base still, with nothing said. */

class Shapes                                /* A second base whose functions no class of the wrapper's hands on, but one. */
{
public:
  virtual ~Shapes ()   {}

  virtual int plain    ()             const        { return 90; }
  virtual int many     (int n, ...)   const        { return n; }
  virtual int on_value ()             const &      { return 91; }
  virtual int restless ()             volatile     { return 92; }
  virtual operator int ()             const        { return 93; }
  virtual int sealed   ()             const        { return 94; }
};

class Odd : public First, public Shapes     /* It overrides each, and 'plain' alone is handed on. */
{
public:
  int plain    ()             const override         { return 190; }
  int many     (int n, ...)   const override         { return n + 100; }
  int on_value ()             const & override       { return 191; }
  int restless ()             volatile override      { return 192; }
  operator int ()             const override         { return 193; }
  int sealed   ()             const final            { return 194; }
};

class Sealed final : public First, public Second      /* A final class, which nothing can be derived from in C++. */
{
public:
  int other ()   const override   { return 95; }
};

class Apart : public First, public Second   /* It overrides nothing of its second base: no class of the wrapper's. */
{
public:
  int first ()   const override   { return 96; }
};

class Shadowing : public Triple             /* It hides a function by one of its name which takes as much: the tool does */
{                                           /* not tell the two apart, and hands on every other function of 'Triple'.   */
public:
  virtual int third (double x)   const   { return (int) x + 97; }
};

class Fenced : public First, public virtual Second     /* A virtual base. */
{
public:
  int other ()   const override   { return 98; }
};


/* What C++ makes itself is of its class, and no class of the wrapper's. */

inline Whole  *new_whole  ()   { return new Whole; }
inline Triple *new_triple ()   { return new Triple; }

inline void free_whole  (Whole  *whole)    { delete whole; }
inline void free_triple (Triple *triple)   { delete triple; }


/* The calls of C++, each by the class which it names. */

inline int          first_by_first   (const First  *first)    { return first->first (); }
inline int          other_by_second  (const Second *second)   { return second->other (); }
inline int          both_by_second   (const Second *second)   { return second->both (); }
inline int          both_by_left     (const Left   *left)     { return left->both (); }
inline int          other_by_whole   (const Whole  *whole)    { return whole->other (); }
inline int          other_by_triple  (const Triple *triple)   { return triple->other (); }
inline int          other_by_deeper  (const Deeper *deeper)   { return deeper->other (); }
inline int          both_by_twice    (const Twice  *twice)    { return twice->both (); }
inline int          root_by_root     (const Root   *root)     { return root->root (); }
inline int          root_by_below    (const Below  *below)    { return below->root (); }
inline int          root_by_rooted   (const Rooted *rooted)   { return rooted->root (); }
inline int          lead_by_lead     (const Lead   *lead)     { return lead->lead (); }
inline int          side_by_side     (const Side   *side)     { return side->side (); }
inline int          more_by_side     (const Side   *side)     { return side->more (); }
inline int          side_by_again    (const Again  *again)    { return again->side (); }
inline int          other_by_guided  (const Guided *guided)   { return guided->other (); }
inline int          summed_by_guided (const Guided *guided)   { Pair pair = { 3, 4 };   return guided->summed (pair); }

inline int          third_by_third   (const Third *third,   int n)                           { return third->third (n); }
inline double       scaled_by_third  (Third       *third,   double by)                       { return third->scaled (by); }
inline int          noted_by_third   (const Third *third)                                    { int into = 0;   third->noted (into);   return into; }
inline const char  *named_by_third   (const Third *third,   const char *as)                  { return third->named (as); }
inline int          paired_by_third  (Third       *third)                                    { Pair pair = { 1, 2 };   Pair with = { 10, 20 };
                                                                                               Pair *given = third->paired (&pair, with);
                                                                                               return given == &pair ? 100 * pair.first + pair.second : -1; }
inline bool         toned_by_third   (const Third *third,   Tone tone)                       { return third->toned (tone); }
inline int          quiet_by_third   (const Third *third)                                    { return third->quiet (); }
inline int          over_by_third    (const Third *third,   int n)                           { return third->over (n); }
inline int          over_by_third    (const Third *third,   double x)                        { return third->over (x); }
inline int          padded_by_third  (const Third *third)                                    { return third->padded (); }
inline long long    wide_by_third    (const Third *third,   long long a, short b, float c)   { return third->wide (a, b, c); }
inline int          chosen_by_third  (const Third *third,   int n)                           { Chooser chosen = third->chosen ();   return chosen ? chosen (n) : -1; }
inline int          guarded_by_third (const Third *third)                                    { return third->guarded_of (); }
inline int          third_by_triple  (const Triple *triple,   int n)                         { return triple->third (n); }
inline int          other_by_hiding  (const Hiding *hiding,   int n)                         { return hiding->other (n); }

inline int          plain_by_shapes    (const Shapes *shapes)   { return shapes->plain (); }
inline int          many_by_shapes     (const Shapes *shapes)   { return shapes->many (1, 2, 3); }
inline int          on_value_by_shapes (const Shapes *shapes)   { return shapes->on_value (); }
inline int          restless_by_shapes (Shapes       *shapes)   { return shapes->restless (); }
inline int          number_by_shapes   (const Shapes *shapes)   { return *shapes; }
inline int          sealed_by_shapes   (const Shapes *shapes)   { return shapes->sealed (); }
