/* -----------------------------------------------------------------------------
 * sys_socket.i
 *
 * The integer types of the sockets of POSIX for Ada, which <sys/socket.h> declares: 'socklen_t', the length of an
 * address or of an option, and 'sa_family_t', the family of an address. Each is declared as the standard type which
 * the C library has it as on a machine of 64 bits that runs Linux, and is so a subtype of that type in Ada.
 *
 * The compiler alone knows what each of them is, so the wrapper asks it, as it does of the types of <sys_types.i>:
 * where a type is not as it is taken here, in its size or in whether it has a sign ('socklen_t' is an 'int' to
 * Winsock, and 'sa_family_t' a byte to the BSDs), the wrapper does not compile, and says which type it is. The
 * interface file then declares the types itself ('typedef int socklen_t;'), in the place of this file.
 *
 * The header declares the two by macros of the C library ('typedef __socklen_t socklen_t;'), which an interface file
 * cannot show the tool. They are in a file of their own, and not in <sys_types.i>, as the wrapper of what includes
 * this one includes <sys/socket.h>, which not every platform has. The structures of the header ('sockaddr', 'msghdr')
 * are not here: a pointer to one is bound by its keyword ('struct sockaddr *'), and what one holds differs between
 * the platforms.
 * ----------------------------------------------------------------------------- */

%{
#include <sys/socket.h>

#ifdef __cplusplus
#  define SWIG_ADA_SOCKET_TAKEN_AS(Type, Taken)  static_assert  (sizeof (Type) == sizeof (Taken) && ((Type) -1 < (Type) 0) == ((Taken) -1 < (Taken) 0), \
                                                                 "swig4ada: '" #Type "' is not as '" #Taken "', which <sys_socket.i> takes it for.");
#else
#  define SWIG_ADA_SOCKET_TAKEN_AS(Type, Taken)  _Static_assert (sizeof (Type) == sizeof (Taken) && ((Type) -1 < (Type) 0) == ((Taken) -1 < (Taken) 0), \
                                                                 "swig4ada: '" #Type "' is not as '" #Taken "', which <sys_socket.i> takes it for.");
#endif

SWIG_ADA_SOCKET_TAKEN_AS (socklen_t,     unsigned int)
SWIG_ADA_SOCKET_TAKEN_AS (sa_family_t,   unsigned short)
%}

typedef unsigned int     socklen_t;
typedef unsigned short   sa_family_t;
