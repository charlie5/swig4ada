/* -----------------------------------------------------------------------------
 * This file is part of SWIG, which is licensed as a whole under version 3
 * (or any later version) of the GNU General Public License. Some additional
 * terms also apply to certain portions of SWIG. The full details of the SWIG
 * license and copyrights can be found in the LICENSE and COPYRIGHT files
 * included with the SWIG source code as distributed by the SWIG developers
 * and at https://www.swig.org/legal.html.
 *
 * include.c
 *
 * The functions in this file are used to manage files in the SWIG library.
 * General purpose functions for opening, including, and retrieving pathnames
 * are provided.
 * ----------------------------------------------------------------------------- */

#include "swig.h"
#include <sys/stat.h>	/* swig4ada, for Swig_include_found() */

#ifndef S_ISREG
#define S_ISREG(mode) (((mode) & S_IFREG) == S_IFREG)
#endif

static List *directories = 0;  /* List of include directories */
static String *lastpath = 0;   /* Last file that was included */
static List *pdirectories = 0; /* List of pushed directories  */
static int dopush = 1;         /* Whether to push directories */
static int file_debug = 0;

/* This functions determine whether to push/pop dirs in the preprocessor */
void Swig_set_push_dir(int push) {
  dopush = push;
}

int Swig_get_push_dir(void) {
  return dopush;
}

/* -----------------------------------------------------------------------------
 * Swig_add_directory()
 *
 * Adds a directory to the SWIG search path.
 * ----------------------------------------------------------------------------- */

List *Swig_add_directory(const_String_or_char_ptr dirname) {
  String *adirname;
  if (!directories)
    directories = NewList();
  assert(directories);
  if (dirname) {
    adirname = NewString(dirname);
    Append(directories, adirname);
    Delete(adirname);
  }
  return directories;
}

/* -----------------------------------------------------------------------------
 * Swig_push_directory()
 *
 * Inserts a directory at the front of the SWIG search path.  This is used by
 * the preprocessor to grab files in the same directory as other included files.
 * ----------------------------------------------------------------------------- */

void Swig_push_directory(const_String_or_char_ptr dirname) {
  String *pdirname;
  if (!Swig_get_push_dir())
    return;
  if (!pdirectories)
    pdirectories = NewList();
  assert(pdirectories);
  pdirname = NewString(dirname);
  assert(pdirname);
  Insert(pdirectories, 0, pdirname);
  Delete(pdirname);
}

/* -----------------------------------------------------------------------------
 * Swig_pop_directory()
 *
 * Pops a directory off the front of the SWIG search path.  This is used by
 * the preprocessor.
 * ----------------------------------------------------------------------------- */

void Swig_pop_directory(void) {
  if (!Swig_get_push_dir())
    return;
  if (!pdirectories)
    return;
  Delitem(pdirectories, 0);
}

/* -----------------------------------------------------------------------------
 * Swig_last_file()
 *
 * Returns the full pathname of the last file opened.
 * ----------------------------------------------------------------------------- */

String *Swig_last_file(void) {
  assert(lastpath);
  return lastpath;
}

/* -----------------------------------------------------------------------------
 * Swig_search_path_any()
 *
 * Returns a list of the current search paths.
 * ----------------------------------------------------------------------------- */

static List *Swig_search_path_any(int syspath) {
  String *filename;
  List *slist;
  int i, ilen;

  slist = NewList();
  assert(slist);
  filename = NewStringEmpty();
  assert(filename);
  Printf(filename, ".%s", SWIG_FILE_DELIMITER);
  Append(slist, filename);
  Delete(filename);

  /* If there are any pushed directories.  Add them first */
  if (pdirectories) {
    ilen = Len(pdirectories);
    for (i = 0; i < ilen; i++) {
      filename = NewString(Getitem(pdirectories, i));
      Append(filename, SWIG_FILE_DELIMITER);
      Append(slist, filename);
      Delete(filename);
    }
  }
  /* Add system directories next */
  ilen = Len(directories);
  for (i = 0; i < ilen; i++) {
    filename = NewString(Getitem(directories, i));
    Append(filename, SWIG_FILE_DELIMITER);
    if (syspath) {
      /* If doing a system include, put the system directories first */
      Insert(slist, i, filename);
    } else {
      /* Otherwise, just put the system directories after the pushed directories (if any) */
      Append(slist, filename);
    }
    Delete(filename);
  }
  return slist;
}

