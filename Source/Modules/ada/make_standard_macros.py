#!/usr/bin/env python3
#
#  swig4ada: makes 'standard_macros.h', the macros which GCC defines otherwise at one standard of the language than at
#  another, with what each stands for at each standard which the tool takes ('-std=', of 'Source/Modules/main.cxx'):
#  the features of the language ('__cpp_if_constexpr', whose values grow with the standard), '__GNUC_STDC_INLINE__',
#  which C90 has as '__GNUC_GNU_INLINE__', '__STDC_UTF_16__', '__CHAR8_TYPE__' and the like. 'platform_macros.cxx'
#  gives them to the Ada module, which defines those of the standard that it is told, beside the macros of
#  'platform_macros.cxx' itself, which the compiler of the tool fills in as it compiles that file, at one standard.
#
#  Every macro of a feature of the language ('__cpp_') is taken, whether or not it differs, but for one which
#  'platform_macros.cxx' names ('__cpp_rtti' and '__cpp_exceptions', which an option of the compiler takes away). Left
#  out are '__cplusplus' and '__STDC_VERSION__', which the core defines from the standard, and '__STRICT_ANSI__', of
#  the modes of ISO C alone, as the tool is told the standard and not the mode (GCC defines each of the others alike in
#  '-std=c++20' and '-std=gnu++20'). A macro is of the compiler itself where its name is of GCC's ('__cpp_',
#  '__GXX_', '__GNUC_', and '__GCC_ATOMIC_' since 2027-01-01, when 'platform_macros.cxx' was given the compiler's
#  macros of atomic operations: the one of them which follows the standard, '__GCC_ATOMIC_CHAR8_T_LOCK_FREE', was of
#  the platform until then, and the only one of them which the tool defined), and is defined for '-compiler-macros'
#  alone; any other is of the platform and the standard.
#  The script fails where a macro which 'platform_macros.cxx' names differs between standards, as it belongs here then,
#  and where a macro which is taken has parameters.
#
#  The compiler is that of the path ('gcc' and 'g++'), as it is for 'Source/Preprocessor/compiler_queries.h', so the
#  two say what one compiler has.
#
#  Usage:  ./make_standard_macros.py               (a second; writes 'standard_macros.h' beside it)
#

import os, re, subprocess, sys

Here = os.path.dirname (os.path.abspath (__file__))

#  The standards which the tool takes, in its order, each with the name by which GCC is told it.
#
Standards = {"c":   ["c90", "iso9899:199409", "c99", "c11", "c17", "c23"],
             "c++": ["c++98", "c++11", "c++14", "c++17", "c++20", "c++23"]}

Compilers = {"c": "gcc", "c++": "g++"}

Left_out  = {"__cplusplus", "__STDC_VERSION__", "__STRICT_ANSI__"}

Of_the_compiler = re.compile (r"^(__cpp_|__GXX_|__GNUC_|__GCC_ATOMIC_)")


def the_Definitions (Language, Standard):
    "What the compiler defines in the language at the standard: each name with its text."
    Done = subprocess.run ([Compilers [Language], "-x", Language, "-std=" + Standard, "-dM", "-E", "/dev/null"],
                           capture_output = True, text = True, check = True)
    Definitions = {}

    for Line in Done.stdout.splitlines ():
        Parts = Line.split (" ", 2)
        Definitions [Parts [1]] = Parts [2] if len (Parts) > 2 else ""

    return Definitions


def as_C (Text):
    return '"' + Text.replace ("\\", "\\\\").replace ('"', '\\"') + '"'


with open (os.path.join (Here, "platform_macros.cxx")) as the_File:
    Named = {(Language, Name) for Kind, Name in re.findall (r"^\s*(THE|OWN|OWN_OF_CPP) \((\w+)\)", the_File.read (), re.M)
                              for Language in (["c++"] if Kind == "OWN_OF_CPP" else ["c", "c++"])}

Entries = []
Faults  = []

for Language in ("c", "c++"):
    At    = [the_Definitions (Language, Standard) for Standard in Standards [Language]]
    Names = sorted (set ().union (*At) - Left_out)

    for Name in Names:
        Texts  = [Each.get (Name) for Each in At]
        Differ = len (set (Texts)) > 1

        if (Language, Name) in Named:
            if Differ:
                Faults.append ("'%s' of 'platform_macros.cxx' differs between the standards of %s: %s" % (Name, Language, Texts))
            continue

        if not (Differ or Name.startswith ("__cpp_")):
            continue

        if "(" in Name:
            Faults.append ("'%s', of %s, has parameters" % (Name, Language))
            continue

        Entries.append ((Name, Language, Texts))

if Faults:
    for Each in Faults:
        print (Each, file = sys.stderr)

    sys.exit (1)

Version = subprocess.run (["gcc", "-dumpfullversion"], capture_output = True, text = True, check = True).stdout.strip ()
Machine = subprocess.run (["gcc", "-dumpmachine"],     capture_output = True, text = True, check = True).stdout.strip ()

with open (os.path.join (Here, "standard_macros.h"), "w") as the_File:
    the_File.write ("/* swig4ada: the macros which GCC %s (%s) defines otherwise at one standard of the language than at another,\n"
                    "   made by 'make_standard_macros.py', which says how. Do not change it by hand.\n\n"
                    "   Each entry is of a name, its language (0 for C, 1 for C++), whether it is one of the compiler itself (1) or of\n"
                    "   the platform and the standard (0), and what it stands for at each standard which the tool takes, from the first\n"
                    "   (C90, C++98) to the last (C23, C++23), or null where it is not defined. */\n\n"
                    "static const swig4ada_standard_macro swig4ada_standard_macros[] = {\n" % (Version, Machine))

    for Name, Language, Texts in Entries:
        the_File.write ('  {"%s", %d, %d, {%s}},\n' % (Name, Language == "c++", bool (Of_the_compiler.match (Name)),
                                                      ", ".join ("0" if Text is None else as_C (Text) for Text in Texts)))

    the_File.write ("  {0, 0, 0, {0, 0, 0, 0, 0, 0}}\n};\n")

print ("%d macros of C and C++ which differ between standards, in standard_macros.h" % len (Entries))
