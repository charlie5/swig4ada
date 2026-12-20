/* Directors: virtual functions which Ada cannot call through the vtable (they return, by value, a class which
   C++ constructs, or take a plain structure by value), overridden in Ada through the director of their class,
   and called by C++. */

#include <string>

struct Point { int x; int y; };                     /* A plain structure. */

class Label                                         /* A class which C++ constructs. */
{
public:
  Label ()                       : text ("none") {}
  Label (const std::string& t)   : text (t)      {}
  Label (const Label& other)     : text (other.text) {}
  ~Label ()                                      {}
  std::string text;
};

class Fixed                                         /* A class which has no constructor that takes nothing. */
{
public:
  Fixed (int v) : value (v) {}
  ~Fixed ()                 {}
  int value;
};

class Speaker
{
public:
  Speaker ()        : volume (1) {}
  Speaker (int v)   : volume (v) {}
  virtual ~Speaker () {}

  virtual int          level () const                  { return volume; }
  virtual std::string  speak (const std::string& word) { return word + "!"; }
  virtual std::string  speak (int times)               { return std::string (times, 'a'); }
  virtual Label        label () const                  { return Label ("speaker"); }
  virtual int          sum   (Point p)                 { return p.x + p.y; }
  virtual Fixed        fixed ()                        { return Fixed (7); }

  std::string reveal () { return secret (); }
  int volume;

protected:
  virtual std::string  secret ()                       { return "hidden"; }
};

inline std::string say      (Speaker* s, const std::string& w) { return s->speak (w); }
inline std::string say_n    (Speaker* s, int n)                { return s->speak (n); }
inline std::string label_of (Speaker* s)                       { return s->label ().text; }
inline int         sum_of   (Speaker* s, int x, int y)         { Point p = {x, y};  return s->sum (p); }
inline int         level_of (Speaker* s)                       { return s->level (); }
inline int         fixed_of (Speaker* s)                       { return s->fixed ().value; }

class Voice                                         /* An abstract class. */
{
public:
  virtual ~Voice () {}
  virtual std::string name  () const = 0;
  virtual int         pitch () const = 0;
};

inline std::string introduce (Voice* v) { return "I am " + v->name (); }
inline int         pitch_of  (Voice* v) { return v->pitch (); }

/* A class derived from one with a director, which has a director of its own: its director lets Ada override the
   functions which it inherits, as well as its own. */
class Talker : public Speaker
{
public:
  Talker () : Speaker (3) {}
  virtual std::string accent () { return "plain"; }
};

inline std::string accent_of (Talker* t) { return t->accent (); }


/* What a director met later: a parameter which is an rvalue reference, one which is passed by value and can only be
   moved, an operator, a constructor which the interface file adds, and a function which a derived class hides by
   another of its name. */

class Parcel                                         /* Which can be moved, and not copied. */
{
public:
  Parcel ()                    : weight (5)        {}
  Parcel (Parcel&& o)          : weight (o.weight) { o.weight = 0; }
  Parcel& operator= (Parcel&& o)                   { weight = o.weight;  o.weight = 0;  return *this; }
  Parcel (const Parcel&)            = delete;
  Parcel& operator= (const Parcel&) = delete;
  int weight;
};

class Joiner
{
public:
  Joiner ()         : count (0) {}
  Joiner (Joiner mySelf, int more) : count (mySelf.count + more) {}     /* Whose parameter is of the class, and is no 'Self'. */
  virtual ~Joiner () {}

  virtual std::string join      (std::string& left, std::string&& right)  { ++count;  return left + right; }
  virtual std::string weigh     (Parcel p)                                { return std::to_string (p.weight); }
  virtual std::string operator* (int n)                                   { return std::string (n, '*'); }
  virtual std::string hidden    ()                                        { return "joiner"; }
  virtual std::string spent     () &&                                     { return "spent"; }      /* Which has no director, */
  virtual operator    std::string ()                                      { return "as text"; }    /* nor has this: each is warned of. */

  int count;
};

class Hider : public Joiner                          /* Its 'hidden' hides the virtual function which it inherits. */
{
public:
  int hidden (int i) { return i + 1; }
};

inline std::string join_by   (Joiner* j, std::string a, std::string b) { return j->join (a, std::move (b)); }
inline std::string weigh_by  (Joiner* j)                               { Parcel p;  return j->weigh (std::move (p)); }
inline std::string times_by  (Joiner* j, int n)                        { return (*j) * n; }
inline std::string hidden_of (Joiner* j)                               { return j->hidden (); }


/* A class with a function beside one which it inherits, which differs by 'const' alone: the director declares both. (Until
   2026-12-20 both had one name there, and the spec of the director did not compile.) */

class Chime
{
public:
  virtual ~Chime () {}
  virtual std::string tone () const { return "low"; }
};

class Bell : public Chime
{
public:
  virtual std::string tone () { return "high"; }
};

inline std::string low_of  (const Chime* c) { return c->tone (); }
inline std::string high_of (Bell* b)        { return b->tone (); }


/* A class with virtual functions which take and return what the interface does not show: they are not bound, and the director leaves them
   alone, its own and those which the class inherits, also where the function takes a class by value, for which the director has an override.
   (Until 2026-12-21 that override named its types as the header does, and the wrapper did not compile; and one which a class inherits
   ended the run.) */

#ifndef SWIG
namespace lodge { namespace inner { struct Scope { int n; }; }   struct Plain { int p; }; }
#endif

namespace lodge
{
   struct Key             { int teeth; };
   struct Lodger          { virtual ~Lodger () {}
                            virtual int          told  (const inner::Scope &scope)  { return scope.n; }
                            virtual int          plain (const Plain &of, Key key)   { return of.p + key.teeth; }
                            virtual inner::Scope given ()                           { return inner::Scope {3}; }
                            virtual std::string  name  ()                           { return "lodger"; } };
   struct Tenant : Lodger { virtual std::string  room  ()                           { return "room"; } };

   inline std::string name_of (Lodger *l)   { return l->name (); }
   inline std::string room_of (Tenant *t)   { return t->room () + " of " + t->name (); }
}
