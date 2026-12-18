# Design record of the Ada module

How each construct of C and C++ is bound, and why: the rule, the fault which led to it, and its date. It was the body of `CLAUDE.md` until 2026-11-27. The rules are filed by what they are about, and the three files of the libraries by where they were found, so a name is best sought in all of them:

```sh
grep -rn '<function or construct>' Doc/Ada/design
```

- `generated-output.md` — the family of specs, packages, naming, overloads, limited views, imported modules, warnings, pointer and guard packages, and the comparison with `g++ -fdump-ada-spec`.
- `generated-output-2.md` — what follows it: a declaration which has the name of its module, or of a package of Ada, literals and members whose names differ by case alone, a ring of packages which closes through a type that is no class, one which closes through a typedef of a pointer, in the profile of a pointer to a function, and a type and a function or a variable of one name, which are both bound.
- `generated-output-3.md` — what follows that: a ring of packages which closes through a class whose layout is not known; a variable which `__asm__` gives a label, which is imported by it, and one which is kept in a register; and an enumerator and a class of one name, which are both bound.
- `classes-and-layout.md` — classes which C++ constructs, constructors and destructors, base classes, the layout engine and its checks, bit-fields, hidden and nested members.
- `classes-and-layout-2.md` — what follows it: a class with a constant member which has no value, and so no default constructor, an anonymous structure or union of C, a class whose layout is not known, which C++ alone makes, a class whose base declares its constructors protected, classes of one name in several namespaces, static functions which are protected or private, the size of an enumeration, and how one of eight bytes is passed.
- `classes-and-layout-3.md` — what follows that: a class which is packed (`#pragma pack`), how its packing reaches the model, the rules of GCC which the engine follows, and how a member which is out of the alignment of its type is written; the layout which an attribute states (`__attribute__ ((packed))`, `aligned`, `alignas`); the keywords of GNU C and of C11, and the digit separators, which the parser did not know; a class which holds an object of a class that cannot be made with no argument, or is derived from one, and so has no default constructor, and a friend, which may make what others cannot; a union which C++ constructs, and a destructor which C++ deletes; and the members which no function reached (one which is storage alone, and those of an anonymous union or structure of a class which C++ alone makes).
- `classes-and-layout-4.md` — what follows that: a class which is derived from a class that names it a friend, and so may use a constructor and a destructor of that base which are private; why the core asks the module. The alignment which a typedef or an alias states, a number or one which is worked out.
- `virtual-functions.md` — vtable places and place holders, overriding, `using` declarations, virtual bases, abstract classes, directors.
- `virtual-functions-2.md` — what follows it: a place which a name holds, and a private function of the second base.
- `types-and-templates.md` — registration, `demand_c_Type_for`, typedefs, template instances, pointers to members, arrays, references.
- `types-and-templates-2.md` — what follows it: an instance of a template which a typedef names, and which the interface does not make, makes under another spelling, or names as the typedef does.
- `types-and-templates-3.md` — what follows that: a typedef which names a typedef of a class, of a namespace or which the model has not; the byte of C++17, and the type of the null pointer; a typedef of a function type which is left out; an object of an enumeration whose size is not known, which Ada does not reach; a qualifier beside the definition of a structure or an enumeration; and what the parser of the core was made to read: a pointer to a member which is constant, a member function which is qualified within the brackets of its declarator, and a return type which follows an arrow.
- `constants-and-variables.md` — C expressions and casts, constants, global and static variables, `%extend` and smart pointer members, default arguments, C++ symbols.
- `constants-and-variables-2.md` — what follows it: a number as one token of the preprocessor.
- `constants-and-variables-3.md` — what follows that: a macro which is defined again, and the constant of its last definition; the macros of the platform, which `-platform-macros` defines; and the value of a constant, which is that of its macro at the end of the input.
- `wrapper-and-library.md` — the `_wrap` file, exceptions, `std::string`, the `Lib/ada` files, typemaps.
- `wrapper-and-library-2.md` — what follows it: the integer types of POSIX, which a file of the library declares, a list of arguments, the strings of UTF-16, the shared pointer, a function of the program in a `std::function`, and the type of an enumeration which has no tag.
- `wrapper-and-library-3.md` — what follows it: a function which is left out has no function in the wrapper file; the precedences of the type checks of a long and a sized integer; the object which a wrapper function hands back, where the result is a constant structure; `#include_next`; what `-platform-macros` says of a hosted implementation, and a header's own definition of a macro of the platform; the operand of a `&&` or a `||` which the preprocessor does not work out, a shift by a count which is not within the bits, and a character constant and a comma in one; a hexadecimal escape whose highest bit is set; the real numbers which C names by their size (`_Float32`); a `#define` which is a string of UTF-16 or of UTF-32; a constant whose value is the size of a class, which the wrapper gives; and a pointer to a type which is written with `_Atomic`, which its function is handed as a `void *`.
- `found-by-libraries-1.md` — LevelDB, pugixml, TagLib, jsoncpp.
- `found-by-libraries-2.md` — yaml-cpp, tinyxml2.
- `found-by-libraries-3.md` — Bullet, Assimp, RE2, Imath, FLAC++, SQLite.
- `found-by-libraries-4.md` — libcurl, zlib, libpng, expat, libxml2, Exiv2, Poppler, hunspell, qpdf.
- `found-by-libraries-5.md` — PoDoFo, snappy, and a sweep of a hundred and fifty libraries of C and thirty of C++ which generates and compiles a binding to each.
- `known-faults.md` — faults which a review found on 2026-11-27 and which are not yet fixed, with the input which shows each, and the improvements of design which it proposed.
- `known-faults-2.md` — what follows it: the faults which the front end, swig4ada-gui, reported on 2026-12-17 from drafting the headers of `/usr/include`, and what it reads of the tool's messages and names.
- `testsuite-history.md` — what the cases of upstream's suite found, batch by batch, and the baseline's counts.

A change to how a construct is bound is described in the file which it belongs to, and in the user manual, `Doc/Manual/Ada.html`. No file here is to pass 40,000 characters: divide one which does.
