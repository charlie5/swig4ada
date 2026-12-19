/* The templates and the classes by which 'example.h' shows what an argument was read as. */

#ifndef PARSER_FORMS_3_TEMPLATES
#define PARSER_FORMS_3_TEMPLATES

struct Place                          { int x, y;   static constexpr int width = 3;   static constexpr bool flat = true; };
struct Other                          { int z; };

template <bool B> struct Truth        { enum { value = B };   int which () const { return B ? 1 : 2; } };
template <int N>  struct Number       { enum { value = N };   int get   () const { return N; } };
template <class A, class B> struct Pair  {};

template <class T> struct Sequence    { typedef T type; };
template <class T> Sequence<T> make   (T a, T b);
template <class T> T           declared ();

#endif
