// What a header of Windows declares with the sized integers of Microsoft's compilers, through the typedefs which
// 'windows.i' of SWIG's library has of them. A compiler which has no such types is given them here, as the type of C
// which each is, and the typedefs as the headers of Windows have them.

#ifndef WIN_H
#define WIN_H

#ifndef SWIG
  #ifndef _MSC_VER
    #define __int8   char
    #define __int16  short
    #define __int32  int
    #define __int64  long long
  #endif

  typedef          __int64   LONG64,  *PLONG64;
  typedef signed   __int64   INT64;
  typedef unsigned __int64   DWORD64, *PDWORD64;
  typedef          __int64   LONGLONG;
  typedef unsigned __int64   ULONGLONG;
#endif


inline LONG64     next_long64     (LONG64    i)              { return i + 1; }
inline INT64      next_int64      (INT64     i)              { return i + 1; }              // A typedef of 'signed __int64'.
inline DWORD64    next_dword64    (DWORD64   i)              { return i + 1; }
inline LONGLONG   next_longlong   (LONGLONG  i)              { return i + 1; }
inline ULONGLONG  next_ulonglong  (ULONGLONG i)              { return i + 1; }

inline LONG64     through         (PLONG64   p)              { return *p; }
inline void       halved          (PDWORD64  p)              { *p /= 2; }
inline DWORD64    spread          (LONG64 a, DWORD64 b)      { return (DWORD64) a + b; }


struct Stamp
{
  __int8    kind;
  LONG64    time;
  DWORD64   mask;
  INT64     offset;
};

inline LONG64     stamp_sum       (const Stamp& s)           { return s.kind + s.time + (LONG64) s.mask + s.offset; }

const LONG64   long_ago  = -5000000000;
const DWORD64  high_mask = (DWORD64) 0xFF << 56;

#endif
