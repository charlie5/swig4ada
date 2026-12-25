/* Virtual functions whose result is of a class derived from that of the function which they override, where C++
   must adjust that result: each has a place of its own among the virtual functions of its class. */

#ifndef EXAMPLE_H
#define EXAMPLE_H


// What the functions return.

struct Pad    { virtual ~Pad () {}     int padding = 0; };
struct Flare  { virtual ~Flare () {}   virtual int hue () { return 7; }   int heat = 0; };
struct Beam   : Pad, Flare    { int width = 3; };      // 'Flare' is its second base, and not at its start.
struct Ray    : Beam          { int reach = 4; };      // 'Beam' is at its start.
struct Brace  { virtual ~Brace () {}   int bracing = 0; };
struct Spot   : Brace, Beam   { int focus = 5; };      // Nor is 'Beam' at its start.

struct Tag    { virtual ~Tag () {}     int mark = 0; };
struct Mark   : virtual Tag   { int more = 6; };       // 'Tag' is inherited virtually.

struct Plain  { int p = 0; };                          // Classes with no table.
struct Other  { int o = 0; };
struct Both   : Plain, Other  { int b = 8; };          // 'Plain' is at its start, and 'Other' is not.

#ifndef SWIG
struct Glint  : Flare         { int gleam = 9; };      // 'Flare' is at its start, which the interface is not shown.
#else
struct Glint;
#endif


// The lamps. Each function says by a number which class it is of.

struct Lamp
{
   virtual ~Lamp () {}

   virtual Flare       *lit    ()         { static Flare the;   the.heat = 10;   return &the; }
   virtual Tag         *tag    ()         { static Tag   the;   the.mark = 10;   return &the; }
   virtual const Flare &shine  () const   { static Flare the;   the.heat = 15;   return  the; }
   virtual Plain       *first  ()         { static Plain the;   the.p    = 10;   return &the; }
   virtual Other       *second ()         { static Other the;   the.o    = 10;   return &the; }
   virtual int          glow   ()         { return 1; }
};

struct Shade : Lamp
{
   virtual int   cover  ()         { return 20; }
   Beam         *lit    ()         { static Beam the;   the.heat = 11;   return &the; }     // A place of its own: 'Flare' is a second base.
   Mark         *tag    ()         { static Mark the;   the.mark = 11;   return &the; }     // And here: 'Tag' is a virtual base.
   const Beam   &shine  () const   { static Beam the;   the.heat = 16;   return  the; }     // And here, of a reference.
   Both         *first  ()         { static Both the;   the.p    = 11;   return &the; }     // None: 'Plain' is at the start.
   Both         *second ()         { static Both the;   the.o    = 11;   return &the; }     // A place of its own.
   virtual int   trim   ()         { return 21; }
};

struct Veiled : Shade     // It overrides none of them, and declares a function after them.
{
   virtual int veil () { return 50; }
};

struct Dim : Shade        // It overrides one again, by a result which needs no adjusting to that of 'Shade': no further place.
{
   Ray        *lit ()   { static Ray the;   the.heat = 12;   return &the; }
   virtual int low ()   { return 30; }
};

struct Stage : Shade      // And by one which does: a third place.
{
   Spot       *lit  ()   { static Spot the;   the.heat = 13;   return &the; }
   virtual int show ()   { return 40; }
};

struct Arena : Stage      // Which this one overrides, with no place of its own.
{
   Spot       *lit   ()   { static Spot the;   the.heat = 14;   return &the; }
   virtual int seats ()   { return 41; }
};


// One which is private, between two functions, and a public one below it.

class Hooded : public Lamp
{
public:
   virtual int hood () { return 60; }
private:
   Beam *lit () { static Beam the;   the.heat = 17;   return &the; }
public:
   virtual int brim () { return 61; }
};

struct Cowl : Hooded
{
   Beam       *lit   ()   { static Beam the;   the.heat = 18;   return &the; }
   virtual int drape ()   { return 62; }
};


// One which the interface file ignores.

struct Masked : Lamp
{
   virtual int mask ()   { return 70; }
   Beam       *lit  ()   { static Beam the;   the.heat = 19;   return &the; }
   virtual int slit ()   { return 71; }
};


// One which is pure, over one which is not, and its definition.

struct Wick : Lamp
{
   virtual Beam *lit  () = 0;
   virtual int   burn ()   { return 80; }
};

