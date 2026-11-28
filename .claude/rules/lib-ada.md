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
- How an object is passed by value is said by `moves` of its `in` typemap: none (it is copied), `"1"` (it is moved: `SWIGTYPE MOVE` of `swigmove.i`, `%unique_ptr`, and `SWIGTYPE SWIG_ADA_MOVE_ONLY`, which the module applies to a class that says it can only be moved) or `"asked"` (`SWIGTYPE SWIG_ADA_MOVE_UNLESS_COPIED`, which the module applies to a type of which it does not see that it can be copied, and which has the compiler say, by `swig_ada_copied_or_moved` of the fragment `SwigAdaCopiedOrMoved`). The module reads it in `passed_by_Value` and `write_what_its_Passing_needs`, and asks for that fragment itself where it writes a use of the function: a typemap which is applied to a type does not name a fragment, as the typemaps of a parameter are sought where no code is written too. The default typemap, which copies, says so by `copies="1"`: the module gives one of the other two only to a type whose parameter would else have that one, so a type or a parameter with an `in` typemap of its own keeps it. Code which only some wrappers need is a fragment, named by its typemap or emitted by the module, so that the other wrappers are as they were (cBound's and the tool's own are compared in every run).
- A type which the Ada model has as a scalar has `ctype`, `in` and `out` typemaps of its own in `ada.swg`: with none it is given those of a class, and its wrapper takes a pointer where the spec gives a value (`wchar_t`, until 2026-11-28).
- A typemap which the other languages run to free a result (`newfree`) is not run in the wrapper, as Ada is given the result itself: the module makes it the body of `free_<function>`. A `ret` typemap is written as it is.
- The fragments which the module asks for by name, each where it writes a use: `SwigAdaBuild` (a result which is built in the object of the caller), `SwigAdaCopiedOrMoved` (above) and `SwigAdaFree` (`swig_ada_free_by_its_class` and `swig_ada_free`, by which the function that destructs and frees an object calls the `operator delete` which its class has; the first names no other operator, so that it does not compile where that of the class cannot be reached).
- A class of a library file declares what the module must see of how it is copied: `std::unique_ptr` declares its copy constructor deleted.

## Support packages

Generated specs depend on the support packages `swig.ads`, `swig-pointers.ads`, `swig-std_strings.ads` and `swig-guards.ads/.adb` at the repository root, and a program may use `swig-exceptions.ads/.adb` beside them, which is why scripts pass `-I../../..` to `gnatpp`/`gnatmake`. The tool itself, and cBound based projects, take `swig.ads` and `swig-pointers.ads` from cBound's `tier-0/swig` library instead, which is a separate copy: a change to a support package must be made in both places (`swig.Guards` was copied there on 2026-11-20; `std_String` was moved out of `swig.ads` and `swig-pointers.ads` into the new `swig-std_strings.ads` on 2026-11-20, and the cBound copies of those two must follow). **`swig-std_strings.ads` must not be copied to cBound:** the main program of the tool is C++, so every Ada unit of cBound's `swig` project is linked into it, and that package cannot be linked without the C++ functions of `std_string.i` (a constructor cannot be made a weak symbol). With the file there the tool does not link, and the failed link removes `ada-build/swig4ada`. cBound compiles them as Ada 2012, so they must not use Ada 2022 syntax such as square bracket aggregates. The `swigmod` builder deletes the guard specs it generates, as the tool has no use for them.
