/* Classes with no virtual function which inherit a base class virtually: C++ lays each virtual base out after all
   of the rest of the object, once, and reaches it through a pointer to a table which the object holds. */

struct V  { int  v;   V () : v (10)  {} };
struct W  : virtual V { int  w;   W () : w (20)  {} };          /* 'V' in the tail of 'W'. */
struct X  : virtual V { char x;   X () : x ('x') {} };
struct Y  : W, X      { int  y;   Y () : y (40)  {} };          /* A diamond: one 'V', which 'W' and 'X' share. */
struct Z  : W         { short z;  Z () : z (5)   {} };          /* The part of 'W' which is not 'V', and then 'V'. */
struct U  : virtual W { int  u;   U () : u (6)   {} };          /* 'W', and then 'V', after 'u'. */

inline int size_of_w () { return sizeof (W); }
inline int size_of_y () { return sizeof (Y); }
inline int size_of_z () { return sizeof (Z); }
inline int size_of_u () { return sizeof (U); }

inline int  w_of        (W* p)          { return p->w; }
inline int  v_of        (W* p)          { return p->v; }
inline int  v_through_x (Y* p)          { return static_cast<X*> (p)->v; }
inline int  v_through_w (Y* p)          { return static_cast<W*> (p)->v; }
inline void set_v       (V* p, int n)   { p->v = n; }
inline int  w_of_u      (U* p)          { return p->w; }
inline int  v_of_u      (U* p)          { return p->v; }
inline int  z_of        (Z* p)          { return p->z; }

/* A virtual base which has nothing but its pointer to the table (one which is 'nearly empty'): the class which
   inherits it virtually, with no other base, shares that pointer with it at the start of the object. */
struct N  : virtual V {};
struct M  : virtual N { int m;  M () : m (7) {} };

inline int size_of_m () { return sizeof (M); }
inline int m_of      (M* p) { return p->m; }
inline int v_of_m    (M* p) { return p->v; }

/* Classes with virtual functions which inherit a base class virtually. One with no other base: its tagged type has
   no parent, and its virtual base is last, as for a class with no virtual function. Its own table lists its own
   virtual functions, one of which overrides that of the virtual base. */
struct Shape {
  int sides;
  Shape () : sides (3) {}
  virtual ~Shape () {}
  virtual int area () { return 1; }
};
struct Square : virtual Shape {
  int side;
  Square () : side (4) { sides = 4; }
  virtual int area ()   { return side * side; }      /* Overrides that of the virtual base. */
  virtual int corners () { return 4; }
};

/* And one whose virtual base has nothing but its pointer: that base is its parent, and shares the pointer. */
struct Named { virtual ~Named () {}  virtual int name () { return 7; } };
struct Label : virtual Named { int label;  Label () : label (8) {}  virtual int text () { return 9; } };

inline int sides_of       (Square* s)   { return s->sides; }      /* Through the offset of the virtual base, in the table. */
inline int area_of        (Square* s)   { return s->area (); }
inline int area_of_shape  (Shape* s)    { return s->area (); }
inline int corners_of     (Square* s)   { return s->corners (); }
inline int name_of        (Label* l)    { return l->name (); }
inline int text_of        (Label* l)    { return l->text (); }

/* A class with virtual functions whose parent is a base which it does not inherit virtually, and which has a
   virtual base too. Its record is a type extension, of the size of its class, and the virtual base is reached by
   'as_Port'. */
struct Port  { int port;   Port  () : port (10)  {}  virtual ~Port  () {}  virtual int open  () { return 1; } };
struct Plug  { int plug;   Plug  () : plug (20)  {}  virtual ~Plug  () {}  virtual int fit   () { return 2; } };
struct Cable : Plug, virtual Port {
  int length;
  Cable () : length (30) {}
  virtual int open   () { return 11; }      /* Overrides that of the virtual base, and has a place of its own. */
  virtual int fit    () { return 22; }      /* Overrides that of the parent. */
  virtual int signal () { return 33; }
};

inline int port_of   (Cable* c)  { return c->port; }
inline int length_of (Cable* c)  { return c->length; }
inline int open_of   (Cable* c)  { return c->open (); }
inline int fit_of    (Plug*  p)  { return p->fit (); }
inline int open_port (Port*  p)  { return p->open (); }


/* Classes with virtual functions which are derived from one that has a virtual base in it. Each is a type extension,
   whose record is of the size of its class: C++ has what the class adds in the tail of the part of its base which
   is not the virtual bases, and each virtual base after all else, once. */

struct Reel : Cable {                          /* Its parent has a parent, and a virtual base. */
  long turns;
  char side;
  Reel () : turns (40), side ('r') {}
  virtual int signal () { return 44; }
};

struct Drum : Reel {                           /* And one further, whose member lies in the tail of 'Reel'. */
  char mark;
  Drum () : mark ('d') {}
};

struct Tile : Square {                         /* Its parent has a virtual base, and no parent. */
  int grout;
  Tile () : grout (2) {}
  virtual int corners () { return 5; }
};

struct Frame  : virtual Shape { int width;  Frame () : width (3) {} };
struct Window : Square, Frame {                /* Two bases, which share the one 'Shape'. */
  int panes;
  Window () : panes (6) {}
};

struct Badge : Label {                         /* Its parent shares the pointer of a virtual base. */
  char pin;
  Badge () : pin ('p') {}
};

struct Inked { long ink;  char tint;  Inked () : ink (5), tint ('t') {} };
struct Stamp : virtual Named, Inked {          /* Its parent is a virtual base, and it has a base of which C++ uses the tail. */
  char seal;
  Stamp () : seal ('s') {}
};

