# Found by binding libraries (4): libcurl, zlib, libpng, expat, libxml2, Exiv2, Poppler, hunspell, qpdf, PoDoFo

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`): what follows `found-by-libraries-3.md`, which is full. Each library is bound from its own headers as a run-time case of the suite, and is run where it is installed; below is what each found, which is now the rule.

## libcurl

libcurl 8.23 was bound on 2026-12-05 from nine of its headers (`curl/curl.h` and those which it includes): handles which are pointers to nothing (`typedef void CURL;`), enumerations of some hundreds of literals for its options and its results, functions of any number of arguments by which an option is set and a result is read, and functions of the program which it calls with what a transfer reads. Its case is `runtime/curl` (22 checks), in a module `curl`: a file is fetched by its address (`file://...`), so that nothing is asked of a network, once by a handle alone and once by a handle among several, with a function of Ada which libcurl calls; an address is taken apart, a text is escaped, and a list is made and walked. The binding has 47 specs.

- No spec of the binding compiled (`invalid prefix "curl" in selected component`). `typedef void CURL;` was declared as `curl.CURL`, in the top package: C tells names apart by their case and Ada does not, so the type had the name of its own package, and hid it from the package itself and from every child of it, in which nothing of the module could then be named. A class of the name of its module had a rule already (its package is `c_<name>`); nothing else had. A type, a function, a variable, a constant and a literal of an enumeration which has the name of the module, or of a package of Ada by which a spec names what it uses, is now given another name, as one which has the name of another declaration is (`generated-output-2.md`): the handle is `curl.CURL_2`. `c_library` has one of each kind.
- A parameter of the name of the module hid it from the type of a parameter which follows it, where that type is a typedef of a number (`curl_ws_send (CURL *curl, ..., curl_off_t fragsize, ...)`): a parameter hides a package of its name to the end of its profile, and a type which is of such a package is named from `Standard`, but the package which was asked of was that of the number (`swig`, for a `long long`), and not that of the typedef, by which the type is written (`curl.curl_off_t`). Both are asked of now. A member of a structure hides a package likewise, from its own declaration to the end of the record, and nothing asked of it: the type of a member is now named from `Standard` where a member of that name is ahead of it, or is the member itself.
- What the interface file of the case says, and a user of libcurl must:
  - `%ignore` for the functions of any number of arguments (`curl_easy_setopt`, `curl_easy_getinfo`, `curl_multi_setopt`, `curl_share_setopt`, `curl_formadd`), which are bound with the arguments which they name, and are of no use so: what is set or read is the argument which follows them. A function is given in their place for each type which the program sets or reads (`static CURLcode curl_easy_setopt_string (CURL* handle, CURLoption option, const char* value) { return curl_easy_setopt (handle, option, value); }`, in an `%inline` block after the headers);
  - `%include <sys_types.i>`, for `time_t`, and each header by its name, as the core does not follow the `#include` of one in another.
- Left out, with warnings: `curl_multi_fdset`, which takes an `fd_set`, and the member `addr` of `curl_sockaddr`, a `struct sockaddr`, neither of which the interface shows.
- A `#define` which names a literal of an enumeration (`#define CURLVERSION_NOW CURLVERSION_TWELFTH`, the name which a program is meant to give) was no constant of the binding, as the core made none of it. It is one since the same day (`constants-and-variables-2.md`), with fifty-eight more of the header, and the tester gives it.

## zlib

zlib 1.3 was bound on 2026-12-05 from `zconf.h` and `zlib.h`: a library of C which works in the buffers of its caller, through a structure whose members point into them and count what is left (`z_stream`), with functions of the program which it calls for what it reads and what it writes (`inflateBack`), sums, and compressed files. Its case is `runtime/zlib` (29 checks): a text is compressed and expanded whole; then through a stream which Ada declares and whose members point into buffers of Ada; a stream is expanded with two functions of Ada, one of which is given a pointer to a pointer to the bytes; and a file is written and read. The binding has 11 specs and 87 functions.

