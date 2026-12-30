#!/usr/bin/env python3
#
#  swig4ada: makes 'library_macros.h', the headers of GCC's C++ library, each with the macros of that library which
#  G++ has defined once it has read that header alone, at each standard of C++ which the tool takes ('-std=', of
#  'Source/Modules/main.cxx'), and 'library_stamp.h', by which the tool knows the library which it was built with for
#  the one of the table. 'cpp.c' defines the macros of a header where an '#include' names one which the tool is not
#  given ('the_library_is_included'), and takes each header of the table for one which is there ('__has_include'),
#  as the compiler of the wrapper has it.
#
#  The macros are of two kinds. Those by which the library says what it has ('__cpp_lib_optional',
#  '__cpp_lib_ranges', ...), which a header asks of whatever the library is. And the library's own ('__GLIBCXX__',
#  '_GLIBCXX_RELEASE', '_GLIBCXX_USE_CXX11_ABI', '_GLIBCXX_VISIBILITY(V)', and the guard of each of its headers,
#  '_GLIBCXX_VECTOR'; since 2026-12-30), by which a header knows that the library is this one, and of which version
#  and configuration.
#
#  G++ defines none of these macros itself: each header of the library defines those of what it declares and of what
#  it includes, and '<version>' all of the first kind, so a header which asks of one ahead of the '#include' which
#  defines it is answered no. The table is therefore of each header by itself, and no list of the macros of a
#  standard.
#
#  A header is each file of the folders of the library which G++ seeks in ('g++ -v'), by its name within that folder,
#  as an '#include' names it ('chrono', 'bits/c++config.h', 'experimental/optional', and 'hash_map' beside
#  'backward/hash_map', as the folder 'backward' is sought in too). A folder is one of the library's where it holds
#  the file by which 'cpp.c' knows such a folder too ('Markers', below; 'is_in_the_library' there), and the script
#  fails where one of the three is not found, as the two must agree. The folders of the other targets which the
#  compiler was made for ('g++ -print-multi-lib') are left out.
#
#  G++ is asked each header at each standard, with nothing ahead of it. Where it does not read the header through at
#  a standard (the '#error' of a header of C++11 at C++98) the header has no macros there, as a wrapper which includes
#  it is not compiled.
#
#  A macro is in the set of a header at a standard only where G++ has it there however the wrapper is compiled, as
#  the tool is told the standard alone. So G++ is asked again in the GNU mode of the standard ('-std=gnu++14') and
#  with each of the options below which it takes, and a macro which one of those has not after the header, or has
#  otherwise, is left out of the set of that header at that standard: '_GLIBCXX_ASSERTIONS' and
#  '_GLIBCXX_EXTERN_TEMPLATE' wherever they are defined (they follow '-O2'), '_GLIBCXX_THROW_OR_ABORT'
#  ('-fno-exceptions'), and '__cpp_lib_three_way_comparison' after 'bits/alloc_traits.h' alone, which does not come
#  to include <compare> with '-fno-exceptions'. What such a mode has more is not in the table either: the GNU mode of
#  a standard before C++17 has a few macros of what the library gives ahead of its standard there
#  ('__cpp_lib_void_t', '__cpp_lib_uncaught_exceptions'), and G++ predefines '__GLIBCXX_TYPE_INT_N_0' in the GNU
#  mode alone. An option which changes the language which a standard names ('-fno-char8_t', '-fcoroutines',
#  '-ffreestanding') is not asked: the standard is what the tool is told.
#
#  A macro has one text at a standard in the table. One of the library's own which has two, by the header which is
#  read ('_GLIBCXX_GTHREAD_USE_WEAK', which is 1 after 'bits/gthr.h' alone and 0 after every other), is left out of
#  the table altogether, as what G++ has then follows which header it read first. The script fails where a macro of
#  the first kind has two, where one has parameters, where its GNU mode has it otherwise, and where the parameters of
#  a macro differ between two standards.
#
#  The macros of the first kind are those of a version of GCC, and the tool defines them where the compiler which
#  built it is of that version ('SWIG4ADA_LIBRARY_OF_GCC'). The library's own are those of one build of the library:
#  its date ('__GLIBCXX__'), what its 'configure' found of the system ('_GLIBCXX_HAVE_...', '_GLIBCXX_USE_...') and
#  what its distribution chose. 'library_stamp.h' has each macro with no parameters which every set of
#  'bits/c++config.h' has, and which is one number, one text of a string or nothing, the same at every standard, with
#  that text as the compiler writes it for '#' ('SWIG4ADA_LIBRARY_STAMP (_GLIBCXX_RELEASE, "16")'). A source of C++ of
#  the tool includes it ('Swig_library_is_that_of_the_table', of 'Source/Modules/main.cxx'), so the tool knows whether
#  the library of the compiler which built it has each of them so, and defines the library's own macros only where it
#  has.
#
#  The compiler is that of the path ('g++'), as it is for 'compiler_queries.h' and for
#  'Source/Modules/ada/standard_macros.h', so that the three say what one compiler has.
#
#  Usage:  ./make_library_macros.py            (some four minutes on a machine with thirty-two processors; writes
#                                               'library_macros.h' and 'library_stamp.h' beside it)
#