struct Spool {                                 /* An object of such a class, as a member. */
  char tag;
  Reel reel;
  int  after;
  Spool () : tag ('s'), after (9) {}
};

inline int size_of_cable  ()   { return sizeof (Cable); }
inline int size_of_reel   ()   { return sizeof (Reel); }
inline int size_of_drum   ()   { return sizeof (Drum); }
inline int size_of_tile   ()   { return sizeof (Tile); }
inline int size_of_window ()   { return sizeof (Window); }
inline int size_of_badge  ()   { return sizeof (Badge); }
inline int size_of_stamp  ()   { return sizeof (Stamp); }
inline int size_of_spool  ()   { return sizeof (Spool); }

inline Reel* three_reels ()
{
  static Reel the_reels [3];
  the_reels [0].turns = 50;  the_reels [1].turns = 51;  the_reels [2].turns = 52;
  the_reels [1].port  = 61;
  return the_reels;
}

inline long turns_of            (Reel* r)     { return r->turns; }
inline int  mark_of             (Drum* d)     { return d->mark; }
inline int  grout_of            (Tile* t)     { return t->grout; }
inline int  panes_of            (Window* w)   { return w->panes; }
inline int  width_of            (Frame* f)    { return f->width; }
inline int  sides_through_frame (Window* w)   { return static_cast<Frame*> (w)->sides; }
inline int  pin_of              (Badge* b)    { return b->pin; }
inline int  seal_of             (Stamp* s)    { return s->seal; }
inline long ink_of              (Stamp* s)    { return s->ink; }
inline int  spool_after         (Spool* s)    { return s->after; }
inline long spool_turns         (Spool* s)    { return s->reel.turns; }


/* Classes with virtual functions whose primary base, as C++ has it, is not the first base with virtual functions
   which they name. The parent of the type is the primary base, as the table of the class begins with the table of
   that one; where the primary base has no virtual function, the type has no parent. */

struct Sign : virtual Label {                  /* 'Named' is a base of its base, which C++ takes from 'Label' for its primary base. */
  int post;
  Sign () : post (12) {}
  virtual int first  () { return 13; }
  virtual int text   () { return 14; }         /* Overrides that of 'Label', which is not primary, and has a place of its own. */
  virtual int second () { return 15; }
};

struct Board : Sign {                          /* And one which is derived from it. */
  int nails;
  Board () : nails (16) {}
  virtual int third () { return 17; }
  virtual int name  () { return 18; }          /* Overrides that of the primary base. */
};

struct Titled : virtual Named { virtual int title () { return 19; } };     /* Nothing but its pointer, and a base. */
struct Book   : virtual Titled {               /* Its primary base is 'Titled', which has a base. */
  int pages;
  Book () : pages (20) {}
  virtual int cover () { return 21; }
  virtual int title () { return 22; }
};

struct Loose  : virtual V {};                  /* Nothing but its pointer, and no virtual function. */
struct Sheet  : virtual Loose {                /* Its primary base has no virtual function, so its type has no parent. */
  int lines;
  Sheet () : lines (23) {}
  virtual ~Sheet () {}
  virtual int fold () { return 24; }
};

struct Wire   : virtual V { int gauge;  Wire () : gauge (25) {} };     /* A pointer for its virtual base, and no virtual function. */
struct Fence  : Wire, Plug {                   /* Its primary base is 'Wire', ahead of a base with virtual functions. */
  int posts;
  Fence () : posts (26) {}
  virtual int climb () { return 27; }
  virtual int fit   () { return 28; }
};

inline int size_of_sign  ()   { return sizeof (Sign); }
inline int size_of_board ()   { return sizeof (Board); }
inline int size_of_book  ()   { return sizeof (Book); }
inline int size_of_sheet ()   { return sizeof (Sheet); }
inline int size_of_fence ()   { return sizeof (Fence); }

inline int first_of  (Sign* s)     { return s->first (); }
inline int second_of (Sign* s)     { return s->second (); }
inline int third_of  (Board* b)    { return b->third (); }
inline int cover_of  (Book* b)     { return b->cover (); }
inline int title_of  (Titled* t)   { return t->title (); }
inline int fold_of   (Sheet* s)    { return s->fold (); }
inline int v_of_sheet (Sheet* s)   { return s->v; }
inline int climb_of  (Fence* f)    { return f->climb (); }
inline int v_of_fence (Fence* f)   { return f->v; }


/* Virtual bases which a class names with a part of their scope ('virtual detail::Random', within the namespace which
   holds 'detail'), as the categories of Boost's iostreams do, or by a typedef. Until 2026-12-23 such a base was taken
   for one which is not inherited virtually: it was the primary base of 'Seek_reader', and 'Seek' and the classes below
   it were laid out eight bytes larger than C++ has them. */

namespace streams
{
  struct Any_tag { };
  namespace detail { struct Random : virtual Any_tag { };   struct One_head : virtual Any_tag { }; }
  typedef detail::Random Random_alias;

  struct Reader        : virtual Any_tag { };
  struct Writer        : virtual Any_tag { };
  struct Seek_reader   : virtual Reader, virtual detail::Random { };
  struct Seek_writer   : virtual Writer, virtual detail::Random { };
  struct Seek          : virtual Seek_reader, virtual Seek_writer, detail::One_head { };
  struct Device        : virtual Any_tag { };
  struct Seek_device   : virtual Device, Seek { };
  struct Seek_aliased  : virtual Reader, virtual Random_alias { };
}

inline int size_of_seek_reader  ()   { return sizeof (streams::Seek_reader); }
inline int size_of_seek         ()   { return sizeof (streams::Seek); }
inline int size_of_seek_device  ()   { return sizeof (streams::Seek_device); }
inline int size_of_seek_aliased ()   { return sizeof (streams::Seek_aliased); }