- It found no fault which stopped it: the binding compiled and ran as it was first generated. It is the first library of which that is so.
- What the interface file of the case says: `%include <sys_types.i>` for `off_t`, and `zconf.h` ahead of `zlib.h`, as the second is written with the macros of the first.
- What a program which uses the binding meets:
  - `deflateInit`, `inflateInit` and their like are macros with arguments, which give the function the version of the header and the size of the structure; no macro with arguments is bound, so a program calls the function itself (`deflateInit_a (the_Stream'Access, Z_BEST_COMPRESSION, ZLIB_VERSION, z_stream.Item'Object_Size / 8)`). The name of the function ends in an underscore in C (`deflateInit_`), which no name of Ada does, and so has an `a` after it;
  - the handle of a compressed file was an address, and not a pointer to its structure, until libpng showed what that costs (below): it is `zlib.gzFile.Item` now, a pointer to `gzFile_s`, through which the tester reads the place in the file.
- Left out, with warnings: `gzvprintf`, which takes a list of arguments.

## libpng

libpng 1.6 was bound on 2026-12-05 from `pnglibconf.h`, `pngconf.h` and `png.h`: a library of C whose configuration header chooses its integer types by the limits of `<limits.h>`, which holds what it reads and writes in structures that no header defines, which calls functions of the program for each run of bytes, and whose simpler interface works in a structure that the program declares. Its case is `runtime/png` (22 checks): an image is written into memory and read again through the simpler interface, with a `png_image` of Ada, and what is no image is refused, which two members of that structure say; and an image is written and read through the full interface, by four functions of Ada (for what is written, flushed, read and warned of), from rows which an array of pointers names. The binding has 93 specs and 255 functions.

- The generator stopped at once, at the `#error` of `pngconf.h`, for two reasons, each a fault of its own:
  - the core's preprocessor worked a conditional out wrongly where an operator stands ahead of two which bind less tightly, and where a negative number is compared ahead of an `&&` (`constants-and-variables-2.md`). It is a fault of upstream SWIG too;
  - the limits which the header tests were known to nothing: `Lib/ada/limits.i` (`wrapper-and-library-2.md`).
- `png_image`, which a program declares and gives to the simpler interface, was a class whose layout is not known: its first member is a `png_controlp`, a typedef of a pointer to a structure which is named by its keyword and defined in no header that a program sees. A class which a type names by its keyword is now declared by that, as C declares it (`types-and-templates.md`). Looking at what that rule changed in the cases of the suite, and in cBound, found four more:
  - a function which takes or returns by value a class which the interface declares and does not define is bound with an address, where C passes the object. One of a class which its keyword alone declares is left out, as it was; the others stay, as cBound's bindings declare so types which are pointers (the same file, and `known-faults.md`);
  - a typedef of a typedef of an enumeration which is named by its keyword (`typedef enum colour colour_t;  typedef colour_t shade_t;`) was a structure which is declared and not defined, and so was the first typedef: a function which took either took an address (the same file);
  - in C a member which points to a type that is not shown was left out, with the layout of its structure, where C++ kept its storage (`classes-and-layout-2.md`);
  - a typedef which a member of a record is of could be declared after the record (`generated-output-2.md`).
- Its header guards a constant by `#if ~0U > 0xffffU`, which the core's evaluator took for false, as it worked in a signed `long`: `PNG_TRANSFORM_SCALE_16` was no constant of the binding, with no warning. It was found when the evaluator was given unsigned numbers, the next thing done (`constants-and-variables-2.md`), and the tester gives it.
- What the interface file of the case says: `%include <sys_types.i>`, `<limits.i>` and `<file.i>`, and the three headers by name, the configuration ahead of what it configures.
- What a program which uses the binding meets:
  - an error of the full interface goes to a function which must not return, and libpng's own leaves by `longjmp`, to where the program called `setjmp`. Ada has neither, and `png_set_longjmp_fn` is left out with its type: a program of Ada uses the simpler interface, which returns its errors, or gives the full one input which it has checked. (An exception of Ada which is raised in such a function would pass through the frames of the library, which were not compiled for that.)
  - `PNG_IMAGE_SIZE` and the other macros with arguments are not bound; a program works the size out itself.
- Left out, with warnings: `png_set_longjmp_fn`, and the type of the function which it takes.

## expat

