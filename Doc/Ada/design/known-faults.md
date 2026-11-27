# Known faults

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`). These were found on 2026-11-27 by a review of the work of 2026-11-24 to 2026-11-27 (commits `65bcbf3` to `a628645`), which probed the tool with inputs that the suite does not have. None is fixed. A fault which is fixed is taken out of this file and described, as a rule, in the file of the topic.

**R** marks a fault which was reproduced twice, by the reviewer and again on its own; the others were reproduced once, unless they are marked *from reading*. Line numbers are those of `a628645`.

Each input below is the body of an `%inline %{ ... %}` of a module `x`, run as `swig4ada -ada -c++ -outdir <scratch> -o <scratch>/x_wrap.cxx x.i`.

## 1. Wrong at run time, with no warning

These compile and link, and do the wrong thing.

### Classes and calls

- **R — A result of a template instance which is named after the function.** `template<class T> struct Holder { std::string name; T v; }; Holder<int> get_holder ();` with `%template (HolderInt) Holder<int>;` after it: `function get_holder return x.HolderInt.Item`, where `HolderInt.Item` is a limited record of convention CPP and the function must be a procedure with a `Result`. With the `%template` first it is right. `is_constructed` of `returns_a_cpp_constructed_Type` (`ada_language.adb:3165`) asks the template only for a destructor and a smart pointer member: not for a member which C++ constructs, a virtual function, a copy constructor or a base. *Fix:* one predicate over the node of a class or of a template, which `note_its_nontrivial_Members` (`ada_language-classhandler.adb:306-336`, which repeats the smart pointer test) and this function share.
- **R — A virtual function which takes, by value, a structure that is not yet a class of the model.** `struct Later; struct A { virtual ~A () {} virtual int early (Later l); }; struct Later { int a, b; };` (and likewise a structure nested in the class): `early` is a primitive of `A`, with no place holder, so a dispatching call passes a pointer where C++ takes the structure. A class which is declared after `Later` has it right (a function of the class-wide type, and `unbound_virtual_1`). `is_called_through_its_Wrapper` (`ada_language.adb:3334-3349`, used at `ada_language-new_c_function.adb:188,193`) decides when the function is met. *Fix:* decide once every class is known (the prune step or the transformer), or take a by-value class type which is not known for one which is called through its wrapper.
- **R — A smart pointer which is not written `std::`.** `namespace q { using namespace std; struct H2 { H2 (); int a; unique_ptr<Impl> d; int z; }; }`: `d` is left out (warning 862 alone), and `H2` is a plain record of 8 bytes where the class has 24 and C++ constructs it. `std::unique_ptr<Impl, Del>` and one whose deleter is a pointer to a function are lost so too. `smart_Pointer_Words` (`ada_language.adb:2899-2947`; callers at `ada_language-classhandler.adb:331`, `ada_language-prune_unknown_c_types.adb:157`, `ada_language.adb:1870,3207`) tests the text `std::unique_ptr<(`. *Fix:* qualify the name of the template through the core first (`Swig_symbol_type_qualify`), and take any `unique_ptr`, `shared_ptr` or `weak_ptr` to make its class one which C++ constructs, whatever its arguments; the storage of a `unique_ptr` with a deleter that has state is not one address.
- **R — A class which declares a move assignment alone.** `struct MoveAssign { MoveAssign (); MoveAssign& operator= (MoveAssign&&); int v; };` is a plain record. C++ deletes its copy constructor and gives it no move constructor, so it is not trivial for the purposes of calls. `note_its_nontrivial_Members` (`ada_language-classhandler.adb:386-392`). `./check_calls` would show it, had the suite such a class.
- **Members which are hidden, declared on one line of the source.** `#define MEMBERS char m1; double m2; char m3;` and `struct Sens { int keep; MEMBERS };` with the three ignored: the record has them as `m3, m1, m2`. A private nested `struct Rep { char c1; double t; char c2; int i; };` written on one line gives `c2, c1, t, i`. The layout check of the wrapper caught one form and not the other. The fault is in `ada_language-add_hidden_members.adb` (placing by `Line` is the likely cause; not traced).
- **`operator=` through a smart pointer.** `memberFunctionHandler` (`ada_language.adb:1584-1585`) tests `Index (function_Name, "operator =") = 1`. A plain `operator=` is named `Foo::operator =`, so it is not left out; and `%extend Foo { %template (equals) operator ==<int>; }` is left out of the smart pointer, with no warning. *Fix:* compare the name less its scope and its template arguments, and warn (861).

### Constants

- **R — A name in brackets ahead of `+` or `-`, in a real expression.** `struct S { static const int k = 3; static constexpr double h = (k) - 1.0; };` gives `h` -1.0 (C: 2.0), and `namespace ns { const double q = 7.0; } const double t = (ns::q) - 1.0;` gives -1.0 (C: 6.0). So too `%constant double D = (P::sk) - 1.0;`, a default argument `double d = (sk) - 1.0`, and any name whose own value was left out. In `Factor` of `c_Expressions.real_Value_of`, the test of a cast asks `is_a_known_Value`, which does not seek a name with a scope by its last part as `Named` does; the name is taken for a cast to a type which is not known, and dropped. *Fix:* one lookup which both use, and a name in brackets which is not known is a cast only where what follows is not `+` or `-`.
- **R — A real constant of the same name in two namespaces.** `namespace a { const double k = 1.5; } namespace b { const double k = 2.5; } namespace a { const double twice = k * 2; }` gives `twice` 5.0 (C: 3.0). `real_symbol_value_Map` is keyed by the name alone (`ada_language.adb:984`, `include` at `:3081`, so the last wins); the integer map (`:945`, `insert`, so the first wins) is wrong the other way. *Fix:* key by the full name, as the static members are. (The two constants `k` are also both declared in the top package, which does not compile; that is older.)
- **R — Integers within a real expression.** `const double C = 010 * 1.5;` gives 15.0 (C: 12.0), as `Number` of the real evaluator reads decimal alone. `(unsigned char) 300 * 1.0` gives 300.0 (C: 44.0), and `(unsigned) -1 * 1.0` gives -1.0 (C: 4294967295.0).
- **R — A cast to a real type within an integer expression.** `#define N ((int) ((double) 7 / 2 * 2))` gives 6 (C: 7), in an enumeration value too. `#define T ((double) 1 / 3)` gives `interfaces.c.double := 0`, which does not compile. `without_Casts` removes the cast; it should refuse, and `constantWrapper` should try the real evaluator first where the type is real.
- **R — The integer evaluator has no types.** There is no sign, no width, and the value is not converted to the type of its constant. (How much of this is older than the work reviewed was not looked into.)

  | Input | The tool | C |
  |---|---|---|
  | `#define A (-1 / 2u)` | `unsigned := 0` | 2147483647 |
  | `#define A (0xFFFFFFFF + 1)` | 4294967296 | 0 |
  | `const int M = 0xFFFFFFFF;` | 4294967295 | -1 |
  | `const int M = 1 << 31;` | 2147483648 | -2147483648 |
  | `const unsigned long M = ~0u;` | -1 | 4294967295 |
  | `const long M = -1u;` | -1 | 4294967295 |
  | `enum { E = ~0u };` | -1 | 4294967295 |
  | `(1u - 2) / 2` | 0 | 2147483647 |
  | `-1 == 0xFFFFFFFF` | 0 | 1 |

- **R — An enumeration value with a cast to a type which SWIG is not shown.** `cpp_enum`'s `CASE2B = mytype2 (10)` is given 11, the next value in sequence, with warning 863, which `runtime/up_cpp_enum/expected-warnings` accepts; its tester does not name `CASE2B` or `CASE3B`. `tinyxml2/expected-warnings` accepts `ITEMS_PER_BLOCK ... given the value 0` four times. A value which is not worked out should leave its literal out, or `T (x)` be taken for `x`.
- **A `long double` expression** (`const long double M = 1.0L / 3;`) is worked out in `double` and written with 16 digits, which is neither value.
- **A `#define` with a cast, which the core now makes a constant, is typed by upstream's `promote ()`**, which makes no integer promotion: `#define SH ((short) 30000 + (short) 30000)` is of type `short` (C: 60000, of `int`), and `#define NEG 2 * (unsigned) - 1` of `int`. This is so for every language.

## 2. Ends the run

- **R — A director of a class with a virtual function that has a parameter which is an rvalue reference.** `struct Sp { virtual ~Sp () {} virtual std::string f (std::string& s, std::string&& t); };` with `%feature ("director") Sp;`: `Internal error: SwigType_del_reference applied to non-reference type z.std::string`, and no spec is written. `pointer_to` (`ada_language-bind_the_director.adb:119-123`); it needs `SwigType_del_rvalue_reference` for `z.`.
- **R — A real `#define` which overflows.** `#define X (1e308 * 10)`: `CONSTRAINT_ERROR : ada_language-constantwrapper.adb:566 invalid data` (`real_Image` of infinity). `real_Value_of` should refuse a result which is not `'Valid`.
- **A shift by a great count.** `const int C = 1 << 100000000;` is written as its literal; `gnat1` took 8 GB on the spec and was killed. Refuse a shift of 64 or more.

## 3. Specs or wrappers which do not compile

- **R — A null pointer for a type which Ada binds as an address.** `void f (void *p = 0);` gives `p : in swig.void_ptr := null`, and `void * const vp = nullptr;` gives `vp : aliased constant swig.void_ptr := null`; so too `int ***`. `default_Argument` (`ada_language.adb:4323`) and the null constant (`:1016`). It is `system.null_Address`, decided from the type of the model, with a `with` of `System`.
- **R — The array type of a member named `item` or `pointer`.** `struct Node { Node* item[2]; int n; };`: the type of the member is `Item_Array`, which the class has (`ada_language-source_generator.adb:674,696`). A flexible array of pointers to the class itself (`struct Fl { int n; Fl* more[]; };`) is of `Pointer_Array (1 .. 0)`, ahead of the record, where that type is not yet declared (the guard `first_Element >= 0` at `:666,693`).
- **R — A static constant member which is an integer is not kept for a later value.** `struct S { static const int k = 3; int arr[k]; };` gives `arr` no length (warning 863); `enum { e = k }` gives 0; `static const int z = k - 1;` is imported by a symbol which does not exist, with no warning; `const int g = S::k + 1;` is left out. `staticMemberVariableHandler` (`ada_language.adb`, near `:2111`) does not enter the value in `integer_symbol_value_Map`, as `globalVariableHandler` does.
- **An integer default which is beyond its type.** `void f (unsigned char c = 300);` gives `:= 300` (`ada_language.adb:4355`). So too a constant: `const unsigned long long M = -1;`, `const short S = 0xFFFF;`. C wraps the value.
- **Other values written as they stand:** `#define H .5`, `-.5`, `(5.)`, `1.e2` (no real literal of Ada); `#define C ((char) 200)` gives `'((char) 200)'`; `#define W L'a'` gives `wchar_t := a`; a default `Mode g = Mode (0)` gives `'Enum_Val (0)` where no literal has that number; `const float F = 1e39;` is not seen to be beyond its type.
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
- The ternary operator is not worked out anywhere; nor `(int) 2.9` in a typed constant, an enumeration or a default (`evaluated_as_Real` serves `constantWrapper` alone), `0X1f`, a hexadecimal real, nor the arrays `const char s[] = "";`, `= {}`, of `bool` and of an enumeration.

## 7. The test suite

- **The coverage of `check_vtables` and `check_calls` can fall unseen.** Each passes over a class which it cannot name (`check_vtables:260`; the regular expressions lean on the wrapper's `*arg1 = 0 ;`), and their counts (757 and 2,808 classes) go to a log which nothing compares. Track a least count, or print the counts in the summary. `check_calls` does not fail for a case which the compiler did not answer (`dynamic_cast`).
- **The libraries are not checked by those two scripts in a run.** The launcher runs them on the suite and on `swigmod` (`launch_testsuite.adb:1964,1971,1989,1995`); the agreement which the record states for LevelDB and the others was of runs by hand. A `run_Step` for each library case which is installed would hold it.
- **A library case depends on the version which is installed:** its `expected-warnings` hold line numbers of the system's headers. Compare without them. A library which is absent is passed over with one line, and not counted.
- `std::string` has no assertion of its size: the 32 bytes of `swig.std_Strings.std_String` are the one layout of the standard library which the wrapper does not check (`SwigAdaStdString`, `Lib/ada/ada.swg:1258`), nor are the type extensions of `std_except.i`.
- Testers which check less than upstream's: `up_abstract_basecast` (the dynamic type is not tested), `up_li_std_vector_enum` (no iterator), `up_typedef_funcptr` (the constants are not bound); and seven have one check (`operbool`, `using1`, `using2`, `typedef_typedef`, `abstract_typedef`, `template_using_directive_typedef`, `constructor_copy_non_const`).
- Warnings which are accepted and look like faults: `up_namespace_virtual_method` and `up_typedef_scope` accept `Foo*[]` and `Foo**` as not known, of a class which is; `up_template_default_arg` accepts `Foo<Foo<int>>` as not known.
- `runtime/up_refcount` is an empty folder which nothing runs.

## 8. Design

In the order in which the review would take them:

1. **One predicate for "C++ constructs this"**, over a class or a template, for `note_its_nontrivial_Members` and `returns_a_cpp_constructed_Type`; `is_called_through_its_Wrapper` decided once every class is known; the names of smart pointers qualified through the core. These are the faults of section 1 which depend only on the order of the declarations.
2. **One evaluator of expressions.** There are four of one grammar: `Value_of` (a reduction of a vector), `real_Value_of` (a recursive descent), the passes over the text `without_Casts` and `applied_the_Cast`, and the module's `resolved_c_integer_Expression` and `is_plain_Expression`; each has its own lookup of a name and its own reader of a literal, and the wrong values of section 1 are where they meet. One recursive descent which gives a value with its C type (a GMP integer or a real), with one lookup and the cast as an operator, would give the usual arithmetic conversions, `?:` and mixed expressions; and `constantWrapper`, the variable handlers and `default_Argument` would each ask one function for "the value, of the declared type".
3. **Directors:** the faults of sections 2 and 3, and `direct` (`ada_language-bind_the_director.adb:267-481`), a body of 200 lines, made a sequence of named steps.
4. **One graph of the dependence of packages**, built once in `generate`, in place of `is_mutually_dependent`, `is_a_Class_of_another_Package`, `leads_to_this_Package`, `is_of_this_Package` and `depends_on` of `ada_Context`, with `in_a_Ring` carrying the answer of one to another.
5. **Text which should be the model:** `directed` (`ada_language-source_generator.adb:3343-3368`) rewrites a profile by seeking `"Self : "` in it; `placed_Name` (`ada_layout.adb:540-543`) tests the suffix `_storage`; a default of an enumeration is known by its first character (`:1284`) and a null constant by `Value = "null"` (`:2826, 2942`).
6. **Size:** `demand_c_Type_for` (`ada_language.adb:3683-4000`) is 320 lines of fallbacks within a handler of `Constraint_Error`, and `array_Aggregate` (`:572-876`) 300 lines within `globalVariableHandler`; each should be a subunit of named steps. The lookup "plain, then resolved, then through typedefs" is twice (`ada_language-bind_the_director.adb:60-70`, `ada_language.adb:3333-3342`), and the table of the forms which are made with a type three times (`ada_language.adb:1199, 3891`, and `make_the_Class`).

## What held

Probed and found right: the braces left out of an array's value (20 shapes); `float` against `double` and `real_Image` (some 45 values, bit for bit with G++); precedence, the escapes of a character, `sizeof`, nested integer casts, and the division, remainder and shift of a negative; the local changes to `parser.y` and `cpp.c` (36 `#define`s, none made a constant which is not one; `(x) - 1` is parsed as upstream parses it); directors of classes in namespaces, of template instances, of abstract classes, with protected, `const`, `noexcept`, renamed, overloaded and inherited functions; the layout of the other shapes of virtual bases; default arguments; the typemaps of `SWIGTYPE *const`, of a thrown `std::string`, and `carrays.i` and `cpointer.i`; and cBound's copies of the support packages, which are as the repository's.
