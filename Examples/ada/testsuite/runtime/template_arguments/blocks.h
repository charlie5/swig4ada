// The templates whose arguments are values, and the constants which those are given by.

#ifndef BLOCKS_H
#define BLOCKS_H

#include <cstddef>

// Of each way of declaring a parameter which is a value.

template <class T, int N> struct Row
{
  T cells [N];
  int length () const { return N; }
  int spare  () const { return 0; }
};

template <int N>              struct Num   { int tag;   Num   () : tag (N)       {}  int get () const { return N; }
                                             static const int value = N;  enum { twice = N * 2 }; };
template <bool B>             struct Flag  { int low;   Flag  () : low (0)       {}  int get () const { return 0; } };
template <std::size_t N>      struct Size  { char held [N];                          int get () const { return (int) N; } };
template <char C>             struct Mark  { int tag;   Mark  () : tag (C)       {}  int get () const { return C; } };
template <class T, T V>       struct Fixed { T   held;  Fixed () : held (V)      {}  int get () const { return (int) V; } };
template <auto V>             struct Any   { int tag;   Any   () : tag (sizeof V) {} int get () const { return (int) V; } };
template <int... Is>          struct Pack  { int tag;   Pack  () : tag (sizeof... (Is)) {} int get () const { return (0 + ... + Is); } };

typedef unsigned a_count;
template <a_count N>          struct Count { int tag;   Count () : tag (N)       {}  int get () const { return N; } };

enum Hue { Red, Green = 4, Blue };
enum class Depth : unsigned char { Shallow = 1, Deep };
template <Hue H>              struct Dye   { int tag;   Dye   () : tag (H)       {}  int get () const { return H; } };

// A specialisation, which is taken only where the value of the argument is found.

template <>                   struct Flag<1 == 1>  { int low, high;  Flag () : low (1), high (2) {}  int get () const { return high; } };
template <class T, int N>     struct Kind          { int one;             Kind () : one (1)                        {} };
template <class T>            struct Kind<T, 2 + 2> { int one, two;       Kind () : one (1), two (2)               {} };
template <>                   struct Kind<char, 0x8> { int one, two, six; Kind () : one (1), two (2), six (6)      {} };

// A default which is an expression of another parameter.

template <int N, int M = N * 2> struct Span { int tag;  Span () : tag (M) {}  int get () const { return M - N; } };

// The arguments of a template are those of others within it.

template <class T, int R, int C> struct Mat
{
  static const int Cells = R * C;
  enum Edges { Edge = R + C };

  Row<T, R * C>   data;
  T               flat [R * C];

  Mat<T, C, R>   *turned  ()            { static Mat<T, C, R> m;  return &m; }
  Row<T, R * C>  *row     ()            { return &data; }
  Row<T, Cells>  *by_constant ()            { return &data; }
  Num<Cells - 1> *last    ()            { static Num<Cells - 1> n;  return &n; }
  Num<Edge>      *edge    ()            { static Num<Edge> n;  return &n; }
  Num<R - C>     *less    ()            { static Num<R - C> n;  return &n; }
  Flag<(R > C)>  *is_tall ()            { static Flag<(R > C)> f;  return &f; }
  Num<sizeof (T)> *width  ()            { static Num<sizeof (T)> n;  return &n; }
  int             takes   (const Row<T, R * C> &r) { return r.length (); }
};

template <int N> struct Offset { Num<3 - N> *above () { static Num<3 - N> n;  return &n; }  Num<N * N> *squared () { static Num<N * N> n;  return &n; } };

// A template which is a function, whose parameter has the name of a constant.

const int SIX = 6, TWO = 2;

template <int SIX> Num<SIX>     *of_its_own ()  { static Num<SIX> n;  return &n; }
template <int N>   Num<N * TWO> *doubled ()     { static Num<N * TWO> n;  return &n; }

// And so has that of a class, in what follows the ':' of a conditional.

template <int SIX, bool B> struct Pick { Num<(B ? 1 : SIX)> *picked () { static Num<(B ? 1 : SIX)> n;  return &n; } };

// A literal is of the type which holds every literal of its enumeration, so that 'None' has no sign; but within the
// braces, of that of its value: 'First' has none there, and 'Letter' is a character.

enum Mask  { None, Some = 5, All = 0xFFFFFFFF };
enum Steps { First = 1u, Wraps = (First - 2) > 0, Letter = 'a', Wide = sizeof (Letter) };

constexpr int twice (int i) { return 2 * i; }

#endif
