/* A header which asks whether GCC compiles it. The tool says so where it is asked to ('-compiler-macros', with which
   this case is generated), and then says what GCC says of the platform too. Until 2026-12-20 it could not be asked: the
   tool took the branch of another compiler, and each class below was laid out otherwise than the wrapper has it. */


/* As most libraries have them: the attributes of GCC, each in a macro which is of nothing for another compiler. */

#if defined (__GNUC__) && (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ >= 2))
#define CM_PACKED        __attribute__ ((__packed__))
#define CM_ALIGNED(n)    __attribute__ ((__aligned__ (n)))
#define CM_UNUSED        __attribute__ ((__unused__))
#define CM_EXTENSION     __extension__
#else
#define CM_PACKED
#define CM_ALIGNED(n)
#define CM_UNUSED
#define CM_EXTENSION
#endif

struct Cm_packed  { char tag;   int value;   char after; } CM_PACKED;
struct Cm_aligned { char tag;   int value;   char after; } CM_ALIGNED (32);

CM_UNUSED static inline int size_of_packed  ()                        { return sizeof (Cm_packed); }
CM_UNUSED static inline int size_of_aligned ()                        { return sizeof (Cm_aligned); }
inline int                  packed_sum      (const Cm_packed *p)      { return p->value + p->after; }
inline int                  aligned_sum     (const Cm_aligned *a)     { return a->value + a->after; }

CM_EXTENSION typedef long long cm_long_t;
inline cm_long_t            cm_longer       (cm_long_t n)             { return n << 33; }


/* A branch of GCC's asks for what GCC says of the platform, which the tool says with it, not having been asked apart. */

#if !defined __GNUC__
typedef short          cm_word_t;
#elif __SIZEOF_POINTER__ == 8 && defined __SIZE_TYPE__ && defined __BYTE_ORDER__
typedef __SIZE_TYPE__  cm_word_t;
#elif __SIZEOF_POINTER__ == 4
typedef unsigned       cm_word_t;
#else
#error "GCC says nothing of its platform"
#endif

struct Cm_worded { char tag;   cm_word_t word;   char after; };

inline int size_of_worded ()                                          { return sizeof (Cm_worded); }
inline int worded_sum     (const Cm_worded *w)                        { return int (w->word) + w->after; }


/* Exceptions and the types of objects, which GCC may be asked to do without ('-fno-exceptions', '-fno-rtti'): a header which
   knows that GCC compiles it asks whether it was, as Boost does, and declares another class where it was. */

#if defined __GNUC__ && !defined __EXCEPTIONS
class Cm_failure { char nothing; };
#else
class Cm_failure
{
public:
  explicit Cm_failure (int code) : line_ (0), code_ (code) {}
  int code () const                                                   { return code_; }
private:
  long line_;
  int  code_;
};
#endif

#if defined __GNUC__ && !defined __GXX_RTTI
struct Cm_typed { char nothing;   char after; };
#else
struct Cm_typed { const void *type;   char after; };
#endif

#if __cpp_exceptions >= 199711 && __cpp_rtti >= 199711
#define CM_BOTH_ARE_TOLD  1
#else
#define CM_BOTH_ARE_TOLD  0
#endif

inline int size_of_failure ()                                         { return sizeof (Cm_failure); }
inline int size_of_typed   ()                                         { return sizeof (Cm_typed); }
inline int both_are_told   ()                                         { return CM_BOTH_ARE_TOLD; }
inline int typed_after     (const Cm_typed *t)                        { return t->after; }


/* What GCC has for atomic operations (2027-01-01): a header takes the builtins of the compiler for its atomic type where the
   compiler names the orders of memory which they take, and a lock where it does not (wolfSSL's 'wc_port.h', grpc's
   'port_platform.h'); numbers its own orders by them (MariaDB's 'gcc_builtins.h'); and asks which types are free of locks
   (Boost's 'caps_gcc_atomic.hpp'). */

