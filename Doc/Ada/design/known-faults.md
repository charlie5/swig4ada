# Known faults

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`). These were found on 2026-11-27 by a review of the work of 2026-11-24 to 2026-11-27 (commits `65bcbf3` to `a628645`), which probed the tool with inputs that the suite does not have. A fault which is fixed is taken out of this file and described, as a rule, in the file of the topic: what is here is not fixed.

**R** marks a fault which was reproduced twice, by the reviewer and again on its own; the others were reproduced once, unless they are marked *from reading*. Line numbers are those of `a628645`.

Each input below is the body of an `%inline %{ ... %}` of a module `x`, run as `swig4ada -ada -c++ -outdir <scratch> -o <scratch>/x_wrap.cxx x.i`.

## 1. Wrong at run time, with no warning

These compile and link, and do the wrong thing.

### Classes and calls

- **A class with an `operator delete` of its own is freed by the global one**, where its virtual destructor is one which the wrapper makes (it is defined in its class, or is that which C++ gives the class, or the class is a template instance): `ada_delete_<class>` (`ada_language-destructorhandler.adb`) destructs the object and then calls `::operator delete`, whatever the class declares. A dispatching call of `destruct` reaches the deleting destructor of C++, which is right; a call which is not dispatching (`Pooled.destruct (Pooled.Item (the_Pointer.all))`), and the place for it in the table of a type which is derived in Ada, reach the function of the wrapper. `struct Pooled { virtual ~Pooled () {}  static void* operator new (std::size_t n);  static void operator delete (void* p); };` with `Pooled* make () { return new Pooled; }`: after `destruct` of what `make` gave, the operator of the class has not been called. With an allocator which does not give what `malloc` gives (Bullet's `BT_DECLARE_ALIGNED_ALLOCATOR`) the heap is damaged. Found on 2026-11-28, and reproduced once.


(A class whose primary base, in C++, was not the parent of its type, so that a dispatching call reached another function, went on 2026-11-28, in `virtual-functions.md`. A type extension which was left to GNAT, and was larger than its class, went that day too, in `classes-and-layout.md`: one with a virtual base in it is laid out, and one which cannot be is warned of. Those which were here went on 2026-11-27: members which are hidden and declared on one line of the source, a nested class which is not public and has a base class, a member which is an object of a type extension, a member which is storage alone after one of a byte, and an array of a class whose record was larger than the class, in `classes-and-layout.md`; `operator=` through a smart pointer, in `found-by-libraries-2.md`; and a function which takes an object of its own class by value, in `virtual-functions.md`.)

### Constants

None is known. (The wrong values which the review found were where four evaluators of one grammar met, and went with them on 2026-11-27. The three which were left went on 2026-11-28, in `constants-and-variables.md`: a literal of an enumeration whose value is not worked out, which has it from the wrapper; a `long double` value with a `double` in it; and a `#define` of another type than C gives its value.)

## 2. Ends the run

One is known, under an option of the core which is for debugging. (The three which the review found, a director of a function with a parameter which is an rvalue reference, a real `#define` which overflows and a shift by a great count, were repaired on 2026-11-27; `sizeof` of a type whose size is not known, in the value of a literal of an enumeration, which was found on 2026-11-28, was repaired that day, in `constants-and-variables.md`.)

- With the core's `-debug-tmused`, which reports each typemap that is used, `template_default` ends on an assertion of the core (`typemap_search_multi: Assertion 'Getfile(parms) && Len(Getfile(parms)) > 0'`, at a parameter of a function of `std::vector` whose place is `:EOF`): the option wants a file of every parameter list which typemaps are sought for. Found on 2026-11-28, with the tool as it was installed; no other input which was tried does so.

## 3. Specs or wrappers which do not compile

(The five which were here went on 2026-11-28: a class which cannot be copied for what it holds, of which the compiler is now asked, in `wrapper-and-library.md`; a class whose base declares the `operator delete` which is not public, in `found-by-libraries-3.md`; and a wide character which is a variable, a static member of a template instance which is never defined, and an array of characters with a backslash in it, in `constants-and-variables.md`, with two constants whose names differ only in case, which was found beside them. A virtual base which a base of the class shares its pointer with, and which was given a place of its own, went that day too, in `virtual-functions.md`. Five went on 2026-11-27: a result which can be neither copied nor moved and a parameter which can only be moved, in `wrapper-and-library.md`; the array type of a member named `item` or `pointer`, in `classes-and-layout.md`; and two constants of one name in two namespaces and a wide character, in `constants-and-variables.md`.)

