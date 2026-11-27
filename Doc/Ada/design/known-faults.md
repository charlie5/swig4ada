# Known faults

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`). These were found on 2026-11-27 by a review of the work of 2026-11-24 to 2026-11-27 (commits `65bcbf3` to `a628645`), which probed the tool with inputs that the suite does not have. A fault which is fixed is taken out of this file and described, as a rule, in the file of the topic: what is here is not fixed.

**R** marks a fault which was reproduced twice, by the reviewer and again on its own; the others were reproduced once, unless they are marked *from reading*. Line numbers are those of `a628645`.

Each input below is the body of an `%inline %{ ... %}` of a module `x`, run as `swig4ada -ada -c++ -outdir <scratch> -o <scratch>/x_wrap.cxx x.i`.

## 1. Wrong at run time, with no warning

These compile and link, and do the wrong thing.

### Classes and calls

- **Members which are hidden, declared on one line of the source.** `#define MEMBERS char m1; double m2; char m3;` and `struct Sens { int keep; MEMBERS };` with the three ignored: the record has them as `m3, m1, m2`. A private nested `struct Rep { char c1; double t; char c2; int i; };` written on one line gives `c2, c1, t, i`. The layout check of the wrapper caught one form and not the other. The fault is in `ada_language-add_hidden_members.adb` (placing by `Line` is the likely cause; not traced).
- **A protected nested class which is derived from a class with virtual functions** (seen on 2026-11-27 in the baseline; not traced). `ProtectedNestedDerived` of `nested_scope` (`class ProtectedNestedOuter { protected: class ProtectedNestedDerived : public ProtectedNestedBase { ... }; };`, whose base has a virtual destructor) is `limited record null` of one byte, with no parent and no function, where its class has the pointer to its table. It is limited since 2026-11-27, as its node tells of its base; the C model has not the base.
- **`operator=` through a smart pointer.** `memberFunctionHandler` (`ada_language.adb:1584-1585`) tests `Index (function_Name, "operator =") = 1`. A plain `operator=` is named `Foo::operator =`, so it is not left out; and `%extend Foo { %template (equals) operator ==<int>; }` is left out of the smart pointer, with no warning. *Fix:* compare the name less its scope and its template arguments, and warn (861).

### Constants

The wrong values which the review found were where four evaluators of one grammar met, and went with them on 2026-11-27 (`constants-and-variables.md`). What is left:

