/* Arrays and pointers, as parameters, results, members and variables. */

%module arrays

%{
#include "example.h"

/* The arrays which the header declares with no first length. */

const unsigned char font_rows  [][8]    = { { 0,  1,  2,  3,  4,  5,  6,  7}, {10, 11, 12, 13, 14, 15, 16, 17}, {20, 21, 22, 23, 24, 25, 26, 27} };
double              cube       [][2][3] = { { {1, 2, 3}, {4, 5, 6} }, { {7, 8, 9}, {10, 11, 12} } };
int                 lattice    [3][4]   = { {0, 1, 2, 3}, {10, 11, 12, 13}, {20, 21, 22, 23} };
const char*         name_pairs [][2]    = { {"one", "first"}, {"two", "second"} };
%}

%include <sys_types.i>     // The integer types of POSIX.
%include <sys_socket.i>    // And those of its sockets.

%include "example.h"
