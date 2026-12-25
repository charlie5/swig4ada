/* A binding to LevelDB which is generated with '-thicken': the names, the keys and the values of a class library are
   given and read as strings of Ada, by the forms of its functions. The headers are those of the case 'leveldb', which
   binds the same library without the option. */

%module leveldb_thick

%include <std_string.i>

%{
#include <leveldb/db.h>
#include <leveldb/comparator.h>
#include <leveldb/write_batch.h>
#include <leveldb/cache.h>
#include <leveldb/filter_policy.h>
#include <leveldb/env.h>
#include "example.h"
%}

#define LEVELDB_EXPORT

//  A slice is LevelDB's view of a string: a pointer to characters which another holds, and their number, as a
//  'std::string_view' is, with the constructor and the two functions which that has ('data', 'size'). Said to be one,
//  as 'std_string_view.i' says it of the standard class, each key and each value which a function takes or returns as
//  a slice is a string of Ada in the form of that function, given and read by the number of its characters.
//
%feature ("ada:string_view") leveldb::Slice;

%include <leveldb/slice.h>
%include <leveldb/status.h>
%include <leveldb/comparator.h>
%include <leveldb/iterator.h>
%include <leveldb/options.h>
%include <leveldb/write_batch.h>
%include <leveldb/db.h>

%include "example.h"
