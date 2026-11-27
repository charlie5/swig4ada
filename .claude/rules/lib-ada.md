---
paths:
  - "Lib/ada/**"
  - "swig.ads"
  - "swig-*.ads"
  - "swig-*.adb"
---

# Library files (`Lib/ada`) and the support packages

- `SWIG_LIB` is compiled in as `/usr/local/share/swig/4.5.1`: a change under `Lib/ada` has no effect until re-installed, unless `SWIG_LIB` points at the repository's `Lib`.
- A `std_*.i` declares the data members of GNU libstdc++ ahead of the member functions, so that the Ada record has the layout of the C++ object, and declares members with the types themselves, not the typedefs of the class. How each library file is bound: `Doc/Ada/design/wrapper-and-library.md`.
- A typemap says what the module must know by an attribute (`byvalue="1"`, `moves="1"`, `out="..."` of a `ctype`), never by text which the module would have to look into.

## Support packages

Generated specs depend on the support packages `swig.ads`, `swig-pointers.ads`, `swig-std_strings.ads` and `swig-guards.ads/.adb` at the repository root, and a program may use `swig-exceptions.ads/.adb` beside them, which is why scripts pass `-I../../..` to `gnatpp`/`gnatmake`. The tool itself, and cBound based projects, take `swig.ads` and `swig-pointers.ads` from cBound's `tier-0/swig` library instead, which is a separate copy: a change to a support package must be made in both places (`swig.Guards` was copied there on 2026-11-20; `std_String` was moved out of `swig.ads` and `swig-pointers.ads` into the new `swig-std_strings.ads` on 2026-11-20, and the cBound copies of those two must follow). **`swig-std_strings.ads` must not be copied to cBound:** the main program of the tool is C++, so every Ada unit of cBound's `swig` project is linked into it, and that package cannot be linked without the C++ functions of `std_string.i` (a constructor cannot be made a weak symbol). With the file there the tool does not link, and the failed link removes `ada-build/swig4ada`. cBound compiles them as Ada 2012, so they must not use Ada 2022 syntax such as square bracket aggregates. The `swigmod` builder deletes the guard specs it generates, as the tool has no use for them.
