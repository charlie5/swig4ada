/* The two integer types of <sys/socket.h> as another platform has them, by the name of the header of the system, so
   that a wrapper which is compiled with this folder ahead of the system's includes this: 'socklen_t' is an 'int', as
   Winsock has it (of the size which the library file takes it for, and with a sign), and 'sa_family_t' a byte, as
   the BSDs have it (of another size). */

#ifndef SWIG_ADA_OTHER_SOCKET_H
#define SWIG_ADA_OTHER_SOCKET_H

typedef int             socklen_t;
typedef unsigned char   sa_family_t;

#endif
