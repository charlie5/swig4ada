/* Forms of C and C++ which the grammar of upstream's parser has not, or which its scanner takes for something else: each
   ended a run with "Syntax error", or with an error of its own. Each is read, and what follows it. */


/* A 'decltype' of an expression which the parser cannot read. What has such a type is left out with a warning, and the rest
   is read. (Upstream passed over too much: 'decltype (a, b)' ended at the bracket which closes the parameters of what it is
   the type of.) */

struct Held { int x; int y; };

inline int  counted ()  { static int count = 0;  return ++count; }

inline decltype (auto)               x_of (Held &held)  { return (held.x); }
inline decltype (counted (), true)   is_counted ()      { return true; }
inline int                           y_of (Held &held)  { return held.y; }

template <class T, class M> struct Member_of
{
  M T::*pointer;
  template <class U> auto operator() (U &&u) const -> decltype (static_cast<U &&> (u).*pointer)  { return static_cast<U &&> (u).*pointer; }
  int size () const  { return sizeof (M); }
};
inline Member_of<Held, int> *new_member ()  { return new Member_of<Held, int> { &Held::y }; }


/* A conversion to a type which holds a 'decltype', whose brackets are not those of the operator. */

inline void  halve (int *value)  { *value /= 2; }

class Owner
{
public:
  Owner (int v) : value (v) {}
  operator decltype (halve) * ()  { return halve; }
  int held ()                     { return value; }
private:
  int value;
};


/* A base class which a 'decltype' gives: that of a variable, which is known, and that of a call, which is not. */

struct Base { int b;  int twice_b () { return b * 2; } };
extern Base  the_base;
Base         make_base ();

struct From_a_variable : decltype (the_base)      { int d; };
struct From_a_call     : decltype (make_base ())  { int d;  From_a_call () { b = 3; d = 4; }  int sum () { return b + d; } };


/* A '>>' which closes two templates, after a 'decltype' in their arguments. */

inline int  a_number ()  { return 3; }

template <typename T>                struct Truth  { static const bool value = true; };
template <bool V>                    struct When   {};
template <typename T, typename = void> struct Chosen { T first;  int which () { return 1; } };
template <typename T>                struct Chosen<T, When<Truth<decltype (a_number ())>::value>>  { int which () { return 2; } };
template <typename T>                struct Boxed  { T content; };
inline int  content_of (Boxed<Boxed<decltype (a_number ())>> *box)  { return box ? box->content.content : -1; }


/* A cast with a name, in the arguments of a template, as those of a function and as a constant. */

template <int N> struct Number { static const int value = N;  int twice () { return N * 2; } };
typedef Number<static_cast<int> (3)>  Three;

inline int  twice_three  (Three *three)                       { return three->twice (); }
inline int  cast_default (int value = static_cast<int> (4.5)) { return value; }
const int   CAST_VALUE = static_cast<int> (7.9);


/* The expansion of a pack within an expression. */

template <int... I> struct Integers  { int sum () { return (0 + ... + I); } };
template <int... I> struct Shifted   { typedef Integers<(I + 1)...> type;  int sum () { return type ().sum (); } };


/* A pointer to a pointer to a member, as an argument of a template and as a type. Ada has none: what has one is left out. */

struct Point { int x;  int y; };
template <class T>     struct Requirement                    { int which () { return 1; } };
template <class Model> struct Requirement<int Model::**>     { int which () { return 2; } };

inline int  through (int Point::**member, Point *point)  { return point->**member; }
struct Selector { int Point::**member;  int after; };


/* The type of a function which is constant, as an argument of a template. */

template <class T>                  struct Function_kind                  { int which () { return 1; } };
template <class R, class A>         struct Function_kind<R (A)>           { int which () { return 2; } };
template <class R, class A>         struct Function_kind<R (A) const>     { int which () { return 3; } };
template <class R, class A>         struct Function_kind<R (A) volatile>  { int which () { return 4; } };


/* A template which is a member of a parameter, as an argument of a template. */

struct Quote { template <class T> struct fn { int value () { return 8; } }; };
template <template <class> class P> struct Apply              { P<int> applied;  int value () { return applied.value (); } };
template <typename Q>               struct Apply_quoted : Apply<Q::template fn>  { int doubled () { return this->value () * 2; } };


/* Partial specialisations of a template which has a pack: each takes as many arguments as it names, or any number where it
   has a pack itself. (Upstream counted a pack as one argument.) */