import collections, concurrent.futures, os, re, subprocess, sys

Here = os.path.dirname (os.path.abspath (__file__))

#  The standards of C++ which the tool takes, in its order.
#
Standards = ["c++98", "c++11", "c++14", "c++17", "c++20", "c++23"]

#  The macros which are taken: those by which the library says what it has, and the library's own.
#
Taken             = re.compile (r"^(__cpp_lib_\w+|__GLIBCXX__|_GLIBCXX\w*)$")
Says_what_it_has  = re.compile (r"^__cpp_lib_\w+$")

#  The options with which a wrapper may be compiled, and which do not change the language that the standard names:
#  what follows one of them is not known to the tool. One which the compiler does not take (that of another
#  processor) is not asked.
#
Options = [["-O2"], ["-Os"], ["-ffast-math"], ["-fno-exceptions"], ["-fno-rtti"], ["-fsanitize=address"], ["-fsanitize=thread"],
           ["-pthread"], ["-fopenmp"], ["-fPIC"], ["-mavx2"], ["-mavx512f"], ["-march=armv8.2-a+sve"]]

#  The file by which a folder of the search path is known to be one of the library: of its headers, of those of the
#  target, and of the older ones. 'cpp.c' has the same three.
#
Markers = ["bits/stl_algobase.h", "bits/c++config.h", "backward_warning.h"]

#  The header whose macros are those of the build of the library, which every other header of it includes.
#
Configuration = "bits/c++config.h"


def run (Command, **Options):
    return subprocess.run (Command, capture_output = True, text = True, **Options)


def the_Folders ():
    "The folders of the library in which G++ seeks a header, in its order."
    Told    = run (["g++", "-E", "-x", "c++", "-", "-v"], input = "").stderr
    Sought  = Told.split ("#include <...> search starts here:") [-1].split ("End of search list.") [0]
    Folders = [os.path.normpath (Line.strip ()) for Line in Sought.splitlines () if Line.strip ()]
    Found   = [Each for Each in Folders if any (os.path.isfile (os.path.join (Each, Marker)) for Marker in Markers)]

    for Marker in Markers:
        if not any (os.path.isfile (os.path.join (Each, Marker)) for Each in Found):
            sys.exit ("No folder which G++ seeks in holds '%s', by which a folder of its library is known." % Marker)

    return Found


def the_Headers (Folders):
    "Each header by the name which an '#include' gives it: the first folder which has the name is the one G++ reads."
    Others  = {Line.split (";") [0] for Line in run (["g++", "-print-multi-lib"]).stdout.split ()} - {"."}
    Headers = set ()

    for Folder in Folders:
        for Root, Below, Files in os.walk (Folder):
            if Root == Folder and os.path.isfile (os.path.join (Folder, "bits", "c++config.h")):
                Below [:] = [Each for Each in Below if Each not in Others]     # Those of '-m32' and the like.

            for File in Files:
                Headers.add (os.path.relpath (os.path.join (Root, File), Folder))

    return sorted (Headers, key = lambda Name: Name.encode ())     # As 'strcmp' has them.


