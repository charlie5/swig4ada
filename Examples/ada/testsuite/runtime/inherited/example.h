#include <memory>

/* Constructors which a class inherits from its base, by a using declaration. C++ takes no account of where such a
   declaration is written: each constructor has the access which it has in the base. Neither the copy constructor of the
   base is inherited, nor a default constructor which the base has not. (The core gave a declaration in a private part
   no symbol, so that 'Graded' inherited nothing, and 'Weighed', which inherits those of 'Graded', had no constructor at
   all; it copied the copy constructor of the base, 'Graded (const Measure&)', whose wrapper does not compile; and the
   Ada module took an abstract class with no constructor of its own to have a default one, 'Graded ()', which C++ does
   not give it. Found by 'XmpValue' of Exiv2.) */

class Measure
{
public:
  explicit Measure (int kind) : kind_ (kind) {}
  Measure (int kind, int scale) : kind_ (kind * scale) {}
  virtual ~Measure () = default;

  virtual int count () const = 0;
  virtual int grade () const   { return kind_; }
  int         kind  () const   { return kind_; }

protected:
  Measure (const Measure&) = default;          // Which no class inherits.

private:
  virtual Measure* clone_ () const = 0;        // A pure virtual function which is private: a place holder has its place.
  int kind_;
};

class Graded : public Measure                  // Abstract still, with the constructors of its base and none of its own.
{
  using Measure::Measure;                      // In its private part.

public:
  int twice () const   { return 2 * kind (); }

  /* A function which overrides one that is private in the base has the place of that one, which a place holder holds:
     it is no new virtual function, and the places after it are where C++ has them. (It was declared a new primitive of
     Ada, as the core does not say that it overrides, and took a place of its own: 'after', below, was called where
     another function is. Found by 'clone_' of Exiv2's 'StringValueBase'.) */

protected:
  Graded* clone_ () const override = 0;
};

class Weighed : public Graded                  // Concrete, with the constructors of 'Graded', which are those of 'Measure'.
{
public:
  using Graded::Graded;

  int         count () const override   { return 3; }
  virtual int after () const            { return 99; }
  Weighed*    copied () const           { return clone_ (); }

protected:
  Weighed* clone_ () const override     { return new Weighed (*this); }
};

inline int count_of (const Measure* m)   { return m->count (); }
inline int grade_of (const Measure* m)   { return m->grade (); }
inline int after_of (const Weighed* w)   { return w->after (); }


/* A pure virtual function which cannot be bound, as a type of it is not shown: a place holder has its place, which is
   abstract. A class which defines the function is one which C++ constructs, and so one of which Ada declares an
   object: its definition cannot be bound either, and overrides the place holder by one which is not abstract. ('Page'
   was an abstract type of Ada. Found by 'DateValue' of Exiv2, which defines the 'write (std::ostream&)' of 'Value'.) */

#ifndef SWIG
struct Stream { int written = 0; };
#endif

class Printed
{
public:
  virtual ~Printed () = default;

  virtual int  before () const            { return 1; }
  virtual void print  (Stream& s) const = 0;
  virtual int  after  () const            { return 2; }
};

class Page : public Printed
{
public:
  void print (Stream& s) const override   { s.written += 10; }
  int  after () const override            { return 20; }
};

inline int print_of (const Printed* p)    { Stream s;   p->print (s);   return s.written + p->after (); }


/* A member which cannot be assigned, in a class which is derived from one with virtual functions, where a member is
   reached by functions of the wrapper: it is given one which reads it, and none which sets it. (It was given both, and
   the one which sets a 'std::unique_ptr' does not compile. Found by 'RemoteIo::p_' of Exiv2.) */

class Bound : public Page
{
public:
  Bound () : owned (new int (5)), plain (6) {}

  std::unique_ptr<int> owned;
  int                  plain;

  int held () const   { return *owned + plain; }
};


/* A member of a class which cannot be assigned for what it holds, in such a class: it too is given a function which
   reads it, and none which sets it. C++ deletes the assignment of a class which holds a 'std::unique_ptr' and declares
   none of its own, and the core does not see that; a class which declares its own is assigned as it says. (Until
   2026-12-18 each was given both functions, and the wrapper of the first did not compile.) */

