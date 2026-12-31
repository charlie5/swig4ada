/* Forms which upstream's parser refuses, as the second list of the GUI's faults gave them (2026-12-19), with those beside each.
   The classes which are derived from an instance show what its argument was read as: the instance gives them their functions. */

#include "templates.h"


/* A comparison in an argument: the '<' opens no template. */

struct Narrow      : Truth<sizeof (int) < 4> {};
struct Wide        : Truth<(sizeof (int)) < 8> {};
struct In_order    : Truth<THREE < FOUR> {};
struct Of_numbers  : Truth<5 < FOUR> {};
struct With_more   : Truth<sizeof (int) < 8 && sizeof (char) < 2> {};
struct Two_of_them : Truth<sizeof (char) < sizeof (int)> {};
struct Shifted     : Truth<1 << 2 < 8> {};
struct Of_a_member : Truth<sizeof (Number<3>) < sizeof (Place)> {};

template <int N>   struct Below_four : Truth<N < 4> {};
template <class T> struct Is_small   : Truth<sizeof (T) < 4> {};
template <class T> struct Nests_one  { typename Choice<sizeof (T) < 4, char, double>::type held;   int size () const { return sizeof (held); } };
template <class T, bool B = sizeof (T) < 4> struct By_default { int which () const { return B ? 1 : 2; } };


/* A call and a cast in an argument: neither is the type of a function, which may stand there too. */

struct From_a_cast     : Number<int (7)> {};
struct From_a_negative : Number<int (-8)> {};
struct From_a_name     : Number<int (THREE)> {};
struct From_a_named    : Number<static_cast<int> (9)> {};
struct From_a_call     : Truth<holds () || true> {};
struct From_a_sum      : Number<twice (4) + 1> {};
struct A_function      : Kinds<int (int)> {};
struct Two_functions   : Kinds<int (int), int (Place)> {};

template <int... N>   struct Doubled    : Sum<twice (N)...> {};
template <class... T> struct Functions  : Kinds<T (int)...> {};
template <class... T> struct Functions_of : Kinds<int (T)...> {};

struct Limits                     { static constexpr int (max) ()  { return 9; }   static constexpr int (least) (int a, int b)  { return a < b ? a : b; } };
template <class T> struct Limit   { static constexpr int (max) ()  { return 5 + sizeof (T); } };

struct Of_a_limit      : Number<(Limits::max) ()> {};
struct Of_a_least      : Number<(Limits::least) (4, 6)> {};
inline int of_a_limit (int a = (Limits::max) (), int b = 2 * (Limit<int>::max) ())  { return 100 * a + b; }


/* A default which is a type with a declarator. */

template <class T, class P = T *>        struct Has_a_pointer    { P place;   T get () const { return *place; } };
template <class P = int *>               struct Has_one_to_int   { P place;   int kind () const { return Kind<P>::of (); } };
template <class T, class P = T &>        struct Has_a_reference  { int kind () const { return Kind<P>::of (); }   int get (P value) const { return value; } };
template <class T, class P = const T *, int N = 3>  struct Has_more { P place;   int count () const { return N; } };
template <class T, class P = T (T)>      struct Has_a_function   { int kind () const { return Kind<P>::of (); } };
template <class T, class P = T (*) (T)>  struct Has_a_callback   { P callback;   int call (int value) const { return callback (value); } };
template <class T, T *P = nullptr>       struct Has_a_null       { int kind () const { return P ? 1 : 2; } };


/* 'noexcept' of the type of a function. */

using Quiet        = int (int) noexcept (true);
using Quiet_place  = int (*) (int) noexcept;
typedef int (*Quiet_again) (int) noexcept;
struct Has_a_quiet { int (*call) (int) noexcept;   int (*loud) (int) noexcept (false); };

inline int call_quiet       (Quiet *which, int value)                { return which (value); }
inline int call_quiet_place (Quiet_place which, int value)           { return which (value); }
inline int call_quiet_again (Quiet_again which, int value)           { return which (value); }
inline int call_unnamed     (int (*which) (int) noexcept, int value) { return which (value); }
inline int call_held        (const Has_a_quiet &which, int value)    { return which.call (value) + which.loud (value); }


/* A specialisation of an operator, whose name ends in a '<'. */

struct Output
{
  int count;

  template <class T> Output &operator<< (const T &value)   { count += 1;   return *this; }
  template <class T> bool    operator<  (const T &value)   { return count < value; }
  Output &put (int value);
};

template <> inline Output &Output::operator<< <int> (const int &value)                    { count += value;   return *this; }
template <> inline Output &Output::operator<< <const char *> (const char *const &value)   { count += 100;     return *this; }
template <> inline bool    Output::operator< <char> (const char &value)                   { return false; }

