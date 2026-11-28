# Known faults

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`). These were found on 2026-11-27 by a review of the work of 2026-11-24 to 2026-11-27 (commits `65bcbf3` to `a628645`), which probed the tool with inputs that the suite does not have. A fault which is fixed is taken out of this file and described, as a rule, in the file of the topic: what is here is not fixed.

**R** marks a fault which was reproduced twice, by the reviewer and again on its own; the others were reproduced once, unless they are marked *from reading*. Line numbers are those of `a628645`.

Each input below is the body of an `%inline %{ ... %}` of a module `x`, run as `swig4ada -ada -c++ -outdir <scratch> -o <scratch>/x_wrap.cxx x.i`.

## 1. Wrong at run time, with no warning

These compile and link, and do the wrong thing.

### Classes and calls

None is known. (A function which takes a wide character by value, which read through the character as an address, was found on 2026-11-28 and went that day, in `wrapper-and-library.md`. A class with an `operator delete` of its own, which the function of the wrapper that destructs and frees an object freed by the global one, was found on 2026-11-28 and went that day, in `virtual-functions.md`. A class whose primary base, in C++, was not the parent of its type, so that a dispatching call reached another function, went on 2026-11-28, in `virtual-functions.md`. A type extension which was left to GNAT, and was larger than its class, went that day too, in `classes-and-layout.md`: one with a virtual base in it is laid out, and one which cannot be is warned of. Those which were here went on 2026-11-27: members which are hidden and declared on one line of the source, a nested class which is not public and has a base class, a member which is an object of a type extension, a member which is storage alone after one of a byte, and an array of a class whose record was larger than the class, in `classes-and-layout.md`; `operator=` through a smart pointer, in `found-by-libraries-2.md`; and a function which takes an object of its own class by value, in `virtual-functions.md`.)

### Constants

One is known, and is the core's. A `#define` whose name is the suffix of its own number (`#define UL 42UL`, `#define L 5L`) is given by the core with the name replaced within the number (`4242UL`, `55L`): the constant is 4242, and 55, in every language (upstream's SWIG 4.5.1 gives Python the same). A constant which names it (`const unsigned long w = UL;`) has the right value. Found on 2026-11-29, by a probe whose constant was so named.

Of the module's own none is known. (A truth value which is false, of an expression that begins with a number in another base, which was bound as true, was found on 2026-11-29 and went that day, in `constants-and-variables.md`. The wrong values which the review found were where four evaluators of one grammar met, and went with them on 2026-11-27. The three which were left went on 2026-11-28, in `constants-and-variables.md`: a literal of an enumeration whose value is not worked out, which has it from the wrapper; a `long double` value with a `double` in it; and a `#define` of another type than C gives its value.)

## 2. Ends the run

One is known, under an option of the core which is for debugging. (A typemap of the kind `adatype_new` ended the run however it was written, until 2026-11-29, in `wrapper-and-library.md`. The three which the review found, a director of a function with a parameter which is an rvalue reference, a real `#define` which overflows and a shift by a great count, were repaired on 2026-11-27; `sizeof` of a type whose size is not known, in the value of a literal of an enumeration, which was found on 2026-11-28, was repaired that day, in `constants-and-variables.md`.)

- With the core's `-debug-tmused`, which reports each typemap that is used, `template_default` ends on an assertion of the core (`typemap_search_multi: Assertion 'Getfile(parms) && Len(Getfile(parms)) > 0'`, at a parameter of a function of `std::vector` whose place is `:EOF`): the option wants a file of every parameter list which typemaps are sought for. Found on 2026-11-28, with the tool as it was installed; no other input which was tried does so.

## 3. Specs or wrappers which do not compile