List *Swig_search_path(void) {
  return Swig_search_path_any(0);
}

/* -----------------------------------------------------------------------------
 * Swig_open()
 *
 * open a file, optionally looking for it in the include path.  Returns an open
 * FILE * on success.
 * ----------------------------------------------------------------------------- */

static FILE *Swig_open_file(const_String_or_char_ptr name, int sysfile, int use_include_path) {
  FILE *f;
  String *filename;
  List *spath = 0;
  char *cname;
  int i, ilen, nbytes;
  char bom[3];

  if (!directories)
    directories = NewList();
  assert(directories);

  cname = Char(name);
  filename = NewString(cname);
  assert(filename);
  if (file_debug) {
    Printf(stdout, "  Open: %s\n", filename);
  }
  f = fopen(Char(filename), "r");
  if (!f && use_include_path) {
    spath = Swig_search_path_any(sysfile);
    ilen = Len(spath);
    for (i = 0; i < ilen; i++) {
      Clear(filename);
      Printf(filename, "%s%s", Getitem(spath, i), cname);
      f = fopen(Char(filename), "r");
      if (f)
        break;
    }
    Delete(spath);
  }
  if (f) {
    Delete(lastpath);
    lastpath = filename;

    /* Skip the UTF-8 BOM if it's present */
    nbytes = (int)fread(bom, 1, 3, f);
    if (nbytes == 3 && bom[0] == (char)0xEF && bom[1] == (char)0xBB && bom[2] == (char)0xBF) {
      /* skip */
    } else {
      fseek(f, 0, SEEK_SET);
    }
  }
  return f;
}

/* Open a file - searching the include paths to find it */
FILE *Swig_include_open(const_String_or_char_ptr name) {
  return Swig_open_file(name, 0, 1);
}

/* Open a file - does not use include paths to find it */
FILE *Swig_open(const_String_or_char_ptr name) {
  return Swig_open_file(name, 0, 0);
}

/* -----------------------------------------------------------------------------
 * Swig_read_file()
 *
 * Reads data from an open FILE * and returns it as a string.
 * ----------------------------------------------------------------------------- */

String *Swig_read_file(FILE *f) {
  int len;
  char buffer[4096];
  String *str = NewStringEmpty();

  assert(str);
  while (1) {
    size_t c = fread(buffer, 1, sizeof(buffer), f);
    if (c > 0)
      Write(str, buffer, (int)c);
    if (c < sizeof(buffer))
      break;
  }
  len = Len(str);
  /* Add a newline if not present on last line -- the preprocessor seems to
   * rely on \n and not EOF terminating lines */
  if (len) {
    char *cstr = Char(str);
    if (cstr[len - 1] != '\n') {
      Append(str, "\n");
    }
  }
  return str;
}

/* -----------------------------------------------------------------------------
 * Swig_include()
 *
 * Opens a file and returns it as a string.
 * ----------------------------------------------------------------------------- */

static String *Swig_include_any(const_String_or_char_ptr name, int sysfile) {
  FILE *f;
  String *str;
  String *file;

  f = Swig_open_file(name, sysfile, 1);
  if (!f)
    return 0;
  str = Swig_read_file(f);
  fclose(f);
  Seek(str, 0, SEEK_SET);
  file = Copy(Swig_last_file());
  Setfile(str, file);
  Delete(file);
  Setline(str, 1);
  return str;
}

String *Swig_include(const_String_or_char_ptr name) {
  return Swig_include_any(name, 0);
}

/* swig4ada: the file which '#include_next' names, of GNU C: the next of that name in the search path, after the
   directory in which the file that has the directive was found ('# include_next <stdint.h>' of the compiler's own
   <stdint.h> is that of the C library). The directory is the first of the path which the name of that file begins
   with, as a file is opened by a directory of the path and the name which was asked for. Where it is one of the
   directories of '-I', the search goes on through those which follow it alone (2026-12-23): GCC's search of '<...>'
   has neither the current directory nor the directory of the file which is being read, which the core puts after
   those of '-I' (Swig_search_path_any()), and until then a file of the directory of the current one was taken for the
   next. Where it is none of them, the whole path is searched, as GCC does. Null where there is no such file. It is
   declared where it is called, in the preprocessor, and in no header, as the tool's own binding is made from those. */