expat 2 was bound on 2026-12-05 from `expat_external.h` and `expat.h`: a library of C which does all of its work by calling functions of the program, each with a pointer which the program gave it, and which takes its storage from functions of the program where a structure gives them. Its case is `runtime/expat` (23 checks). Functions of Ada are told of elements with their attributes (an array of strings which a null ends), of text which no nul ends, of a comment and an instruction, each with the address of a record of Ada; one of them stops the parser, which the program resumes; one describes an encoding which the parser does not know, in a structure of the library with an array of 256 numbers; one reads the declaration of an element from a tree of structures, each with a pointer to an array of its children; the parser reads from a buffer of its own which Ada fills; and a parser takes and gives back its storage through three functions of Ada, which a structure names. The binding has 30 specs and 79 functions.

- The binding compiled and ran as it was first generated, as that of zlib did.
- The name by which a program knows its parser, `XML_Parser`, was no name of the binding: it is `typedef struct XML_ParserStruct *XML_Parser;`, after a declaration of the structure, and in C a typedef which names a known type with a keyword was made nowhere. It is a package now, as in C++ (`types-and-templates.md`).
- What the interface file of the case says: the two headers by name, and no more.
- What a program which uses the binding meets:
  - `XML_TRUE` and `XML_FALSE` are casts of numbers (`((XML_Bool) 1)`), of which no constant was made: a program gave 1 and 0. Each is a constant of `XML_Bool` since the next thing done (`constants-and-variables-2.md`), and the handler of the case stops the parser with one;
  - `XML_GetUserData` is a macro with an argument, and is not bound; each handler is given the pointer;
  - the literal `XML_PARSING` of the enumeration `XML_Parsing` is `the_XML_PARSING`, as Ada does not tell the two names apart;
  - text comes to its handler with a length and no nul (`Value (the_Text, Length)`), and the attributes as a pointer to an array of strings (`swig.Pointers.C_chars_ptr_Pointers.Value`);
  - a handler which is called for an empty element (`<b/>`) is followed by the one for its end before the parser is stopped, as expat calls the two together.

## libxml2

libxml2 2.15 was bound on 2026-12-05, from forty-two of its forty-six headers (all but the old `SAX.h`, `globals.h`, and the two of its own clients of the web): a large library of C whose documents are trees of structures which point to one another, with a path language over them, a reader and a writer of streams, a parser which calls functions of the program, parsers of HTML and of schemas, tables, and errors which come as a structure. Its case is `runtime/xml2` (30 checks). A document is read into a tree, which Ada walks by the members of its structures; a path gives a set of nodes, an array of pointers, and a number; a tree which Ada builds is written into memory which the library allocates, given through a pointer to a pointer; an error comes to a function of Ada as a structure; a text is read by three functions of Ada, given in a structure of some thirty of them; a reader and a writer are used; a table holds addresses of Ada and is scanned by a function of Ada; an address of the web is taken apart; a text of HTML is read; and a document is held against a schema. The binding has 244 specs and 1,373 functions, and the generator makes it in two seconds.

- It found no fault of the tool: the binding compiled and ran as it was first generated, the largest of which that is so. Its wrapper holds 719 checks of the layout of its structures against the compiler, each of which holds, and no structure of it is one whose layout is not known.
- What the interface file of the case says:
  - each header by name, each after those whose types it uses, as the library includes them itself;
  - `#define XML_TREE_INTERNALS` ahead of `tree.h`, and `#undef` after it. The header holds nothing unless that macro is defined, which the library defines where it includes the header itself (it includes `parser.h` otherwise, to keep an old order of inclusion working). With no more than `%include <libxml/tree.h>` the header was empty, with no warning, and the types of every node were ones which are not known, with hundreds of warnings;
  - `%include <sys_types.i>`, `<limits.i>` and `<file.i>`.
