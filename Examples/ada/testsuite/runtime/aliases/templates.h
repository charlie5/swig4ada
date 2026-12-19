#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <initializer_list>

/* The templates, and the aliases of them. An instance of an alias is the type which it stands for, and no class of its own. */

template <class T> struct Box
{
  T held;
  Box (T value = T ())  : held (value) {}
  T    get () const     { return held; }
  void put (T value)    { held = value; }
  typedef T item;
  static const int width = sizeof (T);
};

template <int N> struct Number
{
  enum { value = N };
  int get () const      { return N; }
};

template <class A, class B> struct Pair { A first;  B second; };

template <int... N> struct Sum
{
  int shown () const    { int t = 0;  for (int i : {0, N...}) t = 10 * t + i;  return t; }     /* 'Sum<2, 3>' is 23. */
};

template <class... T> struct Kinds
{
  int shown () const    { int t = 0;  for (int i : {0, int (sizeof (T))...}) t = 10 * t + i;  return t; }
};

template <class T, int N> struct Array { T item [N]; };

template <class T> struct Shape
{
  virtual int area ()   { return 1; }
  virtual ~Shape ()     {}
};

template <class T> struct Traits { typedef T *pointer; };

template <class T> struct Drawer { T first;  T last;  int both () const { return int (first) * 100 + int (last); } };


template <class T>                     using Crate   = Box<T>;
template <class T>                     using Case    = Crate<T>;                         /* An alias of an alias, */
template <int N>                       using Next    = Number<(N + 1)>;                  /* one which works its argument out, */
template <class A, class B>            using Swapped = Pair<B, A>;
template <class T>                     using Twin    = Pair<T, T>;
template <class T, class U = T *>      using Beside  = Pair<T, U>;                       /* one with a default, */
template <class T, int N = 3>          using Row     = Array<T, N * 2>;
template <int... N>                    using Raised  = Sum<(N + 1)...>;                  /* and of a pack. */
template <class... T>                  using Places  = Kinds<T *...>;
template <class First, class... T>     using Rotated = Kinds<T..., First>;
template <class T>                     using Figure  = Shape<T>;
template <class T>                     using Chest   = Drawer<T>;
template <class T>                     using Pointer = typename Traits<T>::pointer;

template <class T>                     using Same      = T;                              /* Those of no class. */
template <class T>                     using Address   = T *;
template <class T>                     using Reference = T &;
template <class T>                     using Constant  = const T &;
template <class T, int N>              using List      = T [N];
template <class R, class... A>         using Call      = R (*) (A...);
template <class R, class... A>         using Function  = R (A...);

#endif