/* The first entry of the path, made with syspath, after the directory of the current file, and the end of the entries
   which follow it. */
static void next_in_the_path(List *spath, const_String_or_char_ptr current, int *first, int *end) {
  int i;
  *first = 0;
  *end = Len(spath);
  for (i = 0; current && i < Len(spath); i++) {
    String *dir = Getitem(spath, i);
    if (Len(dir) && Strncmp(current, dir, Len(dir)) == 0) {
      *first = i + 1;
      if (directories && i < Len(directories))
        *end = Len(directories);	/* Those of '-I' are the first of the path. */
      break;
    }
  }
}

String *Swig_include_next(const_String_or_char_ptr name, const_String_or_char_ptr current) {
  List *spath = Swig_search_path_any(1);
  String *filename = NewStringEmpty();
  String *str = 0;
  String *file = 0;
  FILE *f = 0;
  int ilen;
  int first;
  int i;
  char bom[3];

  next_in_the_path(spath, current, &first, &ilen);
  for (i = first; i < ilen && !f; i++) {
    Clear(filename);
    Printf(filename, "%s%s", Getitem(spath, i), name);
    if (!Equal(filename, current))
      f = fopen(Char(filename), "r");
  }
  Delete(spath);
  if (!f) {
    Delete(filename);
    return 0;
  }
  Delete(lastpath);
  lastpath = filename;
  if (!((int) fread(bom, 1, 3, f) == 3 && bom[0] == (char) 0xEF && bom[1] == (char) 0xBB && bom[2] == (char) 0xBF))
    fseek(f, 0, SEEK_SET);	/* A byte order mark is passed over, as Swig_open_file() does. */
  str = Swig_read_file(f);
  fclose(f);
  Seek(str, 0, SEEK_SET);
  file = Copy(lastpath);
  Setfile(str, file);
  Delete(file);
  Setline(str, 1);
  return str;
}

/* swig4ada: whether '#include' would find the file which is named, of the search path for '<...>' where sysfile is
   set (Swig_open_file()), or '#include_next' would where the file which has the directive is given (Swig_include_next()):
   what '__has_include' and '__has_include_next' ask. Nothing is opened, and what the core notes of the file which it
   opened last is left as it is. A folder is no file, as GCC has it. It is declared where it is called, in the
   preprocessor, and in no header, as the tool's own binding is made from those. Swig_include_place() gives the name
   by which the file was found, a new string, or null (2026-12-30): what the preprocessor asks of an '#include' of a
   header of the compiler's C++ library, which it reads or does not (the_library_is_included() of cpp.c). */

static int is_a_file(const_String_or_char_ptr path) {
  struct stat st;
  return stat(Char(path), &st) == 0 && S_ISREG(st.st_mode);
}

String *Swig_include_place(const_String_or_char_ptr name, int sysfile, const_String_or_char_ptr current) {
  List *spath;
  String *filename = NewString(name);
  int ilen;
  int first;
  int found = 0;
  int i;

  if (!directories)
    directories = NewList();
  spath = Swig_search_path_any(current ? 1 : sysfile);
  if (current) {
    next_in_the_path(spath, current, &first, &ilen);
  } else {
    first = 0;
    ilen = Len(spath);
    found = is_a_file(name);
  }
  for (i = first; i < ilen && !found; i++) {
    Clear(filename);
    Printf(filename, "%s%s", Getitem(spath, i), name);
    found = !(current && Equal(filename, current)) && is_a_file(filename);
  }
  Delete(spath);
  if (!found) {
    Delete(filename);
    filename = 0;
  }
  return filename;
}

int Swig_include_found(const_String_or_char_ptr name, int sysfile, const_String_or_char_ptr current) {
  String *place = Swig_include_place(name, sysfile, current);
  int found = place != 0;
  Delete(place);
  return found;
}

/* swig4ada: the file which a compiler reads for '#include <name>' among the folders which the tool is given, a new
   string, or null: those of '-I' (and of the tool's library) alone. The core seeks such a file after them in the
   current folder and in the folder of each file which is being read, where a compiler does not: a file 'version'
   beside a header which includes another that says '#include <version>' is not the one which is read for it. */

