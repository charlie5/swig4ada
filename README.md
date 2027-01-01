Swig4Ada
========

Provides a SWIG module to generate Ada bindings.

The companion project 'cBound' (link below) provides bindings to several common C libraries
produced by Swig4Ada.


Dependencies
============

- GNAT and gprbuild.
- GMP library.
- PCRE2 library ('libpcre2-8').  SWIG has used PCRE2, not the original 'libpcre', since version 4.1.
- GMP Ada Binding ~ Available at https://github.com/charlie5/cBound

The test suite (optional) also requires:

- lace    ~ Available at https://github.com/charlie5/lace      (the 'lace_environ' project).
- aShell  ~ Available at https://github.com/charlie5/aShell
- Florist ~ The POSIX Ada binding ('lib_florist' project).
- gnatpp, and a GCC which provides C, C++ and the address sanitizer.


Install
=======

- Install the GMP and PCRE2 libraries for your OS.
- Install cBound to provide the GMP library Ada binding.
- Add the cBound 'tier-1/gmp/library' folder to your GPR_PROJECT_PATH
  (cBound's 'cbound-gpr_paths.sh' script sets up the paths for all of its bindings).
  cBound's bindings name the project of the support packages, 'swig4ada_support' of this repository. The build
  script below finds it by itself; for anything else which is built with a binding of cBound, set SWIG4ADA to the
  folder of this repository ahead of that script, or add its 'swig4ada_support' folder to your GPR_PROJECT_PATH.

- $ ./build_ada_swig.sh
- $ sudo ./install_ada_swig.sh

The build is optimised, and keeps the checks of the language. For a build which also finds a variable that is read
before it is set (at some 1.4 times the time of a run), build with `-XSwig4ada_Build_Mode=debug`:

- $ cd ada-build && gprbuild -s -P swig_applet -aP ../swig4ada_support -Xrestrictions=xgc -XSwig4ada_Build_Mode=debug

Installs to /usr/local.

With Alire: the repository is the crate 'swig4ada' ('alire.toml'), which builds the same project. The crate depends on
Alire's 'libgmp', on the PCRE2 library ('libpcre2') and on the crates 'cbound_gmp' (cBound's 'gmp') and
'swig4ada_support'. All of them, and the crate itself, are in Alire's community index (since 2026-12-31), so Alire
fetches the two crates and takes the two libraries from the packages of the system: nothing of cBound need be on the
machine. The crate is declared for Linux, where it has been built (Arch, Debian 13 and Ubuntu); cBound's 'gmp' needs
GMP 6.3.0 or later, which Fedora 40 and CentOS Stream 10 have not. The release of the index, 1.0.0, is the tool as it
was on 2026-12-30.

- $ alr install swig4ada                      ~ Installs the release of the index, with no clone of this repository.
- $ alr build                                 ~ Here: builds 'ada-build/swig4ada', with GNAT 12 or later.
- $ alr exec -- swig4ada -ada -c++ foo.i      ~ Runs it, here or in a crate which depends on this one.
- $ alr install                               ~ Here: installs the tool to '~/.alire/bin' and the library of SWIG
                                                to '~/.alire/share/swig/4.5.1' ('--prefix=<folder>' for another place).

The tool finds its library beside its own executable: '../share/swig/4.5.1' from it where it is installed, under any
prefix, and '../Lib' where it is run in this repository ('swig4ada -swiglib' says which folder it reads). The folder
which the variable SWIG_LIB names comes ahead of both. A standard SWIG reads the same variable, so set it for the
command and not for the shell where one is installed too. Nothing else is shared with a standard SWIG: the tool is
'swig4ada', never 'swig', and the two libraries are one folder only where both are of version 4.5.1 and are installed
under one prefix. The support packages are a crate of their own, 'swig4ada_support' (see 'Usage', below).


Usage
=====

    $ swig4ada -ada [-c++] [-I<dir>] [-outdir <dir>] foo.i

For a module 'foo' this writes the wrapper 'foo_wrap.c' (or 'foo_wrap.cxx') and a family of Ada specs:

- foo.ads                  ~ The top package: simple types, enumerations, constants and variables.
- foo-binding.ads          ~ The functions which are not members of a class.
- foo-<class>.ads          ~ One package for each structure or class, with its principal type 'Item'
                             and its 'Pointer', 'Item_Array' and 'Pointer_Array'.
