// Enumerations of a module which is bound with 'enumtypeunsafe.swg', which is 'enumsimple.swg' by another name: each
// is taken and returned by a constant reference, which is a pointer to the object of the caller in Ada.

#ifndef EXAMPLE_H
#define EXAMPLE_H

#include "safe.h"

enum pitch { flat = -1, natural = 0, sharp = 1 };

enum class Width : unsigned char { narrow = 2, wide = 200 };


struct Dial
{
  enum mark { off = 0, on = 3, over = 70000 };

  mark  at;

  Dial () : at (on) {}

  const mark&          marked     ()              const   { return at; }                          // A reference to its member.
  bool                 is_at      (const mark& m) const   { return m == at; }
  const mark&          turned_to  (const mark& m)         { at = m;  return m; }

  static const pitch&  tuned      (const pitch& p)        { return p; }
};


inline const pitch&  same_pitch    (const pitch& p)       { return p; }                           // The reference which it is given.
inline int           pitch_value   (const pitch& p)       { return static_cast <int> (p); }
inline pitch         opposite      (const pitch& p)       { return static_cast <pitch> (-static_cast <int> (p)); }
inline bool          are_one_pitch (const pitch& a,
                                    const pitch& b)       { return &a == &b; }

inline const Width&  same_width    (const Width& w)       { return w; }
inline int           width_value   (const Width& w)       { return static_cast <int> (w); }

inline int           toned_pitch   (const tone&  t,
                                    const pitch& p)       { return static_cast <int> (t) * 10 + static_cast <int> (p); }     // One of each module.

#endif
