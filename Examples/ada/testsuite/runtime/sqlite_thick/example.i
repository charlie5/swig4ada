/* A binding to SQLite which is generated with '-thicken': the names, the statements and the messages of a library of C
   are given and read as strings of Ada, by the forms of its functions. The header is that of the case 'sqlite', which
   binds the same library without the option. */

%module sqlite_thick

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

//  The text of a column and of a value is typed as bytes with no sign, which are no string to the tool: each is declared here
//  as SQLite documents it, a string of UTF-8 which a nul ends, ahead of the header, whose own declaration then gives way.
//
const char* sqlite3_column_text (sqlite3_stmt*, int iCol);
const char* sqlite3_value_text  (sqlite3_value*);

//  Strings which SQLite makes for its caller, who frees each by sqlite3_free.
//
%newobject sqlite3_expanded_sql;
%newobject sqlite3_mprintf;
%newobject sqlite3_str_finish;
%typemap (newfree) char* "sqlite3_free ($1);"

%include <sqlite3.h>
