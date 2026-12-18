// The sized integers of Microsoft's compilers ('__int8', '__int16', '__int32' and '__int64', and each with 'unsigned'
// or 'signed' before it), in a module which does not include 'windows.i': each is the type of C of its size, taken
// and returned by value.

#ifndef EXAMPLE_H
#define EXAMPLE_H

#include "win.h"


inline          __int8    next_int8      (         __int8   i)     { return i + 1; }
inline          __int16   next_int16     (         __int16  i)     { return i + 1; }
inline          __int32   next_int32     (         __int32  i)     { return i + 1; }
inline          __int64   next_int64_too (         __int64  i)     { return i + 1; }
inline unsigned __int8    next_uint8     (unsigned __int8   i)     { return i + 1; }
inline unsigned __int16   next_uint16    (unsigned __int16  i)     { return i + 1; }
inline unsigned __int32   next_uint32    (unsigned __int32  i)     { return i + 1; }
inline unsigned __int64   next_uint64    (unsigned __int64  i)     { return i + 1; }
inline signed   __int8    next_sint8     (signed   __int8   i)     { return i + 1; }
inline signed   __int64   next_sint64    (signed   __int64  i)     { return i + 1; }

inline __int64            sum_of_all     (__int8 a, __int16 b, __int32 c, __int64 d,
                                          unsigned __int8 e, unsigned __int16 f, unsigned __int32 g, unsigned __int64 h)
                                                                   { return a + b + c + d + e + f + g + (__int64) h; }


// By a constant reference, which is a pointer in Ada, by a pointer and as an array.

inline const          __int64&  same_int64   (const          __int64& i)     { return i; }
inline const unsigned __int16&  same_uint16  (const unsigned __int16& i)     { return i; }
inline const signed   __int8&   same_sint8   (const signed   __int8&  i)     { return i; }

inline void               doubled        (__int64* i)                        { *i *= 2; }
inline __int64            sum_of         (const __int64 v [3])               { return v [0] + v [1] + v [2]; }
inline unsigned __int64   widest_of      (unsigned __int32* v, int count)    { unsigned __int64 w = 0;  for (int i = 0; i < count; ++i) if (v [i] > w) w = v [i];  return w; }


// Typedefs of them, and one of the module which is imported.

typedef          __int64   stamp_t;
typedef unsigned __int8    octet_t, *octet_at;

inline stamp_t            later          (stamp_t s, octet_t by)             { return s + by; }
inline octet_t            first_octet    (octet_at o)                        { return *o; }
inline LONG64             long_of        (stamp_t s, DWORD64 d)              { return s - (LONG64) d; }


// Members, whose places are those which the compiler gives them.

struct Sizes
{
           __int8    a;
           __int64   b;
  unsigned __int16   c;
  unsigned __int32   d;
           __int16   e;
  unsigned __int64   f;
  unsigned __int8    g [3];
           __int32   h;
  signed   __int16   i;
};

inline __int64            sizes_sum      (const Sizes& s)                    { return s.a + s.b + s.c + s.d + s.e + (__int64) s.f + s.g [0] + s.g [1] + s.g [2] + s.h + s.i; }


// Constants, a cast within a value, a size and a default argument.

const          __int64   far_off     = 5000000000;
const unsigned __int64   top_bit     = (unsigned __int64) 1 << 63;
const          __int16   low_part    = (__int16) 70000;
const unsigned __int8    cut_off     = (unsigned __int8) 300;

enum { size_of_wide = sizeof (__int64), size_of_small = sizeof (unsigned __int8), size_of_both = sizeof (__int16) + sizeof (unsigned __int32) };

inline __int64            plus           (__int64 a = 5000000000, unsigned __int8 by = 7)     { return a + by; }


// Macros whose values cast to a sized integer: each is a constant of the type of C which its cast is to. (Until
// 2026-12-18 each was left out, with nothing said: the preprocessor did not hand such a macro on, as the names begin as
// those of the compiler's own do, and the parser had no kind of type for a cast to one.)

#define WIDE_MASK         ((unsigned __int64) 0xF << 60)
#define WIDE_ONE          ((__int64) 1)
#define WIDE_BELOW        ((signed __int64) -5000000000)
#define SMALL_BELOW       ((signed __int8) -3)
#define SHORT_TOP         ((unsigned __int16) 65535)
#define MID_CUT           ((__int32) 5000000000)

inline bool               macros_are     (unsigned __int64 mask, __int64 one, signed __int64 below, signed __int8 small, unsigned __int16 top, __int32 cut)
{
  return mask == WIDE_MASK && one == WIDE_ONE && below == WIDE_BELOW && small == SMALL_BELOW && top == SHORT_TOP && cut == MID_CUT;
}


// A variable, and a class with a virtual function.

extern __int64            tally;                                             // Which the interface file defines.

struct Meter
{
  __int64   base;

  Meter () : base (1000000000000) {}
  virtual ~Meter () {}

  virtual __int64         wide           (__int64 a, unsigned __int8 b)      { return base + a + b; }
  static  unsigned __int16  scale        (unsigned __int16 s)                { return s * 2; }
};

inline __int64            measured       (Meter& m, __int64 a)               { return m.wide (a, 200); }

#endif
