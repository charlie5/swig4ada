#!/usr/bin/env python3
#
#  swig4ada: makes 'library_macros.h', the headers of GCC's C++ library, each with the macros by which the library
#  says what it has ('__cpp_lib_optional', '__cpp_lib_ranges', ...) that G++ has defined once it has read that header
#  alone, at each standard of C++ which the tool takes ('-std=', of 'Source/Modules/main.cxx'). 'cpp.c' defines those
#  of a header where an '#include' names one which the tool is not given ('the_library_is_included'), and takes each
#  header of the table for one which is there ('__has_include'), as the compiler of the wrapper has it.
#
#  G++ defines none of these macros itself: each header of the library defines those of what it declares, and
#  '<version>' all of them, so a header which asks of one ahead of the '#include' which defines it is answered no.
#  The table is therefore of each header by itself, and no list of the macros of a standard.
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
#  it is not compiled. What the table relies on is checked, and the script fails where it does not hold: a macro has
#  one text at a standard, whichever header defines it, and none has parameters.
#
#  The standard is that of '-std=c++..', as the tool is told the standard alone. The GNU mode of a standard before
#  C++17 ('-std=gnu++14') has a few macros more, of what the library gives ahead of its standard there
#  ('__cpp_lib_void_t', '__cpp_lib_uncaught_exceptions'): they are left out, as a macro which the compiler of the
#  wrapper may not have is never defined, and the script fails where the GNU mode has not each macro of the strict
#  standard, with the same text.
#
#  The compiler is that of the path ('g++'), as it is for 'compiler_queries.h' and for
#  'Source/Modules/ada/standard_macros.h', so that the three say what one compiler has.
#
#  Usage:  ./make_library_macros.py                   (some twenty seconds; writes 'library_macros.h' beside it)
#

import concurrent.futures, os, re, subprocess, sys

Here = os.path.dirname (os.path.abspath (__file__))

#  The standards of C++ which the tool takes, in its order, and the GNU mode of each.
#
Standards = ["c++98", "c++11", "c++14", "c++17", "c++20", "c++23"]

#  The macros which are taken: those by which the library says what it has.
#
Taken = re.compile (r"^__cpp_lib_\w+$")

#  The file by which a folder of the search path is known to be one of the library: of its headers, of those of the
#  target, and of the older ones. 'cpp.c' has the same three.
#
Markers = ["bits/stl_algobase.h", "bits/c++config.h", "backward_warning.h"]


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
    "What G++ has defined, of the macros which are taken, once it has read the header alone: None where it does not read it."
    Header, Standard = Asked
    Done = run (["g++", "-std=" + Standard, "-x", "c++", "-dM", "-E", "-"], input = "#include <%s>\n" % Header)

    if Done.returncode != 0:
        return None

    Macros = {}

    for Line in Done.stdout.splitlines ():
        Parts = Line.split (" ", 2)

        if len (Parts) >= 2 and Parts [0] == "#define" and Taken.match (Parts [1].split ("(") [0]):
            Macros [Parts [1]] = Parts [2] if len (Parts) > 2 else ""

    return Macros


def as_C (Text):
    return '"' + Text.replace ("\\", "\\\\").replace ('"', '\\"') + '"'


Folders = the_Folders ()
Headers = the_Headers (Folders)

with concurrent.futures.ThreadPoolExecutor (max_workers = os.cpu_count ()) as Pool:
    Asked  = [(Header, Standard) for Header in Headers for Standard in Standards]
    Strict = dict (zip (Asked, Pool.map (the_Macros, Asked)))
    Gnu    = dict (zip (Asked, Pool.map (the_Macros, [(Header, Standard.replace ("c++", "gnu++")) for Header, Standard in Asked])))

Faults = []
Texts  = {}        # Of each macro, its text at each standard at which a header defines it.
Ahead  = set ()    # The macros which the GNU mode of a standard has and the standard has not.

