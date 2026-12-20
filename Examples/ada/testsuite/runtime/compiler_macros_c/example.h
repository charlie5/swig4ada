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