These were found on 2026-11-28, beside those which went.

- **A function which takes, by value, an object of a class which can be neither copied nor moved** (`struct Fixed { Fixed (const Fixed&) = delete;  Fixed (Fixed&&) = delete; };  int fixed (Fixed f);`, or a class with a member which is a `std::mutex`) has a wrapper which does not compile: no object of the caller can be given to it. Such a function is called with an object which is constructed in the call, and nothing else; it should be left out with a warning, where the class says so itself, and where the compiler alone knows, the wrapper should be written so that it compiles.
- **A type which the interface does not show at all, and which cannot be copied**, where a function takes it by value (`int owned (std::unique_ptr<int> p);` with no `std_unique_ptr.i`, or a class of a header which the tool is not given): the function is not bound, and its wrapper copies, and does not compile. The compiler is asked of a class of the interface, and of an instance of one of its templates; to ask it of every type which is not shown would change the wrappers of functions which are compiled today (cBound's `festival_wrap.cxx` has two such types, a pointer and a pointer to a function).
- **A class whose copy constructor is declared and cannot be made** is taken by the compiler for one which can be copied (`std::is_copy_constructible`): `struct Listed { std::vector<std::unique_ptr<int> > items; };  int listed (Listed l);` has a wrapper which copies, and does not compile, unless the interface file says that the parameter is moved (`%apply SWIGTYPE MOVE`). The copy constructor of a `std::vector` is declared whatever its elements are.
- **Two functions of one profile, and two enumerations, whose names differ only in case** (`int twice (int);  int Twice (int);`, `enum shade { dark };  enum Shade { Light };`) are each declared, and the spec does not compile: the functions are taken for two forms of one function, which they are not. Two variables which differ so are told apart (`unique_Name_of`), as are a variable and a function, two classes (`x-point.ads`, `x-point_2.ads`) and two typedefs (`Length_2`).

## 4. Slow

- `demand_c_Type_for` walks the whole map of types, asking the core to resolve each key, for every instance which is not known (`ada_language.adb:3869`).
- *From reading:* `walk` of `c_Type.all_virtual_Bases` has no set of the classes visited, and `shared_Base` asks it of each class of a hierarchy; `pointer_Package` (`ada_language-source_generator.adb:111-160`) scans the types of its package on every call.

## 5. From reading alone

- `depends_on` of `ada_Dependence` counts the package of what a variable's type is made of, and not that of the type itself: a variable of a package which is a structure of another does not make it depend on that one (as the walk which it replaces did not).
- `is_named_by_the_Origin` (`ada_language-source_generator.adb:1052`) dereferences `the_Type.resolved_Type.all` with no test for null.
- `origin_Package` (`:1033`) gives null unless the package of the origin is generated in this run, so an override of a virtual function of an imported base chooses its own view, which may not conform; nor does it then write a parameter which is an object of the class of that base, by value, of the class-wide type, as the function which it overrides does.
- A `%extend` variable which is met as the member of the pointee of a smart pointer matches neither branch of `memberVariableHandler` (`ada_language.adb:1953,1977`), and is left out with no warning.
- `is_constant_Array` (`ada_language.adb:562-564`) matches `").q(const)."` anywhere in the type: `static const int (*fns[2]) (int)` is taken for an array of constants.
- The formats of the accessor names and `static_Flag` are set back to fixed values, not to what they were (`ada_language.adb:1958-1990, 2053-2062`).

## 6. What a user of a binding lacks

- **A `%newobject` result cannot be freed.** Since `aaed6e7` the `newfree` typemap is not written, and the result belongs to the caller: a `char*` of `strdup` with `%typemap (newfree) char * "free ($1);"` has no `free` in the binding, and neither has a `std::string*`. `up_li_attribute`'s tester turns the leak check off over two whole blocks for it. Bind a function which frees the result, or at least warn (863) where a `newfree` typemap is dropped.
- A `ret` typemap of an interface file is looked up and never written (older).
- The arrays `const char s[] = "";`, `= {}`, of `bool` and of an enumeration are not given their values.
- `char16_t` and `char32_t` are not known types: a function which takes one is left out, with a warning, and so is `const char16_t mark = u'c';`. Ada has `interfaces.C.char16_t` and `char32_t` for them.

## 7. The test suite

- **The coverage of `check_vtables` and `check_calls` can fall unseen.** Each passes over a class which it cannot name (`check_vtables:355`; the regular expressions lean on the wrapper's `*arg1 = 0 ;`), and their counts (776 and 2,808 classes) go to a log which nothing compares. Track a least count, or print the counts in the summary. `check_calls` does not fail for a case which the compiler did not answer (`dynamic_cast`).
- **The libraries are not checked by those two scripts in a run.** The launcher runs them on the suite and on `swigmod` (`launch_testsuite.adb:1964,1971,1989,1995`); the agreement which the record states for LevelDB and the others was of runs by hand. A `run_Step` for each library case which is installed would hold it.
- **A library case depends on the version which is installed:** its `expected-warnings` hold line numbers of the system's headers. Compare without them. A library which is absent is passed over with one line, and not counted.
- `std::string` has no assertion of its size: the 32 bytes of `swig.std_Strings.std_String` are the one layout of the standard library which the wrapper does not check (`SwigAdaStdString`, `Lib/ada/ada.swg:1258`), nor are the type extensions of `std_except.i`.
- Testers which check less than upstream's: `up_abstract_basecast` (the dynamic type is not tested), `up_li_std_vector_enum` (no iterator), `up_typedef_funcptr` (the constants are not bound); and seven have one check (`operbool`, `using1`, `using2`, `typedef_typedef`, `abstract_typedef`, `template_using_directive_typedef`, `constructor_copy_non_const`).
- Warnings which are accepted and look like faults: `up_namespace_virtual_method` and `up_typedef_scope` accept `Foo*[]` and `Foo**` as not known, of a class which is; `up_template_default_arg` accepts `Foo<Foo<int>>` as not known.
- `runtime/up_refcount` is an empty folder which nothing runs.

## 8. Design

In the order in which the review would take them. (The first five of its list were done on 2026-11-27: one predicate for "C++ constructs this", with the four faults of the order of the declarations, in `classes-and-layout.md`; one evaluator of expressions, with the wrong values of the constants, in `constants-and-variables.md`; the directors, in `virtual-functions.md`; one graph of the dependence of packages, `ada_Dependence`, in `generated-output.md`; and the four decisions which were read out of text, each in the file of its construct.)

1. **The rule of the ring in `depends_on`** (`ada_Dependence`, `is_Deep`): a package whose types form a ring, or lie more than ten deep, is said to depend on every other, which is the cut-off of the walk that it replaces, kept so that no spec changed. It gives a limited view where the whole would often serve, and the depth of ten is of no meaning. Work out which packages of a ring need the limited view (those which the ring leads back to), and what a binding loses or gains by the whole elsewhere; `in_a_Ring` could then go too, with the context asking one question of the graph.
2. **Text which is still read where the model should say** (the four which the review named are done; these were seen beside them, in how the source generator writes a constant): a character constant is known by `interfaces.c.char'Val (` within its value, a `sizeof` by the value beginning `sizeof(`, a constant of an enumeration by a value which is all digits, an unsigned one has every `U` taken out of its value, and the `use type` clauses of a spec are chosen by looking for an operator in the values of its constants (`ada_language-source_generator.adb`, where the variables are written and where the context is made). The variable should say what kind of value it has, as it now says that it is the null pointer. The layout checks know a class of the standard library by `std::` at the start of its name, and a member of the implementation by `__`.
3. **Size:** `demand_c_Type_for` (`ada_language.adb:3683-4000`) is 320 lines of fallbacks within a handler of `Constraint_Error`, and `array_Aggregate` (`:572-876`) 300 lines within `globalVariableHandler`; each should be a subunit of named steps. The lookup "plain, then resolved, then through typedefs" is twice (`ada_language-bind_the_director.adb:60-70`, `ada_language.adb:3333-3342`), and the table of the forms which are made with a type three times (`ada_language.adb:1199, 3891`, and `make_the_Class`).

## What held

Probed and found right: the braces left out of an array's value (20 shapes); `float` against `double` and `real_Image` (some 45 values, bit for bit with G++); precedence, the escapes of a character, `sizeof`, nested integer casts, and the division, remainder and shift of a negative; the local changes to `parser.y` and `cpp.c` (36 `#define`s, none made a constant which is not one; `(x) - 1` is parsed as upstream parses it); directors of classes in namespaces, of template instances, of abstract classes, with protected, `const`, `noexcept`, renamed, overloaded and inherited functions; the layout of the other shapes of virtual bases; default arguments; the typemaps of `SWIGTYPE *const`, of a thrown `std::string`, and `carrays.i` and `cpointer.i`; and cBound's copies of the support packages, which are as the repository's.
