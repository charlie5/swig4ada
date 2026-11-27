# Known faults

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`). These were found on 2026-11-27 by a review of the work of 2026-11-24 to 2026-11-27 (commits `65bcbf3` to `a628645`), which probed the tool with inputs that the suite does not have. A fault which is fixed is taken out of this file and described, as a rule, in the file of the topic: what is here is not fixed.

**R** marks a fault which was reproduced twice, by the reviewer and again on its own; the others were reproduced once, unless they are marked *from reading*. Line numbers are those of `a628645`.

Each input below is the body of an `%inline %{ ... %}` of a module `x`, run as `swig4ada -ada -c++ -outdir <scratch> -o <scratch>/x_wrap.cxx x.i`.

## 1. Wrong at run time, with no warning

These compile and link, and do the wrong thing.

### Classes and calls

- **An array of a class whose Ada record is larger than the class.** A class which is derived from one with virtual functions is a type extension, which GNAT begins after the whole of its parent, where C++ begins it in the unused tail of the base: `class Gate { public: int width; virtual ~Gate (); }; class Door : public Gate { public: int bars; };` is of 16 bytes, and `Door.Item` of 24. A member which is one such object is laid out as its class is (2026-11-27, `classes-and-layout.md`); an array of them is not: `Door.Item_Array`, the arithmetic of `Door.Pointer_Pointer` and of a pointer to the first of several, and a member `Door doors [4];` have the stride of the Ada record. Nothing says so. *Fix:* make the type extension itself of the size of its class: its record need only reserve the bytes which the class has beyond its parent (none here), as its members are reached by functions already, and `ada_Layout` knows the size of the class since 2026-11-27. That changes how every type extension is written (the components `<member>_storage` go), and is a decision of design.
- **Bytes in a type extension are not aligned** (from reading, 2026-11-27; not reproduced). A member which is storage alone (of a class that Ada cannot construct) is an array of bytes. In a record which is laid out by a clause it is placed as its class is aligned; a type extension is left to GNAT, which puts it at the next byte, so that after a member of one byte the Ada record may be up to seven bytes smaller than the class, and a constructor of C++ would write beyond an object which Ada declares. *Fix:* a type of its own for the bytes, with the alignment of the class.

(Those which were here went on 2026-11-27: members which are hidden and declared on one line of the source, a nested class which is not public and has a base class, a member which is an object of a type extension, and a member which is storage alone after one of a byte, in `classes-and-layout.md`; `operator=` through a smart pointer, in `found-by-libraries-2.md`; and a function which takes an object of its own class by value, in `virtual-functions.md`.)

### Constants

The wrong values which the review found were where four evaluators of one grammar met, and went with them on 2026-11-27 (`constants-and-variables.md`). What is left:

- **A literal of an enumeration whose value is not worked out** is given the next value in sequence, with warning 863: `enum Marks { One = twice (3) };`, of a `constexpr` function, is 0 where C++ has 6, and `tinyxml2/expected-warnings` accepts `ITEMS_PER_BLOCK ... given the value 0` four times, of a value which depends on a parameter of its template. To leave such a literal out would leave tinyxml2's enumeration with none, which Ada does not allow: the enumeration, and what is declared with it, would have to go too.
- **A `long double` value with a `double` in it.** The core takes the suffix off a literal which is a `long double` (`1.0L / 3` is kept as `1.0/3`), and says only that the whole value is one, so each real number of such a value is read as a `long double`: `const long double m = 0.1 + 1.0L;` is given `0.1L + 1.0L`, which differs from C's in its last digits.
- **A `#define` has the type of the core where that holds its value**, which need not be the type of C: `#define UC4 ((unsigned char) 1 << 4)` is an `unsigned char` of the core and an `int` of C (upstream's `promote ()` makes no integer promotion). Its value is right; where the core's type does not hold the value, the constant is of C's type.

## 2. Ends the run

None is known. (The three which the review found, a director of a function with a parameter which is an rvalue reference, a real `#define` which overflows and a shift by a great count, were repaired on 2026-11-27.)

