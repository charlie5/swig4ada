---
name: update-swig-core
description: Move swig4ada's copy of the SWIG core to a later upstream release, applying the local changes again.
---

# Update the core to a later SWIG

The local changes and what the Ada module needs of the core are in `.claude/rules/swig-core.md`. The procedure, as it was done for 4.5.1:

Updating the core to a later SWIG (done for 4.5.1 on 2026-11-21): replace every upstream file, remove those which upstream has dropped, and apply the local changes again. They are few, and each is marked `swig4ada` or `For Ada`: `Source/CParse/parser.y` (below, and the flags `cparse_keep_unnamed_nested` and `cparse_keep_private_nested`; `parser.c` and `parser.h` are then made by `bison -d --output=CParse/parser.c CParse/parser.y`, run in `Source`), `Source/Modules/lang.cxx`, `swigmod.h` and `utils.cxx` (protected and private members), `swigmain.cxx` (the `-ada` module, `adainit` and `adafinal`), `Source/Modules/allocate.cxx` (`allocate:implicit_destructor`, below), `Source/Modules/nested.cxx` (a nested class which is not public is kept in the tree, ignored, where `cparse_keep_private_nested` is set), `Source/CParse/templ.c` (a partial specialisation which names the default arguments of a template within its own, below), `Source/Preprocessor/cpp.c` (a cast to a standard type in a `#define`, below), `Lib/exception.i` (`SWIG_exception` for Ada) and `Examples/test-suite/preproc.i`. `Source/Include/swigconfig.h` and `Lib/swigwarn.swg` come from running upstream's `autogen.sh`, `configure` and `make libfiles` in a scratch copy. Then regenerate the three self bindings with the old tool, build, and regenerate them with the new one. Upstream's own `.claude`, `.agents` and `.github` directories (skills and CI workflows for upstream's development) are not taken. The outputs of autotools which SWIG 4.0.0 came with (`configure`, the `Makefile`s, `CCache/config.*`, `Tools/config/*`) and its built manual were removed on 2026-11-22, as they were not used: the tree holds upstream's sources, and of what upstream generates only the four files which the build needs (`parser.c`, `parser.h`, `swigconfig.h` and `swigwarn.swg`).

After the update: set the new version in `install_ada_swig.sh` and wherever `SWIG_LIB` is named, run the whole suite (`run-testsuite`), and note in `.claude/rules/swig-core.md` what changed in the core as the Ada module sees it.