template <typename... T>              struct Chain           { int length () { return 0; } };
template <typename T, typename... R>  struct Chain<T, R...>  { T head;  int length () { return 1 + sizeof... (R); } };
template <typename H, typename... R>  struct Listed          { H head;  int more;  int kind () { return 1; } };
template <typename H>                 struct Listed<H>       { H head;  int kind () { return 2; } };
template <typename H, typename S>     struct Listed<H, S>    { H head;  S second;  int kind () { return 3; } };


/* Comparisons outside brackets: in enumerators, constants, the arguments of templates, bounds and defaults. */

enum { WIDE = 3, NARROW = 2, IS_LESS = NARROW < WIDE };
enum { IS_MORE = NARROW > WIDE, LAST_OF_THEM };
enum { BOTH_OF_THEM = NARROW < WIDE && WIDE > NARROW, PICKED_BY_IT = NARROW * NARROW > WIDE ? 10 : 20, SHIFTED = 1 << 4 > 3 };

const int   LESS_AS_AN_INT  = NARROW < WIDE;
const bool  MORE_AS_A_BOOL  = NARROW > WIDE;
const int   OF_THREE        = NARROW < WIDE ? 30 : 40;

template <int P> struct Ranged  { enum { within = P < 3 && P > 1 };  bool has [P > 1 ? 4 : 5]; };
template <class T> struct Plain { static const int size = sizeof (T);  static const bool small = Plain<T>::size < 2; };

inline int   compared (int value = NARROW < WIDE, int other = 5)  { return value * 10 + other; }
inline bool  operator< (const Point &left, const Point &right)    { return left.x < right.x; }
struct Bits { unsigned low : 3 < 4 ? 5 : 6;  unsigned high : 4; };
inline int   nested_closes (Plain<Plain<int>> *p)                 { return p ? 1 : 0; }


/* An '&&' in the arguments of a template, which is an operator. */

template <bool B> struct Constant  { static const bool value = B;  int as_int () { return B; } };
const bool  YES = true, NO = false;

struct Both_hold : Constant<YES && !NO>           { int which () { return as_int (); } };
struct One_holds : Constant<YES && (NO || YES)>   { int which () { return as_int () + 1; } };
struct Counts    : Constant<YES && 2 == 1 + 1>    { int which () { return as_int () + 2; } };
inline int  both (Constant<YES && !NO> *c)        { return c->as_int (); }
template <class T> struct Forwards { typedef Constant<sizeof (T &&) == 1> type;  int which () { return 5; } };


/* A destructor whose '::' ends a line. */

class Counted_out
{
public:
  Counted_out (int *count) : total (count) {}
  virtual ~Counted_out ();
  int *total;
};

inline Counted_out::
~Counted_out () { ++*total; }


/* 'unsigned const char': the words of a type stand in any order. */

unsigned const char (*get_id ()) [4];
unsigned const char  A_BYTE = 200;
signed const int     A_SIGNED = -5;
struct Identity { unsigned const char *bytes;  unsigned const char first;  signed const char second; };
inline int  byte_at (unsigned const char *bytes, unsigned const index)  { return bytes [index]; }


/* A function which returns by 'auto', whose name stands in brackets, so that a macro 'max' is not called. */

struct Civil
{
  int year;
  static auto (max) () -> int           { return 9999; }
  auto (min) (int other) const -> int   { return year < other ? year : other; }
};
inline auto (greatest) (int a, int b) -> int  { return a > b ? a : b; }


/* 'const static', the words of which stand in either order. */

const static int  CONST_STATIC = 4;
struct Has_statics { const static int n = 5;  const inline static int m = 6;  int value; };
const extern int  const_extern;


/* A label, which names the symbol of a variable or of a function. */

extern "C" int  labelled asm ("the_label_of_it");
int  labelled_function (int) asm ("the_label_of_a_function");


/* A default argument, and that of a member, which is a list in braces after the name of a class. */

struct Order { int by;  int then; };
inline int  sorted (int value, Order order = Order {1, 2}, int rest = int {3})  { return value * 100 + order.by * 10 + order.then + rest; }
struct Has_an_order { Order order = Order {6, 7};  int after = int {8}; };


/* A pointer to a constant pointer to a member, and a reference to one: as an argument of a template, and as a type. */

template <class Model> struct Requirement<int Model::* const *>  { int which () { return 3; } };
template <class Model> struct Requirement<int *Model::* const *> { int which () { return 4; } };

