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



/* A library which has a typedef of one name in each of its namespaces ('Ogg::FieldListMap' and
   'RIFF::Info::FieldListMap', of TagLib), and a typedef of a class of another namespace by the name of that class
   ('Ogg::Vorbis::File', a typedef of 'Vorbis::File'). A typedef is a type of the top package of the module, or a
   package of it, whichever namespace it is declared in, so it is named as a class is: after its namespace, but for
   the one which is declared outside the others. A typedef of a class which has the name that the class is bound by
   declares nothing, whether that is the name which each has in C++ or the one which each is given after its
   namespace. */

namespace media {

  typedef short Bitrate;

  namespace mpeg { typedef int  Bitrate;   typedef int  Decoder (int);    typedef int  (*Filter) (int);    typedef int  Window [2]; }
  namespace flac { typedef long Bitrate;   typedef long Decoder (long);   typedef long (*Filter) (long);   typedef long Window [3]; }

  namespace mpeg { typedef media::mpeg::Track Stream; }                        /* Two typedefs of classes, of one name.            */
  namespace ogg  { typedef media::flac::Track Stream; }

  namespace ogg  { namespace mpeg { typedef media::mpeg::Track Track; } }     /* Of 'mpeg_Track', which it is named as.           */

  typedef depot::Bay Bay;                                                      /* Of 'Bay', which keeps its name, as this one does. */

  inline Bitrate         plain_rate ()                                  { return 128; }
  inline mpeg::Bitrate   mpeg_rate  ()                                  { return 320; }
  inline flac::Bitrate   flac_rate  ()                                  { return 1411; }

  inline int             halved  (int  value)                           { return value / 2; }
  inline long            doubled (long value)                           { return value * 2; }

  inline mpeg::Decoder*  mpeg_decoder ()                                { return &halved; }
  inline flac::Decoder*  flac_decoder ()                                { return &doubled; }
  inline mpeg::Filter    halving_filter  ()                             { return &halved; }
  inline flac::Filter    doubling_filter ()                             { return &doubled; }

  inline int             decoded_mpeg  (mpeg::Decoder* by, int  value)  { return by (value); }
  inline long            decoded_flac  (flac::Decoder* by, long value)  { return by (value); }
  inline int             filtered_mpeg (mpeg::Filter   by, int  value)  { return by (value); }
  inline long            filtered_flac (flac::Filter   by, long value)  { return by (value); }

  inline int             mpeg_width (mpeg::Window* window)              { return (*window) [0] + (*window) [1]; }
  inline long            flac_width (flac::Window* window)              { return (*window) [0] + (*window) [1] + (*window) [2]; }

  inline int             frames_in (const ogg::mpeg::Track& track)      { return track.frames (); }
  inline int             frames_of_stream (const mpeg::Stream& stream)  { return stream.frames (); }
  inline int             kind_of_stream   (const ogg::Stream&  stream)  { return stream.kind (); }
  inline int             held_in   (const Bay& bay)                     { return bay.depot (); }
}


/* A type which is named from the outermost scope ('::geometry::Size', as the headers of some libraries write every
   name) is the type itself, in a typedef as in what a function takes and returns. (Until 2026-12-11 a typedef of one
   was a structure which is declared and not defined, with nothing said, and a function which took one took an
   address where C++ has the object, or the number of a literal.) */

typedef ::geometry::Size   outer_size_t;
typedef ::geometry::Axis   outer_axis_t;
typedef outer_size_t       outer_extent_t;        /* A typedef of the typedef. */

inline int                outer_area    (outer_size_t s)                 { return s.width * s.height; }
inline outer_size_t       outer_grown   (outer_size_t s, int by)         { s.width += by;  s.height += by;  return s; }
inline int                outer_extent  (const outer_extent_t& s)        { return s.width + s.height; }
inline outer_axis_t       outer_turned  (outer_axis_t a)                 { return a == ::geometry::Horizontal ? ::geometry::Vertical : ::geometry::Horizontal; }
inline ::geometry::Size   outer_square  (int side)                       { ::geometry::Size s;  s.width = side;  s.height = side;  return s; }
inline int                outer_width   (const ::geometry::Size* s)      { return s->width; }


