# The generated output (4)

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`): what follows `generated-output-3.md`, which is nearly full.

## A pointer to a function which names an enumeration of its class

- **The profile of a pointer to a function names an enumeration through a limited view of its class, where the two packages would close a ring** (2026-12-20, `enumeration_which_leads_back` of `ada_Dependence`). `struct Op { enum status { not_done, done };  typedef status (*perform_t) (Op *);  perform_t perform; };` is enough. The class holds a pointer to the function, so its package needs the whole of that of the pointer; the profile names `Op.status`, for which the package of the pointer had the whole of that of the class, and neither of the two compiled (`circular unit dependency`), nor a spec which names either.
  - The pointer to the class in the same profile has a limited view of its package since 2026-12-18 (`names_a_Callback_of`, `generated-output-2.md`). The enumeration takes the same view: `limited with m.Op;  type Item is access function (arg_1 : access m.Op.Item) return m.Op.status;`. Ada 2012 lets the profile of an access to a subprogram name a type which it sees so, as a parameter by value and as a result; Ada 2005 does not, so such a spec is one of Ada 2012. Who calls through the pointer has a `with` of the package of the class, as Ada requires, and passes a value of the enumeration as any other.
  - A limited view shows no subtype, so a typedef of the enumeration (`typedef status state_t;`) is written as the enumeration itself.
  - It is so only where the package of the class needs the whole of that of the pointer, so a binding which compiled is as it was: no spec of the baseline differs.
  - **It is never done for a class which is passed or returned by value.** GNAT 16 compiles such a profile, and is wrong at run time: Ada passes the address of the object where C takes the object (tried with three records of convention `C_Pass_By_Copy`, beside a control which sees the record whole, and is right). An enumeration was tried in the same way, of one, two, four and eight bytes, as a parameter and as a result, at `-O0` and `-O2`, as Ada 2012 and as Ada 2022, with C calling Ada and Ada calling C, and each is right. What a class by value in such a ring is bound as is below.
  - It is an old fault, which the survey of Boost.Asio reached: `reactor_op` was a class which C++ alone makes, whose members are reached by functions, until its `std::error_code` kept its storage (`classes-and-layout-5.md`). Three more headers then had the ring.
  - Checked by `runtime/callbacks` (`Operation`, 7 checks, with enumerations of one, four and eight bytes: Ada calls what C++ set, C++ calls it, and C++ calls functions of Ada) and by the unit test `dependence` (6 checks).

## An array of strings with several dimensions

- **A member or a variable which is an array of strings with more than one dimension compiles** (2026-12-20; `struct L { const char *names [2][3]; };`, `extern const char *words [2][4];`). An array type of its own is declared for it, which names `interfaces.c.strings.chars_ptr`, and the spec did not `with` that package: `missing "with Interfaces.C.Strings;"`. An array of one dimension is of the array type of `swig`, whose package is all that it needs, and the context asked for that alone. `is_of_Strings_in_several_Dimensions` of `emit_Spec` asks for the package of the elements. Found in writing a check of `struct Locale`, whose neighbour it is (`classes-and-layout-5.md`); `kept_storage` has it.

## Rings of packages which are left

The specs of the 3,392 headers of the sweeps had been made and never compiled, until 2026-12-20. Those of fifteen headers were refused, of some 2,800 which are read: `db.h` (280 of 361), `gpgme.h`, `gts.h`, `recodext.h`, `X11/SelectionI.h` and `ltc.h` of C, and of C++ two of Boost, one of LLVM, one of Boost.Compute and five of cuDNN. All compile now, by the rules of this section and of the two which follow it.

- **A ring of packages which is left once the contexts are worked out is cut** (2026-12-20, the package `ada_Rings`, and `cut_the_Rings` of the source generator). Each rule by which a package takes a limited view of another looks ahead, from what is declared, and was written for a ring which a library had. This one looks at what the packages do ask for, so it needs no knowledge of how a ring came about: `typedef struct sig *sig_t;  struct sig { HIDDEN h;  sig_t next; };` of gpgme, where the layout of the structure is not known, so that a function reaches `next` and returns a pointer to a `sig_t`.
  - The contexts of the packages are worked out, with nothing written. `ada_Rings.cut` makes the graph of those which have the whole of another, finds the shortest ring, and cuts it at one `with`; then it seeks the next. The contexts are worked out again, as a cut changes them, until no ring is left which can be cut. All that is ahead of any spec. It takes no time which can be measured: 40 seconds of LLVM's `MIPatternMatch.h` before and after, and 1.3 for 1.2 of `db.h`.
  - **What can be cut.** A package is cut from another where it names the types of that one in the profiles of its subprograms alone, and in members which are pointers, and each is a pointer. It is not where it holds one by value, is derived from one, has a variable or a subtype of one, or overrides a function whose origin has the whole of the other.
  - **What it costs.** A pointer to a class is written as an access to it, through a limited view, and loses nothing. A pointer which a limited view cannot show (to a typedef of a pointer, or to a function) is a `system.Address`. Of the places where a ring may be cut, that is taken which makes the fewest addresses, and the first by the order of the packages where two are equal, so the same input gives the same specs.
  - What is cut is asked of `ada_Dependence` (`is_Cut`, `is_an_Address_across_a_Cut`, `class_which_is_pointed_to`) by the context and by whatever writes a type, as the two must agree.
  - An imported module is cut as its own run cuts it, ahead of the main one, so an override is written with the view of its origin, and `./check_imports` holds that. `origin_Package` makes no spec for it any more: the contexts are there.
  - A binding which compiled has no ring, and is as it was: no spec of the baseline differs.
  - Checked by `runtime/c_library` (structures of C whose layout is not known: the form of Berkeley DB, a typedef of the own pointer, two structures by the typedefs of each other's, and one by that of a pointer to a function), by `runtime/mutual_classes` (a typedef of the own pointer, two classes by typedefs of the pointers of each other, and three with a virtual function which is overridden) and by the unit test `dependence`.
- **A pointer to a function which a structure's functions name leads back to it as one which its members name does** (`structure_which_leads_back`, which asks `names_a_Callback_of` too). Each handle of Berkeley DB (`typedef struct __db_site DB_SITE;`) has members which point to functions that take the handle, and its layout is not known, so that functions reach them. Its members alone were asked of.
- **A pointer to a function which takes or returns by value a class that needs the pointer is bound as an address** (`class_by_Value_which_leads_back`; `class tribool;  typedef bool (*keyword_t) (tribool, int);  class tribool { public: tribool (keyword_t); };`, of Boost). Ada has no profile for it: a `with` closes the ring, and a limited view has GNAT pass the address of the object (above). The type is `subtype Item is swig.void_ptr;`, with warning 861 ("The pointer to a function '...' takes or returns the class '...' by value, whose package needs that of the pointer, so it is bound as an address."). Ada hands on what C++ gives, or the address of a function. A constant of such a type whose value is a function is left out, with warning 861 too, and a default which is null is `system.null_Address`. Checked by `runtime/callbacks` (`Tristate`).

## Names and lines which no compiler took

- **A parameter or a member which is named `standard`** (2026-12-20; `ltc.h`, of libtomcrypt): what follows one that has the name of a package is named from `Standard` (`generated-output-2.md`), which this one hides in turn. It is `the_standard` where another parameter, or another member, of its own profile or record hides a package, and `standard` otherwise. Its own type was written with the prefix `Standard` for nothing, as was that of each with the name.
- **No line of a spec is longer than 32,000 characters** (2026-12-20, `with_no_Line_too_long` of `write_Spec`): GNAT reads none beyond 32,766. The value of an array with some thousands of elements, or a long text, was one line. It is divided after a comma, or within a text as `"..." &`, and never within a doubled quote.
- **A literal which has the value of one ahead of it is told apart from the literals of the other enumerations** (2026-12-20, `becomes_a_Constant` of `ada_literal_Name`). Ada has such a literal as a constant of the enumeration, which overloads nothing. LLVM ends each enumeration of bits with one of the same name (`LLVM_BITMASK_LARGEST_ENUMERATOR = Last`), so the second was declared twice. The later is `the_<name>`, as a literal of an enumeration which is bound as an integer type is (`generated-output-3.md`).

## An enumeration which a structure of C declares

- **A typedef may name it ahead of the structure** (2026-12-20; `typedef enum kind kind_t;  struct holds { enum kind { A, B } which; };`). In C a structure is no scope, so `enum kind` is one enumeration wherever it is written. The core has it within the structure, as C++ does (`holds::kind`), and did not find it for the typedef.
  - **It was wrong at run time, with nothing said.** The typedef was a structure which is declared and not defined, whose type of Ada is an address. A function which takes or returns a `kind_t` by value was bound with an address for the number. Where the typedef has the name of the tag, C alone made the structure, with warning 862.
  - `top` notes the tag of each enumeration which a structure declares, ahead of the walk (`nested_enum_Tags`), and the typedef handler takes such a typedef for one of an enumeration which follows (`names_an_Enumeration_which_follows`), as it does of one which stands outside a structure (`generated-output-3.md`). The typedef is a subtype of the enumeration: `c_library.ne_kind_t.Item`.
  - A typedef of the typedef, of a pointer to it, and of a pointer to a function which takes it are right by that.
- **One which a union with no name declares is known by its tag** (`struct outer { union { enum shared { S0, S1 } s; int raw; }; };  enum shared give (void);`). It was made by its scope, as such a union is bound ahead of it, and was not known by its tag, so each function which names it was left out, with warning 861. `less_the_Scope_of_its_Structure` of `demand_c_Type_for` takes the scope off a name whose last part is such a tag, in C alone.
- Checked by `runtime/c_library` (`ne_...`, each form against C).

## How long a run takes

2026-12-21, of the seventh round of the GUI's faults: the time of a run grew as the square of the number of classes. 1,000 small classes took 15 seconds, 2,000 took 68 and 4,000 took 311. What the tool writes is the same, byte for byte.

- **Nothing walks every type, every name or every package for each declaration.** Each place which did asks an index, or a set, now:
  - the names by which a type is entered: `enter_the_Type` of the module body is the one place which enters a type by a name, and keeps what the core resolves each name to (`resolved_Names`), by which `Names_which_resolve_to` gives the names of a class. The class handler and `demand_c_Type_for` had walked all of them;
  - whether a package declares a name: `declares_a_Type`, `declares_a_Literal`, `declares_a_Variable` and `Subprograms_named` of `ada_Package`, which take in what was added since they were last asked. The transformer asks them in telling names apart, and had walked the types of the package;
  - whether a type is one of those which are not known: `is_not_fully_Known` of the prune step, and `depends_directly_on_one` of `c_Type`, which asks once of each part of a type, where each type was asked of each of those which are not known;
  - the children of a package (`the_Children` of the source generator), the packages of a namespace (`a_Namespace`, a map), what one package was found to lead to (`Callback` of `ada_Dependence`), and which type has a subtype in a context (`ada_Context`).
- **The sort of the types of a package begins again where it swapped a pair**, and no more at the first type (`sort_Types_by_dependence`). The order is the same.
- A set which is hashed by an address is asked, and never walked, as its order differs from run to run; a map by names is walked in the order which the names alone give.
- The time grows with the number of classes now (seconds, on the machine on which the rest of this record was measured; `-python` of upstream takes 6, 12 and 24 for the first three):

  | Header | before | now |
  |---|---|---|
  | 1,000 small classes | 15.4 | 5.1 |
  | 2,000 | 67.9 | 10.6 |
  | 4,000 | 311 | 24.3 |
  | 1,000 structures of C with their functions | 43.6 | 6.4 |
  | 1,000 classes with bases and instances of templates | 50.3 | 11.9 |

- **A change of this is measured by instructions, and not by seconds**, which another program on the machine changes: `valgrind --tool=callgrind` of a header and of one twice as long. 1,000 small classes take 29.0 thousand million, and 2,000 take 61.5. A function whose count grows fourfold between the two is one which walks everything.
- What is left is upstream's: the core holds each overload of a name against every other (`clean_overloaded` of `overload.c`), which tells where a thousand classes each declare one operator.

## A class whose name another type has

- **Such a class is pruned as any other** (2026-12-22, `prune_unknown_C_Types`): the passes which leave out a member whose type is not known go through the classes of both maps, those found by their names (`named_Types`) and those which another type's name hides, found by their swig types alone (`named_as_Another`, which the search for what is not known had gone through since 2026-12-05, and these passes had not). Such a class kept the member, was left out whole as not known, and a class derived from it with virtual functions ended the run in the transformer (`key not in map`): xla's `Backend`, whose name an enumeration `autotuner::Backend` of a namespace within its own has, and a class which is used by its plain name ahead of its declaration, which the core then knows by no scope (`void track (Service *parent);`, where a header which the interface does not show declares `Service` ahead).
  - A class derived from one which is left out is left out too (`derives_from_One`), with 861 saying that it `is derived from a class which is not known`; until then it reached the transformer without its base.
  - The function which names the class ahead of its declaration is still left out, as the type which the core gives it names no class (`p.Service`).
  - Found by the tenth round of the GUI's faults; checked by `runtime/namespaces`.
