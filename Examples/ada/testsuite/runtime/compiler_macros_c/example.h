/* A header of C which asks whether GCC compiles it, as the tool says where it is asked to ('-compiler-macros'). */

#include <stdarg.h>


/* What G++ defines for C++ alone is not told of in C: the C library is not asked for all that it has, and there are no
   exceptions to turn off. */

#if defined __GNUG__ || defined _GNU_SOURCE || defined __EXCEPTIONS || defined __GXX_RTTI
#define CC_IS_CPP  1
#else
#define CC_IS_CPP  0
#endif

static int compiled_is_cpp (void)                         { return CC_IS_CPP; }


/* A structure whose members GCC's own words choose ('__typeof__', and the size of an address). */

#ifdef __GNUC__
struct cc_chosen { char tag;   __typeof__ (sizeof 0) wide;   unsigned char bytes [__SIZEOF_POINTER__ + 1];   char after; } __attribute__ ((packed));
#else
struct cc_chosen { char tag;   short wide;                   unsigned char bytes [3];                        char after; };
#endif

static int size_of_chosen (void)                          { return sizeof (struct cc_chosen); }
static int chosen_sum     (const struct cc_chosen *c)     { return (int) c->wide + c->bytes [2] + c->after; }


/* What GCC has for atomic operations, which it has in C as in C++ (2027-01-01): a header takes its builtins where the orders of
   memory which they take are named (grpc's 'port_platform.h' takes its 'atm_gcc_atomic.h' so, and 'atm_gcc_sync.h' otherwise),
   and numbers its own orders by them. The version of the ABI of C++ is told of in C too, as GCC has it there, and that it has
   weak symbols is not, as GCC has that for C++ alone. */

#if defined __GNUC__ && defined __ATOMIC_RELAXED
typedef struct { volatile long count;   char after; }             cc_counted;
#define CC_ATOMIC_BY_BUILTINS  1
#define CC_ORDERS              (__ATOMIC_RELAXED + 10 * __ATOMIC_CONSUME + 100 * __ATOMIC_ACQUIRE + 1000 * __ATOMIC_RELEASE + 10000 * __ATOMIC_ACQ_REL + 100000 * __ATOMIC_SEQ_CST)
#define CC_LOCK_FREE           (__GCC_ATOMIC_INT_LOCK_FREE + 10 * __GCC_ATOMIC_LLONG_LOCK_FREE + 100 * __GCC_ATOMIC_POINTER_LOCK_FREE + 1000 * __GCC_HAVE_SYNC_COMPARE_AND_SWAP_8)
#else
typedef struct { int lock;   int count;   int waiting;   char after; }   cc_counted;
#define CC_ATOMIC_BY_BUILTINS  0
#define CC_ORDERS              -1
#define CC_LOCK_FREE           -1
#endif

#ifdef __GXX_ABI_VERSION
#define CC_ABI  __GXX_ABI_VERSION
#else
#define CC_ABI  0
#endif

#ifdef __GXX_WEAK__
#define CC_WEAK  1
#else
#define CC_WEAK  0
#endif

/* What the processor has, where every compile for it has that, is told of in C as in C++ (2027-01-01). */

#if defined __SSE__ && defined __SSE2__ && defined __SSE_MATH__ && defined __SSE2_MATH__ && defined __MMX__ && defined __MMX_WITH_SSE__ && defined __FXSR__
#define CC_UNITS  (1000000 * __SSE__ + 100000 * __SSE2__ + 10000 * __SSE_MATH__ + 1000 * __SSE2_MATH__ + 100 * __MMX__ + 10 * __MMX_WITH_SSE__ + __FXSR__)
#else
#define CC_UNITS  0
#endif

static int compiled_units     (void)                      { return CC_UNITS; }
static int atomic_by_builtins (void)                      { return CC_ATOMIC_BY_BUILTINS; }
static int size_of_counted    (void)                      { return sizeof (cc_counted); }
static int counted_sum        (const cc_counted *c)       { return (int) c->count + c->after; }
static int compiled_orders    (void)                      { return CC_ORDERS; }
static int compiled_lock_free (void)                      { return CC_LOCK_FREE; }
static int compiled_abi       (void)                      { return CC_ABI; }
static int compiled_weak      (void)                      { return CC_WEAK; }


/* The name of what is declared for the linker, as the C library gives it to GCC alone ('__REDIRECT' of <sys/cdefs.h>): to another
   compiler it defines a macro of the name, and the function which is called is another. */

#ifdef __GNUC__
static int cc_scan (int n) __asm__ ("cc_scan_of_c99") __attribute__ ((__unused__));
#else
static int cc_scan_of_c99 (int n);
#define cc_scan cc_scan_of_c99
#endif

static int cc_scan (int n)                                { return n + 1; }
static int after_the_scan (void)                          { return 98; }
