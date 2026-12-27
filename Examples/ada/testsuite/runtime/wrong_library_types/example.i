/* The integer types of the sockets of POSIX as <sys_socket.i> declares them, and a function of each: the wrapper of
   this holds the assertions of that file, which the launcher has fail by a header of another platform
   ('other/sys/socket.h'). */

%module wrong_library_types

%include <sys_socket.i>

%inline %{
static socklen_t    same_length (socklen_t   length)   { return length; }
static sa_family_t  same_family (sa_family_t family)   { return family; }
%}
