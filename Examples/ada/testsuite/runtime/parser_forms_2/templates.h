/* The templates of which 'example.h' has instances. They are read ahead of it, so that the interface can name the instances. */

template <bool B>  struct Truth  { int which () const { return B ? 1 : 2; } };
template <int N>   struct Number { int value () const { return N; } };
template <class T> struct Kind                      { static int of () { return 0; } };
template <>        struct Kind<int>                 { static int of () { return 1; } };
template <class T> struct Kind<T *>                 { static int of () { return 10 + Kind<T>::of (); } };
template <class T> struct Kind<T &>                 { static int of () { return 20 + Kind<T>::of (); } };
template <class R, class A> struct Kind<R (A)>      { static int of () { return 30 + Kind<A>::of (); } };
template <int... N>   struct Sum     { int total () const { int sum = 0;  int all [] = { 0, N... };  for (int each : all) sum += each;  return sum; } };
template <class... T> struct Kinds   { int total () const { int sum = 0;  int all [] = { 0, Kind<T>::of ()... };  for (int each : all) sum += each;  return sum; } };
template <bool B, class T, class F> struct Choice           { typedef T type; };
template <class T, class F>         struct Choice<false, T, F> { typedef F type; };

const int THREE = 3;
const int FOUR  = 4;

constexpr bool holds ()             { return true; }
constexpr int  twice (int value)    { return 2 * value; }

struct Place { int x;   int y;   int *to;   int *to_other; };