struct Clasp
{
  std::unique_ptr<int> grip;
  int                  turns;

  Clasp () : grip (new int (3)), turns (4) {}
};

struct Hinge
{
  std::unique_ptr<int> pin;
  int                  swings;

  Hinge () : pin (new int (1)), swings (2) {}
  Hinge& operator= (const Hinge& other)   { swings = other.swings;   return *this; }
};

class Fastened : public Page
{
public:
  Fastened () : count (7) {}

  Clasp clasp;        /* Read, and not set. */
  Hinge hinge;        /* Read and set.      */
  int   count;

  int total () const   { return clasp.turns + hinge.swings + count; }
};


/* A ring of classes which closes through a base class: 'Entry' has a function which takes a pointer to a 'Shelf',
   which has functions that take a pointer to a 'Volume', which is derived from 'Entry'. The package of a derived class
   needs the whole of that of its base, so 'Entry' has a limited view of 'Shelf'. (That a derived class needs its base
   was not counted, each of the three was given the whole of the next, and none of their specs compiled. Found by
   'Metadatum', 'ExifData' and 'Exifdatum' of Exiv2.) */

class Shelf;

class Entry
{
public:
  virtual ~Entry () = default;

  virtual int size () const   { return 1; }
  int listed (const Shelf* s) const;
};

class Volume : public Entry
{
public:
  int size () const override   { return 5; }
};

class Shelf
{
public:
  void add (const Volume* v)   { total += v->size (); }
  int  total = 0;
};

inline int Entry::listed (const Shelf* s) const   { return s->total + size (); }


/* A structure which is nested in a class has a package of its own, beside the top one. Where a literal of an
   enumeration of the top package has its name in another case, the package is given a suffix, as one is which has the
   name of a type there. ('Tone' had the package 'inherited.Tone', beside the literal 'tone', and neither spec compiled.
   Found by 'DateValue::Date' of Exiv2, beside the literal 'date'.) */

enum Surface { matt, tone, gloss };

class Paint
{
public:
  struct Tone { int depth;   Surface surface; };

  Tone toned () const   { Tone t;   t.depth = 4;   t.surface = tone;   return t; }
};


/* A virtual function whose name is that of another of its class but for the case ('bool Peek (char&) const;' and
   'virtual bool peek (char&) const = 0;' of PoDoFo's 'InputStreamDevice') has a name and a place of its own. A class
   which defines it overrides it, and the virtual function which the class declares after it has the place which C++
   gives it. (Until 2026-12-20 a place holder had its place, and what defines it was no primitive.) */

class Reader
{
public:
  virtual ~Reader () {}
  int Peek ()   { return peek (); }
protected:
  virtual int peek   () = 0;
  virtual int ending ()   { return 1; }
};

class Span : public Reader
{
protected:
  int peek () override    { return 4; }
public:
  virtual int length ()   { return 3; }
};


/* A function which is private and overrides one of the second base of its class, which is not the parent of the Ada
   type ('getContentsObject' of PoDoFo's 'PdfPage', of its second base 'PdfCanvas'), has a place of its own among
   the virtual functions of its class, which is held, so that the one which follows it has its own. */

class Element
{
public:
  virtual ~Element () {}
  int tag = 1;
};

class Canvas
{
public:
  virtual ~Canvas () {}
  virtual int bounds () const = 0;
  int drawn ()   { return contents () + bounds (); }
protected:
  virtual int contents () = 0;
};

class Sheet : public Element, public Canvas
{
public:
  int bounds () const override   { return 7; }
private:
  int contents () override       { return 5; }
public:
  virtual int after () const     { return 9; }
};


/* So has a virtual function which differs from the other of its name by what it returns too, though Ada has one type
   for both, a reference and a pointer to a class ('PdfObject& GetDescendantFontObject ();' and 'virtual PdfObject*
   getDescendantFontObject ();' of PoDoFo's 'PdfFont'). (What a function returns was taken for a part of its
   parameters, so the two were not seen to be one profile of Ada: 'Composite' declared 'getGlyph' a new virtual
   function, beyond the places which C++ has. Found by the fonts of PoDoFo 1.1.3.) */

