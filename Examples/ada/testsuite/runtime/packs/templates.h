#ifndef TEMPLATES_H
#define TEMPLATES_H

/* The templates whose instances tell what an argument was: each gives what C++ has of its arguments. */

template <int... N> struct Sum
{
  int total () const  { int t = 0;  for (int i : {0, N...}) t += i;  return t; }
  int count () const  { return sizeof... (N); }
  int shown () const  { int t = 0;  for (int i : {0, N...}) t = 10 * t + i;  return t; }     /* 'Sum<2, 3>' is 23. */
};

template <class... T> struct Kinds
{
  int total () const  { int t = 0;  for (int i : {0, int (sizeof (T))...}) t = 10 * t + i;  return t; }
  int count () const  { return sizeof... (T); }
};

template <bool... B> struct Truths
{
  int shown () const  { int t = 0;  for (int i : {0, (B ? 1 : 2)...}) t = 10 * t + i;  return t; }
};

template <char... C> struct Letters
{
  int count () const  { return sizeof... (C); }
  int total () const  { int t = 0;  for (int i : {0, int (C)...}) t += i;  return t; }
};

template <int N> struct Number
{
  int get () const    { return N; }
};

template <class A, class B> struct Pair { A a;  B b; };

#endif
