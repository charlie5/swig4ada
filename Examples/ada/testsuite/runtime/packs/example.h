#include "templates.h"

/* A pack of values, and an expression of one, among the arguments of a base class. */

template <int... N> struct Plain       : Sum<N...>                        {};
template <int... N> struct Next        : Sum<(N + 1)...>                  {};
template <int... N> struct Doubled     : Sum<2 * N...>                    {};
template <int... N> struct Tripled     : Sum<N * 3 ...>                   {};
template <int... N> struct Negated     : Sum<-N...>                       {};
template <int... N> struct Chosen      : Sum<(N < 2 ? 8 : N)...>          {};
template <int... N> struct Cast        : Sum<int (N)...>                  {};
template <int... N> struct Above_one   : Truths<(N > 1)...>               {};

/* A pack which is not the last argument, or stands beside another expansion of itself. */

template <int... N> struct Between     : Sum<9, (N + 1)..., 5>            {};
template <int... N> struct Ahead       : Sum<N..., 5>                     {};
template <int... N> struct Twice_over  : Sum<(N + 1)..., N...>            {};
template <char... C> struct Spelt      : Letters<C..., '!'>               {};

/* How many there are, by itself and within an expansion; and what a fold gives. */

template <int... N> struct Counted     : Sum<sizeof... (N)>               {};
template <int... N> struct With_count  : Sum<(N + sizeof... (N))...>      {};
template <int... N> struct Folded      : Sum<(N - ...)>                   {};
template <int... N> struct From_ten    : Sum<(10 - ... - N)>              {};
template <int... N> struct And_five    : Sum<(N + ... + 5)>               {};
template <int... N> struct All_above   : Truths<((N > 0) && ...)>         {};

/* A pack of types. */

template <class... T> struct Sizes     : Sum<sizeof (T)...>               {};
template <class... T> struct And_char  : Kinds<T..., char>                {};
template <int... N>   struct Numbers   : Kinds<Number<(N + 1)>...>        {};

/* A base class for each, among others. */

struct First  { int first = 1; };
struct Last   { int last  = 4; };
struct Second { int second = 2; };
struct Third  { int third  = 3; };

template <int... N>   struct Each      : Number<(N + 1)>...               { int own = 7; };
template <class... T> struct Joined    : First, T..., Last                { int own = 9; };

/* More than one pack, which a partial specialisation finds, and a parameter which is a value beside one. */

template <class S, class T> struct Laid_end_to_end;
template <class S, class T> struct Added;
template <class S, class T> struct Zipped;
template <int K, class S>   struct Scaled;

template <int... N, int... M>     struct Laid_end_to_end<Sum<N...>, Sum<M...> > : Sum<N..., 7, M...>      {};
template <int... N, int... M>     struct Added<Sum<N...>, Sum<M...> >           : Sum<(N + M)...>         {};
template <class... A, class... B> struct Zipped<Kinds<A...>, Kinds<B...> >      : Kinds<Pair<A, B>...>    {};
template <int K, int... N>        struct Scaled<K, Sum<N...> >                  : Sum<(K * N)...>         {};

/* The members of a class. */

template <int... N> struct Holder
{
  int       held [sizeof... (N)];
  int       after;
  unsigned  low  : sizeof... (N);
  unsigned  high : sizeof... (N) + 3;

  static const     int COUNT        = sizeof... (N);
  static constexpr int VALUES  []   = {N...};
  static constexpr int SQUARES [sizeof... (N)] = {(N * N)...};

  enum { TOTAL = (N + ... + 0),   SIZE = sizeof... (N) };

  typedef Sum<(N + 1)...> next_sum;

  next_sum * next ()                                                  { static next_sum it;  return &it; }
  int take (const Sum<(N + 1)...> * s, int times = (N * ... * 1))     { return s->total () * times; }
  int add  (const Number<N> &... numbers)                             { return (numbers.get () + ... + 0); }

  int  set_high (int value)     { high = value;  return low; }
  int  size_of  () const        { return sizeof (*this); }

  /* The pack of a member is another: what is declared with it is for an instance of the member. */
  template <int... M> int own (int (&a) [sizeof... (M)], Sum<M...> * s)     { return s->count (); }
};

template <int... N> int take_next (const Sum<(N + 1)...> * s, const Sum<N...> * t)     { return 100 * s->shown () + t->shown (); }

/* The width of a bit field which a parameter gives, with no pack. */

template <int N> struct Fields
{
  unsigned  low  : N;
  unsigned  high : N + 1;
  unsigned  last : 3;

  int shown () const     { return 10000 * low + 100 * high + last; }
};
