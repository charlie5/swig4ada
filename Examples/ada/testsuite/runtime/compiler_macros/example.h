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
