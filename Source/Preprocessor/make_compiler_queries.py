#!/usr/bin/env python3
#
#  swig4ada: makes 'compiler_queries.h', what GCC answers to the operators by which a header asks the compiler what
#  it has: '__has_attribute', '__has_cpp_attribute', '__has_c_attribute' (each of a name alone and of one in the
#  scope 'gnu::'), '__has_builtin', '__has_feature' and '__has_extension'. 'cpp.c' answers them from the table
#  ('answer_of_the_table'), as the compiler of the wrapper does.
#
#  GCC knows no list of its names which can be asked for, so the names are sought: every identifier in the text of
#  the compiler's own programs ('cc1' and 'cc1plus'), and every ending of one, as the linker keeps a name which ends
#  another only once ('nonnull' is the end of 'returns_nonnull'); every word of GCC's manual; and every name which a
#  header of '/usr/include' asks one of the operators of. GCC is then asked each name, with each operator, in C and
#  in C++, at each standard, with no macro defined but those of the standard ('-undef'), as it expands a macro in what
#  it is asked of. A name which is a macro even so is left out, as are the operators themselves and the names which
#  spoil the line they stand on ('__FILE__', 'bitand'): none is the name of an attribute, a builtin or a feature.
#  (When this was first made, from GCC 16.2, the manual added no name to those of the programs which the spelling
#  '__x__' does not stand for.)
#
#  What GCC asserts here, and the table relies on, is checked, and the script fails where it does not hold: an answer
#  which is not zero is the same at each standard from the first which gives it; and a name of an attribute or of a
#  feature is the same as '__name__', and the scope 'gnu' as '__gnu__', so the table has the plain spellings alone.
#  The standard is that of '-std=c..' and '-std=c++..', not of the GNU modes, which make a few more functions of the
#  C library builtins by their own names ('bzero', '__printf_chk'), as the tool is told the standard alone. The
#  builtins of the target are those of the instructions which GCC uses with no '-m' option.
#
#  Usage:  ./make_compiler_queries.py                   (some two minutes; writes 'compiler_queries.h' beside it)
#

import concurrent.futures, glob, gzip, os, re, subprocess, sys

Here = os.path.dirname (os.path.abspath (__file__))

#  The kinds of question, as 'cpp.c' names them, each with the text which asks it of a name.
#
Kinds = [("SWIG4ADA_ATTRIBUTE",         "__has_attribute(%s)"),
         ("SWIG4ADA_ATTRIBUTE_GNU",     "__has_attribute(gnu::%s)"),
         ("SWIG4ADA_CPP_ATTRIBUTE",     "__has_cpp_attribute(%s)"),
         ("SWIG4ADA_CPP_ATTRIBUTE_GNU", "__has_cpp_attribute(gnu::%s)"),
         ("SWIG4ADA_C_ATTRIBUTE",       "__has_c_attribute(%s)"),
         ("SWIG4ADA_C_ATTRIBUTE_GNU",   "__has_c_attribute(gnu::%s)"),
         ("SWIG4ADA_BUILTIN",           "__has_builtin(%s)"),
         ("SWIG4ADA_FEATURE",           "__has_feature(%s)"),
         ("SWIG4ADA_EXTENSION",         "__has_extension(%s)")]

Spelt_alike = {"SWIG4ADA_ATTRIBUTE", "SWIG4ADA_ATTRIBUTE_GNU", "SWIG4ADA_CPP_ATTRIBUTE", "SWIG4ADA_CPP_ATTRIBUTE_GNU",
               "SWIG4ADA_C_ATTRIBUTE", "SWIG4ADA_C_ATTRIBUTE_GNU", "SWIG4ADA_FEATURE", "SWIG4ADA_EXTENSION"}

Standards = {"c":   ["c90", "iso9899:199409", "c99", "c11", "c17", "c23", "c2y"],
             "c++": ["c++98", "c++11", "c++14", "c++17", "c++20", "c++23", "c++26"]}

Left_out = re.compile (r"^(__has_|_Pragma$|__VA_|__pragma$)")


def run (Command, **Options):
    return subprocess.run (Command, capture_output = True, text = True, **Options)


def the_Names ():
    Names = set ()

    for Program in ("cc1", "cc1plus"):
        Path = run (["gcc", "-print-prog-name=" + Program]).stdout.strip ()

        for Line in run (["strings", "-n", "2", Path]).stdout.splitlines ():
            for Word in re.findall (r"[A-Za-z_][A-Za-z0-9_]*", Line):
                for Start in range (len (Word)):
                    if Word [Start].isalpha () or Word [Start] == "_":
                        Names.add (Word [Start:])

    for Manual in glob.glob ("/usr/share/info/gcc.info*"):
        with gzip.open (Manual, "rt", errors = "replace") if Manual.endswith (".gz") else open (Manual, errors = "replace") as the_File:
            Names.update (re.findall (r"[A-Za-z_][A-Za-z0-9_]*", the_File.read ()))

    Asked = re.compile (r"__has_(?:attribute|builtin|cpp_attribute|c_attribute|feature|extension)\s*\(\s*(?:[A-Za-z_]\w*\s*::\s*)?([A-Za-z_]\w*)")

    for Folder, Subfolders, Files in os.walk ("/usr/include"):
        for Each in Files:
            try:
                with open (os.path.join (Folder, Each), errors = "replace") as the_File:
                    Names.update (Asked.findall (the_File.read ()))
            except OSError:
                pass

    return sorted (Name for Name in Names if not Left_out.match (Name))