(A type which the interface does not show at all, of which the compiler is now asked as it is of a class, and a function which takes, by value, an object of a class that says itself that it can be neither copied nor moved, which is left out, are in `wrapper-and-library.md`, and two functions, and two enumerations, whose names differ only in case are told apart, in `generated-output.md`: these went on 2026-11-28, with five before them that day. Those were a class which cannot be copied for what it holds, of which the compiler is now asked, in `wrapper-and-library.md`; a class whose base declares the `operator delete` which is not public, in `found-by-libraries-3.md`; and a wide character which is a variable, a static member of a template instance which is never defined, and an array of characters with a backslash in it, in `constants-and-variables.md`, with two constants whose names differ only in case, which was found beside them. A virtual base which a base of the class shares its pointer with, and which was given a place of its own, went that day too, in `virtual-functions.md`. Five went on 2026-11-27: a result which can be neither copied nor moved and a parameter which can only be moved, in `wrapper-and-library.md`; the array type of a member named `item` or `pointer`, in `classes-and-layout.md`; and two constants of one name in two namespaces and a wide character, in `constants-and-variables.md`.)

These are left. Each is of something which the tool is not shown, or which the compiler alone knows.

- **A class which can be neither copied nor moved for what it holds** (`struct Locked { std::mutex lock; };  int locked (Locked l);`), which declares nothing of it: the compiler says that it cannot be copied, the wrapper then moves, and does not compile. The call cannot be written for such a class at all, and the tool does not know that it is one. `%ignore` the function.
- **A class whose copy constructor is declared and cannot be made** is taken by the compiler for one which can be copied (`std::is_copy_constructible`): `struct Listed { std::vector<std::unique_ptr<int> > items; };  int listed (Listed l);` has a wrapper which copies, and does not compile, unless the interface file says that the parameter is moved (`%apply SWIGTYPE MOVE`). The copy constructor of a `std::vector` is declared whatever its elements are, and nothing which a program can ask of the compiler tells.

## 4. Slow

None is known in the module. (The run of the generator was measured on 2026-11-29, with a profile of the binding of Bullet, which is the largest that the suite has, and of the three slowest cases of upstream's suite, in `wrapper-and-library.md`. The three places which were listed here cost under 1.3% of a run together, and two were given the plain remedy all the same. What a run spends most on is the core's seeking of typemaps, a third to a half of it, of which the module sought a part that nothing read; that part went.)

What is left is the core's: the seeking of the typemaps of the parameters of each function (`Swig_typemap_attach_parms`, a quarter of the run of Bullet for the five of `emit_attach_parmmaps` alone), which every language module pays.

## 5. From reading alone

None is known. (The seven which the review listed were each tried on 2026-11-28. Five were faults which an input shows, and went that day: two packages whose ring goes through a static member variable, neither of whose specs compiled, and a member function which is prefixed for a type of its class, whose override in a derived class was left out, are in `generated-output.md`; an override of a virtual function of an imported class, which did not conform, is in `virtual-functions.md`, and what that left, where a member which was not collected decides the view, went later that day, when an imported module was made known as its own run knew it, in `generated-output.md`; and a variable which `%extend` adds, met through a smart pointer and left out with no warning, and an array whose elements are constant through a typedef, which was bound to a symbol that does not exist, are in `constants-and-variables.md`. Two no input shows, and each was made safe: `is_named_by_the_Origin` asks whether a type is resolved to none before it reads what it is resolved to, and the names of the accessors and `static_Flag` are set back to what they were, in `constants-and-variables.md`.)

## 6. What a user of a binding lacks

(The three which were left went on 2026-11-29. A `#define` of a character of UTF-16 or of UTF-32 is of the type which its prefix says, and a function which the interface declares by a `%constant` alone is bound, in `constants-and-variables.md`; a function or a variable which a module adds, by `%extend`, to a class of a module which it imports is a function of that module, in `generated-output.md`. Before them, on 2026-11-28: an object of a class with no virtual destructor which C++ made, and which nothing freed, is deleted by `delete` of the package of its class, and the result of a `%newobject` function is freed by `free_<function>`, with the `ret` typemap, in `wrapper-and-library.md`; the arrays of truth values and of an enumeration, of empty braces and of the empty string, in `constants-and-variables.md`; and `char16_t` and `char32_t`, which are known types, in `types-and-templates.md`.)

These are left.