struct Glyph { int width; };

class Font
{
public:
  Font ()   { plain.width = 10; }
  virtual ~Font () {}
  Glyph& GetGlyph ()   { return *getGlyph (); }
protected:
  virtual Glyph* getGlyph ()   { return &plain; }
  virtual int    kind     ()   { return 1; }
  Glyph plain;
};

class Composite : public Font
{
public:
  Composite ()   { wide.width = 20; }
protected:
  Glyph* getGlyph () override   { return &wide; }
  Glyph  wide;
public:
  virtual int count ()   { return 30; }
};


/* A virtual function which is not public, cannot be bound, and overrides one whose place a base holds: the core does
   not say of such a function that it overrides, and it has that place all the same, and none of its own. Where the
   one which it overrides is pure, its class is one which C++ constructs. ('Loaded' gave each a place beyond those
   of C++, so that 'loaded' was called two places on, and was an abstract type of Ada. Found by
   'ExportType3GlyphData' of PoDoFo's 'PdfFontMetricsObject' and 'embedFontFileSubset' of its 'PdfFontCIDCFF'.) */

class Metrics
{
public:
  virtual ~Metrics () {}
  int exported () const   { Stream s;   export_to (s);   return s.written; }
protected:
  virtual void export_to (Stream& s) const   { s.written += 1; }
};

class Based : public Metrics
{
public:
  virtual int base () const   { return 2; }
  int embedded ()             { Stream s;   embed (s);   return s.written; }
protected:
  virtual void embed (Stream& s) = 0;
};

class Loaded : public Based
{
protected:
  void export_to (Stream& s) const override   { s.written += 40; }
  void embed     (Stream& s) override         { s.written += 60; }
public:
  virtual int loaded () const                 { return 50; }
};


/* Two functions which Ada cannot tell apart, as one is constant, and which override those of the second base of
   their class: each has a place of its own among the virtual functions of the class, and that of the one which is
   left out is held. (It had none, as the core says that it overrides, so each function after it was one place
   early: 'has' was called for 'count'. Found by the two 'GetValue' of PoDoFo's 'PdfNameTrees', of its second base
   'PdfNameTreeOperations'.) */

class Operations
{
public:
  virtual ~Operations () {}
  virtual const Glyph* found (int key) const = 0;
  virtual Glyph*       found (int key)       = 0;
  virtual bool         has   (int key) const = 0;
  int probed ()   { return has (1) ? found (1)->width : -1; }
};

class Trees : public Element, public Operations
{
public:
  Trees ()   { held.width = 6; }
  const Glyph* found (int key) const override   { return key == 1 ? &held : nullptr; }
  Glyph*       found (int key) override         { return key == 1 ? &held : nullptr; }
  bool         has   (int key) const override   { return key == 1; }
  virtual int  count () const                   { return 8; }
private:
  Glyph held;
};


/* A member of a derived class whose name is a macro by the end of the header. The functions of the wrapper which get
   and set it name the member, and the wrapper includes the header whole, so the macro is put aside for them. (Until
   2026-12-18 it was not: the functions got and set the member which the macro names.) */

class Marked_base
{
public:
  virtual ~Marked_base () = default;
  int base_mark = 1;
};

class Marked : public Marked_base
{
public:
  int  mark_lead   = 2;
  long mark_follow = 3;
  long sum () const   { return base_mark + 10 * mark_lead + 100 * mark_follow; }     // Ahead of the macro.
};

#define mark_lead   mark_follow


/* Conversion operators which a using declaration brings in, one to a type with a scope. */

namespace paint_box { struct Tint { int level; }; }

struct Mixer
{
   operator paint_box::Tint () const   { paint_box::Tint t = {3};   return t; }
   operator int             () const   { return 4; }
};

struct Toned : private Mixer
{
   using Mixer::operator paint_box::Tint;
   using Mixer::operator int;
};