def the_Macros (Asked):
    """What G++ has defined, of the macros which are taken, once it has read the header alone: each by its name, with
       its parameters as G++ writes them ('(a,b)', or none) and its text. None where it does not read the header."""
    Header, Standard, Extra = Asked
    Done = run (["g++", "-std=" + Standard, "-x", "c++", "-dM", "-E", "-"] + Extra, input = "#include <%s>\n" % Header)

    if Done.returncode != 0:
        return None

    Macros = {}

    for Line in Done.stdout.splitlines ():
        Parts = Line.split (" ", 2)

        if len (Parts) >= 2 and Parts [0] == "#define":
            Name, Bracket, Parameters = Parts [1].partition ("(")

            if Taken.match (Name):
                Macros [Name] = (Bracket + Parameters or None, Parts [2] if len (Parts) > 2 else "")

    return Macros


def as_C (Text):
    return "0" if Text is None else '"' + Text.replace ("\\", "\\\\").replace ('"', '\\"') + '"'


Folders = the_Folders ()
Headers = the_Headers (Folders)
Asked   = [(Header, Standard) for Header in Headers for Standard in Standards]
Modes   = [("the GNU mode", lambda Standard: Standard.replace ("c++", "gnu++"), [])] \
        + [(" ".join (Each), lambda Standard: Standard, Each) for Each in Options if run (["g++", "-E", "-x", "c++", "-"] + Each, input = "").returncode == 0]

with concurrent.futures.ThreadPoolExecutor (max_workers = os.cpu_count ()) as Pool:
    Strict = dict (zip (Asked, Pool.map (the_Macros, [(Header, Standard, []) for Header, Standard in Asked])))
    Others = {Label: dict (zip (Asked, Pool.map (the_Macros, [(Header, As (Standard), Extra) for Header, Standard in Asked])))
              for Label, As, Extra in Modes}

#  What each header has at each standard however it is compiled, and what each mode took out of that.
#
Faults = []
Kept   = {}
Taken_out = collections.defaultdict (collections.Counter)      # Of each mode, the macros which it has not somewhere, or has otherwise, and in how many places.
Places_of = collections.Counter ()                             # In how many places the standard has each macro.
Ahead     = set ()                             # The macros which the GNU mode of a standard has and the standard has not.

for Each, Macros in Strict.items ():
    Kept [Each] = dict (Macros or {})
    Places_of.update (list (Kept [Each]))

    for Label, Other in Others.items ():
        Theirs = Other [Each]

        if Macros is None or Theirs is None:     # A header which is not read through is in no wrapper which is compiled so.
            continue

        if Label == "the GNU mode":
            Ahead |= set (Theirs) - set (Macros)

        for Name, Definition in Macros.items ():
            if Theirs.get (Name) != Definition:
                Taken_out [Label] [Name] += 1
                Kept [Each].pop (Name, None)

                if Label == "the GNU mode" and Says_what_it_has.match (Name):
                    Faults.append ("'<%s>' has '%s' at %s, which its GNU mode has not, or has otherwise" % (Each [0], Name, Each [1]))

#  A macro has one text at a standard, and its parameters at every standard.
#
Definitions = collections.defaultdict (lambda: collections.defaultdict (set))      # Of each macro, at each standard.

for (Header, Standard), Macros in Kept.items ():
    for Name, Definition in Macros.items ():
        Definitions [Name] [Standard].add (Definition)

Of_two_texts = set ()

for Name, By_standard in Definitions.items ():
    if len ({Parameters for Each in By_standard.values () for Parameters, Text in Each}) > 1:
        Faults.append ("the parameters of '%s' differ between two standards, or two headers" % Name)

    elif Says_what_it_has.match (Name) and any (Parameters for Each in By_standard.values () for Parameters, Text in Each):
        Faults.append ("'%s' has parameters" % Name)

    elif any (len (Each) > 1 for Each in By_standard.values ()):
        if Says_what_it_has.match (Name):
            Faults.append ("'%s' has two texts at a standard, by the header which is read" % Name)
        else:
            Of_two_texts.add (Name)