/* A typedef of a class of a namespace, and the typedefs which name it: one within the class, which names it with no
   scope, one within the namespace and one outside it. Each is the enumeration. (Until 2026-12-18 a typedef of a class
   was entered by the name of its class alone, 'Hair::shade_t', where the core names it by its whole scope,
   'curly::Hair::shade_t': each typedef which names it then found no such type, and was a structure which is declared
   and not defined. A function which took one took an address where C++ passes a number, with nothing said, and a
   class with a member of one lost its layout.) */

namespace curly
{
  struct Hair
  {
    enum colour { blonde, ginger = 5 };

    typedef colour  shade_t;
    typedef shade_t tint_t;

    tint_t tint;
    int    length;
  };

  typedef Hair::shade_t near_t;

  inline int             near_of       (near_t s)                         { return (int) s + 10; }
}

typedef curly::Hair::tint_t far_t;

inline int                far_of        (far_t s)                        { return (int) s + 20; }
inline curly::Hair::tint_t next_tint    (curly::Hair::tint_t t)          { return t == curly::Hair::blonde ? curly::Hair::ginger : curly::Hair::blonde; }
inline int                hair_sum      (const curly::Hair& h)           { return (int) h.tint + h.length; }


/* A variable which '__asm__' gives a label has that label for its symbol, whatever its scope: of a namespace, a
   static member of a class, an object of a class, and one of an 'extern "C"' block. Ada imports each by its label,
   where one with no label is imported by the symbol which C++ makes of its name. (Until 2026-12-18 each label was
   passed over, and the variable was imported by the symbol of its name, which no object has.) */

namespace linked
{
  struct Dial
  {
    static int marks        __asm__ ("linked_marks_as_linked");
    static int plain_marks;
    int        level;
  };

  long         depth        __asm__ ("linked_depth_as_linked") = 12;
  long         plain_depth  = 13;
  Dial         a_dial       __asm__ ("linked_dial_as_linked")  = { 5 };

  inline long  depth_as_compiled ()   { return depth + plain_depth; }
  inline int   marks_as_compiled ()   { return Dial::marks + Dial::plain_marks + a_dial.level; }
}

int linked::Dial::marks       = 21;
int linked::Dial::plain_marks = 22;

extern "C" { double linked_ratio __asm__ ("linked_ratio_as_linked") = 4.5; }

inline double  linked_ratio_as_compiled ()   { return linked_ratio; }


/* A variable which is 'extern "C"' has its name alone for its symbol, whatever namespace it is in, and whether the braces
   stand in the namespace or the namespace in the braces. (Until 2026-12-19 each was imported by the symbol which C++ would
   make of its name, which no object has, with no warning: a program which used one did not link.) */

namespace plain_c
{
  struct Xl_point { int x; int y; };

  extern "C"
  {
    int                   xl_count = 1;
    Xl_point              xl_both  = {2, 3};
    extern const Xl_point xl_far;
    inline const Xl_point xl_near  = {4, 5};
    extern "C++" { int    xl_back  = 6; }          /* Which has the symbol of C++ again. */
  }

  extern "C" int xl_alone;
  int            xl_mangled = 7;
}

int plain_c::xl_alone = 8;
extern "C" { const plain_c::Xl_point plain_c::xl_far = {9, 10}; }

extern "C"
{
  namespace within_c
  {
    int xl_inner = 11;
    namespace deeper { int xl_deep = 12; }
    struct Xl_dial { static int xl_marks; };       /* A member of a class has the symbol of C++. */
  }
}

int within_c::Xl_dial::xl_marks = 13;

inline int xl_item (int which)
{
  switch (which)
  {
    case 0:  return plain_c::xl_count;
    case 1:  return 100 * plain_c::xl_both.x + plain_c::xl_both.y;
    case 2:  return 100 * plain_c::xl_far.x  + plain_c::xl_far.y;
    case 3:  return 100 * plain_c::xl_near.x + plain_c::xl_near.y;
    case 4:  return plain_c::xl_back;
    case 5:  return plain_c::xl_alone;
    case 6:  return plain_c::xl_mangled;
    case 7:  return within_c::xl_inner;
    case 8:  return within_c::deeper::xl_deep;
    default: return within_c::Xl_dial::xl_marks;
  }
}


/* A friend whose namespace declares it again, after the class, with its parameter written otherwise: 'detail::shade' there, and by
   its whole name in the core's text of the friend. The wrapper declares a friend which a class alone declares, and no other: its
   declaration of this one, with no 'constexpr', was refused, as that of the header has one which a macro hides from the tool. (On
   2026-12-20, as fmt's 'fg (detail::color_type)'.) */