## 3. Specs or wrappers which do not compile

- **A function which returns, by value, a class that can be neither copied nor moved** (found on 2026-11-27, while the faults of the order of the declarations were repaired; it is older than they are). `struct NoCopy { NoCopy (); NoCopy (const NoCopy&) = delete; int v; }; NoCopy make ();`, which C++17 allows, as the result is constructed where it is wanted; so too a class which declares a move assignment alone. `swig_ada_replace` of the wrapper (`adahead.swg`) moves the result into the object of the caller, and does not compile (`use of deleted function`). *Fix:* destruct the object and construct the result in its place from the call itself (`::new (target) T (f ())`), which needs no constructor since C++17.
- **R — The array type of a member named `item` or `pointer`.** `struct Node { Node* item[2]; int n; };`: the type of the member is `Item_Array`, which the class has (`ada_language-source_generator.adb:674,696`). A flexible array of pointers to the class itself (`struct Fl { int n; Fl* more[]; };`) is of `Pointer_Array (1 .. 0)`, ahead of the record, where that type is not yet declared (the guard `first_Element >= 0` at `:666,693`).
- **A wide character:** `#define W L'a'` gives `wchar_t := a`. (The other values which were written as they stand, `.5`, `1.e2`, `((char) 200)`, a default `Mode (0)` and `const float F = 1e39;`, are worked out or left out since 2026-11-27.)
- **Two constants of one name in two namespaces** (`namespace a { const double k = 1.5; } namespace b { const double k = 2.5; }`) are both declared in the top package, which does not compile. (Each is known by its own value to an expression of its namespace, since 2026-11-27.)
- **A parameter by value of a class which can only be moved**, where the interface file does not say that it is moved: the plain wrapper copies it (`arg2 = *argp2;`), which does not compile, and so does the director. With `%apply SWIGTYPE MOVE` of `swigmove.i` both move it (the director since 2026-11-27). The tool knows from the class itself that it cannot be copied (`is_a_cpp_constructed_Class` works that out), and does not yet use it here.
- **A nearly empty virtual base which is the primary base of a base.** `struct V0 { int a; }; struct N : virtual V0 {}; struct A : virtual N { int x; }; struct D : A { int d; };`: the tool takes `D` to be of 32 bytes, where it has 24 (`N` is at 0, the primary base of `A`). The layout check of the wrapper fails, so nothing is built wrongly. `ada_layout.adb:299-318` looks for the shared base only where the class has no base with a vtable which is not virtual.
- **A static member of a template instance which is declared and never defined** (`template<class T> struct foo { static int test; };`): the wrapper still takes its address (`swig_ada_keep_...`, `ada_language.adb:2169`), so that every program which is linked with the wrapper fails, where before only one which used the variable did. (The wrapper was seen; nothing was linked.)
- **`deletes_privately`** (`ada_language-destructorhandler.adb:19-41`) looks at the class alone: a class whose base declares the `operator delete` which is not public still has `delete arg1;` in its wrapper.
- **`items_of`** (`ada_language.adb:718`) takes the second quote of `'\\'` for one which is escaped, so `const char esc[] = { '\\', 'a' };` is left out, with a warning.

## 4. Slow

- `demand_c_Type_for` walks the whole map of types, asking the core to resolve each key, for every instance which is not known (`ada_language.adb:3869`).
- *From reading:* `walk` of `add_virtual_Bases` (`transformer.adb:1435`) has no set of the classes visited; `pointer_Package` (`ada_language-source_generator.adb:111-160`) scans the types of its package on every call.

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

## 7. The test suite

- **The coverage of `check_vtables` and `check_calls` can fall unseen.** Each passes over a class which it cannot name (`check_vtables:260`; the regular expressions lean on the wrapper's `*arg1 = 0 ;`), and their counts (757 and 2,808 classes) go to a log which nothing compares. Track a least count, or print the counts in the summary. `check_calls` does not fail for a case which the compiler did not answer (`dynamic_cast`).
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
