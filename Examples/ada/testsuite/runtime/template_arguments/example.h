// The arguments of a template which are values, each written in every way which names the same class to C++.

#ifndef EXAMPLE_H
#define EXAMPLE_H

#include "blocks.h"

const int      THREE_TWOS = TWO * 3;
const unsigned THREE      = 3;
const bool     YES        = true;
const bool     NO_SUCH    = false;
const Hue      Best       = Green;
enum { E_SIX = 6, E_TWO = 2 };
#define SUM_OF_SIX (2 + 4)

struct Limits { static const int six = 6;  static constexpr int two = 2;  enum { third = 2 }; };

template <class A> A *made () { static A a;  return &a; }

// One class, whatever way its argument is written in.

inline Row<double, 6>                     *six_1  () { return made<Row<double, 6> > (); }
inline Row<double, 2 * 3>                 *six_2  () { return six_1 (); }
inline Row<double, (2 * 3)>               *six_3  () { return six_1 (); }
inline Row<double, 0x6>                   *six_4  () { return six_1 (); }
inline Row<double, 06>                    *six_5  () { return six_1 (); }
inline Row<double, 6u>                    *six_6  () { return six_1 (); }
inline Row<double, SIX>                   *six_7  () { return six_1 (); }
inline Row<double, TWO * 3>               *six_8  () { return six_1 (); }
inline Row<double, THREE_TWOS>            *six_9  () { return six_1 (); }
inline Row<double, E_SIX>                 *six_10 () { return six_1 (); }
inline Row<double, E_TWO + 4>             *six_11 () { return six_1 (); }
inline Row<double, Limits::six>           *six_12 () { return six_1 (); }
inline Row<double, Limits::two * 3>       *six_13 () { return six_1 (); }
inline Row<double, Limits::third * 3>     *six_14 () { return six_1 (); }
inline Row<double, SUM_OF_SIX>            *six_15 () { return six_1 (); }
inline Row<double, sizeof (int) + 2>      *six_16 () { return six_1 (); }
inline Row<double, -2 + 8>                *six_17 () { return six_1 (); }
inline Row<double, (TWO > 1 ? 6 : 7)>     *six_18 () { return six_1 (); }
inline Row<double, 1 << 2 | 2>            *six_19 () { return six_1 (); }
inline Row<double, static_cast<int> (6.5)> *six_20 () { return six_1 (); }
inline Row<double, 0xFFFFFFFF + 7>        *six_21 () { return six_1 (); }    // Of an 'unsigned', which wraps.
inline Row<double, Num<3>::value * 2>     *six_22 () { return six_1 (); }
inline Row<double, Num<3>::twice>         *six_23 () { return six_1 (); }

// An argument has the type of its parameter.

inline Flag<true>              *flag_1 () { return made<Flag<true> > (); }
inline Flag<1>                 *flag_2 () { return flag_1 (); }
inline Flag<YES>               *flag_3 () { return flag_1 (); }
inline Flag<(TWO < 3)>         *flag_4 () { return flag_1 (); }
inline Flag<YES && !false>     *flag_5 () { return flag_1 (); }
inline Flag<TWO == 3>          *flag_6 () { return made<Flag<false> > (); }
inline Size<THREE>             *size_1 () { return made<Size<3> > (); }
inline Size<sizeof (short) + 1> *size_2 () { return size_1 (); }
inline Count<1 + 2>            *count_1 () { return made<Count<3> > (); }
inline Mark<'a' + 1>           *mark_1 () { return made<Mark<'b'> > (); }
inline Mark<98>                *mark_2 () { return mark_1 (); }
inline Fixed<bool, 1>          *fixed_1 () { return made<Fixed<bool, true> > (); }
inline Fixed<short, 2 * 3>     *fixed_2 () { return made<Fixed<short, 6> > (); }
inline Num<-5 + 2>             *minus_3 () { return made<Num<-3> > (); }
inline Num<Green + 1>          *hue_5 () { return made<Num<5> > (); }
inline Num<Green>              *hue_4 () { return made<Num<4> > (); }
inline Num<(int) Depth::Deep>  *depth_2 () { return made<Num<2> > (); }
inline Num<(None - 1 > 0)>     *no_sign_1 () { return made<Num<1> > (); }
inline Num<Wraps + Wide>       *within_2 () { return made<Num<2> > (); }
inline Num<sizeof (None) + 0>  *size_4 () { return made<Num<4> > (); }
inline Dye<Best>               *dye_1 () { return made<Dye<Green> > (); }
inline Pack<1, 1 + 1, THREE>   *pack_1 () { return made<Pack<1, 2, 3> > (); }

