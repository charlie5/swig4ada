#
#  The cases of the launcher, for the checks which do something with each of them ('./check_imports',
#  './check_tmused'): its 'generate' calls, and its 'run' calls (the run-time cases of the suite's own), with the
#  language and the options which each is given there.
#

import os, re

Here     = os.path.dirname(os.path.abspath(__file__))
Root     = os.path.abspath(os.path.join(Here, "..", "..", ".."))
Suite    = os.path.join(Root, "Examples", "test-suite")
Launcher = os.path.join(Here, "source", "launch_testsuite.adb")


def the_Cases(Only=()):
    """The cases of the launcher: (name, interface file, is C++, options of the generator). 'Only' names those which
       are wanted, where it names any."""

    Source = "\n".join(re.sub(r"--.*$", "", Line) for Line in open(Launcher).read().split("\n"))
    Cases  = []

    def option(Call, Name):
        Found = re.search(r"(?<![A-Za-z_])" + Name + r'\s*=>\s*"([^"]*)"', Call)     # 'Options', and not the 'Cxx_Options' of the compiler.
        return Found.group(1) if Found else ""

    for Call in re.finditer(r'^\s*generate\s*\("([^"]+)\.i"([^;]*)\);', Source, re.M):
        Name, Rest = Call.group(1), Call.group(2)
        Options    = (  (["-no-check-layout"]  if re.search(r"check_Layout\s*=>\s*False",  Rest) else [])
                      + (["-no-check-handles"] if re.search(r"check_Handles\s*=>\s*False", Rest) else [])
                      + option(Rest, "Options").split())

        Cases.append((Name,
                      os.path.join(Suite, Name + ".i"),
                      re.search(r"use_CPP\s*=>\s*True", Rest) is not None,
                      Options + ["-I/usr/include"]))

    for Call in re.finditer(r'^\s*run\s*\("([^"]+)"(\s*[,)][^;]*);', Source, re.M):     # 'run_Upstream' takes a case of the list above.
        Name, Rest = Call.group(1), Call.group(2)
        Folder     = os.path.join(Here, "runtime-build", Name)     # Which the launcher generates the case in, and its options are written for.
        Input      = option(Rest, "Input")
        Options    = []

        for Each in option(Rest, "Options").split():
            if Each.startswith("-I") and not os.path.isabs(Each[2:]):
                Each = "-I" + os.path.normpath(os.path.join(Folder, Each[2:]))

            Options.append(Each)

        Cases.append(("runtime-" + Name,
                      os.path.normpath(os.path.join(Folder, Input)) if Input else os.path.join(Here, "runtime", Name, "example.i"),
                      re.search(r"use_CPP\s*=>\s*False", Rest) is None,
                      Options + ["-I" + os.path.join(Here, "runtime", Name)]))

    return [Each for Each in Cases if not Only or Each[0] in Only or Each[0].replace("runtime-", "") in Only]


def the_imported_Modules():
    """The interface file of the module which a run-time case imports and the launcher generates ahead of it
       ('Imported' of its 'run' call), by the name which 'the_Cases' gives the case."""

    Source = "\n".join(re.sub(r"--.*$", "", Line) for Line in open(Launcher).read().split("\n"))
    Found  = {}

    for Call in re.finditer(r'^\s*run\s*\("([^"]+)"(\s*[,)][^;]*);', Source, re.M):
        Imported = re.search(r'Imported\s*=>\s*"([^"]*)"', Call.group(2))

        if Imported:
            Found["runtime-" + Call.group(1)] = os.path.join(Here, "runtime", Call.group(1), Imported.group(1) + ".i")

    return Found