for (Header, Standard), Macros in Strict.items ():
    Wider = Gnu [(Header, Standard)]

    if Macros is not None and (Wider is None or any (Wider.get (Name) != Text for Name, Text in Macros.items ())):
        Faults.append ("'<%s>' has a macro at %s which its GNU mode has not, or has otherwise" % (Header, Standard))

    if Macros is not None and Wider is not None:
        Ahead |= set (Wider) - set (Macros)

    for Name, Text in (Macros or {}).items ():
        if "(" in Name:
            Faults.append ("'%s', which '<%s>' defines, has parameters" % (Name, Header))

        elif Texts.setdefault (Name, {}).setdefault (Standard, Text) != Text:
            Faults.append ("'%s' is '%s' in '<%s>' and '%s' elsewhere, at %s" % (Name, Text, Header, Texts [Name] [Standard], Standard))

if Faults:
    for Each in sorted (set (Faults)):
        print (Each, file = sys.stderr)

    sys.exit (1)

Names = sorted (Texts)
Place = {Name: Index for Index, Name in enumerate (Names)}


def as_Set (Macros):
    "The macros as a text of hexadecimal digits, each of four macros of the table in their order, the first the lowest bit."
    Digits = [0] * ((len (Names) + 3) // 4)

    for Name in Macros or {}:
        Digits [Place [Name] // 4] |= 1 << (Place [Name] % 4)

    return "".join ("%x" % Each for Each in Digits).rstrip ("0")


Sets  = sorted ({as_Set (Strict [Each]) for Each in Asked})
Which = {Set: Index for Index, Set in enumerate (Sets)}

Version = run (["gcc", "-dumpfullversion"]).stdout.strip ()
Machine = run (["gcc", "-dumpmachine"]).stdout.strip ()

with open (os.path.join (Here, "library_macros.h"), "w") as the_File:
    the_File.write ("/* swig4ada: the headers of the C++ library of GCC %s (%s), each with the macros by which the library says what it\n"
                    "   has that G++ has defined once it has read that header alone, made by 'make_library_macros.py', which says how.\n"
                    "   Do not change it by hand.\n\n"
                    "   A macro has its name and what it stands for at each standard of C++ which the tool takes, from C++98 to C++23,\n"
                    "   or null where no header defines it there. A set is a text of hexadecimal digits, each of four macros in the\n"
                    "   order of the table, the first of the four the lowest bit, with the zeros at its end left off. A header has\n"
                    "   its name, as an '#include' gives it, and the number of its set at each standard; the headers are in the order\n"
                    "   of their names, as 'strcmp' has them.\n\n"
                    "   The table is that of one version of GCC, whose first number is named below: a later library has more, and\n"
                    "   an earlier one less, so the preprocessor asks it only where the compiler which compiles the preprocessor\n"
                    "   is of that number. */\n\n"
                    "#define SWIG4ADA_LIBRARY_OF_GCC %s\n\n"
                    "static const swig4ada_library_macro swig4ada_library_macros[] = {\n" % (Version, Machine, Version.split (".") [0]))

    for Name in Names:
        the_File.write ("  {%s, {%s}},\n" % (as_C (Name), ", ".join (as_C (Texts [Name] [Standard]) if Standard in Texts [Name] else "0"
                                                                  for Standard in Standards)))

    the_File.write ("};\n\nstatic const char *const swig4ada_library_sets[] = {\n")

    for Set in Sets:
        the_File.write ("  %s,\n" % as_C (Set))

    the_File.write ("};\n\nstatic const swig4ada_library_header swig4ada_library_headers[] = {\n")

    for Header in Headers:
        the_File.write ("  {%s, {%s}},\n" % (as_C (Header), ", ".join (str (Which [as_Set (Strict [(Header, Standard)])]) for Standard in Standards)))

    the_File.write ("};\n")

print ("%d headers of %d folders, %d macros and %d sets of them, in library_macros.h" % (len (Headers), len (Folders), len (Names), len (Sets)))
print ("Left out, as the GNU mode of a standard has them and the standard has not: %s" % (", ".join (sorted (Ahead)) or "none"))
