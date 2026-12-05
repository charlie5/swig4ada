/* A binding to SQLite, from its own header: a library of C whose handles are structures which are declared and never
   shown, which calls back for each row of a result and for each use of a function that a program adds, and whose
   tables of functions are structures of callbacks, some of which are given callbacks in their turn. */

%module sqlite

%{
#include <sqlite3.h>
%}

//  Functions which the header declares and a library has only where it was built for them: those of Windows, of a
//  build which checks itself, and of what the library may be built without. Their wrappers would not link.
//
%ignore sqlite3_win32_set_directory;
%ignore sqlite3_win32_set_directory8;
%ignore sqlite3_win32_set_directory16;
%ignore sqlite3_mutex_held;
%ignore sqlite3_mutex_notheld;
%ignore sqlite3_stmt_scanstatus;
%ignore sqlite3_stmt_scanstatus_v2;
%ignore sqlite3_stmt_scanstatus_reset;
%ignore sqlite3_snapshot_get;
%ignore sqlite3_snapshot_open;
%ignore sqlite3_snapshot_free;
%ignore sqlite3_snapshot_cmp;
%ignore sqlite3_snapshot_recover;
%ignore sqlite3_carray_bind;
%ignore sqlite3_carray_bind_v2;

%include <sqlite3.h>