struct Candle : Wick
{
   Beam       *lit  ()   { static Beam the;   the.heat = 21;   return &the; }
   virtual int drip ()   { return 81; }
};


// One which defines a pure function.

struct Ember
{
   virtual ~Ember () {}
   virtual Flare *lit () = 0;
};

struct Coal : Ember
{
   Beam       *lit ()   { static Beam the;   the.heat = 22;   return &the; }
   virtual int ash ()   { return 90; }
};


// One whose result is of a class which the interface is not shown: whether it has a place is not known.

struct Lens : Lamp
{
   Glint      *lit   ()   { static Glint the;   the.heat = 23;   return &the; }
   virtual int grind ()   { return 95; }
};


// Classes which are inherited virtually, each with a function that returns its own class.

struct Outline
{
   virtual ~Outline () {}
   virtual Outline *self  () = 0;
   virtual int      sides () = 0;
};

struct Solid : virtual Outline
{
   virtual Solid *self  () = 0;      // A place of its own, which is pure.
   virtual int   faces () = 0;
};

struct Cube : Solid
{
   Cube       *self  ()   { return this; }
   int         sides ()   { return 4; }
   int         faces ()   { return 6; }
   virtual int edges ()   { return 12; }
};


// What is in an object which a function returns.

inline int heat_of    (Beam  *the)   { return the->heat;  }
inline int width_of   (Beam  *the)   { return the->width; }
inline int focus_of   (Spot  *the)   { return the->focus; }
inline int gleam_of   (Glint *the)   { return the->gleam; }


// What C++ finds by each place.

inline int heat_by_lamp    (Lamp        *the)   { return the->lit ()->heat; }
inline int heat_by_shade   (Shade       *the)   { return the->lit ()->heat; }
inline int width_by_shade  (Shade       *the)   { return the->lit ()->width; }
inline int heat_by_stage   (Stage       *the)   { return the->lit ()->heat; }
inline int focus_by_stage  (Stage       *the)   { return the->lit ()->focus; }
inline int heat_by_wick    (Wick        *the)   { return the->lit ()->heat; }
inline int heat_by_ember   (Ember       *the)   { return the->lit ()->heat; }
inline int heat_by_coal    (Coal        *the)   { return the->lit ()->heat; }

inline int mark_by_lamp    (Lamp        *the)   { return the->tag ()->mark; }
inline int mark_by_shade   (Shade       *the)   { return the->tag ()->mark; }
inline int shine_by_lamp   (const Lamp  *the)   { return the->shine ().heat; }
inline int shine_by_shade  (const Shade *the)   { return the->shine ().heat; }
inline int first_by_lamp   (Lamp        *the)   { return the->first ()->p; }
inline int first_by_shade  (Shade       *the)   { return the->first ()->p; }
inline int second_by_lamp  (Lamp        *the)   { return the->second ()->o; }
inline int second_by_shade (Shade       *the)   { return the->second ()->o; }

inline int glow_of         (Lamp        *the)   { return the->glow  (); }
inline int cover_of        (Shade       *the)   { return the->cover (); }
inline int trim_of         (Shade       *the)   { return the->trim  (); }
inline int veil_of         (Veiled      *the)   { return the->veil  (); }
inline int low_of          (Dim         *the)   { return the->low   (); }
inline int show_of         (Stage       *the)   { return the->show  (); }
inline int seats_of        (Arena       *the)   { return the->seats (); }
inline int hood_of         (Hooded      *the)   { return the->hood  (); }
inline int brim_of         (Hooded      *the)   { return the->brim  (); }
inline int drape_of        (Cowl        *the)   { return the->drape (); }
inline int mask_of         (Masked      *the)   { return the->mask  (); }
inline int slit_of         (Masked      *the)   { return the->slit  (); }
inline int burn_of         (Wick        *the)   { return the->burn  (); }
inline int drip_of         (Candle      *the)   { return the->drip  (); }
inline int ash_of          (Coal        *the)   { return the->ash   (); }
inline int grind_of        (Lens        *the)   { return the->grind (); }

inline int sides_by_outline (Outline    *the)   { return the->self ()->sides (); }
inline int faces_by_solid   (Solid       *the)   { return the->self ()->faces (); }
inline int edges_by_cube    (Cube       *the)   { return the->self ()->edges (); }

#endif
