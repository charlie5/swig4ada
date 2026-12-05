/* -----------------------------------------------------------------------------
 * sys_types.i
 *
 * The integer types of POSIX for Ada, which <sys/types.h> declares ('off_t', 'ssize_t', 'pid_t', 'time_t' and the
 * like, and 'clock_t' of <time.h>). Each is declared as the standard type which the C library has it as on a machine
 * of 64 bits that runs Linux, and is so a subtype of that type in Ada.
 *
 * The compiler alone knows what each of them is, so the wrapper asks it: where a type is not as it is taken here, in
 * its size or in whether it has a sign, the wrapper does not compile, and says which type it is. The interface file
 * then declares the types itself ('typedef long long off_t;'), in the place of this file.
 *
 * These are the types which the header declares whatever the standard of C that is asked for. 'id_t', 'key_t',
 * 'suseconds_t' and 'useconds_t' are declared only where a feature of the library is asked for, and are not here, as
 * the wrapper could not ask of them; nor are 'nlink_t' and 'blksize_t', which the C library does not have as one type
 * on every machine of 64 bits.
 * ----------------------------------------------------------------------------- */

%{
#include <sys/types.h>
#include <time.h>

#ifdef __cplusplus
#  define SWIG_ADA_TAKEN_AS(Type, Taken)  static_assert  (sizeof (Type) == sizeof (Taken) && ((Type) -1 < (Type) 0) == ((Taken) -1 < (Taken) 0), \
                                                          "swig4ada: '" #Type "' is not as '" #Taken "', which <sys_types.i> takes it for.");
#else
#  define SWIG_ADA_TAKEN_AS(Type, Taken)  _Static_assert (sizeof (Type) == sizeof (Taken) && ((Type) -1 < (Type) 0) == ((Taken) -1 < (Taken) 0), \
                                                          "swig4ada: '" #Type "' is not as '" #Taken "', which <sys_types.i> takes it for.");
#endif

SWIG_ADA_TAKEN_AS (off_t,       long)
SWIG_ADA_TAKEN_AS (ssize_t,     long)
SWIG_ADA_TAKEN_AS (pid_t,       int)
SWIG_ADA_TAKEN_AS (uid_t,       unsigned int)
SWIG_ADA_TAKEN_AS (gid_t,       unsigned int)
SWIG_ADA_TAKEN_AS (mode_t,      unsigned int)
SWIG_ADA_TAKEN_AS (dev_t,       unsigned long)
SWIG_ADA_TAKEN_AS (ino_t,       unsigned long)
SWIG_ADA_TAKEN_AS (blkcnt_t,    long)
SWIG_ADA_TAKEN_AS (clock_t,     long)
SWIG_ADA_TAKEN_AS (time_t,      long)
SWIG_ADA_TAKEN_AS (clockid_t,   int)
%}

typedef long            off_t;
typedef long            ssize_t;
typedef int             pid_t;
typedef unsigned int    uid_t;
typedef unsigned int    gid_t;
typedef unsigned int    mode_t;
typedef unsigned long   dev_t;
typedef unsigned long   ino_t;
typedef long            blkcnt_t;
typedef long            clock_t;
typedef long            time_t;
typedef int             clockid_t;