- foo-<class>-guards.ads   ~ For a class with a virtual destructor (see 'Destructors', below).
- foo-pointers.ads         ~ Pointer types, where any are needed.

A program which uses the binding compiles the specs and the wrapper, and needs the support packages
'swig', 'swig.pointers', 'swig.guards' and, where they are used, 'swig.std_Strings' (C++ strings) and
'swig.Exceptions' (C++ exceptions). These are the 'swig*.ads'
and 'swig*.adb' files at the root of this repository; they are not installed, so add that folder to the
source directories of your project. The projects under 'Examples/ada' show how.

They are a project of their own too, 'swig4ada_support/swig4ada_support.gpr', which the project of a binding may
name in its context in place of that folder, and the crate 'swig4ada_support' of Alire
('alr with swig4ada_support --use=<this repository>/swig4ada_support'). 'Doc/Manual/Ada.html' ("Compiling and linking")
says what its two externals choose.

With the option '-debug-log' (or the environment variable 'SWIG4ADA_DEBUG' set), a record of what the
module does is written to 'swig4ada-debug.log' in the current directory.


Using a generated binding
=========================

The examples below are taken from the run-time cases of the test suite ('Examples/ada/testsuite/runtime'),
each of which is a complete, tested program.

Structures and simple classes
-----------------------------

A C structure, or a C++ class which has no virtual function and declares neither a destructor nor a copy
constructor, is an Ada record. It may be declared, copied and assigned as usual.

    P : aliased Point.Item := make_point (3, 4);
    ...
    shift (P'unchecked_Access, 10, 20);     -- void shift (Point* p, int dx, int dy);

A pointer or a reference in C or C++ is a pointer in Ada, so a variable is passed as 'X'Access' or
'X'unchecked_Access'. This holds for the simple types too: 'void increment (int& value)' is called as
'increment (I'unchecked_Access)'.

Classes which C++ constructs
----------------------------

A class which declares a destructor or a copy constructor, or has a base class or a member which does
(a 'std::string' member, or a standard container, say), is a limited record of convention CPP. Its objects
are made by its C++ constructors, and cannot be copied or assigned in Ada.

    A : aliased Buffer.Item := Buffer.construct (4);     -- Buffer (int n);
    B : aliased Buffer.Item;                             -- The default constructor is called.