- What the suite lacked: the switches which a case gives the compiler of its wrapper (`Cxx_Options`) were given to a C++ wrapper alone. The headers of libxml2 are in a folder of their own, so the test project now gives them to a C wrapper too.
- What a program which uses the binding meets:
  - a string of the library is a pointer to bytes (`xmlChar*`, an `unsigned char`), `xml2.Pointers.xmlChar_Pointer`, and no `chars_ptr`: a program keeps an array of bytes with a zero at its end and gives a pointer to its first, and reads one with `C_xmlChar_Pointers.Value`. `BAD_CAST`, by which C casts a string to it, is a cast with no operand, and no constant;
  - a member which is such a string, or a pointer to another node, is an anonymous access (`name : access xml2.xmlChar`, `next : access xml2.a_xmlNode.Item`), which a program converts to the named pointer type where a function asks for one (`xmlNode.Pointer (the_Node.next)`);
  - a structure whose name begins with an underscore has a package with `a` ahead of it (`struct _xmlNode` is `xml2.a_xmlNode`), and its typedef a package of its own name whose types are subtypes of those (`xml2.xmlNode.Pointer`), by which the functions are written;
  - `xmlFree` and `xmlMalloc` are variables which hold a pointer to a function, and are called through it (`xmlFree (the_Chars.all'Address)`);
  - the options of a parser are literals of an enumeration, which a function takes as an `int`: a program gives `xmlParserOption'Enum_Rep (XML_PARSE_NOBLANKS)`, and adds two of them so.
- Left out, with warnings: fifteen functions which take a list of arguments (`va_list`).

## Exiv2

Exiv2 0.28 was bound on 2026-12-06 from seventeen of its headers: a library of C++ which reads and writes what an image says of itself. Its classes are derived from one another, some inherit the constructors of their base, its objects are owned by `std::unique_ptr`, its values are assigned by overloaded operators, and its errors are exceptions. Its case is `runtime/exiv2` (21 checks): an image is made in memory by a function which returns it in a `std::unique_ptr`; what it says of itself is written through references, by one of nine forms of an assignment and by a value which another such pointer owns; the image is written, read out of the storage of the library through a reference to an abstract class, and opened again from those bytes; what was written is read; and bytes which are no image, and a key which is none, each leave an exception of the library recorded. The binding has 178 specs and 1,168 subprograms. After five libraries of C which found little, it found eight faults, none of which any case of the suite had shown:

- three specs named each other in a ring which closed through a base class, and a package had the name of a literal of the module (`generated-output-2.md`);
- a member which is a `std::unique_ptr` was given functions which copy and assign it (`classes-and-layout-2.md`);
- the constructors which a class inherits by a using declaration were lost where the declaration is private, the copy constructor of the base was taken for one of them, and an abstract class with no constructor of its own was given a default one which C++ does not give it. The first two are faults of the core, and of upstream SWIG (`virtual-functions.md`);
- a class which defines a pure virtual function that cannot be bound was an abstract type of Ada, and a function which overrides a private one took a place of its own in the vtable, so that four classes had their virtual functions one place out (the same file). The second was found by `./check_vtables`, when the case was first run.
- What the interface file of the case says:
  - `%include <std_unique_ptr.i>`, with `%unique_ptr` and a `%template` of the pointer for each class which the library gives away so (`Image`, `Value`, `BasicIo`), ahead of the headers;
  - `%include <std_except.i>` and an `%exception` which catches `std::exception`, as the error of the library is derived from it;
  - `%rename` of `operator=`, `operator[]` and `operator==`;
  - the three macros by which the headers mark what the library exports, defined as nothing;
  - each header by name, `slice.hpp` among them: without it the template `Slice` was known in no namespace, and the wrapper named it with none.
- What a program which uses the binding meets:
  - a function which returns a `std::unique_ptr`, or a string, takes the object which is to receive it as its last parameter (`ImageFactory.create (jpeg, the_Owner'Access)`), and the object is reached by `get` of the pointer;
  - an object of Ada of a class with a virtual destructor is destructed by `destruct_0`; `destruct` frees it, which is for one that C++ made;
  - an entry is found by `element` (the `operator[]`), as `findKey` returns an iterator of a list, which is not bound;
  - the functions which write to a `std::ostream` are left out, as the interface does not show one;
  - `Rational` is a typedef of a `std::pair`, which the interface names with its unsigned form (`%template (Rational) std::pair<int32_t, int32_t>;`) since 2026-12-06. Until then a function which returns one was bound with an address, and nothing warned of it: Poppler found that fault, below, and the case now checks a fraction which a virtual function returns (22 checks).