#if defined (__GNUC__)
#  define FR_CONSTEXPR constexpr
#else
#  define FR_CONSTEXPR
#endif

namespace fr_outer {
inline namespace fr_inner {

namespace detail { struct fr_shade { int value; }; }

struct fr_style
{
   int level;
   friend FR_CONSTEXPR fr_style fr_of     (detail::fr_shade shade) noexcept;
   friend int                   fr_hidden (const fr_style *s)      { return s->level + 1; }      /* Which the class alone declares. */
};

constexpr inline fr_style fr_of (detail::fr_shade shade) noexcept   { return fr_style {shade.value * 2}; }

}}

/* A class whose name an enumeration of a namespace within its own has, with a member of a type which the interface does not show; a class
   with a virtual function which points to it; and a class derived from that one. And a class which a header that the interface does not
   show declares ahead, used by its name ahead of its own declaration, with a member of such a type and a virtual function, and a class
   derived from it. (Until 2026-12-22 each ended the run, as the class of the name was taken for another type: xla's 'Backend', beside
   'autotuner::Backend', in 'Service' and 'LocalService'.) */

#include "unshown_pool.h"

namespace tracking
{
   namespace inner { enum Backend { first_backend, second_backend }; }

   class Backend
   {
   public:
      Backend () : number (42)   {}
      int id () const            { return number; }

      Unshown_pool pool;
      int          number;
   };

   class Service
   {
   public:
      virtual ~Service ()        {}
      virtual int level ()       { return 7; }
      int backend_id () const    { return backend ? backend->id () : -1; }

      Backend *backend = nullptr;
   };

   class Local_service : public Service
   {
   public:
      int level () override      { return 8; }
   };

   inline Tracked *same_tracked (Tracked *t)   { return t; }

   class Tracked
   {
   public:
      virtual ~Tracked ()        {}
      virtual int weight ()      { return 3; }

      Unshown_pool pool;
   };

   class Tracked_below : public Tracked
   {
   public:
      int weight () override     { return 4; }
   };
}


/* Two classes which each have typedefs of one name: of an enumeration of each, and of numbers of two sizes. The
   typedefs of the second are declared in the package of its class, by their own names, where a typedef of a number of
   the first is a type of the top package. (Until 2026-12-24 those of the second were passed over, with nothing said, as
   the instances of a template each have the typedefs of the template: what named one was of the type which it stands
   for, and the binding had no name for it.) */

struct Oak { enum fibre { coarse, fine = 3 };        typedef fibre cut_t;   typedef int  rings_t;                             cut_t cut;   rings_t rings; };
struct Elm { enum fibre { knotty = 7, straight };    typedef fibre cut_t;   typedef long rings_t;   typedef rings_t ringed_t;   cut_t cut;   rings_t rings; };

inline int                oak_sum       (const Oak& o)                   { return (int) o.cut + o.rings; }
inline long               elm_sum       (const Elm& e)                   { return (long) e.cut + e.rings; }
inline Elm::rings_t       elm_rings     (Elm::cut_t c,  Elm::ringed_t r) { return (long) c * 1000 + r; }
inline Elm::cut_t         elm_cut       (int which)                      { return which == 0 ? Elm::knotty : Elm::straight; }


/* A namespace which uses itself, which C++ takes: 'namespace own {}  namespace own { using namespace own; }', as the
   headers of Imath and OpenEXR come to where a macro names the namespace and the one which is used alike
   ('ImathNamespace.h', bound alone). So does one which uses itself by its whole name, and so do two which use each
   other. (Until 2026-12-26 the first ended the run, at an assertion of the core: 'SwigType_inherit_scope'.) */

namespace own   {}
namespace own   { using namespace own;     struct Own_kept { int kept; };   inline int own_held ()                   { return 71; } }
namespace own   { using namespace ::own;                                    inline int own_more (const Own_kept& k)  { return k.kept + 1; } }

namespace left  { struct Left_part  { int l; }; }
namespace right { using namespace left;    struct Right_part { int r; };    inline int right_sum (const Left_part& a, const Right_part& b)  { return a.l + b.r; } }
namespace left  { using namespace right;                                    inline int left_sum  (const Left_part& a, const Right_part& b)  { return a.l - b.r; } }