- A wide character beyond the 65,536 of Ada (`#define FACE L'\x1F600'`, a `wchar_t` of four bytes with GCC on Linux) is left out, with warning 861: `interfaces.C.wchar_t` is a wide character of Ada, which cannot state it. Declare it as a `char32_t` (`U'\x1F600'`), which is bound.
- A `#define` of a character with the prefix `u8` (`u8'c'`) is a `wchar_t`, as it was: `char8_t` is not a type which the tool knows.
- A module adds functions and variables alone, by `%extend`, to a class of a module which it imports. A constructor or a destructor which is added so is left out, with warning 861, as no function of another package can stand for one of the package of the class (and an enumeration, a class and a typedef, which are no types of the class in C++). Add it in the module of the class, or, for a constructor, bind a function which returns the object.

## 7. The test suite

(The seven which the review listed were dealt with on 2026-11-28, in the rules of the suite (`.claude/rules/testsuite.md`) unless another file is named. The coverage of `./check_vtables` and `./check_calls` is held by the tracked file `expected-coverage`, and each names the classes which it passes over; a case of which the compiler cannot be asked is an expected difference. Each run-time case of the suite's own, the libraries among them, runs both checks on its classes. The warnings of a header of the system are compared less their lines, and a library which is absent is counted. The wrapper asserts the layout of `std::string`, in `wrapper-and-library.md`; the type extensions of `std_except.i` had been checked since the record of a type extension was made to be of the size of its class. The warnings which two cases accepted, of `Foo*[]` and `Foo**` as not known, were of a fault of the tool, two types of one name in different scopes, which went with a second that the probe of it found, in `types-and-templates.md`; the third, of `Foo<Foo<int>>`, is right, as upstream's input never names that instance. `refcount` is a run-time case, in `testsuite-history.md`. The testers which make one check are after tests of upstream's which make one, or none.)

These are left.

- The two compiler-backed checks pass over a class which C++ cannot name: one with no name, and no member which declares it (a structure or a union with no name whose members C++ takes for those of the outer class; four of `nested_class`, which `expected-coverage` names). Every other class is checked since 2026-11-29, when the tool came to say which class of C++ each package binds (`.claude/rules/testsuite.md`), and the assertion of the layout of `std::string` is shown to be able to fail by a step of the suite.
- What a tester cannot check as upstream's does: `up_abstract_basecast` does not test the dynamic type of an object which C++ made, which Ada cannot (`generated-output.md`); `up_li_std_vector_enum` reads its vector by index, the iterator of upstream's test being Python's; `up_typedef_funcptr` gave functions of Ada alone until the constants of upstream's input were bound (2026-11-29), and gives those too.

## 8. Design

In the order in which the review would take them. (The first five of its list were done on 2026-11-27: one predicate for "C++ constructs this", with the four faults of the order of the declarations, in `classes-and-layout.md`; one evaluator of expressions, with the wrong values of the constants, in `constants-and-variables.md`; the directors, in `virtual-functions.md`; one graph of the dependence of packages, `ada_Dependence`, in `generated-output.md`, with the rule of the ring which it kept, and which went on 2026-11-29; and the four decisions which were read out of text, each in the file of its construct. The readings of the text of a constant's value which were seen beside those went on 2026-11-29, in `constants-and-variables.md`.)

1. **Size:** `demand_c_Type_for` (`ada_language.adb:3683-4000`) is 320 lines of fallbacks within a handler of `Constraint_Error`, and `array_Aggregate` (`:572-876`) 300 lines within `globalVariableHandler`; each should be a subunit of named steps. The lookup "plain, then resolved, then through typedefs" is twice (`ada_language-bind_the_director.adb:60-70`, `ada_language.adb:3333-3342`), and the table of the forms which are made with a type three times (`ada_language.adb:1199, 3891`, and `make_the_Class`).

## What held

Probed and found right: the braces left out of an array's value (20 shapes); `float` against `double` and `real_Image` (some 45 values, bit for bit with G++); precedence, the escapes of a character, `sizeof`, nested integer casts, and the division, remainder and shift of a negative; the local changes to `parser.y` and `cpp.c` (36 `#define`s, none made a constant which is not one; `(x) - 1` is parsed as upstream parses it); directors of classes in namespaces, of template instances, of abstract classes, with protected, `const`, `noexcept`, renamed, overloaded and inherited functions; the layout of the other shapes of virtual bases; default arguments; the typemaps of `SWIGTYPE *const`, of a thrown `std::string`, and `carrays.i` and `cpointer.i`; and cBound's copies of the support packages, which are as the repository's.