if Faults:
    for Each in sorted (set (Faults)):
        print (Each, file = sys.stderr)

    sys.exit (1)

for Macros in Kept.values ():
    for Name in Of_two_texts & set (Macros):
        del Macros [Name]

#  The macros in the order of how many sets have them, the most first, so that the zeros at the end of a set, which
#  are left off, are many: the macros of the configuration are in nearly every set, and the guard of a header in few.
#
Count = collections.Counter (Name for Macros in Kept.values () for Name in Macros)
Names = sorted (Count, key = lambda Name: (-Count [Name], Name))
Place = {Name: Index for Index, Name in enumerate (Names)}


def as_Set (Macros):
    "The macros as a text of hexadecimal digits, each of four macros of the table in their order, the first the lowest bit."
    Digits = [0] * ((len (Names) + 3) // 4)

    for Name in Macros:
        Digits [Place [Name] // 4] |= 1 << (Place [Name] % 4)

    return "".join ("%x" % Each for Each in Digits).rstrip ("0")


Sets  = sorted ({as_Set (Kept [Each]) for Each in Asked})
Which = {Set: Index for Index, Set in enumerate (Sets)}

#  The stamp: each macro of the library's own, with no parameters, which the configuration has in every set, and which
#  is one number, one text of a string or nothing, the same at every standard: what the compiler writes of such a
#  macro for '#' is that text, whatever else is defined, so the source which includes the stamp is compiled by any
#  library.
#
Plain = re.compile (r"""^(|[0-9][0-9A-Za-z.]*|"[^"\\]*")$""")
Stamp = []

for Name in sorted (Names):
    Defined = [Kept [(Configuration, Standard)].get (Name) for Standard in Standards]

    if not Says_what_it_has.match (Name) and None not in Defined and len (set (Defined)) == 1 and Defined [0] [0] is None and Plain.match (Defined [0] [1]):
        Stamp.append ((Name, Defined [0] [1]))

if not any (Name == "__GLIBCXX__" for Name, Text in Stamp):
    sys.exit ("The stamp of the library has not '__GLIBCXX__', its date: '<%s>' does not define it alike at every standard." % Configuration)

Version = run (["gcc", "-dumpfullversion"]).stdout.strip ()
Machine = run (["gcc", "-dumpmachine"]).stdout.strip ()

with open (os.path.join (Here, "library_macros.h"), "w") as the_File:
    the_File.write ("/* swig4ada: the headers of the C++ library of GCC %s (%s), each with the macros of that library which G++ has\n"
                    "   defined once it has read that header alone, however the wrapper is compiled: those by which the library says\n"
                    "   what it has ('__cpp_lib_...'), and its own ('__GLIBCXX__', '_GLIBCXX_...'). Made by 'make_library_macros.py',\n"
                    "   which says how. Do not change it by hand.\n\n"
                    "   A macro has its name, its parameters as G++ writes them ('(a,b)'), or null where it has none, and what it\n"
                    "   stands for at each standard of C++ which the tool takes, from C++98 to C++23, or null where no header defines\n"
                    "   it there. The macros are in the order of how many sets have them. A set is a text of hexadecimal digits, each\n"
                    "   of four macros in the order of the table, the first of the four the lowest bit, with the zeros at its end left\n"
                    "   off. A header has its name, as an '#include' gives it, and the number of its set at each standard; the headers\n"
                    "   are in the order of their names, as 'strcmp' has them.\n\n"
                    "   The table is that of one version of GCC, whose first number is named below: a later library has more, and\n"
                    "   an earlier one less, so the preprocessor asks it only where the compiler which compiles the preprocessor\n"
                    "   is of that number. And the library's own macros are those of one build of the library, which the tool knows\n"
                    "   its own by ('library_stamp.h'). */\n\n"
                    "#define SWIG4ADA_LIBRARY_OF_GCC %s\n\n"
                    "static const swig4ada_library_macro swig4ada_library_macros[] = {\n" % (Version, Machine, Version.split (".") [0]))

    for Name in Names:
        Parameters = {Parameters for Each in Definitions [Name].values () for Parameters, Text in Each}.pop ()
        Texts      = {Standard: next (iter (Each)) [1] for Standard, Each in Definitions [Name].items ()}

        the_File.write ("  {%s, %s, {%s}},\n" % (as_C (Name), as_C (Parameters), ", ".join (as_C (Texts.get (Standard)) for Standard in Standards)))

    the_File.write ("};\n\nstatic const char *const swig4ada_library_sets[] = {\n")

    for Set in Sets:
        the_File.write ("  %s,\n" % as_C (Set))

    the_File.write ("};\n\nstatic const swig4ada_library_header swig4ada_library_headers[] = {\n")

    for Header in Headers:
        the_File.write ("  {%s, {%s}},\n" % (as_C (Header), ", ".join (str (Which [as_Set (Kept [(Header, Standard)])]) for Standard in Standards)))

    the_File.write ("};\n")

with open (os.path.join (Here, "library_stamp.h"), "w") as the_File:
    the_File.write ("/* swig4ada: the stamp of the build of the C++ library of GCC %s (%s) which 'library_macros.h' is of, made by\n"
                    "   'make_library_macros.py', which says how. Do not change it by hand.\n\n"
                    "   Each macro of the library's own, with no parameters, which G++ has once it has read '<%s>'\n"
                    "   and which is one number, one text of a string or nothing, the same at every standard of C++ and however the\n"
                    "   wrapper is compiled, with that text as the compiler writes it for '#'. A library which has each of them so is\n"
                    "   taken for the one of the table: 'Swig_library_is_that_of_the_table' of 'Source/Modules/main.cxx' includes\n"
                    "   this file twice, first for the version of GCC which the stamp is of, and then, where its compiler is of that\n"
                    "   version, with 'SWIG4ADA_LIBRARY_STAMP' defined, for the macros. */\n\n"
                    "#if !defined (SWIG4ADA_LIBRARY_STAMP_OF_GCC)\n"
                    "#define SWIG4ADA_LIBRARY_STAMP_OF_GCC %s\n"
                    "#endif\n\n"
                    "#if defined (SWIG4ADA_LIBRARY_STAMP)\n" % (Version, Machine, Configuration, Version.split (".") [0]))

    for Name, Text in Stamp:
        the_File.write ("SWIG4ADA_LIBRARY_STAMP (%s, %s)\n" % (Name, as_C (Text)))

    the_File.write ("#endif\n")

Own = [Name for Name in Names if not Says_what_it_has.match (Name)]

print ("%d headers of %d folders, %d macros (%d of the library's own, %d with parameters) and %d sets of them, in library_macros.h"
       % (len (Headers), len (Folders), len (Names), len (Own), sum (1 for Name in Names if any (P for Each in Definitions [Name].values () for P, T in Each)), len (Sets)))
print ("%d macros in library_stamp.h" % len (Stamp))
print ("Asked beside each standard: %s" % ", ".join (Label for Label, As, Extra in Modes))

for Label, As, Extra in Modes:
    Wholly = sorted (Name for Name, Places in Taken_out [Label].items () if Places == Places_of [Name])
    Partly = sorted (set (Taken_out [Label]) - set (Wholly))

    if Wholly:
        print ("Left out, as G++ has them otherwise with %s wherever they are defined: %s" % (Label, ", ".join (Wholly)))

    if Partly:
        print ("Left out of some sets, as G++ has them otherwise there with %s: %s%s"
               % (Label, ", ".join (Partly [:8]), " and %d more" % (len (Partly) - 8) if len (Partly) > 8 else ""))

print ("Left out, as they have two texts at a standard: %s" % (", ".join (sorted (Of_two_texts)) or "none"))
print ("Left out, as the GNU mode of a standard has them and the standard has not: %s" % (", ".join (sorted (Ahead)) or "none"))
