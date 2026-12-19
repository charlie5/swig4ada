/* Templates which the library defines itself. */

template <class T> T largest (T a, T b)   { return a > b ? a : b; }

template <class T> struct Pair {
  T first;
  T second;
  T    sum  () const   { return first + second; }
  void swap ()         { T t = first;  first = second;  second = t; }
};

template <class T, int Size = 4> class Ring {
  T   items [Size];
  int next;
public:
  typedef T value_type;

  Ring () : next (0)            { for (int i = 0; i < Size; i++) items [i] = T (); }
  void put (const T& v)         { items [next] = v;  next = (next + 1) % Size; }
  T    get (int index) const    { return items [index]; }
  int  capacity () const        { return Size; }
};

/* A template with virtual functions, and a class which is derived from an instance of it. */
template <class T> class Source {
public:
  static int alive;
  Source ()                     { alive++; }
  virtual ~Source ()            { alive--; }
  virtual T next ()             { return T (); }
  T twice ()                    { return next () + next (); }
};

template <class T> int Source<T>::alive = 0;

/* A virtual template whose instance is not named as C++ names it: it has a default argument, and an argument which is a typedef. */
typedef int Whole;

inline int& tracked_alive ()   { static int alive = 0;  return alive; }
inline int  tracked_count ()   { return tracked_alive (); }

template <class T, class Extra = long> class Tracked {
public:
  T value;
  Tracked (T v) : value (v)    { tracked_alive ()++; }
  virtual ~Tracked ()          { tracked_alive ()--; }
  virtual T get ()             { return value; }
};

/* Functions which use instances ahead of the '%template' lines which name them, as a header does. */
inline Tracked<Whole>* new_tracked (int v)                  { return new Tracked<Whole> (v); }     // Made by C++, and freed by the destructor which Ada calls.
inline Pair<int>       pair_of     (int a, int b)           { Pair<int> p;  p.first = a;  p.second = b;  return p; }
inline int             difference  (const Pair<int>& p)     { return p.first - p.second; }
inline long            first_of    (Ring<long, 8>* r)       { return r->get (0); }


/* Member templates whose names are reserved words of Ada. Each instance has the name which its '%template' gives it;
   one which is named as the word itself is given the prefix of such a name. (The library gives a declaration which is
   named as some of the words another name, 'the_In', and each instance was given that one in place of its own: the
   second instance of 'In' was left out, as an overload which Ada cannot tell from the first.) */

struct Sorter
{
  int bias;

  Sorter () : bias (1) {}

  template <class T> int In  (T value) const     { return (int) value + bias; }
  template <class T> int End (T value) const     { return (int) value + bias + 10; }
};


/* Instances which are given no argument at all, each of whose defaults names the parameters ahead of it. (Until 2026-12-20 the
   name of such an instance had the parameter as it is written, 'Backing< 0,0,Either< Min&&... >::type >', and the wrapper did
   not compile. One which is given an argument was right.) */

template <class T>                  struct Shelf_of            { typedef T type;  T one; };
template <bool B, class T, class F> struct Either              { typedef F type; };
template <class T, class F>         struct Either<true, T, F>  { typedef T type; };

template <unsigned Min = 0, unsigned Max = 0, class A = typename Either<Min && (Min == Max), char, Shelf_of<long> >::type>
struct Backing
{
  int digits_held;
  int room () const   { return (int) sizeof (A); }
};

template <class T = int, class U = T *, int N = (sizeof (T) > 2), class V = Shelf_of<Shelf_of<T> > >
struct Chest_of
{
  T held;
  U beside;
  int kind () const   { return N * 100 + (int) sizeof (V); }
};

typedef Backing<>          backing_t;
typedef Backing<128, 128>  fixed_t;

inline int         digits_of  (const backing_t& b)        { return b.digits_held; }
inline Backing<>   backing    (int count)                 { Backing<> b;  b.digits_held = count;  return b; }
inline int         room_of    (const fixed_t& b)          { return b.room (); }
inline fixed_t*    new_fixed  ()                          { return new fixed_t (); }
inline void        let_go_of  (fixed_t* b)                { delete b; }
inline int         held_in    (Chest_of<>* c)             { return c->beside ? *c->beside : c->held; }
inline int         held_by    (const Chest_of<int>& c)    { return c.held; }
