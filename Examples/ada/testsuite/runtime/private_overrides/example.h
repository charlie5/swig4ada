/* A class may override a virtual function by one which it declares private or protected, and which its package therefore does
   not show: Ada inherits the function of the base, and the package overrides it in its private part, by a function of the
   wrapper. A type of Ada below such a class may override the function in turn and call that of its parent, as a class of C++
   does ('Shade::glow ()' within 'Bright::glow ()'). The function of the wrapper must then call the function of the class itself:
   a virtual call finds the function of Ada again, with no end (as it did until 2026-12-25).

   C++ lets no call name a function which is not accessible, so the wrapper reaches it by its address, which an explicit
   instantiation may name. The wrapper of this case is compiled with access closed ('-faccess-control'), as that of a program
   outside the suite is: nothing which is private here can be named by a call. */

struct Flare                       { virtual ~Flare () {}   virtual int hue () { return 7; }   int heat; };
struct Beam      : Flare           { Beam () { heat = 42; }   int hue () { return 8; } };

inline int &token_copies ()        { static int copies = 0;   return copies; }

struct Token                       { Token (int v = 0) : value (v) {}   Token (const Token &other) : value (other.value) { ++token_copies (); }
                                     Token &operator= (const Token &other) { value = other.value;   return *this; }   int value; };

struct Lamp
{
  Lamp () {}
  virtual ~Lamp () {}

  virtual int    glow  ()                                                  { return 1; }
  virtual int    glow  (int n) const                                       { return n; }
  virtual Flare *lit   ()                                                  { return &flare; }
  virtual int    take  (Token by_value, const Token &by_reference, int *counted)  { *counted += 1;   return by_value.value + by_reference.value; }
  virtual void   trim  (int &length) const                                 { length += 1; }
  virtual int   &dial  ()                                                  { return setting; }
  virtual Flare &spark ()                                                  { return flare; }
  virtual int    tint  (int n)                                             { return n + 1; }      /* Of two which differ in being constant alone, */
  virtual int    tint  (int n) const                                       { return n + 2; }      /* the first is bound, */
  virtual int    tone  (int n)                                             { return n + 3; }
  virtual int    tone  (int n) const                                       { return n + 4; }      /* or the constant one, where the other is ignored. */

  Flare flare;
  int   setting = 5;
};

struct Shade     : Lamp                                                    /* Each of its overrides is private, */
{
  virtual int    cover ()                                                  { return 20; }

  Beam beam;
  int  other = 6;

private:
  int    glow  ()                                                          { return 2; }
  int    glow  (int n) const                                               { return 10 * n; }
  Beam  *lit   ()                                                          { return &beam; }
  int    take  (Token by_value, const Token &by_reference, int *counted)   { *counted += 10;   return 100 * by_value.value + by_reference.value; }
  void   trim  (int &length) const                                         { length += 10; }
  int   &dial  ()                                                          { return other; }
  Beam  &spark ()                                                          { return beam; }
  int    tint  (int n)                                                     { return n + 10; }
  int    tint  (int n) const                                               { return n + 20; }
  int    tone  (int n)                                                     { return n + 30; }
  int    tone  (int n) const                                               { return n + 40; }
};

struct Dim       : Shade           { int glow () { return 4; } };          /* A class below, which overrides again, */
struct Veiled    : Shade           { virtual int veil () { return 50; } }; /* and one which does not. */

struct Hearth                      { virtual ~Hearth () {}   virtual int warm () = 0;   virtual int soot () { return 60; } };
struct Stoked    : Hearth          { private: int warm () { return 6; } }; /* A private definition of a pure function, */
struct Kiln      : Hearth          { virtual int fire () = 0;              /* and that of a class which is abstract still. */
                                     private: int warm () { return 9; } };
struct Oven      : Kiln            { int fire () { return 70; } };

inline int  lamp_glow          (Lamp *l)                                   { return l->glow (); }
inline int  lamp_glow_of       (const Lamp *l, int n)                      { return l->glow (n); }
inline int  lamp_hue           (Lamp *l)                                   { return l->lit ()->hue (); }
inline int  lamp_take          (Lamp *l, int v, int w, int *counted)       { Token a (v), b (w);   return l->take (a, b, counted); }
inline int  lamp_trim          (const Lamp *l, int length)                 { l->trim (length);   return length; }
inline int  lamp_dial          (Lamp *l)                                   { return l->dial (); }
inline int  lamp_spark         (Lamp *l)                                   { return l->spark ().hue (); }
inline int  lamp_tint          (Lamp *l, int n)                            { return l->tint (n); }
inline int  lamp_tone          (const Lamp *l, int n)                      { return l->tone (n); }
inline int  hearth_warm        (Hearth *h)                                 { return h->warm (); }
