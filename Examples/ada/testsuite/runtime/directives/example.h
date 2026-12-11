/* A library whose binding the interface file changes with directives. */

struct Reading { int raw;  int hidden_detail;  double value; };

class Sensor {
public:
  int    id;
  int    internal_state;
  Sensor (int i) : id (i), internal_state (0), last (0)  {}

  int    read         ()                 { return last = id * 10; }
  int    read_raw     (int scale)        { return id * scale; }
  void   secret       ()                 { internal_state = 99; }
  int    begin        ()                 { return 1; }            /* A reserved word of Ada. */
  int    type         ()                 { return 2; }            /* Another. */
  int    get_Last     ()                 { return last; }
  bool   operator<    (const Sensor& o) const   { return id < o.id; }
  int    operator[]   (int i) const      { return id + i; }
  Sensor operator-    () const           { return Sensor (-id); }

private:
  int    last;
};

inline int   old_name       (int a)                      { return a + 1; }
inline int   not_wanted     (int a)                      { return a; }
inline void  output_pair    (int in, int* sum, int* product)   { *sum = in + in;  *product = in * in; }
inline int   sum_bytes      (const unsigned char* data, int count)   { int s = 0;  for (int i = 0; i < count; i++) s += data [i];  return s; }
inline int   end            (int a)                      { return a * 2; }       /* A reserved word of Ada. */
inline int   _leading       (int a)                      { return a * 3; }       /* Not an identifier of Ada. */
inline int   trailing_      (int a)                      { return a * 4; }
inline int   double__under  (int a)                      { return a * 5; }
inline int   checked        (int a)                      { return a; }

/* Functions which give their caller a new object ('%newobject'), which the caller frees as the interface says: a
   string which is made by 'new []', and an object of a class, by a typemap of the interface file. */

struct Token { int number;  static int alive;  Token (int n) : number (n) { ++alive; }  ~Token () { --alive; } };

inline char*  new_text    (int count)   { char* text = new char [count + 1];  for (int i = 0; i < count; i++) text [i] = 'a';  text [count] = 0;  return text; }
inline char*  new_text    ()            { return new_text (3); }
inline Token* new_token   (int n)       { return new Token (n); }
inline int    tokens_alive ()           { return Token::alive; }

/* A class whose objects are counted ('%refobject', '%unrefobject'): a new one has a reference for its caller, who gives
   it back, and the object deletes itself when none is left. */

struct Tally {
  int references;
  static int alive;
  Tally () : references (0)               { ++alive; }
  ~Tally ()                               { --alive; }
  void take ()                            { ++references; }
  void give ()                            { if (--references == 0) delete this; }
};

inline Tally* new_tally    ()             { return new Tally; }
inline int    tallies_alive ()            { return Tally::alive; }

struct Press {
  int made;
  Press () : made (0)                   {}
  char*        print ()                 { ++made;  return new_text (made); }
  static char* stamp ()                 { return new_text (5); }
};

#define      HIDDEN_LIMIT   5
#define      SHOWN_LIMIT    6


/* Names which are reserved words of the later versions of Ada: 'some', of Ada 2012, and 'parallel', of Ada 2022. (Until
   2026-12-11 the tool knew neither: a declaration which is named 'some' was written by that name, in a spec which did
   not compile.) */

enum class Share { nothing, some, everything };

struct Portion
{
  int    some;                                                   /* A member. */
  int    parallel;

  int    more         (int some) const   { return this->some + some; }           /* A parameter. */
};

int          parallel      = 7;                                                  /* A variable. */

inline int   some          (int a)                      { return a + 10; }       /* A function. */
inline int   share_of      (Share s)                    { return (int) s; }
inline int   read_parallel ()                           { return parallel; }
inline int   portion_sum   (const Portion* p)           { return p->some + p->parallel; }