typedef int Point::* const  *Const_place;
inline int  through_const     (int Point::* const *member, Point *point)  { return point->**member; }
inline int  through_reference (int Point::* const &member, Point *point)  { return point->*member; }
inline int  through_unnamed   (int Point::* const *, int Point::* const & = &Point::x, int Point::* [2] = 0)  { return 1; }
struct Const_selector { int Point::* const *member;  int after; };


/* A '*' or an '&' in the arguments of a template, which is an operator: a product of two names, and a pack which is expanded
   within an expression that no brackets stand round. And those which are not. */

template <int... I> struct Doubled      { typedef Integers<I * 2 ...> type;        int sum () { return type ().sum (); } };
template <int... I> struct Doubled_less { typedef Integers<I * 2 - 1 ..., 5> type;  int sum () { return type ().sum (); } };
template <int... I> struct Squared      { typedef Integers<I * I ...> type;        int sum () { return type ().sum (); } };
template <int N>    struct Extent       { static const int count = N;  int cells () { return N; } };
template <int R, int C> struct Grid     { int cells () { return Extent<R * C> ().cells (); }  typedef Extent<R * C> extent;  typedef Extent<R & 1> odd; };

const int  ROWS = 4, COLUMNS = 5;
struct Table : Extent<ROWS * COLUMNS>        { int size () { return cells (); } };
struct Wide_table : Extent<ROWS * (2 + 3)>   { int size () { return cells () + 1; } };
struct Masked : Extent<ROWS & COLUMNS>       { int size () { return cells () + 2; } };

template <class T, T * p> struct Holds_one   { int held () { return *p; } };
extern int  the_held_one;
template <class T> struct Pointers_to        { int which () { return Requirement<T *> ().which () * 10 + Requirement<int T::*> ().which (); } };


/* The storage class of a declaration, which stands after a type: C has these words in any order. */

const unsigned static int  OF_THREE_WORDS = 4;
int const static           OF_A_TYPE      = 5;
long long const static     OF_FOUR_WORDS  = 6;
unsigned char typedef      octet;
double extern              extern_after_its_type;
struct Origin { int x; }   ;
Origin typedef             Start;
Extent<3> typedef          Extent_of_three;

struct Order_of_words
{
  const unsigned static int  a = 7;
  unsigned constexpr static  b = 8;
  int                        value;
  int static                 of_the_class (octet c)  { return c + 1; }
  int virtual                overridden ()           { return value; }
  int inline                 in_line ()              { return value + 1; }
  virtual ~Order_of_words () {}
};

int inline  after_its_type (Start *start)  { return start->x; }
template <class T> T inline  of_a_template (T value)  { return value; }


/* A lambda in a value, the statements of which the parser passes over. */

inline int  with_a_lambda  (int value = [] (int a) { int b = a;  return b; } (3), int other = 4)  { return value * 10 + other; }
inline int  with_a_call    (int (*f) (int) = [] (int a) { char c = ')';  const char *s = "});";  return a + (c && s); }, int other = 4)  { return f (other); }
inline int  within_a_sum   (int value = 1 + [] (int a) -> int { for (int i = 0; i < 3; ++i) { a += i; }  return a; } (3))  { return value; }

static const int  OF_A_LAMBDA = [] { int a = 12;  return a; } ();
struct Has_a_lambda { int first = [] { int a = 9;  return a; } ();  int second = 8;  int get (int value = [] { return 2; } ()) const { return value; } };
auto  an_auto_lambda = [] (int a) { int b = a;  return b; };

#define AT_LEAST_ONE [1]     /* Which is no lambda. */
struct Has_a_tail { int count;  int cells AT_LEAST_ONE; };


/* A pointer to a member of a parameter of a template, in the parameters of its members. */

template <class T> struct Reader
{
  int T::*member;

  Reader (int T::*from) : member (from) {}
  void      choose (int T::*other)                            { member = other; }
  int       read   (T *from)                                  { return from->*member; }
  int       call   (int (T::*method) () const, T *from)       { return (from->*method) (); }
  int T::*  chosen ()                                         { return member; }
};

struct Pair { int left;  int right;  int total () const { return left + right; } };
typedef int (Pair::*Summing) () const;
inline int Pair::*  the_left  ()  { return &Pair::left; }
inline int Pair::*  the_right ()  { return &Pair::right; }
inline Summing      the_total ()  { return &Pair::total; }


/* And all which follows is read. */

inline int  after_them_all ()  { return 99; }