- **A literal of an enumeration whose value is not worked out** is given the next value in sequence, with warning 863: `enum Marks { One = twice (3) };`, of a `constexpr` function, is 0 where C++ has 6, and `tinyxml2/expected-warnings` accepts `ITEMS_PER_BLOCK ... given the value 0` four times, of a value which depends on a parameter of its template. To leave such a literal out would leave tinyxml2's enumeration with none, which Ada does not allow: the enumeration, and what is declared with it, would have to go too.
- **A `long double` value with a `double` in it.** The core takes the suffix off a literal which is a `long double` (`1.0L / 3` is kept as `1.0/3`), and says only that the whole value is one, so each real number of such a value is read as a `long double`: `const long double m = 0.1 + 1.0L;` is given `0.1L + 1.0L`, which differs from C's in its last digits.
- **A `#define` has the type of the core where that holds its value**, which need not be the type of C: `#define UC4 ((unsigned char) 1 << 4)` is an `unsigned char` of the core and an `int` of C (upstream's `promote ()` makes no integer promotion). Its value is right; where the core's type does not hold the value, the constant is of C's type.

## 2. Ends the run

- **R — A director of a class with a virtual function that has a parameter which is an rvalue reference.** `struct Sp { virtual ~Sp () {} virtual std::string f (std::string& s, std::string&& t); };` with `%feature ("director") Sp;`: `Internal error: SwigType_del_reference applied to non-reference type z.std::string`, and no spec is written. `pointer_to` (`ada_language-bind_the_director.adb:119-123`); it needs `SwigType_del_rvalue_reference` for `z.`.

## 3. Specs or wrappers which do not compile

- **A function which returns, by value, a class that can be neither copied nor moved** (found on 2026-11-27, while the faults of the order of the declarations were repaired; it is older than they are). `struct NoCopy { NoCopy (); NoCopy (const NoCopy&) = delete; int v; }; NoCopy make ();`, which C++17 allows, as the result is constructed where it is wanted; so too a class which declares a move assignment alone. `swig_ada_replace` of the wrapper (`adahead.swg`) moves the result into the object of the caller, and does not compile (`use of deleted function`). *Fix:* destruct the object and construct the result in its place from the call itself (`::new (target) T (f ())`), which needs no constructor since C++17.
- **R — A null pointer for a type which Ada binds as an address.** `void f (void *p = 0);` gives `p : in swig.void_ptr := null`, and `void * const vp = nullptr;` gives `vp : aliased constant swig.void_ptr := null`; so too `int ***`. `default_Argument` (`ada_language.adb:4323`) and the null constant (`:1016`). It is `system.null_Address`, decided from the type of the model, with a `with` of `System`.
- **R — The array type of a member named `item` or `pointer`.** `struct Node { Node* item[2]; int n; };`: the type of the member is `Item_Array`, which the class has (`ada_language-source_generator.adb:674,696`). A flexible array of pointers to the class itself (`struct Fl { int n; Fl* more[]; };`) is of `Pointer_Array (1 .. 0)`, ahead of the record, where that type is not yet declared (the guard `first_Element >= 0` at `:666,693`).
- **A wide character:** `#define W L'a'` gives `wchar_t := a`. (The other values which were written as they stand, `.5`, `1.e2`, `((char) 200)`, a default `Mode (0)` and `const float F = 1e39;`, are worked out or left out since 2026-11-27.)
- **Two constants of one name in two namespaces** (`namespace a { const double k = 1.5; } namespace b { const double k = 2.5; }`) are both declared in the top package, which does not compile. (Each is known by its own value to an expression of its namespace, since 2026-11-27.)
- **Directors (`ada_language-bind_the_director.adb`):**
  - a class with a constructor which `%extend` adds: the director's constructor calls one which the class has not (`construct`, `:492-496`);
  - a class which hides, by its name, a virtual function that it inherits (`Base { virtual std::string hidden (); }`, `Der : Base { int hidden (int); }`): the default body calls `this->Der::hidden ()` (`the_Own`, `:401`); it should name the class which declares the function;
  - a parameter by value of a class which can only be moved: `*(MoveOnly *) swig_ada_a0` copies (`:372`); the plain wrapper of such a function does not compile either (`arg2 = *argp2;`);
  - a virtual operator (`:575`) and a function with the qualifier `&&` are given no director, and no warning.
- **A nearly empty virtual base which is the primary base of a base.** `struct V0 { int a; }; struct N : virtual V0 {}; struct A : virtual N { int x; }; struct D : A { int d; };`: the tool takes `D` to be of 32 bytes, where it has 24 (`N` is at 0, the primary base of `A`). The layout check of the wrapper fails, so nothing is built wrongly. `ada_layout.adb:299-318` looks for the shared base only where the class has no base with a vtable which is not virtual.
- **A static member of a template instance which is declared and never defined** (`template<class T> struct foo { static int test; };`): the wrapper still takes its address (`swig_ada_keep_...`, `ada_language.adb:2169`), so that every program which is linked with the wrapper fails, where before only one which used the variable did. (The wrapper was seen; nothing was linked.)
- **`deletes_privately`** (`ada_language-destructorhandler.adb:19-41`) looks at the class alone: a class whose base declares the `operator delete` which is not public still has `delete arg1;` in its wrapper.
- **`items_of`** (`ada_language.adb:718`) takes the second quote of `'\\'` for one which is escaped, so `const char esc[] = { '\\', 'a' };` is left out, with a warning.

## 4. Slow

- **`leads_to_this_Package`** (`ada_language-source_generator.adb:1741-1854`) walks the whole graph of packages anew, with a vector of those visited, for each parameter, result and pointer member. On classes which each name eight others: 2 s for 60, 8 s for 120, 39 s for 240. *Fix:* work the answer out once for each pair of packages in `generate` (or the strongly connected components), and make `Visited` a hashed set.
- `demand_c_Type_for` walks the whole map of types, asking the core to resolve each key, for every instance which is not known (`ada_language.adb:3869`).
- *From reading:* `walk` of `add_virtual_Bases` (`transformer.adb:1435`) has no set of the classes visited; `pointer_Package` (`ada_language-source_generator.adb:111-160`) scans the types of its package on every call.

## 5. From reading alone

- `is_named_by_the_Origin` (`ada_language-source_generator.adb:1052`) dereferences `the_Type.resolved_Type.all` with no test for null.
- `origin_Package` (`:1033`) gives null unless the package of the origin is generated in this run, so an override of a virtual function of an imported base chooses its own view, which may not conform.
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

In the order in which the review would take them. (The first two of its list were done on 2026-11-27: one predicate for "C++ constructs this", with the four faults of the order of the declarations, in `classes-and-layout.md`; and one evaluator of expressions, with the wrong values of the constants, in `constants-and-variables.md`.)

1. **Directors:** the faults of sections 2 and 3, and `direct` (`ada_language-bind_the_director.adb:267-481`), a body of 200 lines, made a sequence of named steps.
2. **One graph of the dependence of packages**, built once in `generate`, in place of `is_mutually_dependent`, `is_a_Class_of_another_Package`, `leads_to_this_Package`, `is_of_this_Package` and `depends_on` of `ada_Context`, with `in_a_Ring` carrying the answer of one to another.
3. **Text which should be the model:** `directed` (`ada_language-source_generator.adb:3343-3368`) rewrites a profile by seeking `"Self : "` in it; `placed_Name` (`ada_layout.adb:540-543`) tests the suffix `_storage`; a default of an enumeration is known by its first character (`:1284`) and a null constant by `Value = "null"` (`:2826, 2942`).
4. **Size:** `demand_c_Type_for` (`ada_language.adb:3683-4000`) is 320 lines of fallbacks within a handler of `Constraint_Error`, and `array_Aggregate` (`:572-876`) 300 lines within `globalVariableHandler`; each should be a subunit of named steps. The lookup "plain, then resolved, then through typedefs" is twice (`ada_language-bind_the_director.adb:60-70`, `ada_language.adb:3333-3342`), and the table of the forms which are made with a type three times (`ada_language.adb:1199, 3891`, and `make_the_Class`).

## What held

Probed and found right: the braces left out of an array's value (20 shapes); `float` against `double` and `real_Image` (some 45 values, bit for bit with G++); precedence, the escapes of a character, `sizeof`, nested integer casts, and the division, remainder and shift of a negative; the local changes to `parser.y` and `cpp.c` (36 `#define`s, none made a constant which is not one; `(x) - 1` is parsed as upstream parses it); directors of classes in namespaces, of template instances, of abstract classes, with protected, `const`, `noexcept`, renamed, overloaded and inherited functions; the layout of the other shapes of virtual bases; default arguments; the typemaps of `SWIGTYPE *const`, of a thrown `std::string`, and `carrays.i` and `cpointer.i`; and cBound's copies of the support packages, which are as the repository's.
