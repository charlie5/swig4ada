/* Declarations in namespaces, one of them nested. */

namespace geometry {

  const int Dimensions = 2;

  enum Axis { Horizontal, Vertical };

  struct Size { int width; int height; };

  inline int area (Size s)  { return s.width * s.height; }

  class Counter {
  public:
    int total;
    Counter ()         : total (0)  {}
    ~Counter ()        {}
    void add (int n)   { total += n; }
    int  get ()        { return total; }
  };

  class Figure {
  public:
    static int alive;
    Figure ()                   { alive++; }
    virtual ~Figure ()          { alive--; }
    virtual int corners ()      { return 0; }
  };

  namespace solid {

    class Box : public Figure {
    public:
      int side;
      Box (int s) : side (s)    {}
      virtual int corners ()    { return 8; }
      int volume ()             { return side * side * side; }
    };

    inline int twice (int value)   { return value * 2; }
  }

  inline int corners_of (Figure* f)   { return f->corners (); }
  inline int figures_alive ()         { return Figure::alive; }
}

/* Two types of one name in different scopes. A class which is declared in one namespace, and never shown, has the name
   of one which another namespace defines; and a typedef of a class has the name of one outside it. Each has an array
   and pointers of its own, though they are known by one name: a function which takes a pointer to a pointer of the
   second of the two, or a pointer to its typedef, is bound as any other is. */

namespace hidden { class Part; }

namespace shown {
  struct Part { int n;  double w; };
}

inline int  is_given    (const hidden::Part* p)             { return p ? 1 : 0; }
inline int  second_of   (shown::Part** list)                { return list [1]->n; }
inline void next_part   (shown::Part** at, shown::Part* p)  { *at = p; }
inline shown::Part* new_part (int n)                        { shown::Part* p = new shown::Part;   p->n = n;   p->w = 0.0;   return p; }

typedef const char* Label;

struct Tag {
  typedef int Label;
  Label   number;
  ::Label text;          /* A member of the typedef of a string, which has a package of its own. */
};

inline void  fill_tag    (Tag* t)                           { t->number = 7;  t->text = "seven"; }
inline int   number_at   (Tag::Label* numbers, int i)       { return numbers [i]; }
inline int   label_count (::Label* labels)                  { int n = 0;  while (labels [n]) ++n;  return n; }



/* A class which has a member of the name of the namespace which it is declared in ('QPDF* qpdf () const;' of
   'qpdf::BaseHandle', of qpdf). A name which follows '->' is sought among the members of the class first, so the
   wrapper names the class from the global scope where it calls a function of it. */

namespace depot {
  class Bay {
    int held;
  public:
    Bay () : held (6) {}
    int depot () const   { return held; }
    int twice () const   { return held * 2; }
  };
}



/* A library which has a class of one name in each of its namespaces ('TagLib::File', 'TagLib::MPEG::File',
   'TagLib::Ogg::File', 'TagLib::Ogg::FLAC::File' and 'TagLib::FLAC::File', of TagLib). Each is a package of the module,
   whichever namespace it is declared in, so each is named after its namespace but for the one which is declared
   outside the others, and after the namespace around that where the name is still that of another. One of them is
   declared ahead of its definition, and a function takes it before it is defined. */

namespace media {

  class Track {
  public:
    virtual ~Track ()               {}
    virtual int kind () const       { return 1; }
    int         length () const     { return 10; }
  };

  namespace mpeg { class Track; }

  int frames_of (const mpeg::Track& track);

  namespace mpeg {
    class Track : public media::Track {
    public:
      int kind () const override    { return 2; }
      int frames () const           { return 20; }
    };

    struct Header { int layer; };
  }

  namespace ogg {
    class Track : public media::Track {
    public:
      int kind () const override    { return 3; }
    };

    namespace flac {
      class Track : public ogg::Track {
      public:
        int kind () const override  { return 4; }
      };
    }
  }

  namespace flac {
    class Track : public media::Track {
    public:
      int kind () const override    { return 5; }
    };

    struct Header { int blocks; };
  }

  inline int frames_of (const mpeg::Track& track)   { return track.frames () + track.length (); }
  inline int kind_of   (const Track& track)         { return track.kind (); }

  inline ogg::flac::Track* new_ogg_flac ()          { return new ogg::flac::Track; }
}
