/* Two classes, each of which uses the other. */

class Owner;

class Pet {
public:
  int    age;
  Owner* owner;
  Pet () : age (3), owner (0) {}
  Owner* get_owner ()            { return owner; }
  void   set_owner (Owner* o)    { owner = o; }
};

class Owner {
public:
  int  id;
  Pet* pet;
  Owner () : id (7), pet (0) {}
  void adopt     (Pet* p)        { pet = p;  p->set_owner (this); }
  Pet* get_pet   ()              { return pet; }
  int  pet_age   ()              { return pet ? pet->age : -1; }
  Pet  first_pet ()              { return *pet; }     // Returns the other class by value.
};

/* A base class which knows of the class that is derived from it. */

class Leaf;

class Node {
public:
  int depth;
  Node () : depth (1) {}
  virtual ~Node () {}
  virtual int weight ()   { return 1; }
  Leaf* as_leaf ();                         // Returns a pointer to the derived class.
  int   weight_of (Node* other, Leaf* leaf);   // Takes a pointer to the derived class.
};

class Leaf : public Node {
public:
  int value;
  Leaf () : value (9) {}
  virtual int weight ()   { return 5; }
};

inline Leaf* Node::as_leaf ()   { return dynamic_cast <Leaf*> (this); }
inline int   Node::weight_of (Node* other, Leaf* leaf)   { return other->weight () + leaf->weight (); }

/* Two classes whose ring goes through a variable: 'Ledger' has a static member which is a 'Posting', and needs the whole
   of its package, and 'Posting' has a function which takes a 'Ledger', and has a limited view of that one. */

class Ledger;

class Posting {
public:
  int amount;
  int total_with (Ledger l);
};

class Ledger {
public:
  static Posting opening;
  int          balance;
};

inline int Posting::total_with (Ledger l)   { return amount + l.balance; }



/* A class whose name is that of a function of another class with the name of that class ahead of it: 'Frond_stem', and
   the function 'stem' of 'Frond', which every language but Ada binds as 'Frond_stem' too ('page_transition' and
   'page::transition ()', of Poppler). The two are in two packages. */

class Frond_stem {
public:
  int length;
  Frond_stem (int l) : length (l) {}
};

class Frond {
  Frond_stem my_stem;
public:
  Frond (int l) : my_stem (l) {}
  const Frond_stem* stem () const   { return &my_stem; }
  int               span () const   { return my_stem.length * 2; }
};


/* And the other order: the function 'tip' of 'Twig', which the core names 'Twig_tip', ahead of the class 'Twig_tip'.
   (Until 2026-12-18 the run ended there: "'Twig_tip' is multiply defined in the generated target language module".) */

class Twig {
public:
  int length;
  Twig (int l) : length (l) {}
  int tip () const   { return length + 1; }
};

class Twig_tip {
public:
  int sharpness;
  Twig_tip (int s) : sharpness (s) {}
  int scaled (const Twig& t) const   { return sharpness * t.tip (); }
};


/* A ring of packages which closes through the functions of two classes and a pointer to a function: 'Hive' has a
   function which returns a 'Comb*', so needs the whole of its package; 'Comb' has one which returns a 'hive_visit', so
   needs the whole of that one; and the profile of 'hive_visit' points to a 'Hive', of which its package so has a
   limited view. (Until 2026-12-18 it had the whole of it: what a package depends on was followed through the members
   of a class, and not through its functions, so each of the three had the whole of the next, and none compiled.
   Found by libconfuse, in C, see 'runtime/c_library'.) */

class Hive;
class Comb;

typedef int (*hive_visit) (Hive* hive, int by);

class Hive {
public:
  int bees;
  Hive () : bees (40) {}
  Comb* comb ();
};

class Comb {
public:
  int cells;
  Comb () : cells (6) {}
  hive_visit visitor () const;
};

#ifndef SWIG
static Comb the_comb;
static int  bees_by (Hive* hive, int by)   { return hive->bees * by; }

inline Comb*      Hive::comb ()            { return &the_comb; }
inline hive_visit Comb::visitor () const   { return bees_by; }
#endif


/* Classes whose functions take and return typedefs of their own pointers, and pointers to those; two each of which gives a
   pointer to the typedef of a pointer to the other; and three with virtual functions, of which the constructor of the first
   takes the second, a function of the second gives the third, and an override of a class below the third takes the first. */

struct Strand;   typedef Strand *strand_p;   typedef Strand strand_t;
struct Strand
{
   int n;
   Strand () : n (1) {}
   void      link   (strand_p *all)   { n += all [0]->n + all [1]->n; }
   void      one    (strand_t *s)     { n += s->n; }
   strand_p  first  ()                { return this; }
   strand_t *second (strand_t **s)    { return s [1]; }
};

struct Warp;   typedef Warp *warp_p;
struct Weft;   typedef Weft *weft_p;
struct Warp { weft_p *wefts ();   int n;   Warp () : n (3) {} };
struct Weft { warp_p *warps ();   int n;   Weft () : n (4) {} };

struct Clause;   struct Verb;
struct Phrase { int n;   Phrase (Verb *v);   virtual int length ()  { return n; }   virtual ~Phrase () {} };
struct Verb   { int n;   Verb () : n (5) {}   virtual Clause *clause ();              virtual ~Verb () {} };
struct Clause { int n;   Clause () : n (0) {}   virtual void add (Phrase &p)  { n += p.length (); }          virtual ~Clause () {} };
struct Aside : Clause                          { void add (Phrase &p)          { n += 10 * p.length (); } };

#ifndef SWIG
static Warp    the_warp;
static Weft    the_weft;
static warp_p  the_warps [] = {&the_warp};
static weft_p  the_wefts [] = {&the_weft};
static Aside   the_aside;

inline weft_p *Warp::wefts  ()                { return the_wefts; }
inline warp_p *Weft::warps  ()                { return the_warps; }
inline         Phrase::Phrase (Verb *v) : n (v->n + 1) {}
inline Clause *Verb::clause ()                { return &the_aside; }
#endif

inline bool is_the_warp (warp_p *w)           { return w == the_warps; }


/* A typedef of a class of a ring of three, which another class of the ring names (2026-12-25, oneDNN's 'using stream_t = dnnl_stream;'
   in TensorFlow): the context of the spec asked for the class which the pointer points to, and the profile named the package of the
   typedef, which nothing asked for. */

struct Stream;   struct Memory;

typedef Stream stream_t;

struct Storage { int map (stream_t *s);   stream_t *stream ();   int n;   Storage () : n (7) {} };
struct Memory  { Storage *get ();                                  int n;   Memory  () : n (8) {} };
struct Stream  { int pad (Memory *m);                              int n;   Stream  () : n (9) {} };

#ifndef SWIG
static Stream  the_stream;
static Storage the_storage;

inline int       Storage::map    (stream_t *s)   { return s->n + n; }
inline stream_t *Storage::stream ()              { return &the_stream; }
inline Storage  *Memory ::get    ()              { return &the_storage; }
inline int       Stream ::pad    (Memory *m)     { return m->n + n; }
#endif