// One of 'auto' has its type from the argument: these are four classes.

inline Any<1 + 2>              *of_int () { return made<Any<3> > (); }
inline Any<THREE>              *of_unsigned () { return made<Any<3u> > (); }
inline Any<THREE * 1ul>        *of_long () { return made<Any<3ul> > (); }
inline Any<(TWO > 1 ? true : NO_SUCH)> *of_a_choice () { return made<Any<true> > (); }
inline Any<!false>             *of_bool () { return made<Any<true> > (); }

inline Kind<int, 2 * 2>        *kind_of_4 () { return made<Kind<int, 4> > (); }
inline Kind<int, 5>            *kind_of_5 () { return made<Kind<int, 5> > (); }
inline Kind<char, 4 * 2>       *kind_of_8 () { return made<Kind<char, 8> > (); }

inline Span<3>                 *a_span_1 () { return made<Span<3> > (); }
inline Span<3, 6>              *a_span_2 () { return a_span_1 (); }
inline Span<1 + 2, TWO * 3>    *a_span_3 () { return a_span_1 (); }

// A name is that of its own scope.

namespace apart
{
  const int TWO  = 3;
  const int SAME = TWO;

  inline Num<TWO>  *here () { return made<Num<3> > (); }

  struct Nest
  {
    static const int TWO = 4;

    Num<TWO>         *own    () { return made<Num<4> > (); }
    Num<TWO + 1>     *more   () { return made<Num<5> > (); }
    Num<apart::TWO>  *around () { return made<Num<3> > (); }
    Num<::TWO * 1>   *outer  () { return made<Num<2> > (); }
  };

  template <class T> struct Bin
  {
    static const int TWO = sizeof (T);

    Num<TWO>     *own  () { return made<Num<sizeof (T)> > (); }
    Num<TWO * 2> *more () { return made<Num<2 * sizeof (T)> > (); }
  };
}

inline Num<apart::SAME>      *as_there () { return made<Num<3> > (); }       // Whose value names the 'TWO' which is 3.
inline Num<apart::SAME + 1>  *after () { return made<Num<4> > (); }

// The call of a function is not worked out, so this is left out, with a warning, though there is a 'Num<2>' and a 'Num<3>'.

inline Num<1 + twice (1)>    *by_a_call () { return made<Num<3> > (); }

// Where an instance may stand.

typedef Row<double, 12 / 2> a_row_of_six;

struct Tray
{
  static const int wide = 3;

  Row<double, 2 * 3> whole;
  int                after;
  Row<double, wide * 2> *seen;

  Tray () : after (7), seen (&whole) { for (int i = 0; i < 6; ++i) whole.cells [i] = i + 0.5; }
};

struct Longer : Row<double, TWO * 3>
{
  int more;
  Longer () : more (9) { cells [5] = 5.5; }
};

inline double       sum_of      (Row<double, 3 + 3> r)            { double s = 0;  for (int i = 0; i < 6; ++i) s += r.cells [i];  return s; }
inline double       first_of    (const Row<double, 7 - 1> &r)     { return r.cells [0]; }
inline a_row_of_six filled_with (double d)                        { a_row_of_six r;  for (int i = 0; i < 6; ++i) r.cells [i] = d;  return r; }
inline Row<Row<double, 2 * 3>, 1 + 1> *nested ()                  { return made<Row<Row<double, 6>, 2> > (); }
inline int          which       (Row<double, 2 * 3> *)            { return 6; }
inline int          which       (Row<double, 4 * 2> *)            { return 8; }

#endif