/* The constructors which a class takes from a base that the interface does not show, as a header which is not included has it. The
   base may have no default constructor, and then the class has none: 'new_Item' of 'Unseen_below' makes no object, and leaves an
   exception pending. Where the base has one, so has the class, 'Unseen_with', which says so of itself, and 'Unseen_left'. The
   compiler alone knows which it is. One which declares a default constructor has that, and one whose base is shown has what C++ gives
   it. (Until 2026-12-20 the wrapper named a constructor which C++ did not give, and did not compile; and on that day no such class was
   given a 'new_Item', nor was one which says that it has the compiler's, 'Unseen_defaulted' and 'Unseen_with'.) */

#ifndef SWIG
template <class T> struct Unseen   { T kept;   Unseen (T first, int second) : kept (first + second) {} };
template <class T> struct Unseen_1 { T kept;   Unseen_1 () : kept (7) {}   Unseen_1 (T first, int second) : kept (first * second) {} };
#endif

struct Unseen_below     : Unseen<int>   { using Unseen<int>::Unseen;   int twice () const { return 2 * kept; } };
struct Unseen_defaulted : Unseen<int>   { using Unseen<int>::Unseen;   Unseen_defaulted () = default;   int twice () const { return 2 * kept; } };
struct Unseen_declared  : Unseen<int>   { using Unseen<int>::Unseen;   Unseen_declared () : Unseen<int> (5, 6) {}   int twice () const { return 2 * kept; } };
struct Unseen_held                      { Unseen_below held;   int after; };
struct Unseen_further   : Unseen_below  { };
struct Unseen_with      : Unseen_1<int> { using Unseen_1<int>::Unseen_1;   Unseen_with () = default;   int twice () const { return 2 * kept; } };
struct Unseen_left      : Unseen_1<int> { using Unseen_1<int>::Unseen_1;   int twice () const { return 2 * kept; } };
struct Unseen_within                    { Unseen_with held;   int after;   int sum () const { return held.kept + after; } };

template <class T> struct Shown_made  { T kept;   Shown_made () : kept (3) {}   Shown_made (T first) : kept (first) {} };
struct Shown_below      : Shown_made<int>   { using Shown_made<int>::Shown_made;   int twice () const { return 2 * kept; } };

inline Unseen_below *unseen_below ()    { static Unseen_below it (20, 1);   return &it; }
inline Shown_below  *shown_below  ()    { return new Shown_below; }
inline Unseen_below  unseen_given (int v)                  { return Unseen_below (v, 1); }     /* Not bound, as its layout is not known. */
inline int           unseen_taken (Unseen_defaulted it)    { return it.kept; }                 /* The wrapper holds an object which it cannot make. */


/* The constructors which a class declares, where a base that the interface does not show may keep C++ from making an object
   by them: a pure function of that base which the class does not define makes it abstract ('Unseen_abstract'), and an
   'operator new' which that base deletes keeps it from being made by 'new' ('Unseen_banned'). The compiler alone knows, and is
   asked (2026-12-23, as it is of the default constructor above): 'new_Item' makes no object then, and leaves an exception
   pending, and one which can be made is made, the base being one of a base too ('Unseen_deeper'). (Until then the wrapper made
   the object, and did not compile where C++ makes none.) */

#ifndef SWIG
struct Unseen_pure   { virtual int pure () const = 0;   virtual ~Unseen_pure () {}   int base_kept = 3; };
struct Unseen_no_new { void *operator new (std::size_t) = delete;   int base_kept = 4; };
#endif

struct Unseen_abstract : Unseen_pure     { Unseen_abstract (int v) : v (v) {}   Unseen_abstract (int a, double b) : v (a + (int) b) {}   int v; };
struct Unseen_banned   : Unseen_no_new   { Unseen_banned (int v) : v (v) {}   int v;   int sum () const { return v + base_kept; } };
struct Unseen_concrete : Unseen_pure     { Unseen_concrete (int v, double w) : v (v + (int) w) {}   int pure () const override { return v; }   int v;
                                           int sum () const { return v + base_kept; } };
struct Unseen_deeper   : Unseen_abstract { Unseen_deeper (int v) : Unseen_abstract (v, 0.5) {}   int pure () const override { return 2 * v; }
                                           int sum () const { return pure () + base_kept; } };