String *Swig_include_place_given(const_String_or_char_ptr name) {
  String *filename = NewStringEmpty();
  int found = 0;
  int i;

  if (!directories)
    directories = NewList();
  for (i = 0; i < Len(directories) && !found; i++) {
    Clear(filename);
    Printf(filename, "%s%s%s", Getitem(directories, i), SWIG_FILE_DELIMITER, name);
    found = is_a_file(filename);
  }
  if (!found) {
    Delete(filename);
    filename = 0;
  }
  return filename;
}

/* swig4ada: whether there is a file of the name: what the preprocessor asks of the file by which a folder of the
   compiler's C++ library is known (is_in_the_library() of cpp.c). */

int Swig_file_is_there(const_String_or_char_ptr path) {
  return is_a_file(path);
}

String *Swig_include_sys(const_String_or_char_ptr name) {
  return Swig_include_any(name, 1);
}

/* -----------------------------------------------------------------------------
 * Swig_insert_file()
 *
 * Copies the contents of a file into another file
 * ----------------------------------------------------------------------------- */

int Swig_insert_file(const_String_or_char_ptr filename, File *outfile) {
  char buffer[4096];
  int nbytes;
  FILE *f = Swig_include_open(filename);

  if (!f)
    return -1;
  while ((nbytes = Read(f, buffer, 4096)) > 0) {
    Write(outfile, buffer, nbytes);
  }
  fclose(f);
  return 0;
}

/* -----------------------------------------------------------------------------
 * Swig_register_filebyname()
 *
 * Register a "named" file with the core.  Named files can become targets
 * for %insert directives and other SWIG operations.  This function takes
 * the place of the f_header, f_wrapper, f_init, and other global variables
 * in SWIG1.1
 * ----------------------------------------------------------------------------- */

static Hash *named_files = 0;

void Swig_register_filebyname(const_String_or_char_ptr filename, File *outfile) {
  if (!named_files)
    named_files = NewHash();
  Setattr(named_files, filename, outfile);
}

/* -----------------------------------------------------------------------------
 * Swig_filebyname()
 *
 * Get a named file
 * ----------------------------------------------------------------------------- */

File *Swig_filebyname(const_String_or_char_ptr filename) {
  if (!named_files)
    return 0;
  return Getattr(named_files, filename);
}

/* -----------------------------------------------------------------------------
 * Swig_file_extension()
 *
 * Returns the extension of a file
 * ----------------------------------------------------------------------------- */

String *Swig_file_extension(const_String_or_char_ptr filename) {
  String *name = Swig_file_filename(filename);
  const char *c = strrchr(Char(name), '.');
  String *extension = c ? NewString(c) : NewString("");
  Delete(name);
  return extension;
}

/* -----------------------------------------------------------------------------
 * Swig_file_basename()
 *
 * Returns the filename with the extension removed.
 * ----------------------------------------------------------------------------- */

String *Swig_file_basename(const_String_or_char_ptr filename) {
  String *extension = Swig_file_extension(filename);
  String *basename = NewStringWithSize(filename, Len(filename) - Len(extension));
  Delete(extension);
  return basename;
}

/* -----------------------------------------------------------------------------
 * Swig_file_filename()
 *
 * Return the file name with any leading path stripped off
 * ----------------------------------------------------------------------------- */
String *Swig_file_filename(const_String_or_char_ptr filename) {
  const char *delim = SWIG_FILE_DELIMITER;
  const char *c = strrchr(Char(filename), *delim);
  return c ? NewString(c + 1) : NewString(filename);
}

/* -----------------------------------------------------------------------------
 * Swig_file_dirname()
 *
 * Return the name of the directory associated with a file
 * ----------------------------------------------------------------------------- */
String *Swig_file_dirname(const_String_or_char_ptr filename) {
  const char *delim = SWIG_FILE_DELIMITER;
  const char *c = strrchr(Char(filename), *delim);
  return c ? NewStringWithSize(filename, (int)(c - Char(filename) + 1)) : NewString("");
}

/*
 * Swig_file_debug()
 */
void Swig_file_debug_set(void) {
  file_debug = 1;
}