- Left out, with 106 warnings: what takes a stream, an iterator, a `std::vector` or a `std::map` which the interface names in no `%template`, and the copy constructor of three classes.

## Poppler

The C++ interface of Poppler 26.10 (`poppler-cpp`) was bound on 2026-12-06 from its twelve headers: a library which reads PDF documents. It is small, and written otherwise than the libraries before it: its strings are of a class which is derived from an instance of a template of the standard library (`class ustring : public std::basic_string<char16_t>`), its rectangles are instances of a template of its own which a header names by typedefs (`using rectf = rectangle<double>;`), its classes cannot be copied, and what it cannot read it reports to a function of the caller. Its case is `runtime/poppler` (23 checks): a document of one page is written into storage by the tester and read by the library; its version, its title, its keys and its date are asked for; its page gives its bounds, its text and where a word is; the page is drawn into an image, whose first dot is of the colour which the paper was given; its fonts are returned as a vector and through an object which goes from page to page; a string is made from UTF-8 and turned back into it; and what is no document is reported to a procedure of Ada, with the address which was given with it. The binding has 45 specs. It found five faults:

- a function which returns a rectangle was bound with an address, where the interface makes no instance of the template: C++ wrote the four numbers of the result over the page. This is wrong at run time, and nothing warned of it (`types-and-templates-2.md`). The same fault was in the bindings of Exiv2, TagLib and yaml-cpp, and in eight cases of upstream's suite;
- beside it, an instance which a header names by two typedefs was one class by the first alone (the vectors of Assimp), and a typedef of an instance by the name which the interface gives the instance had a package of its own (the same file);
- the library had no file for a string of UTF-16, so the base of `ustring` was not known, and its constructor did not compile (`std_u16string.i`, in `wrapper-and-library-2.md`);
- `page::transition ()` was left out, as the core names it `page_transition`, which is a class (`generated-output-2.md`).
- What the interface file of the case says:
  - `%include <std_u16string.i>`, and `%include <sys_types.i>` for the `time_t` of its dates;
  - `%template` of the vectors which the library takes and returns: that of bytes by the name of the typedef which a header has for it, and ahead of that header;
  - `%template` of the two rectangles, after the header which declares their template, by the names of its typedefs;
  - the two macros by which the headers mark what the library exports, defined as nothing.
- What a program which uses the binding meets:
  - the bytes of a document which is read from storage (`load_from_raw_data`) must stay where they are for as long as the document is used;
  - a string of the library is received in an object of the caller (`document.get_title (the_Document.all, the_Title'Access)`), and its characters are read through its base (`ustring.as_u16string`), or by `to_latin1` and `to_utf8`;
  - a rectangle is a plain record, which a function returns as it is;
  - the text of a page ends with a form feed;
  - the functions of `std::vector<char>` take and return a character through a pointer to it (`known-faults.md`).
- Left out, with 11 warnings: what takes a vector or a map which the interface does not name (`text_list`, `embedded_files`, `create_destination_map`, the children of an entry of the contents), and the two functions which return an iterator of such a vector.

## hunspell

hunspell 1.7.6 was bound on 2026-12-06 from its six headers: a library which checks the spelling of words. It is one class of C++, whose functions take and return strings and vectors of strings of the standard library, most of them with a deprecated form of the same name which takes strings of C; and beside the class an interface of C to the same object, `hunspell.h`, each function of which is named `Hunspell_<function>`. Both are bound in one module. Its case is `runtime/hunspell` (17 checks): the tester writes a dictionary of three words, two of which take a plural; a speller is constructed from it as an object of Ada, and is asked of words, of the root of one through a pointer to a string, of suggestions, stems and what a word is made of, each returned as a vector; a word is added and taken away; the library calls a procedure of Ada for each decision which it makes; and the same is asked through the interface of C, whose suggestions come back through a pointer to a list of strings. The binding has 18 specs. It found one fault:

- six functions of the interface of C were left out, each with a warning that another declaration is bound by its name: the core names the function `add` of the class `Hunspell_add` too. The two are in two packages, and each is now bound (`generated-output-2.md`). The fault had no effect on a function of the class which is overloaded, as most are.
- What the interface file of the case says: `%template` of the vector of strings, and of the vector of `w_char`, a structure of two bytes, which one function returns a reference to. Nothing is renamed, ignored or defined.
- What a program which uses the binding meets:
  - the class has the name of the module, so its package is `hunspell.c_Hunspell` (`generated-output-2.md`);
  - a function which returns a vector takes the object which is to receive it as its last parameter;
  - the deprecated forms are bound beside the others, as Ada tells them apart by their types, and the compiler of the wrapper warns of each;
  - a `#define` whose value has the size of a type in it (`MAXCONDLEN_1`) is no constant (`known-faults.md`).
- Left out, with two warnings: an inline function which takes a `FILE*`. The preprocessor of the core worked out each conditional of the headers, and the macro which names a type (`#define FLAG unsigned short`) gave the members which are declared with it their type.

## qpdf

qpdf 12.4 was bound on 2026-12-06 from twenty of its headers, and the same day from all sixty-three: a library of C++ which reads, changes and writes PDF documents. Each object of a document is a handle (`QPDFObjectHandle`), a small class which holds a shared pointer and is passed and returned by value throughout; what the library gives away is in a `std::shared_ptr`; a program derives from its classes to be told of what is read and written; it takes `std::function`; and its errors are exceptions. Its case is `runtime/qpdf` (28 checks): a document of one page is written into storage by the tester and read; its trailer, its catalogue, what it says of itself, its page, the bounds and the contents of the page are asked for, each a handle; the contents are parsed, and each object of them given to a type of Ada, as a handle by value through the table of virtual functions; the document is changed, by handles which functions of the class make, and a dictionary is given to it by value; it is written into storage which a shared pointer owns, while a type of Ada, and then a procedure of Ada in a `std::function`, is told how far the writing has come; what was written is read again; and two errors each leave an exception recorded. The binding had 142 specs, and with every header has 306, of which `./check_vtables` holds 71 classes and `./check_calls` 121. It found four faults, each in the first twenty headers:

- the tool took a handle for a class which can be neither copied nor moved, as its base declares its copy and move constructors protected, and left out the 27 functions which take one by value (`classes-and-layout-2.md`);
- the wrapper did not compile, as the base of a handle has a function `qpdf` and is declared in the namespace `qpdf`, by which the wrapper named it after `->` (`wrapper-and-library-2.md`);
- the library had no file for `std::shared_ptr`, and its file for `std::function` gave Ada no way to make one (the same file).
- What the interface file of the case says:
  - `%include <std_shared_ptr.i>` and `<std_function.i>`, with a `%template` of each instance which the case uses, and of a vector of handles, a vector of page helpers and a set of strings, each ahead of the header which names it;
  - an `%exception` which catches `std::exception`;
  - `%ignore` of three functions which return a class that the headers declare and do not define, which C++ cannot call (`known-faults.md`);
  - `%ignore` of what the headers declare and the library does not export, which a program cannot link with: the functions of the base of a handle, by a `%rename` with a pattern which keeps its constructors and its member, and some twenty-five others. The headers mark what is exported (`QPDF_DLL`), which SWIG cannot be told to follow.
  - A function with a default argument is ignored in each of its forms only where the `%ignore` gives the default (`%ignore InputSource::read (size_t count, qpdf_offset_t at = -1);`), as upstream has it.
- What a program which uses the binding meets:
  - the class of a document has the name of the module, so its package is `qpdf.c_QPDF`;
  - a handle which is declared with no value is constructed, and holds nothing; each is destructed (`QPDFObjectHandle.destruct`), or what it shares is never freed;
  - a type which is derived in Ada from `ParserCallbacks` or `ProgressReporter` overrides its functions as primitives, with no director: a handle which is taken by value comes through the table of virtual functions as Ada takes a limited record;
  - an object of such a type is given where the library takes a shared pointer by `borrowed`;
  - the bytes of a document which is read from storage must stay where they are for as long as the document is used.