#if defined __GNUC__ && defined __ATOMIC_RELAXED
typedef volatile int Cm_count;
struct Cm_counted { Cm_count count;   char after; };
#define CM_ATOMIC_BY_BUILTINS  1
#else
struct Cm_counted { long lock;   int count;   int waiting;   char after; };
#define CM_ATOMIC_BY_BUILTINS  0
#endif

#ifdef __ATOMIC_SEQ_CST
enum Cm_order { cm_relaxed = __ATOMIC_RELAXED,   cm_consume = __ATOMIC_CONSUME,   cm_acquire = __ATOMIC_ACQUIRE,
                cm_release = __ATOMIC_RELEASE,   cm_acq_rel = __ATOMIC_ACQ_REL,   cm_seq_cst = __ATOMIC_SEQ_CST };
#define CM_HLE         (__ATOMIC_HLE_ACQUIRE + __ATOMIC_HLE_RELEASE)
#define CM_LOCK_FREE   (  __GCC_ATOMIC_BOOL_LOCK_FREE         +       10 * __GCC_ATOMIC_CHAR_LOCK_FREE   +      100 * __GCC_ATOMIC_CHAR16_T_LOCK_FREE  \
                        +     1000 * __GCC_ATOMIC_CHAR32_T_LOCK_FREE  +    10000 * __GCC_ATOMIC_WCHAR_T_LOCK_FREE  +   100000 * __GCC_ATOMIC_SHORT_LOCK_FREE  \
                        +  1000000 * __GCC_ATOMIC_INT_LOCK_FREE       + 10000000 * __GCC_ATOMIC_LONG_LOCK_FREE     + 100000000 * __GCC_ATOMIC_LLONG_LOCK_FREE)
#define CM_OF_POINTERS (__GCC_ATOMIC_POINTER_LOCK_FREE + 10 * __GCC_ATOMIC_TEST_AND_SET_TRUEVAL)
#else
enum Cm_order { cm_relaxed = 10,   cm_consume,   cm_acquire,   cm_release,   cm_acq_rel,   cm_seq_cst };
#define CM_HLE         -1
#define CM_LOCK_FREE   -1
#define CM_OF_POINTERS -1
#endif

#if defined __GCC_HAVE_SYNC_COMPARE_AND_SWAP_1 && defined __GCC_HAVE_SYNC_COMPARE_AND_SWAP_2 && defined __GCC_HAVE_SYNC_COMPARE_AND_SWAP_4 && defined __GCC_HAVE_SYNC_COMPARE_AND_SWAP_8
#define CM_SWAPS_EACH_WIDTH  1
#else
#define CM_SWAPS_EACH_WIDTH  0
#endif

inline int atomic_by_builtins ()                                      { return CM_ATOMIC_BY_BUILTINS; }
inline int size_of_counted    ()                                      { return sizeof (Cm_counted); }
inline int counted_sum        (const Cm_counted *c)                   { return c->count + c->after; }
inline int order_of           (int n)                                 { static const Cm_order all [] = { cm_relaxed, cm_consume, cm_acquire, cm_release, cm_acq_rel, cm_seq_cst };   return all [n]; }
inline int compiled_hle       ()                                      { return CM_HLE; }
inline int compiled_lock_free ()                                      { return CM_LOCK_FREE; }
inline int compiled_pointers  ()                                      { return CM_OF_POINTERS; }
inline int swaps_each_width   ()                                      { return CM_SWAPS_EACH_WIDTH; }


/* The version of its ABI of C++, by which a header says what it was built for (the signature of wxWidgets' 'build.h', which a
   program is held against as it starts), that it has weak symbols, and the size by which it keeps the objects of two threads
   apart, which lays out a class. */

#if defined __GXX_ABI_VERSION && __GXX_ABI_VERSION >= 1002
#define CM_ABI  __GXX_ABI_VERSION
#elif defined __GNUG__
#define CM_ABI  __GNUC__
#else
#define CM_ABI  0
#endif