inline Output &Output::put (int value)  { return *this << value << static_cast<const char *> ("text"); }


/* A pointer to a member, through a pointer: '->*'. */

template <class P> struct Getter
{
  P member;

  template <class U> auto operator() (U *object) const -> decltype (object->*member)  { return object->*member; }

  int read (Place *object) const  { return object->*member; }
};


/* A pack of templates. */

template <class T> struct Plain {};

template <template <class> class Head, template <class> class... Tail> struct Templates
{
  static int count ()  { return 1 + sizeof... (Tail); }
};

template <template <class> class Head> struct Templates<Head>
{
  static int count ()  { return 11; }
};


/* A specialisation with fewer arguments than the template has, where what gives its default is not read: it is left out. */

#ifdef SWIG
template <class T, class E>        struct Not_given;
#else
template <class T, class E = void> struct Not_given;
#endif
template <>        struct Not_given<int>            { int value; };
template <class T> struct Not_given<Plain<T> >      { int value; };


/* A member of what 'decltype' gives. */

struct Says_so        { static const bool value = true;   typedef int type; };
Says_so says (int);

struct Both_say       : Truth<true && decltype (says (0))::value> {};
struct Other_way      : Truth<decltype (says (0))::value || false> {};
inline int size_of_it (int size = sizeof (decltype (says (0))::type))  { return size; }


/* A value in round brackets. */

struct Made
{
  int value;

  Made (int a)          : value (a)      {}
  Made (int a, int b)   : value (a + b)  {}
};

const int        OF_A_NUMBER (10);
static const int OF_A_NAME (THREE);
const int        OF_A_SUM (THREE * 5 + 1),  AND_ANOTHER (7);
const double     OF_A_FRACTION (2.5);
int              a_variable (17);          /* These have a symbol, as the wrapper alone reads this header. */
Made             made_1 ((21));
Made             made_2 (22);
Made             made_3 (20, 3);
Made             made_4 ((Made (24)));
int             *to_the_variable (&a_variable);
int  no_value (Place);
int  nor_this (Place *place, int value);


/* A pointer to a pointer to a member which is a pointer. */

extern int * (Place::**the_members);
void set_the_member (int * (Place::**which));
int * (Place::* const *the_other_member (int which));
template <class P> int * (P::**of_a_parameter (void (*) (P)));


/* The type of a function in the argument of a template, within 'decltype': the lookup of it never ended. */

template <class T> T *a_pointer ();
template <class T> struct Wrapped {};
Wrapped<decltype (a_pointer<int ()> ())> *the_wrapped ();


/* A member which is called in an argument, where the scope has a declaration of its name: the brackets are those of that call, and
   the name of the member is not sought in the scope (Highway's 'Vec128<T, Repartition<T, D> ().MaxLanes ()>' beside its
   'MaxLanes (D)', at which a run ended, 2027-01-01). Nor did a run read a member which is called with an argument, or with an
   operator after the call. The value of such an argument is not worked out, so what is of such a type is left out, and told of. */

struct Lane_tag                      { constexpr int lanes () const { return 4; }   constexpr int more (int n) const { return 4 + n; }   int spare = 2; };
template <class T> struct Lanes_for  { constexpr int lanes () const { return sizeof (T); } };

template <class D> constexpr int lanes (D)      { return 7; }     /* Of the names of the members, in the scope: a template of a function, */
constexpr int                    more (int n)   { return n; }     /* a function                                                          */
const int                        spare = 9;                       /* and a constant.                                                     */

template <class D>          int by_a_member   (D d, Number<D ().lanes ()> n)              { return n.value (); }
template <class D, class T> int by_a_template (D d, Number<Lanes_for<T> ().lanes ()> n)   { return n.value (); }
inline int of_a_member      (Number<Lane_tag ().lanes ()> n)                              { return n.value (); }
inline int with_an_argument (Number<Lane_tag ().more (2)> n)                              { return n.value (); }
inline int and_a_sum        (Number<Lane_tag ().lanes () + 1> n)                          { return n.value (); }
inline int and_a_product    (Number<Lane_tag ().lanes () * (2)> n)                        { return n.value (); }
inline int of_two           (Number<Lane_tag ().more (2) + Lane_tag ().more (1)> n)       { return n.value (); }
inline int by_an_arrow      (Lane_tag *t, Number<sizeof (t->spare)> n)                    { return n.value (); }
struct Of_lanes : Number<Lane_tag ().lanes ()> {};
struct Of_more  : Number<Lane_tag ().more (2) + 1> {};
inline int after_the_members (int n = Lane_tag ().more (2) + more (1))                    { return n; }


inline int after_them_all ()  { return 99; }