- The rest of the headers found nothing (2026-12-06, after the whole of PoDoFo had found a fault which a part of it did not show): the helpers of forms, annotations, outlines, labels, embedded files and the trees of names and numbers, the pipelines, the logger, the job and its configuration, JSON, the functions of the namespace `QUtil`, and the interface of C to the same documents (`qpdf-c.h`, `qpdfjob-c.h`, `qpdflogger-c.h`), whose functions are bound beside the classes. Each spec compiles in full, and each class is as the compiler has it. Ten more functions which the library does not export are ignored, seven of them by one pattern. The tester has six checks of them: two functions of the namespace, a pipeline which writes on to another, each an object of Ada, a matrix, a value of JSON which is made, written and read, two more helpers of a document, and the same document read through the interface of C.
- Left out, with 229 warnings: what takes a `std::function`, a `std::map` or a `std::vector` of which the interface names no instance, the streams of the standard library, and the iterators of a handle and of the trees.

## PoDoFo

PoDoFo 0.10.6 was bound on 2026-12-06: a library of C++ which makes, reads and changes PDF documents. Its case, `runtime/podofo` (17 checks), is made from all 137 of its headers, in the order in which the compiler finishes them: 560 specs, of which `./check_vtables` holds 144 classes and `./check_calls` 237. (It was first made from 43 of them, its object model, its documents and its pages; the rest was added the same day, with the classes ignored which the library does not export.) Its classes are derived from one another, with virtual bases and second bases; they have static members of their own class; an enumeration names the operators of a page, which differ by case alone; and what it returns may be absent (`nullable<T>`, a template of its own, with a form for a reference). The tester makes a document in storage, with a page; sets and reads its title; makes objects of a string, a number, a truth, a real number, a name and an array, and gives them to the dictionary of the catalogue; writes the document into a string through a device, and reads it again from that string through another device, which the library takes in a shared pointer; and two errors each leave an exception recorded. It found six faults:

- an enumeration with two literals which differ by case alone, and a literal of the name of a package which was made ahead of it, each of which left the spec of the module one which does not compile, and with it nearly every other (`generated-output-2.md`);
- a static member of a class which is of the class itself, declared ahead of the subprograms of its package, which Ada does not allow (`constants-and-variables-2.md`);
- a function which overrides one whose place a name holds, which took a place beyond those of C++, so that a call of it was a call of another function; and a private function which overrides one of the second base, which had no place (`virtual-functions-2.md`). Both were found by `./check_vtables`, when the case was first run in the suite.
- a structure which holds a `std::function` of which the interface names no instance, which was taken for a plain record (`classes-and-layout-2.md`). It was found by `./check_calls`, in two structures of the headers which the case did not have at first: the semantic pass of the compiler, by which those headers had been tried, says nothing of how C++ passes a class.
- What the interface file of the case says:
  - each header by name, in the order of the compiler, but the declarations ahead of the header of the errors, which refuses the other order;
  - `%ignore` of the nineteen classes which are declared with no mark of what is exported (those of the fonts by their kinds, of the encryption by its methods, of the table of the objects of a file), of the constructors of two structures, and of two functions: a program cannot link with them;
  - the macros by which the headers mark what the library exports, defined as nothing after the header which defines them;
  - `%template` of the device which writes into a string (`StringStreamDevice`, by the name of the typedef which a header has for it), of the shared pointer to a device which is read, and of a string which may be absent and a reference to one which may be;
  - an `%exception` which catches `std::exception`.
- What a program which uses the binding meets:
  - of the two constructors of a device which take a string alone, SWIG keeps the one which takes it constant, whose device only reads: the one which says how the string is used is called (`construct (the_Bytes'Access, ReadWrite, Yes)`);
  - a device is given where the library writes by the second of its base classes (`StreamDevice.as_OutputStreamDevice`), and where it reads by `borrowed` of the shared pointer;
  - a view of some bytes (`bufferview`, an alias of a template of another library) is an address, which Ada cannot make: a document is read through a device;
  - a key is a `std::string_view`, which is made of a string of C that must outlast it.
  - a document is made by the library (`PdfMemDocument.new_Item`) though every header is shown, as its class holds an object of a class whose layout is not known.
- Left out, with 440 warnings: what takes a `std::function`, a `nullable` or a container of which the interface names no instance, a view of some bytes, or a stream of the standard library.

### PoDoFo 1.1.3