#if __GXX_WEAK__
#define CM_WEAK  1
#else
#define CM_WEAK  0
#endif

#ifdef __GCC_DESTRUCTIVE_SIZE
#define CM_KEPT_APART   __GCC_DESTRUCTIVE_SIZE
#define CM_NEARBY  __GCC_CONSTRUCTIVE_SIZE
#else
#define CM_KEPT_APART   48
#define CM_NEARBY  48
#endif

struct Cm_apart { char first;   char between [CM_KEPT_APART - 1];   char second;   char rest [CM_NEARBY];   char after; };

inline int compiled_abi     ()                                        { return CM_ABI; }
inline int compiled_weak    ()                                        { return CM_WEAK; }
inline int compiled_apart   ()                                        { return 1000 * CM_KEPT_APART + CM_NEARBY; }
inline int size_of_apart    ()                                        { return sizeof (Cm_apart); }
inline int apart_sum        (const Cm_apart *a)                       { return a->first + a->second + a->after; }


/* What the processor has, where every compile for it has that (2027-01-01): the vector unit of x86-64 and its older one. A
   header chooses by one what it declares: simde's 'simde-f16.h' has '_Float16' for its real of 16 bits where '__SSE2__' is
   defined and a structure where it is not, and Boost's 'uuid' reads another file. Each is told of as the compiler which built
   the tool has it, so on a processor which has none of them none is. What a compile has only where it is told a later
   processor ('-mavx512f') is not told of. What such a branch then declares of the processor's vectors is left out, as a vector
   type is one which is not known (the case 'vector_types'). */

#if defined __SSE__ && defined __SSE2__ && defined __SSE_MATH__ && defined __SSE2_MATH__
#define CM_VECTOR_UNIT  (1000 * __SSE__ + 100 * __SSE2__ + 10 * __SSE_MATH__ + __SSE2_MATH__)
#else
#define CM_VECTOR_UNIT  0
#endif

#if defined __MMX__ && defined __MMX_WITH_SSE__ && defined __FXSR__
#define CM_OLDER_UNIT  (100 * __MMX__ + 10 * __MMX_WITH_SSE__ + __FXSR__)
#else
#define CM_OLDER_UNIT  0
#endif

#ifdef __AVX512F__
#define CM_LATER_UNIT  1
#else
#define CM_LATER_UNIT  0
#endif

#ifdef __SSE2__
struct Cm_chosen { double value;   char after; };     // The shape which a header has for the processor's unit,
#else
struct Cm_chosen { float value;   char after; };      // and the one which it has without.
#endif

inline int    compiled_vector_unit ()                                 { return CM_VECTOR_UNIT; }
inline int    compiled_older_unit  ()                                 { return CM_OLDER_UNIT; }
inline int    compiled_later_unit  ()                                 { return CM_LATER_UNIT; }
inline int    size_of_chosen       ()                                 { return sizeof (Cm_chosen); }
inline double chosen_sum           (const Cm_chosen *c)               { return c->value + c->after; }


/* What else G++ defines of itself: that it is the compiler of C++, and all of the C library. */

#if defined __GNUG__ && defined _GNU_SOURCE
#define CM_IS_CPP  1
#else
#define CM_IS_CPP  0
#endif

inline int compiled_is_cpp   ()                                       { return CM_IS_CPP; }
inline int compiled_version  ()                                       { return __GNUC__; }

#define CM_VERSION       __GNUC__


/* One which the command line defines is left as it was given (the case is generated with '-D__GNUC_PATCHLEVEL__=77', which
   the compiler is not given), and a header's own definition takes the place of the tool's with no warning, as many a file
   has that of '_GNU_SOURCE': this case has no file of expected warnings. */

#define CM_AS_GIVEN      __GNUC_PATCHLEVEL__

#ifdef SWIG
#define _GNU_SOURCE
#endif

inline int after_the_macros ()                                        { return 99; }