def version_of (Language, Standard):
    "The value of '__STDC_VERSION__' or '__cplusplus' which the standard has, 0 where it has none."
    Macros = run (["gcc", "-dM", "-E", "-x", Language, "-std=" + Standard, "/dev/null"]).stdout
    Found  = re.search (r"#define (?:__STDC_VERSION__|__cplusplus) (\d+)L", Macros)
    return int (Found.group (1)) if Found else 0


def the_Answers (Language, Standard, Names):
    "What GCC answers of each name, with each kind of question, where some answer is not zero."
    Macros  = {Line.split () [1].split ("(") [0]
               for Line in run (["gcc", "-undef", "-dM", "-E", "-x", Language, "-std=" + Standard, "/dev/null"]).stdout.splitlines ()}
    Asked   = [Name for Name in Names if Name not in Macros]
    Answers = {}
    Spoilt  = []

    for Start in range (0, len (Asked), 50000):     # Given through the standard input, a part at a time.
        Text = "".join ('"%s" %s\n' % (Name, " ".join (Text % Name for Kind, Text in Kinds)) for Name in Asked [Start:Start + 50000])

        for Line in run (["gcc", "-undef", "-E", "-P", "-w", "-x", Language, "-std=" + Standard, "-"], input = Text).stdout.splitlines ():
            Parts = Line.split ()

            try:
                assert len (Parts) == 1 + len (Kinds) and Parts [0].startswith ('"')
                Values = [int (Each.rstrip ("L")) for Each in Parts [1:]]
            except (AssertionError, ValueError):
                Spoilt.append (Parts [0] if Parts else "")
                continue

            if any (Values):
                Answers [Parts [0].strip ('"')] = Values

    return Answers, Spoilt


def main ():
    Names  = the_Names ()
    Jobs   = [(Language, Standard) for Language in Standards for Standard in Standards [Language]]

    with concurrent.futures.ThreadPoolExecutor (len (Jobs)) as Pool:
        Results = dict (zip (Jobs, Pool.map (lambda Job: the_Answers (Job [0], Job [1], Names), Jobs)))

    Versions = {Job: version_of (*Job) for Job in Jobs}
    Failures = []

    for Job, (Answers, Spoilt) in Results.items ():
        if len (Spoilt) > 40:
            Failures.append ("%s %s: %d lines were not read, among them %s" % (Job + (len (Spoilt), Spoilt [:10])))

    #  For each kind, name and language: the least version which gives an answer, and the answer.
    #
    Table = {}

    for Language in Standards:
        for Kind_Index, (Kind, Text) in enumerate (Kinds):
            Seen = set ().union (*(Results [(Language, Standard)] [0] for Standard in Standards [Language]))

            for Name in Seen:
                Values = [Results [(Language, Standard)] [0].get (Name, [0] * len (Kinds)) [Kind_Index]
                          for Standard in Standards [Language]]
                Given  = [Each for Each in Values if Each]

                if not Given:
                    continue

                First = next (Index for Index, Each in enumerate (Values) if Each)

                if len (set (Given)) > 1 or 0 in Values [First:]:
                    Failures.append ("%s of '%s' in %s is not the same at each standard: %s" % (Kind, Name, Language, Values))

                Table.setdefault ((Kind, Name), {}) [Language] = (Versions [(Language, Standards [Language] [First])] if First else 0, Given [0])

    #  The spelling '__x__' is the plain one, which alone is kept.
    #
    for (Kind, Name) in list (Table):
        if Kind in Spelt_alike and len (Name) > 4 and Name.startswith ("__") and Name.endswith ("__"):
            Plain = Name [2:-2]

            if Table.get ((Kind, Plain)) != Table [(Kind, Name)]:
                Failures.append ("%s of '%s' is not that of '%s'" % (Kind, Name, Plain))

            del Table [(Kind, Name)]

    if Failures:
        print ("The table is not made, as what it relies on does not hold:\n   " + "\n   ".join (Failures [:40]))
        sys.exit (1)

    Version = run (["gcc", "-dumpfullversion"]).stdout.strip ()
    Target  = run (["gcc", "-dumpmachine"]).stdout.strip ()

    with open (os.path.join (Here, "compiler_queries.h"), "w") as the_File:
        the_File.write ("/* swig4ada: what GCC %s (%s) answers to the operators by which a header asks the compiler what it has,\n"
                        "   made by 'make_compiler_queries.py', which says how. Do not change it by hand.\n\n"
                        "   Each entry is of a name and a kind of question: the least value of '__STDC_VERSION__' of C, and of\n"
                        "   '__cplusplus' of C++, from which the compiler gives the answer (0 for every standard, -1 for none), and\n"
                        "   the answer. A name of an attribute or of a feature is in its plain spelling, which '__x__' stands for.\n"
                        "   The entries are in the order of the name, and then of the kind, as 'strcmp' has them. */\n\n"
                        % (Version, Target))
        the_File.write ("static const swig4ada_query swig4ada_queries[] = {\n")

        for (Kind, Name) in sorted (Table, key = lambda Key: (Key [1].encode (), Key [0])):
            C   = Table [(Kind, Name)].get ("c",   (-1, 0))
            Cpp = Table [(Kind, Name)].get ("c++", (-1, 0))
            the_File.write ('  {"%s", %s, %dL, %dL, %dL, %dL},\n' % (Name, Kind, C [0], C [1], Cpp [0], Cpp [1]))

        the_File.write ("};\n")

    Counts = {}

    for (Kind, Name) in Table:
        Counts [Kind] = Counts.get (Kind, 0) + 1

    print ("Names asked of:  %d" % len (Names))
    print ("Entries written: %d" % len (Table))

    for Kind, Text in Kinds:
        print ("   %-28s %d" % (Kind, Counts.get (Kind, 0)))


main ()