A function which returns such a class by value is a procedure in Ada. Its last parameter, 'Result', points
to an object of the caller, which is replaced by the result:

    make_buffer (10, B'unchecked_Access);                -- Buffer make_buffer (int n);

Classes with virtual functions
------------------------------

A class with a virtual function is a tagged limited type, which shares the vtable of the C++ class. Calls
dispatch in both directions, a 'Pointer' may point to an object of any derived class, and a type may be
derived from the class in Ada:

    type Item is new Shape.Item with
       record
          Side : aliased double;
       end record;

    overriding
    function area (Self : access Item) return double;
    pragma Convention (CPP, area);

C++ then calls 'area' through a 'Shape*'. Such a type, and any Ada function which is given to C or C++ as a
callback, must be declared at library level, not inside a subprogram.

Only the first base class which has virtual functions becomes the parent of the Ada type. Any other base
class is reached by a function, 'as_<base>', which returns a pointer to the part of the object which is that
base class:

    Sprite.as_Position (the_Sprite'Access).y := 7;                   -- class Sprite : public Drawable, public Position
    click_it (Button.as_Clickable (the_Button'Access));              -- class Button : public Drawable, public Clickable

The members which a derived class adds are read and written through functions, not as record components:

    the_Colour := Horse.coat (the_Horse'Access);         -- Colour coat;
    Horse.set_coat (the_Horse, Blue);

C++ lays such members out in a way which an Ada type extension cannot follow, so the components of the
record (named '<member>_storage') only reserve their storage, and must not be used. The members of a base
class, and of a class which is not derived, are ordinary components.

Destructors
-----------

Ada does not call the destructor of a C++ object. Call 'destruct' yourself, or, for a class with a virtual
destructor, declare a guard after the object, which calls it when the guard leaves scope:

    the_Circle : aliased Circle.Item := Circle.construct (2.0);
    the_Guard  : Circle.Guards.Guard (the_Circle'Access) with Unreferenced;

For a class with a virtual destructor, 'destruct_0' destructs the object and 'destruct' also frees it, so
'destruct' is only for an object which was allocated by C++ 'new'.

Strings and containers
----------------------

A 'std::string' is 'swig.std_Strings.std_String'. The interface file must '%include <std_string.i>', which
adds to the wrapper the functions which that package imports.

    Name   : aliased std_String := to_std_String (to_C ("Ada"));
    Result : aliased std_String;
    ...
    greeting (Name, Result'unchecked_Access);            -- std::string greeting (std::string name);
    put_Line (to_Ada (Result));
    destruct (Result);
    destruct (Name);

'std_vector.i', 'std_list.i', 'std_deque.i', 'std_set.i', 'std_multiset.i', 'std_map.i', 'std_multimap.i',
'std_pair.i' and 'std_complex.i' provide the containers, each instantiated with '%template' as usual. They
bind the common members (size, element access, insertion and removal), and assume the GNU libstdc++.

Exceptions
----------

A C++ exception does not reach Ada. A wrapper which catches one records it, and the call returns as though
nothing had happened, so a program asks after the call whether an exception is pending:

    Result := element (7);                               -- int element (int index);
    swig.Exceptions.check;                               -- Raises 'swig.Exceptions.Error' if C++ threw.

The interface file says which exceptions a function may throw, with '%catches' or an exception
specification. With '%include <std_except.i>' a standard exception is recorded by its kind and its own
message ('swig.Exceptions.pending_Kind', 'pending_Message'), and the message becomes that of the Ada
exception. An exception which the wrapper does not catch ends the program.

Other things to know
--------------------

- An overloaded function keeps its name, and a default argument gives one Ada function for each form of
  the call. An operator needs a name: '%rename (plus) Money::operator+;'.
- A static member function is a function of the package of its class.
- A static member variable is a variable of the package of its class ('Counter.total'), or a constant
  where it has a value in the class.
- A member whose type is a nested structure or union with no name has a type named for it
  ('Variant_val' for 'union { ... } val;' in 'Variant'). The members of an anonymous union are reached
  through a member of the outer type: 'the_Variant.anonymous_3.i'.
- A structure with bit-fields is laid out as C has it, by a record representation clause, for the machine
  which generates the binding.
- The wrapper checks, when it is compiled, that each class has the size, and each public member the place,
  which its Ada record takes it to have, and does not compile if it has not: the binding must then be
  generated again on that machine. '-no-check-layout' keeps the checks to the records which are laid out
  for the generating machine, and defining 'SWIG_ADA_NO_LAYOUT_CHECKS' when compiling leaves them all out.
- C++ may place the members of a derived class in the unused end of its base class. The record is then
  laid out to match, and that base is storage alone ('Base_storage'), reached by 'as_Base':

      Derived.as_Base (the_Derived).i := 5;                            -- class Derived : public Base
- A member variable which is ignored ('%ignore Sensor::state;') still has a component, 'state_storage',
  so that the members after it stay where C++ has them.
- 'operator->' is the function 'dereference', and the functions of the class which a smart pointer points
  to are also functions of the smart pointer.
- A class of a namespace has its package directly under the module, as namespaces are not kept.
- A wrapper calls the protected members of a class, so a C++ wrapper is compiled with access opened to it:
  by 'g++ -fno-access-control', or by '#define protected public' ahead of the class in the interface file.

Limitations
-----------

- A class with a virtual base class has a record which does not match it. A warning says so.
- With more than one base class which has virtual functions, only the first is a parent of the Ada type.
  The others are reached by 'as_<base>', and a function of the class which overrides one of theirs is not
  marked as overriding.
- The destructor of a class with virtual functions is imported by its C++ symbol, which is made for a
  class in namespaces and for the simpler template instances only.
- Directors.


Test Suite
==========

- Add the lace and aShell library folders to your GPR_PROJECT_PATH.

- $ cd Examples/ada/testsuite
- $ gprbuild -P testsuite.gpr
- $ ./launch_testsuite

The launcher runs the generator over the interface files of the SWIG test suite, and checks that each
case generates, that its specs compile and that its wrapper compiles. It then builds and runs the cases
under 'runtime', each of which binds a small C or C++ library and tests the binding from Ada. These are
built with the address sanitizer of GCC.

The launcher runs the tool of this repository, which reads the 'Lib' folder of this repository (or the folder
which the 'SWIG_LIB' environment variable names).
