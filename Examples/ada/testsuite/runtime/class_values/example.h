#include <string>
class Buffer {
public:
  int*        items;
  int         count;
  std::string label;
  Buffer ()                : items (new int [1]), count (1), label ("default") { items [0] = 0; }
  Buffer (int n)           : items (new int [n]), count (n), label ("sized")   { for (int i = 0; i < n; i++) items [i] = i; }
  Buffer (const Buffer& o) : items (new int [o.count]), count (o.count), label (o.label + " (copy)") { for (int i = 0; i < count; i++) items [i] = o.items [i]; }
  ~Buffer ()               { delete [] items; }
  Buffer& operator= (const Buffer& o) { if (this != &o) { delete [] items; items = new int [o.count]; count = o.count; label = o.label + " (assigned)"; for (int i = 0; i < count; i++) items [i] = o.items [i]; } return *this; }
  int    sum ()            { int s = 0; for (int i = 0; i < count; i++) s += items [i]; return s; }
  Buffer doubled ()        { Buffer r (count * 2); r.label = "doubled"; return r; }      // a member which returns its class by value
};
inline Buffer make_buffer (int n)        { Buffer b (n); b.label = "made"; return b; }   // a function which returns the class by value
inline int    total       (Buffer b)     { return b.sum (); }                             // a function which takes the class by value


/* A class which manages a resource through its copy constructor and destructor alone. It declares no
   assignment, so that which the compiler generates would share the resource between two objects. */
class Token {
public:
  int* value;
  Token ()               : value (new int (0))          {}
  Token (int v)          : value (new int (v))          {}
  Token (const Token& o) : value (new int (*o.value))   {}
  ~Token ()              { delete value; }
  int   get ()           { return *value; }
  Token next ()          { return Token (*value + 1); }     // a member which returns its class by value
};
inline Token make_token (int v)   { return Token (v); }     // a function which returns the class by value


/* Objects which C++ makes with 'new'. Each is destructed and freed by 'delete' of the package of its class: neither
   class has a virtual destructor, so that 'destruct' of it destructs an object where it is, and frees nothing. */

inline Token*  new_token  (int v)       { return new Token (v); }
inline Buffer* new_buffer (int n)       { return new Buffer (n); }

/* One of a class with an 'operator delete' of its own, which 'delete' of an object of it calls. */

#include <cstdlib>

class Ticket {
public:
  int number;
  static int freed;                     // By the operator of the class.
  Ticket (int n) : number (n)           {}
  static void* operator new    (std::size_t size)   { return std::malloc (size); }
  static void  operator delete (void* p)            { ++freed;  std::free (p); }
};

inline Ticket* new_ticket  (int n)      { return new Ticket (n); }
inline int     tickets_freed ()         { return Ticket::freed; }



// A function which returns a constant structure by value: by its own qualifier, and by a typedef of a typedef of a
// constant one. (Until 2026-12-18 the core took the qualifier off one typedef alone, where it declares the object
// which is given the result: that of a 'FixedPair' was constant, and the wrapper did not compile, in every language.)

struct Pair { int first;   int second; };

typedef const Pair   ConstPair;
typedef ConstPair    FixedPair;

inline const Pair   const_pair (int n)     { Pair p = { n, n + 1 };   return p; }
inline ConstPair    named_pair (int n)     { Pair p = { n, n + 2 };   return p; }
inline FixedPair    fixed_pair (int n)     { Pair p = { n, n + 3 };   return p; }