The system moved to PoDoFo 1.1.3 on 2026-12-08, and the case, which names each header, no longer generated: nineteen of the headers which it includes are gone, and twenty-four are new. It was made again from the headers of that version on 2026-12-11 (17 checks, as before): 141 of its 142 headers, 735 specs, of which `./check_vtables` holds 191 classes and `./check_calls` 313, with 705 warnings. What is said above of 0.10.6 holds of it but where this says otherwise. It found three faults, each in the places of a vtable, and each shown by `./check_vtables` when the case was first run (`virtual-functions-2.md`):

- a virtual function which differs from another of its class by case, and in C++ by what it returns too, a pointer where the other returns a reference, which a class that defines it declared a new virtual function, beyond the places which C++ has (`getDescendantFontObject` of `PdfFontCID`);
- a protected function which overrides one whose place a class above its parent holds, and cannot be bound, which was given a place of its own; where the one which it overrides is pure, its class was an abstract type of Ada (`ExportType3GlyphData` of `PdfFontMetricsObject`, `embedFontFileSubset` of `PdfFontCIDCFF` and `PdfFontCIDTrueType`);
- two functions, one constant, which override those of the second base of their class, of which the one that Ada cannot tell apart had no place (`GetValue` of `PdfNameTrees`; `PdfResources` was two places short in the same way).
- What the interface file says which it did not:
  - the headers which the library's header of all does not include (`PdfEncryptSession.h`, `PdfFontCIDCFF.h`, `PdfFontObject.h` and two of its folder `optional`) are included in the wrapper by name;
  - `%ignore` of five classes, the constructor of a structure and one function (`PdfFont::GetSubsetPrefix`, which a header declares inline and does not define), where there were nineteen classes: the classes of the fonts are exported now, and those which are left are found by linking the wrapper of all with the library, and reading what is not defined;
  - the form of `nullable` for a reference, declared for the tool as a specialisation which it can read (`template <typename T> class nullable<T&>`, with its constructors, `value`, `has_value` and its one member). The header now chooses that form by `std::enable_if`, which the core does not follow: `nullable<const PdfString&>` was taken for an instance of the template itself, and the check of the layout in the wrapper refused it (`the Ada record of 'PoDoFo::nullable< PoDoFo::PdfString const & >' has not the size of its class`). Its copy constructor is declared `= default`, as the header has it, so that it is a plain record which a function returns, as `./check_calls` requires;
  - `%template` of the base which gives a datum its text, for each of the five classes which name themselves to it (`class PdfReference final : private PdfDataMember, public PdfDataProvider<PdfReference>`): without them the base of each is not known, and neither is its layout;
  - `%ignore` of `PdfContent::Data` and of the two operators which give it: a structure which a member of its own name hides (`struct Data Data;`), whose name the wrapper cannot write (`known-faults.md`);
  - one header is left out, `optional/PdfNames.h`, each of whose names is given its value by a literal of the library's own (`"Contents"_n`), the use of which the core's parser does not read.
- What a program which uses the binding meets, which it did not:
  - an object (`PdfObject`), a variant and a colour are of classes which C++ alone makes, as each holds what the tool has no layout for (an instance of a template which is nested in `PdfVariant`, and a `std::array`): the library makes each (`PdfObject.new_Item (42)`), and frees it;
  - what a document says of itself is returned as a reference which may be absent (`nullable<const PdfString&>`, a record of one pointer, as a function result), where it was returned as a string which may be;
  - a string and a name give their characters as a view (`std::string_view`, by value), and are made of one; the view of an empty name has no address;
  - a reference writes itself by a function of its base, an instance of the template (`Provider_of_Reference.ToString (PdfReference.as_Provider_of_Reference (the_Reference).all, ...)`);
  - a document is loaded by `Load`, which takes the shared pointer to its device by value;
  - `PdfColor::ConvertToGrayScale`, which returns a colour by value, is left out, as the layout of the class is not known.
- The library as it is installed ends the program where it is given what has not the first line of a document: an assertion of its own fails (`m_PdfVersion != PdfVersion::Unknown`, in `PdfParser.cpp`). The tester gives it that line and nothing more of one, which leaves an exception recorded (`InvalidEOFToken`).
- `./check_calls` passes over five classes of the case, which `expected-coverage` names: three unions with no name, and the two structures with no name which members of one of them declare (`known-faults.md`).
