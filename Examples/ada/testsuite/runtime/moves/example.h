/* Objects which can be moved and not copied. */

#include <utility>
#include <memory>

/* A buffer which owns its storage: it can be moved, and cannot be copied. */
class Buffer {
  int* data;
  int  size;
public:
  static int alive;                                  // the buffers which hold storage

  Buffer (int n) : data (new int [n]), size (n)      { alive++;  for (int i = 0;  i < n;  i++) data [i] = i + 1; }
  Buffer (Buffer&& o) noexcept
    : data (o.data), size (o.size)                   { o.data = 0;  o.size = 0; }
  Buffer& operator= (Buffer&& o) noexcept
  {
    if (this != &o)
    {
      if (data) { delete [] data;  alive--; }
      data = o.data;  size = o.size;
      o.data = 0;     o.size = 0;
    }
    return *this;
  }
  Buffer (const Buffer&)            = delete;
  Buffer& operator= (const Buffer&) = delete;
  ~Buffer ()                                         { if (data) { delete [] data;  alive--; } }

  int  length   () const                             { return size; }
  bool is_empty () const                             { return data == 0; }
  int  sum      () const                             { int s = 0;  for (int i = 0;  i < size;  i++) s += data [i];  return s; }
};

inline int    buffers_alive ()                       { return Buffer::alive; }

inline Buffer make_buffer (int n)                    { return Buffer (n); }            // returned by value, which moves it

inline int    peek    (Buffer&& b)                   { return b.length (); }           // an rvalue reference which is left alone
inline int    take    (Buffer&& b)                   { Buffer mine (std::move (b));  return mine.sum (); }   // and one which is moved from
inline int    consume (Buffer b)                     { return b.sum (); }              // passed by value, which must move it

/* A class which is given a buffer, and keeps it. */
class Holder {
  Buffer held;
public:
  Holder (Buffer b) : held (std::move (b))           {}
  int  length () const                               { return held.length (); }
  void adopt  (Buffer&& b)                           { held = std::move (b); }
};

/* A pointer which owns its buffer. */
inline std::unique_ptr<Buffer> make_owned   (int n)                                { return std::unique_ptr<Buffer> (new Buffer (n)); }
inline int                     owned_length (const std::unique_ptr<Buffer>& p)     { return p ? p->length () : -1; }
inline int                     take_owned   (std::unique_ptr<Buffer> p)            { return p->sum (); }     // which frees the buffer


/* A class which can be neither copied nor moved, which a function returns by value all the same: since C++17 the
   result is constructed where it is wanted. The wrapper has the call construct it in the object of the caller. */

class Fixture {
public:
  int id;
  static int made;
  Fixture ()                 : id (0) { ++made; }
  explicit Fixture (int n)   : id (n) { ++made; }
  Fixture (const Fixture&)             = delete;
  Fixture& operator= (const Fixture&)  = delete;
  ~Fixture ()                { --made; }
};

inline Fixture make_fixture   (int n)   { return Fixture (n); }
inline int     fixtures_made  ()        { return Fixture::made; }


/* A class which can only be moved, which a function takes by value, where the interface file does not say that the
   argument is moved: the class says so itself, and the wrapper moves from the object of the caller. */

class Crate {
public:
  int weight;
  Crate ()                       : weight (5) {}
  Crate (Crate&& other)          : weight (other.weight) { other.weight = 0; }
  Crate (const Crate&)             = delete;
  Crate& operator= (const Crate&)  = delete;
};

inline int weigh (Crate c)          { return c.weight; }
inline int look  (const Crate& c)   { return c.weight; }     // Which leaves it as it is.
