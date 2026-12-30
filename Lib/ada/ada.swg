
/* -----------------------------------------------------------------------------
 * ada.swg
 *
 * Ada typemaps
 * ----------------------------------------------------------------------------- */


%include "adahead.swg"

/* A nested class or union with no name is bound by the Ada module, where the core says that it is ignored. */
#pragma SWIG nowarn=312



// The typemaps of this library are of the kinds which the Ada module, or the core, seeks: 'ctype', 'in', 'out',
// 'throws' and 'typecheck'. (The module seeks 'newfree' and 'ret' too, which an interface file gives.) Until
// 2026-11-29 the library had some three hundred of other kinds, 'adatype' and 'link_symbol_code' the most of them,
// which nothing sought: the Ada type of a C type is worked out by the module, from its model, and is not said by a
// typemap.


// primitive c types
//


// - the ctype typemap contains the C type used in the C/C++ code.


// primitive types
//
%typemap (ctype)      FILE*                                                         "FILE*"


%typemap (ctype)      void                                                          "void"
%typemap (ctype)      void *                                                        "void*"


%typemap (ctype)      bool                                                          "unsigned char"
%typemap (ctype)      bool *,          const bool *                                 "bool*"
%typemap (ctype)      bool &,          const bool &                                 "bool*"
%typemap (ctype)      bool [],         bool [ANY]                                   "bool*"


%typemap (ctype)      size_t                                                        "size_t"
%typemap (ctype)      size_t *,       const size_t *                                "size_t*"
%typemap (ctype)      size_t &,       const size_t &                                "size_t*"
%typemap (ctype)      size_t [],      size_t [ANY]                                  "size_t*"


%typemap (ctype)      ptrdiff_t                                                        "ptrdiff_t"
%typemap (ctype)      ptrdiff_t *,       const ptrdiff_t *                             "ptrdiff_t*"
%typemap (ctype)      ptrdiff_t &,       const ptrdiff_t &                             "ptrdiff_t*"
%typemap (ctype)      ptrdiff_t [],      ptrdiff_t [ANY]                               "ptrdiff_t*"



%typemap (ctype)      char                       "char"
%typemap (ctype)      const char &                       "char*"
%typemap (ctype)      int8_t                "int8_t"
%typemap (ctype)      const int8_t &                "int8_t*"
%typemap (ctype)      int8_t        *,      int8_t              *         "int8_t*"
%typemap (ctype)      int8_t         [],    int8_t        [ANY]           "int8_t*"

%typemap (ctype)      int16_t                "int16_t"
%typemap (ctype)      const int16_t &                "int16_t*"
%typemap (ctype)      int16_t        *,      int16_t              *         "int16_t*"
%typemap (ctype)      int16_t         [],    int16_t        [ANY]           "int16_t*"

%typemap (ctype)      int32_t                                                       "int32_t"
%typemap (ctype)      int32_t *,              const int32_t *                       "int32_t*"
%typemap (ctype)      int32_t &,              const int32_t &                       "int32_t*"
%typemap (ctype)      int32_t [],             int32_t [ANY]                         "int32_t*"

%typemap (ctype)      int64_t                                                       "int64_t"
%typemap (ctype)      int64_t *,              const int64_t *                       "int64_t*"
%typemap (ctype)      int64_t &,              const int64_t &                       "int64_t*"
%typemap (ctype)      int64_t [],             int64_t [ANY]                         "int64_t*"



%typemap (ctype)      uint8_t                "uint8_t"
%typemap (ctype)      const uint8_t &                "uint8_t*"
%typemap (ctype)      uint8_t        *,      uint8_t              *         "uint8_t*"
%typemap (ctype)      uint8_t         [],    uint8_t        [ANY]           "uint8_t*"

%typemap (ctype)      uint16_t                "uint16_t"
%typemap (ctype)      const uint16_t &                "uint16_t*"
%typemap (ctype)      uint16_t        *,      uint16_t              *         "uint16_t*"
%typemap (ctype)      uint16_t         [],    uint16_t        [ANY]           "uint16_t*"

%typemap (ctype)      uint32_t                "uint32_t"
%typemap (ctype)      const uint32_t &                "uint32_t*"
%typemap (ctype)      uint32_t        *,      uint32_t              *         "uint32_t*"
%typemap (ctype)      uint32_t         [],    uint32_t        [ANY]           "uint32_t*"

%typemap (ctype)      uint64_t                "uint64_t"
%typemap (ctype)      const uint64_t &                "uint64_t*"
%typemap (ctype)      uint64_t        *,      uint64_t              *         "uint64_t*"
%typemap (ctype)      uint64_t         [],    uint64_t        [ANY]           "uint64_t*"



%typemap (ctype)      signed char                "signed char"
%typemap (ctype)      const signed char &                "signed char*"
%typemap (ctype)      signed char        *,      signed char              *         "signed char*"
%typemap (ctype)      signed char         [],      signed char        [ANY]         "signed char*"


%typemap (ctype)      unsigned char              "unsigned char"
%typemap (ctype)      const unsigned char &              "unsigned char*"
%typemap (ctype)      unsigned char      *,      unsigned char            *         "unsigned char*"
%typemap (ctype)      unsigned char       [],      unsigned char      [ANY]         "unsigned char*"



%typemap (ctype)      short                                                         "short"
%typemap (ctype)      short *,      const short *                                   "short*"
%typemap (ctype)      short &,      const short &                                   "short*"
%typemap (ctype)      short [],     short [ANY]                                     "short*"


%typemap (ctype)      unsigned short                                                "unsigned short"
%typemap (ctype)      unsigned short *,       const unsigned short *                "unsigned short*"
%typemap (ctype)      unsigned short &,       const unsigned short &                "unsigned short*"
%typemap (ctype)      unsigned short [],      unsigned short [ANY]                  "unsigned short*"


%typemap (ctype)      int                                                           "int"
%typemap (ctype)      int *,              const int *                               "int*"
%typemap (ctype)      int &,              const int &                               "int*"
%typemap (ctype)      int [],             int [ANY]                                 "int*"


%typemap (ctype)      unsigned int                                                  "unsigned int"
%typemap (ctype)      unsigned int *,       const unsigned int *                    "unsigned int*"
%typemap (ctype)      unsigned int &,       const unsigned int &                    "unsigned int*"
%typemap (ctype)      unsigned int [],      unsigned int [ANY]                      "unsigned*"


%typemap (ctype)      long                                                          "long"
%typemap (ctype)      long *,               const long *                            "long*"
%typemap (ctype)      long &,               const long &                            "long*"
%typemap (ctype)      long [],              long [ANY]                              "long*"


%typemap (ctype)      unsigned long                                                 "unsigned long"
%typemap (ctype)      unsigned long *,      const unsigned long *                   "unsigned long*"
%typemap (ctype)      unsigned long &,      const unsigned long &                   "unsigned long*"
%typemap (ctype)      unsigned long [],     unsigned long [ANY]                     "unsigned long*"


%typemap (ctype)      long long                                                     "long long"
%typemap (ctype)      long long *,      const long long *                           "long long*"
%typemap (ctype)      long long &,      const long long &                           "long long*"
%typemap (ctype)      long long [],     long long [ANY]                             "long long*"


%typemap (ctype)      unsigned long long                                            "unsigned long long"
%typemap (ctype)      unsigned long long *,      const unsigned long long *         "unsigned long long*"
%typemap (ctype)      unsigned long long &,      const unsigned long long &         "unsigned long long*"
%typemap (ctype)      unsigned long long [],     unsigned long long [ANY]           "unsigned long long*"


%typemap (ctype)      float                                                         "float"
%typemap (ctype)      float *,           const float *                              "float*"
%typemap (ctype)      float &,           const float &                              "float*"
%typemap (ctype)      float [],          float [ANY]                                "float*"


%typemap (ctype)      double                                                        "double"
%typemap (ctype)      double *,           const double *                            "double*"
%typemap (ctype)      double &,           const double &                            "double*"
%typemap (ctype)      double [],          double [ANY]                              "double*"


%typemap (ctype)      long double                                                   "long double"
%typemap (ctype)      long double *,      const long double *                       "long double*"
%typemap (ctype)      long double &,      const long double &                       "long double*"
%typemap (ctype)      long double [],     long double [ANY]                         "long double*"



//
// 'dummy' is used to force swig to recognise the Ada 'system.Address' type
// (tbd: find better way, in code)



// std::string
//


%typemap (ctype)      std::string                                                   "std::string"
%typemap (ctype)      std::string*                                                  "std::string*"
%typemap (ctype)      std::string&                                                  "std::string*"




%typemap (in)                                        std::string
%{ 
  $1 = ($1_ltype) $input; 
%}


%typemap (out)                                       std::string
%{ 
  $result = $1; 
%}




%typemap (in)                            std::string *, std::string &
%{ 
  $1 = ($1_ltype) $input;
%}


%typemap (out)                           std::string *, std::string &
%{ 
  $result = ($1_ltype) $1; 
%}



// char * - treat as String 
//

%typemap (ctype)      char *, char[ANY], char[]                          "char *"



%typemap (in)         char *                                             %{ $1 = ($1_ltype) $input; %}     // Cast, as the typemap may be applied to another type ('%apply').
%typemap (out)        char *                                             %{ $result = $1; %}



// non primitive types

//  The attribute 'itself' says that the wrapper returns the object, so that a result of a class which is declared and
//  not defined cannot be bound: a typemap of the interface file for such a class, which has no such attribute, says how
//  the wrapper returns it, and the function is bound ('has_a_result_Typemap' of the module).
//
%typemap (ctype, itself="1")   SWIGTYPE                   "$c_classname"

%typemap (ctype)               SWIGTYPE []                "void *"

%typemap (ctype)               SWIGTYPE *                 "void *"
%typemap (ctype)               SWIGTYPE *const            "void *"     // A pointer which is constant is passed as any pointer is.

%typemap (ctype)               SWIGTYPE &                 "void *"
%typemap (ctype)               SWIGTYPE &&                "void *"     // An rvalue reference is bound as a reference is.



// pointer to a class member

%typemap (ctype, out="swig_ada_member< $1_ltype >")         // Ada passes the record of 'swig' which it takes the pointer for
                               SWIGTYPE (CLASS::*),        // by reference, and takes it as a result as C returns a structure.
                               SWIGTYPE (CLASS::*const)    "void *"     // One which is itself constant is passed so too, and not as a pointer.



// - The following are the in and out typemaps. 
//
// - These are the c/c++ code generating typemaps for converting from 
//   Ada to C and visa versa, in the c/c++ wrapper.


// Primitive Types
//

%typemap (in)                  bool
%{ 
  $1 = $input ? true : false; 
%}


%typemap (in)                  char, 

                               int8_t, 
                               int16_t, 
                               int32_t, 
                               int64_t, 

                               uint8_t, 
                               uint16_t, 
                               uint32_t, 
                               uint64_t, 

                               signed char, 
                               unsigned char, 
                               short, 
                               unsigned short, 
                               int, 
                               size_t, 
                               ptrdiff_t, 
                               unsigned int, 
                               long, 
                               unsigned long, 
                               long long, 
                               unsigned long long, 
                               float, 
                               double,
                               long double
%{
  $1 = ($1_ltype) $input; 
%}




// - a wide character is passed and returned by value, as any number is. (Until 2026-11-28 it had no typemaps of its
//   own, and was taken for a class: the wrapper took a pointer to it, where Ada gives the character itself, so that a
//   function which takes one by value read through the character as an address.)

%typemap (ctype)                          wchar_t              "wchar_t"
%typemap (in)                             wchar_t              %{ $1 = ($1_ltype) $input; %}
%typemap (out)                            wchar_t              %{ $result = $1; %}

// - so are the characters of UTF-16 and of UTF-32.

%typemap (ctype)                          char16_t             "char16_t"
%typemap (in)                             char16_t             %{ $1 = ($1_ltype) $input; %}
%typemap (out)                            char16_t             %{ $result = $1; %}

%typemap (ctype)                          char32_t             "char32_t"
%typemap (in)                             char32_t             %{ $1 = ($1_ltype) $input; %}
%typemap (out)                            char32_t             %{ $result = $1; %}

// - and a character of UTF-8 ('char8_t' of C++20), which Ada has as a 'char'. A pointer to one, a reference and an
//   array are passed as those of a 'char' are, and are of its own type in the wrapper, as C++ does not take a
//   pointer to 'char' for one to 'char8_t'.

%typemap (ctype)                          char8_t              "char8_t"
%typemap (in)                             char8_t              %{ $1 = ($1_ltype) $input; %}
%typemap (out)                            char8_t              %{ $result = $1; %}

%typemap (ctype)                          char8_t *, char8_t [ANY], char8_t [], const char8_t &     "char8_t *"
%typemap (in)                             char8_t *, char8_t [ANY], char8_t [], const char8_t &     %{ $1 = ($1_ltype) $input; %}
%typemap (out)                            char8_t *, char8_t [ANY], char8_t [], const char8_t &     %{ $result = $1; %}

// - and the byte of C++17 ('std::byte', of '<cstddef>'), which Ada has as an 'unsigned char': it is an enumeration of
//   no literal, whose values are those of that number. It is passed and returned by value, and a pointer to one, a
//   reference and an array are of its own type in the wrapper, as C++ does not take a pointer to 'unsigned char'
//   for one to 'std::byte'. (Until 2026-12-18 it was a type which is not known.)

%typemap (ctype)                          std::byte            "std::byte"
%typemap (in)                             std::byte            %{ $1 = ($1_ltype) $input; %}
%typemap (out)                            std::byte            %{ $result = $1; %}

%typemap (ctype)                          std::byte *, std::byte [ANY], std::byte [], const std::byte &     "std::byte *"
%typemap (in)                             std::byte *, std::byte [ANY], std::byte [], const std::byte &     %{ $1 = ($1_ltype) $input; %}
%typemap (out)                            std::byte *, std::byte [ANY], std::byte [], const std::byte &     %{ $result = $1; %}

// - and the type of the null pointer ('std::nullptr_t', of the same header), which Ada has as an address: it has the
//   one value, which C++ is given whatever address Ada gives, and which is returned as the null address. (Until
//   2026-12-18 it was a type which is not known.)

%typemap (ctype)                          std::nullptr_t       "void *"
%typemap (in)                             std::nullptr_t       %{ $1 = nullptr; %}
%typemap (out)                            std::nullptr_t       %{ $result = nullptr; %}

// - and the integers of the size of an address. (Until 2026-12-11 they had no typemaps of their own, and were taken
//   for a class, as a wide character had been.)

%typemap (ctype)                          intptr_t             "intptr_t"
%typemap (in)                             intptr_t             %{ $1 = ($1_ltype) $input; %}
%typemap (out)                            intptr_t             %{ $result = $1; %}

%typemap (ctype)                          uintptr_t            "uintptr_t"
%typemap (in)                             uintptr_t            %{ $1 = ($1_ltype) $input; %}
%typemap (out)                            uintptr_t            %{ $result = $1; %}



// - a type of the C library which a header of C++ names in the namespace 'std' ('std::size_t', 'std::int32_t', as
//   <cstddef> and <cstdint> have them) is the type itself to the Ada module, which passes it by value. The core
//   knows these types by their typemaps alone, and not as typedefs, so it finds none for the name in 'std': each
//   such name is given the typemaps of its type here. (Until 2026-12-11 it had none, and was taken for a class: the
//   wrapper took a pointer to it, where Ada gives the number itself, also where a typedef of the interface names
//   it.) Each type of the lists above whose name C++ lets a namespace hold is here, and a type which is added to
//   them is added here too.
//
//   A type which a file declares by a typedef needs no such line ('time_t' of 'sys_types.i', 'int_least8_t' of
//   'stdint.i'): a name which the namespace 'std' has not is sought by the core in the scope around it, where the
//   typedef is. A pointer and a reference to a type which is named in 'std' are an address in the wrapper, as
//   those to a class are, which is how Ada gives them.

#ifdef __cplusplus

%apply  size_t      { std::size_t    };
%apply  ptrdiff_t   { std::ptrdiff_t };

%apply  int8_t      { std::int8_t    };
%apply  int16_t     { std::int16_t   };
%apply  int32_t     { std::int32_t   };
%apply  int64_t     { std::int64_t   };

%apply  uint8_t     { std::uint8_t   };
%apply  uint16_t    { std::uint16_t  };
%apply  uint32_t    { std::uint32_t  };
%apply  uint64_t    { std::uint64_t  };

%apply  intptr_t    { std::intptr_t  };
%apply  uintptr_t   { std::uintptr_t };


// - the two numbers which a string of the standard library, or a view of one, names within itself are 'size_t' and
//   'ptrdiff_t' to the Ada module ('std::string::size_type', 'std::wstring_view::difference_type'), as the standard
//   has them: the class of 'std::string' is declared by its name alone, so no declaration has either, and each name
//   is given the typemaps of its number here, as the names above are. (Until 2026-12-27 it had none, and was a type
//   which nothing defines, an address: 'using size_type = std::string::size_type;' of 'Glib::ustring'.) The names
//   are those of 'string_Number' of the module's 'c_Expressions', and a string which is added there is added here.

%apply  size_t      { std::string::size_type,          std::wstring::size_type,          std::u8string::size_type,
                      std::u16string::size_type,       std::u32string::size_type,
                      std::string_view::size_type,     std::wstring_view::size_type,     std::u8string_view::size_type,
                      std::u16string_view::size_type,  std::u32string_view::size_type };

%apply  ptrdiff_t   { std::string::difference_type,          std::wstring::difference_type,          std::u8string::difference_type,
                      std::u16string::difference_type,       std::u32string::difference_type,
                      std::string_view::difference_type,     std::wstring_view::difference_type,     std::u8string_view::difference_type,
                      std::u16string_view::difference_type,  std::u32string_view::difference_type };


// - a declaration which brings such a name into a namespace ('namespace lib { using std::size_t; }') names what the
//   core knows no symbol for, of which it warns (315, "Nothing known about 'std::size_t'."), though the Ada module
//   binds the type, by the lines above. The warning is turned off for a declaration of each of these names. (Until
//   2026-12-18 it was given, and at each lookup of the name: seven times for the one declaration of a small header.)
//   A name which is added to the lines above is added here too.

%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  size_t;
%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  ptrdiff_t;

%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  int8_t;
%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  int16_t;
%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  int32_t;
%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  int64_t;

%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  uint8_t;
%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  uint16_t;
%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  uint32_t;
%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  uint64_t;

%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  intptr_t;
%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  uintptr_t;

//   So it is for the three other names of 'std' which the Ada module binds with no library file: the string, the
//   byte and the type of the null pointer, each of which has its typemaps in this file.

%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  string;
%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  byte;
%warnfilter (SWIGWARN_PARSE_USING_UNDEF)  nullptr_t;

#endif


// tbd: use single typemap with multiple types
//
%typemap (out)                            bool                 %{ $result = $1; %}     
%typemap (out)                            char                 %{ $result = $1; %}

%typemap (out)                            int8_t               %{ $result = $1; %}
%typemap (out)                            int16_t              %{ $result = $1; %}
%typemap (out)                            int32_t              %{ $result = $1; %}
%typemap (out)                            int64_t              %{ $result = $1; %}

%typemap (out)                            uint8_t              %{ $result = $1; %}
%typemap (out)                            uint16_t             %{ $result = $1; %}
%typemap (out)                            uint32_t             %{ $result = $1; %}
%typemap (out)                            uint64_t             %{ $result = $1; %}

%typemap (out)                            signed char          %{ $result = $1; %}
%typemap (out)                            unsigned char        %{ $result = $1; %}
%typemap (out)                            short                %{ $result = $1; %}
%typemap (out)                            unsigned short       %{ $result = $1; %}
%typemap (out)                            int                  %{ $result = $1; %}
%typemap (out)                            size_t               %{ $result = $1; %}
%typemap (out)                            ptrdiff_t            %{ $result = $1; %}
%typemap (out)                            unsigned int         %{ $result = $1; %}
%typemap (out)                            long                 %{ $result = $1; %}
%typemap (out)                            unsigned long        %{ $result = $1; %}
%typemap (out)                            long long            %{ $result = $1; %}
%typemap (out)                            unsigned long long   %{ $result = $1; %}
%typemap (out)                            float                %{ $result = $1; %}
%typemap (out)                            double               %{ $result = $1; %}
%typemap (out)                            long double          %{ $result = $1; %}
%typemap (out)                            void                 ""



// primitive types by const reference
//

%typemap (in)                                        const bool &
%{ 
  $1 = ($1_ltype) $input; 
%}


//%typemap (in)                                        const bool & (bool temp)
//%{ 
//  temp = $input ? true : false; 
//  $1   = &temp; 
//%}




%typemap (in)                                        const char &                (char              temp), 

                                                     const int8_t &              (int8_t            temp), 
                                                     const int16_t &             (int16_t           temp), 
                                                     const int32_t &             (int32_t           temp), 
                                                     const int64_t &             (int64_t           temp), 

                                                     const uint8_t &             (uint8_t           temp), 
                                                     const uint16_t &            (uint16_t          temp), 
                                                     const uint32_t &            (uint32_t          temp), 
                                                     const uint64_t &            (uint64_t          temp), 

                                                     const signed char &         (signed char       temp), 
                                                     const unsigned char &       (unsigned char     temp), 
                                                     const short &               (short             temp), 
                                                     const unsigned short &      (unsigned short    temp), 
                                                     const int &                 (int               temp), 
                                                     const size_t &              (size_t            temp), 
                                                     const ptrdiff_t &           (ptrdiff_t         temp), 
                                                     const unsigned int &        (unsigned int      temp), 
                                                     const long &                (long              temp), 
                                                     const unsigned long &       (unsigned long     temp), 
                                                     const long long &           ($*1_ltype         temp), 
                                                     const unsigned long long &  ($*1_ltype         temp), 
                                                     const float &               (float             temp), 
                                                     const double &              (double            temp),
                                                     const long double &         (long double       temp)
%{
  $1 = ($1_ltype) $input;      // The reference is to the object of the caller, which Ada passes by pointer.
%}



//%typemap (out)                                        const bool &                                       %{ $result = *$1; %}
%typemap (out)                                        const bool &                                       %{ $result = $1; %}

%typemap (out)                                        const char &                                       %{ $result = $1; %}

%typemap (out)                                        const int8_t &                                     %{ $result = $1; %}
%typemap (out)                                        const int16_t &                                    %{ $result = $1; %}
%typemap (out)                                        const int32_t &                                    %{ $result = $1; %}
%typemap (out)                                        const int64_t &                                    %{ $result = $1; %}

%typemap (out)                                        const uint8_t &                                    %{ $result = $1; %}
%typemap (out)                                        const uint16_t &                                   %{ $result = $1; %}
%typemap (out)                                        const uint32_t &                                   %{ $result = $1; %}
%typemap (out)                                        const uint64_t &                                   %{ $result = $1; %}

%typemap (out)                                        const signed char &                                %{ $result = $1; %}
%typemap (out)                                        const unsigned char &                              %{ $result = $1; %}
%typemap (out)                                        const short &                                      %{ $result = $1; %}
%typemap (out)                                        const unsigned short &                             %{ $result = $1; %}
%typemap (out)                                        const int &                                        %{ $result = $1; %}
%typemap (out)                                        const size_t &                                     %{ $result = $1; %}
%typemap (out)                                        const ptrdiff_t &                                  %{ $result = $1; %}
%typemap (out)                                        const unsigned int &                               %{ $result = $1; %}
%typemap (out)                                        const long &                                       %{ $result = $1; %}
%typemap (out)                                        const unsigned long &                              %{ $result = $1; %}
%typemap (out)                                        const long long &                                  %{ $result = $1; %}
%typemap (out)                                        const unsigned long long &                         %{ $result = $1; %}
%typemap (out)                                        const float &                                      %{ $result = $1; %}
%typemap (out)                                        const double &                                     %{ $result = $1; %}
%typemap (out)                                        const long double &                                %{ $result = $1; %}



// - default handling
// - object passed by value
// - Ada passes a record to an imported subprogram by reference, so the wrapper takes a pointer to it

// - 'copies' tells the Ada module that this is the typemap which copies: it gives another to a type which cannot be
//   copied, or of which it does not see that it can be (below), and leaves alone a type which has one of its own.

%typemap (in, copies="1")           SWIGTYPE ($&1_type    argp)
%{ 
   argp = ($&1_ltype) $input; 
   
   $1 = *argp; 
%}

// - an object of a class which can only be moved (it has a move constructor, and no copy constructor which can be
//   used) is moved from the object of the caller, which is left as its class leaves an object that has been moved
//   from. The Ada module applies this typemap to each such class of the interface (as '%apply SWIGTYPE MOVE' of
//   'swigmove.i' does for a parameter which the interface file names); 'moves' tells it that the argument is moved.

%typemap (in, moves="1")            SWIGTYPE SWIG_ADA_MOVE_ONLY
%{
  $1 = SWIG_STD_MOVE (*($&1_ltype) $input);
%}

// - an object of a type of which the Ada module does not see that it can be copied (a class which holds a member, or
//   has a base, of a type which the interface does not show, such as a 'std::unique_ptr', or a type which is itself
//   not shown) is copied where the compiler says that it can be, and is moved from the object of the caller else.
//   The module applies this typemap to each such type; 'moves' tells it that the compiler is asked, and it then has
//   the fragment 'SwigAdaCopiedOrMoved' written, where it writes the code of a wrapper which uses the function.

%typemap (in, moves="asked")        SWIGTYPE SWIG_ADA_MOVE_UNLESS_COPIED
%{
  $1 = swig_ada_copied_or_moved (*($&1_ltype) $input);
%}

// - a type which an interface file alone declares ('class LISP;', 'struct TF_Buffer;'), or names with nothing which
//   declares it ('typedef TSL_Code TF_Code;'), is a class to the tool, and to the compiler whatever the headers have
//   it as: a pointer or a number, which is a handle, or a class. The type of Ada is an address. The function of the
//   wrapper takes an address and returns one, and asks the compiler which the type is: the address holds a handle
//   itself, or is that of an object (of a copy on the heap, which the caller owns, where it is a result). So what one
//   function returns can be given to another, whichever the type is. The Ada module applies these typemaps to each
//   such type which has those of this file ('copies' and 'itself' say so); 'handle' tells it that the compiler is
//   asked, and it then has the fragment 'SwigAdaHandleOrObject' written, where it writes a use of its functions.
//   (Until 2026-12-26 a parameter was the address of an object, and a result the value itself: a handle which one
//   function returned could not be given to another, and a structure was returned to an Ada which took an address.)
//   The copy which a result is, of an object, is the caller's to free: 'ada_frees' is the body of the function of the
//   wrapper which frees one of the type, with the address as '$1', and does nothing with a handle. The module writes
//   that function for each such type which a function returns, and the specs have a procedure 'free_<type>' for it.

%typemap (ctype)                    SWIGTYPE SWIG_ADA_HANDLE_OR_OBJECT   "void *"

%typemap (in, handle="asked")       SWIGTYPE SWIG_ADA_HANDLE_OR_OBJECT
#ifdef __cplusplus
%{
  $1 = swig_ada_opaque< $1_ltype >::given ($input);
%}
#else
%{
  swig_ada_take (&$1, $input, sizeof ($1), SWIG_ADA_IS_AN_OBJECT ($1));
%}
#endif

%typemap (out, handle="asked")      SWIGTYPE SWIG_ADA_HANDLE_OR_OBJECT
#ifdef __cplusplus
%{
  $result = swig_ada_opaque< $1_ltype >::taken (*(&$1));
%}
#else
%{
  $result = swig_ada_give (&$1, sizeof ($1), SWIG_ADA_IS_AN_OBJECT ($1));
%}
#endif

%typemap (ada_frees)                SWIGTYPE SWIG_ADA_HANDLE_OR_OBJECT
#ifdef __cplusplus
%{
  swig_ada_opaque< $1_ltype >::freed ($1);
%}
#else
%{
  swig_ada_free_copy ($1, SWIG_ADA_IS_AN_OBJECT (*($&1_ltype) $1));
%}
#endif

// - a list of arguments ('va_list') is no value which C assigns, as it is an array on some machines: it is copied as C
//   copies one. Ada has no type for it, so a function which takes one is left out of the specs, with a warning, and
//   its function in the wrapper is written all the same. (Until 2026-12-05 that function assigned the list, and the
//   wrapper of a header which declares one did not compile: 'sqlite3_vmprintf' of SQLite.)

%fragment ("SwigAdaStdarg", "header") %{
#include <stdarg.h>
%}

%typemap (in, fragment="SwigAdaStdarg")   va_list
%{
  va_copy ($1, *(va_list *) $input);
%}



/* Original

%typemap (in)                       SWIGTYPE ($&1_type    argp)
%{ 
   argp = ($&1_ltype) &$input; 
   
   if (!argp) 
   {
     SWIG_AdaThrowException (SWIG_AdaNullReferenceException, "Attempt to dereference null $1_type");
   }
   
   $1 = *argp; 
%}

*/




//  'itself' says, as it does of the 'ctype' above, that this is the typemap of this file, which returns the object.
//
%typemap (out, itself="1")                      SWIGTYPE 
#ifdef __cplusplus
%{
  $result = SWIG_STD_MOVE (*(&$1));      // Both may be held in a 'SwigValueWrapper', which cannot be assigned to another, and whose address is that of its value. Moved, as the type may not be one which can be copied.
%}
#else
{
  $result = $1; 
}
#endif



/* Original

%typemap (out)                                  SWIGTYPE 
#ifdef __cplusplus
%{
  $result = $1; 
  //$result = new $1_ltype (($1_ltype &) $1); 
%}
#else
{
  $&1_ltype       $1ptr = ($&1_ltype) malloc(sizeof($1_ltype));
  
  memmove ($1ptr, &$1, sizeof ($1_type));
  $result = $1ptr;
}
#endif
*/




// generic pointers and references 

%typemap (in)                                   SWIGTYPE *                 %{ $1 = ($1_ltype)$input; %}
%typemap (in)                                   SWIGTYPE *const            %{ $1 = ($1_ltype)$input; %}
%typemap (in)                                   SWIGTYPE (CLASS::*),
                                                SWIGTYPE (CLASS::*const)   %{ $1 = *($&1_ltype) $input; %}

%typemap (in)                                   SWIGTYPE & 
%{ 
  $1 = ($1_ltype)$input;
%}

%typemap (in)                                   SWIGTYPE && 
%{ 
  $1 = ($1_ltype)$input;
%}

/* Original

%typemap (in)                                   SWIGTYPE & 
%{ 
  $1 = ($1_ltype)$input;
  
  if (!$1) 
  {
    SWIG_AdaThrowException (SWIG_AdaNullReferenceException, "$1_type reference is null");
  }
%}

*/



%typemap (in)            double             *,     const double             *,     double             [],     double             [ANY],
                         long double        *,     const long double        *,     long double        [],     long double        [ANY],
                         float              *,     const float              *,     float              [],     float              [ANY],
                         short              *,     const short              *,     short              [],     short              [ANY],
                         unsigned short     *,     const unsigned short     *,     unsigned short     [],     unsigned short     [ANY],
                         int                *,     const int                *,     int                [],     int                [ANY],
                         size_t             *,     const size_t             *,     size_t             [],     size_t             [ANY],
                         ptrdiff_t          *,     const ptrdiff_t          *,     ptrdiff_t          [],     ptrdiff_t          [ANY],
                         unsigned           *,     const unsigned           *,     unsigned           [],     unsigned           [ANY],
                         long               *,     const long               *,     long               [],     long               [ANY],
                         unsigned long      *,     const unsigned long      *,     unsigned long      [],     unsigned long      [ANY],
                         long long          *,     const long long          *,     long long          [],     long long          [ANY],
                         unsigned long long *,     const unsigned long long *,     unsigned long long [],     unsigned long long [ANY],
                         bool               *,     const bool               *,     bool               [],     bool               [ANY],

                         int8_t             *,     const int8_t             *,     int8_t             [],     int8_t             [ANY],
                         int16_t            *,     const int16_t            *,     int16_t            [],     int16_t            [ANY],
                         int32_t            *,     const int32_t            *,     int32_t            [],     int32_t            [ANY],
                         int64_t            *,     const int64_t            *,     int64_t            [],     int64_t            [ANY],

                         uint8_t            *,     const uint8_t            *,     uint8_t            [],     uint8_t            [ANY],
                         uint16_t           *,     const uint16_t           *,     uint16_t           [],     uint16_t           [ANY],
                         uint32_t           *,     const uint32_t           *,     uint32_t           [],     uint32_t           [ANY],
                         uint64_t           *,     const uint64_t           *,     uint64_t           [],     uint64_t           [ANY],

                         signed char        *,     const signed char        *,     signed char        [],     signed char        [ANY],
                         unsigned char      *,     const unsigned char      *,     unsigned char      [],     unsigned char      [ANY],
                         FILE *
%{ 
  $1 = ($1_ltype) $input;
%}



%typemap (out)           double&,               const double&,               double             *,  const double             *,   double             [],  double             [ANY],
                         long double&,          const long double&,          long double        *,  const long double        *,   long double        [],  long double        [ANY],
                         float&,                const float&,                float              *,  const float              *,   float              [],  float              [ANY],
                         short&,                const short&,                short              *,  const short              *,   short              [],  short              [ANY],
                         unsigned short&,       const unsigned short&,       unsigned short     *,  const unsigned short     *,   unsigned short     [],  unsigned short     [ANY],
                         int&,                  const int&,                  int                *,  const int                *,   int                [],  int                [ANY],
                         size_t&,               const size_t&,               size_t             *,  const size_t             *,   size_t             [],  size_t             [ANY],
                         ptrdiff_t&,            const ptrdiff_t&,            ptrdiff_t          *,  const ptrdiff_t          *,   ptrdiff_t          [],  ptrdiff_t          [ANY],
                         unsigned&,             const unsigned&,             unsigned           *,  const unsigned           *,   unsigned           [],  unsigned           [ANY],
                         long&,                 const long&,                 long               *,  const long               *,   long               [],  long               [ANY],
                         unsigned long&,        const unsigned long&,        unsigned long      *,  const unsigned long      *,   unsigned long      [],  unsigned long      [ANY],
                         long long&,            const long long&,            long long          *,  const long long          *,   long long          [],  long long          [ANY],
                         unsigned long long &,  const unsigned long long &,  unsigned long long *,  const unsigned long long *,   unsigned long long [],  unsigned long long [ANY],
                         bool               &,  const bool               &,  bool               *,  const bool               *,   bool               [],  bool               [ANY],

                         int8_t             *,  const int8_t             *,     int8_t             [],     int8_t             [ANY],
                         int16_t            *,  const int16_t            *,     int16_t            [],     int16_t            [ANY],
                         int32_t            *,  const int32_t            *,     int32_t            [],     int32_t            [ANY],
                         int64_t            *,  const int64_t            *,     int64_t            [],     int64_t            [ANY],

                         uint8_t            *,  const uint8_t            *,     uint8_t            [],     uint8_t            [ANY],
                         uint16_t           *,  const uint16_t           *,     uint16_t           [],     uint16_t           [ANY],
                         uint32_t           *,  const uint32_t           *,     uint32_t           [],     uint32_t           [ANY],
                         uint64_t           *,  const uint64_t           *,     uint64_t           [],     uint64_t           [ANY],

                         signed char        *,  const signed char        *,     signed char        [],     signed char        [ANY],
                         unsigned char      *,  const unsigned char      *,     unsigned char      [],     unsigned char      [ANY],
                         FILE *
%{ 
  $result = ($1_ltype) $1; 
%}




%typemap (out)               SWIGTYPE *,  SWIGTYPE *const,  SWIGTYPE &,  SWIGTYPE &&      %{ $result = (void *) $1;      %} 
%typemap (out)               SWIGTYPE (CLASS::*),  SWIGTYPE (CLASS::*const)          %{ $result.value = $1; %} 



// default array handling

%typemap (in)                SWIGTYPE []                  %{ $1      = ($1_ltype) $input; %}
%typemap (out)               SWIGTYPE []                  %{ $result = $1; %} 



// char arrays - treat as String

%typemap (in)                char[ANY], char[]            %{ $1 = ($1_ltype) $input; %}
%typemap (out)               char[ANY], char[]            %{ $result = $1; %}



// typecheck typemaps
//
// - the purpose of these is merely to issue a warning for overloaded C++ functions 
//   that cannot be overloaded in Ada as more than one C++ type maps to a single Ada type

%typecheck (SWIG_TYPECHECK_BOOL)        bool,
                                        const bool &                  ""

%typecheck (SWIG_TYPECHECK_CHAR)        char, 
                                        const char &                  ""

%typecheck (SWIG_TYPECHECK_INT8)        int8_t,
                                        signed char,
                                        const signed char &           ""

%typecheck (SWIG_TYPECHECK_UINT8)       uint8_t,
                                        unsigned char, 
                                        const unsigned char &         ""

%typecheck (SWIG_TYPECHECK_INT16)       short, 
                                        const short &                 ""

%typecheck (SWIG_TYPECHECK_UINT16)      uint16_t,
                                        unsigned short, 
                                        const unsigned short &        ""

%typecheck (SWIG_TYPECHECK_INT32)       int, 
                                        int32_t, 
                                        const int &                   ""

//%typecheck (SWIG_TYPECHECK_SIZE_T)      size_t, 
//                                        const size_t &                ""

%typecheck (SWIG_TYPECHECK_UINT32)      uint32_t,
                                        unsigned int, 
                                        const unsigned int &          ""

%typecheck (SWIG_TYPECHECK_INT64)       long long, 
                                        const long long &             ""

%typecheck (SWIG_TYPECHECK_UINT64)      unsigned long long,
                                        const unsigned long long &    ""

// A 'long' is another type of Ada than an 'int', and than a 'long long', whatever its size, and so is a sized
// integer of 64 bits another than either ('swig.int64_t'): each has a precedence of its own, so that two forms of a
// function which differ so are both bound. (Until 2026-12-18 a 'long' had the precedence of an 'int', and
// 'int64_t' that of a 'long long': of 'f (int)' and 'f (long)' the later was left out, with warning 516.)

%define SWIG_TYPECHECK_ADA_ULONG    41 %enddef
%define SWIG_TYPECHECK_ADA_LONG     46 %enddef
%define SWIG_TYPECHECK_ADA_UINT64   51 %enddef
%define SWIG_TYPECHECK_ADA_INT64    56 %enddef

%typecheck (SWIG_TYPECHECK_ADA_LONG)    long, 
                                        const long &                  ""

%typecheck (SWIG_TYPECHECK_ADA_ULONG)   unsigned long, 
                                        const unsigned long &         ""

%typecheck (SWIG_TYPECHECK_ADA_INT64)   int64_t                       ""

%typecheck (SWIG_TYPECHECK_ADA_UINT64)  uint64_t                      ""

%typecheck(SWIG_TYPECHECK_FLOAT)        float,
                                        const float &                 ""

%typecheck (SWIG_TYPECHECK_DOUBLE)      double,
                                        const double &                ""

//%typecheck (SWIG_TYPECHECK_LONG_DOUBLE) long double,
//                                        const long double &           ""

%typecheck (SWIG_TYPECHECK_STRING)      char *,
                                        char[ANY],
                                        char[]                        ""

%typecheck (SWIG_TYPECHECK_POINTER)     SWIGTYPE, 
                                        SWIGTYPE *, 
                                        SWIGTYPE *const, 
                                        SWIGTYPE &, 
                                        SWIGTYPE &&, 
                                        SWIGTYPE [],
                                        SWIGTYPE (CLASS::*),
                                        SWIGTYPE (CLASS::*const)      ""




// exception handling  --- TBD

%typemap (throws)                       int, 
                                        long, 
                                        short, 
                                        unsigned int, 
                                        unsigned long, 
                                        unsigned short 
{
  char         error_msg [256];
  
  sprintf (error_msg,  "C++ $1_type exception thrown, value: %d", $1);
  SWIG_AdaThrowException (SWIG_AdaException, error_msg);
}



%typemap (throws)                       SWIGTYPE,  SWIGTYPE &,  SWIGTYPE &&,  SWIGTYPE *,  SWIGTYPE [ANY] 
%{
  (void) $1;
  SWIG_AdaThrowException (SWIG_AdaException, "C++ $1_type exception thrown");
%}



%typemap (throws)                       char * 
%{
  SWIG_AdaThrowException (SWIG_AdaException, $1);
%}



// - the sized integers of Microsoft's compilers ('__int8', '__int16', '__int32' and '__int64', and each with
//   'unsigned' or 'signed' before it), which the core's scanner has as types of their own, are the types of C of
//   those sizes to the Ada module ('c_library_Type'), which passes each by value, and a constant reference to one as
//   a pointer. Each is given the typemaps of its type here, as 'windows.i' gives them, so that the function of the
//   wrapper takes the number whether or not that file is included, and for the forms with 'signed' too, which that
//   file leaves out. (Until 2026-12-18 the module did not know these types: one of 64 bits was a class which is
//   declared and not defined, an address, where 'windows.i' has the wrapper take and give the number, and what
//   named another was left out.) They follow every typemap of a number, so that each is taken.

%apply  signed char                   {       __int8,                 signed __int8     };
%apply  const signed char &           { const __int8 &,         const signed __int8 &   };
%apply  unsigned char                 {       unsigned __int8     };
%apply  const unsigned char &         { const unsigned __int8 &   };

%apply  short                         {       __int16,                signed __int16    };
%apply  const short &                 { const __int16 &,        const signed __int16 &  };
%apply  unsigned short                {       unsigned __int16    };
%apply  const unsigned short &        { const unsigned __int16 &  };

%apply  int                           {       __int32,                signed __int32    };
%apply  const int &                   { const __int32 &,        const signed __int32 &  };
%apply  unsigned int                  {       unsigned __int32    };
%apply  const unsigned int &          { const unsigned __int32 &  };

%apply  long long                     {       __int64,                signed __int64    };
%apply  const long long &             { const __int64 &,        const signed __int64 &  };
%apply  unsigned long long            {       unsigned __int64    };
%apply  const unsigned long long &    { const unsigned __int64 &  };


// - the real numbers which C names by their size, and which have the form of a real number that Ada has ('_Float32',
//   '_Float64', '_Float32x' and '_Float64x', of C23), are the numbers of C which they are laid out and passed as, to
//   the Ada module ('c_library_Type'). Each is given the typemaps of that number, so that the function of the wrapper
//   takes the number by value, as Ada gives it. (Until 2026-12-18 the module did not know these types, and what named
//   one was left out.)

%apply  float                         {       _Float32            };
%apply  const float &                 { const _Float32 &          };
%apply  double                        {       _Float64,                 _Float32x   };
%apply  const double &                { const _Float64 &,         const _Float32x & };
%apply  long double                   {       _Float64x           };
%apply  const long double &           { const _Float64x &         };


// - the integers of 128 bits of GCC and Clang ('__int128', and 'unsigned __int128', which the core's scanner reads as
//   one name) are numbers of their own to the Ada module ('swig.int128' and 'swig.unsigned_int128', which the forge
//   makes): each is passed and returned by value, and a pointer, a reference or an array of one as a pointer, as any
//   number is. The typedefs which the compiler has of them ('__int128_t' and '__uint128_t', which no header
//   declares, and which the module takes for the integers: 'c_library_Type') are given their typemaps. (Until
//   2026-12-23 the module did not know these types, and what named one was left out.)

%typemap (ctype)      __int128                                                      "__int128"
%typemap (ctype)      __int128 *,           const __int128 *                        "__int128*"
%typemap (ctype)      __int128 &,           const __int128 &                        "__int128*"
%typemap (ctype)      __int128 [],          __int128 [ANY]                          "__int128*"

%typemap (ctype)      unsigned __int128                                             "unsigned __int128"
%typemap (ctype)      unsigned __int128 *,  const unsigned __int128 *               "unsigned __int128*"
%typemap (ctype)      unsigned __int128 &,  const unsigned __int128 &               "unsigned __int128*"
%typemap (ctype)      unsigned __int128 [], unsigned __int128 [ANY]                 "unsigned __int128*"

%typemap (in)         __int128,
                      unsigned __int128                                             %{ $1 = ($1_ltype) $input; %}

%typemap (out)        __int128,
                      unsigned __int128                                             %{ $result = $1; %}

%typemap (in)         const __int128 &                ($*1_ltype temp),
                      const unsigned __int128 &       ($*1_ltype temp)
%{
  $1 = ($1_ltype) $input;      // The reference is to the object of the caller, which Ada passes by pointer.
%}

%typemap (in)         __int128 *,           const __int128 *,           __int128 [],           __int128 [ANY],
                      unsigned __int128 *,  const unsigned __int128 *,  unsigned __int128 [],  unsigned __int128 [ANY]
%{
  $1 = ($1_ltype) $input;
%}

%typemap (out)        __int128 &,           const __int128 &,           __int128 *,           const __int128 *,
                      __int128 [],          __int128 [ANY],
                      unsigned __int128 &,  const unsigned __int128 &,  unsigned __int128 *,  const unsigned __int128 *,
                      unsigned __int128 [], unsigned __int128 [ANY]
%{
  $result = ($1_ltype) $1;
%}

%typecheck (SWIG_TYPECHECK_INT128)      __int128,
                                        const __int128 &              ""

%typecheck (SWIG_TYPECHECK_UINT128)     unsigned __int128,
                                        const unsigned __int128 &     ""

%apply  __int128                      {       __int128_t          };
%apply  const __int128 &              { const __int128_t &        };
%apply  unsigned __int128             {       __uint128_t         };
%apply  const unsigned __int128 &     { const __uint128_t &       };



// Ada specific directives

#define %adaconst       (flag)               %feature ("ada:const",      "flag")
#define %adaconstvalue  (value)              %feature ("ada:constvalue", value)
#define %adaenum(wrapapproach)               %feature ("ada:enum",       "wrapapproach")    // tbd: whitespace bewtween %adaenum and (wrapapproach) breaks enums ?!? (core swig prob ?)
#define %adamethodmodifiers                  %feature ("ada:methodmodifiers")



// some ANSI C typemaps

//%apply unsigned long    { size_t };



// Ada keywords

%include "adakw.swg"



// default enum handling

%include "enums.swg"



// The function call operator, which has no name of its own, is 'call' ('Functor.call (the_Functor, 1)'), as Python's
// library names it '__call__'. An interface file which renames it ('%rename(Functor) operator ();') gives it that name.

%rename("call", "notmatch$template$templatetype"="cdecl") operator ();



// rename functions & class/struct members to guard reserved words and pre-underscored identifiers (tbd: better way ?)
//
// Each line states a condition, so that the core keeps it in its list of renames, and compares it with the name of
// a declaration as that stands. A line with no condition is kept in the core's table, where a name of a class or of
// a namespace is sought less its template arguments too ('Swig_name_object_get'): so each instance of a member
// template of such a name, and of a template of a namespace, was given the one name of this list in place of the
// name which its '%template' gives it. (Until 2026-12-18: '%extend Holder { %template (In_int) In<int>;
// %template (In_long) In<long>; }' gave 'the_In', and the second instance was left out as an overload which Ada
// cannot tell from the first; '%template (FloatArray3D) stir::Array<3, float>;' gave 'the_Array'.)
//
// The condition is one which every declaration that a line is for meets: it passes over an instance of a template
// of a function, which has the name of its '%template'. The module guards that name where it is a reserved word.
//

%rename ("a_declare",    "notmatch$template$templatetype"="cdecl")   declare;
%rename ("the_Declare",  "notmatch$template$templatetype"="cdecl")   Declare;

%rename ("an_array",     "notmatch$template$templatetype"="cdecl")   array;
%rename ("the_Array",    "notmatch$template$templatetype"="cdecl")   Array;
%rename ("an_ARRAY",     "notmatch$template$templatetype"="cdecl")   ARRAY;

%rename ("a_body",       "notmatch$template$templatetype"="cdecl")   body;
%rename ("the_Body",     "notmatch$template$templatetype"="cdecl")   Body;

%rename ("a_do",         "notmatch$template$templatetype"="cdecl")   do;
%rename ("the_Do",       "notmatch$template$templatetype"="cdecl")   Do;

%rename ("a_end",        "notmatch$template$templatetype"="cdecl")   end;
%rename ("the_End",      "notmatch$template$templatetype"="cdecl")   End;

%rename ("a_in",         "notmatch$template$templatetype"="cdecl")   in;
%rename ("the_In",       "notmatch$template$templatetype"="cdecl")   In;

%rename ("o_R",          "notmatch$template$templatetype"="cdecl")   oR;
//%rename (an_or)          or;             tbd: this causes an 'Error: Syntax error in input(1)' error, due to the 'or' part
%rename ("the_Or",       "notmatch$template$templatetype"="cdecl")   Or;

%rename ("a_raise",      "notmatch$template$templatetype"="cdecl")   raise;
%rename ("the_Raise",    "notmatch$template$templatetype"="cdecl")   Raise;

//%rename (a_type)         type;
//%rename (the_Type)       Type;

//%rename (a_use)         use;
//%rename (the_Use)       Use;

%rename (an_id)          _id;
%rename (the_Id)         _Id;

%rename (a_p1)           _p1;
%rename (the_P1)         _P1;



// renames functions arguments to guard reserved words (and illegal identifiers) (tbd: fix identifers with leading '_' in code)
// (tbd: get rid of this)

//#define  Type      the_Type
//#define  array     the_array




// make typemaps from 'typemaps.i' available

//%include "typemaps.i"




/* Says that a type has no default constructor, for which other languages leave out the members of a container
   which need one. Ada keeps them: a container which is given a size is then empty, and an exception is pending. */
%define %std_nodefconst_type(Type...)
%enddef


/* -----------------------------------------------------------------------------
 * How an object is given to a function which takes it by value, where the compiler is asked (a fragment, which the
 * Ada module asks for where it writes a use of the function, so that a wrapper which has none is as it was).
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaCopiedOrMoved", "header") %{
#ifdef __cplusplus
/* Gives an object as itself, to be copied, where its class can be copied, and else as one which may be moved from.
   The compiler says which, as it alone knows of a class which holds what the interface does not show (a member which
   is a 'std::unique_ptr') whether it can be copied. */
#if __cplusplus >= 201103L
#  include <type_traits>

template <typename T>
static typename std::conditional<std::is_copy_constructible<T>::value, T&, T&&>::type swig_ada_copied_or_moved (T& object)
{
  /* An object which can be neither copied nor moved cannot be given to a function which takes one by value: C++ lets
     a caller give one only by constructing it in the call. The Ada module leaves such a function out where it sees
     that the class is so (it says so itself, or holds a mutex, say). Where the class holds what the interface does
     not show, the compiler alone knows, and says it here: the function is to be ignored in the interface file. */
  static_assert (std::is_copy_constructible<T>::value || std::is_move_constructible<T>::value,
                 "swig4ada: an object of this class can be neither copied nor moved, so no object can be given to a function which takes one by value. "
                 "%ignore, in the interface file, the function whose wrapper function this is required from.");

  return static_cast<typename std::conditional<std::is_copy_constructible<T>::value, T&, T&&>::type> (object);
}
#else
#  define swig_ada_copied_or_moved(object) (object)
#endif
#endif
%}

/* -----------------------------------------------------------------------------
 * How a value of a type which the interface file alone declares is taken and given, where the compiler is asked
 * whether it is a handle or an object (a fragment, as above; see the typemaps of 'SWIG_ADA_HANDLE_OR_OBJECT').
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaHandleOrObject", "header", fragment="SwigAdaCopiedOrMoved") %{
/* A type which the interface file alone declares is known to the compiler by the headers: as a pointer or a number,
   which is a handle, or as a class. Ada has an address for it. A type which is no structure, class or union, and is
   no larger than an address, is a handle, and the address holds its value itself; any other is an object, and the
   address is that of one. */
#include <string.h>
#include <stdlib.h>

#ifdef __cplusplus
template <typename T>
struct swig_ada_is_an_object
{
  template <typename U> static char (&has_members (int U::*)) [2];     /* A class and a union have pointers to members. */
  template <typename U> static char   has_members (...);

  enum { value = sizeof (has_members<T> (0)) == 2 || sizeof (T) > sizeof (void *) };
};

template <typename T, bool is_an_object = swig_ada_is_an_object<T>::value>
struct swig_ada_opaque
{
  /* The object whose address Ada gives: to be copied, or moved from where its class cannot be copied. */
#if __cplusplus >= 201103L
  static auto given (void *address) -> decltype (swig_ada_copied_or_moved (*static_cast<T *> (address)))
#else
  static T &given (void *address)
#endif
  {
    return swig_ada_copied_or_moved (*static_cast<T *> (address));
  }

  /* The address of a copy of the result, on the heap, which the caller owns: C++ returns an object in registers, or
     in storage which the caller gives, and Ada takes an address. */
  static void *taken (T &value)
  {
    return new T (SWIG_STD_MOVE (value));
  }

  /* That copy is deleted, once Ada has done with it. */
  static void freed (void *address)
  {
    delete static_cast<T *> (address);
  }
};

template <typename T>
struct swig_ada_opaque<T, false>
{
  /* The handle which the address holds. */
  static T given (void *address)
  {
    T value;

    memcpy (&value, &address, sizeof (T));
    return value;
  }

  /* An address which holds the handle, and nothing else. */
  static void *taken (const T &value)
  {
    void *address = 0;

    memcpy (&address, &value, sizeof (T));
    return address;
  }

  /* A handle is no copy: there is nothing to free. */
  static void freed (void *)
  {
  }
};
#else
/* GCC and Clang say of what kind the type of a value is (12 is a structure, and 13 a union). With another compiler
   a structure or a union which is no larger than an address is taken and given as a handle is, by its value: what
   one function returns can still be given to another. */
#if defined (__GNUC__)
#  define SWIG_ADA_IS_AN_OBJECT(value)   (   sizeof (value) > sizeof (void *)             \
                                          || __builtin_classify_type (value) == 12       \
                                          || __builtin_classify_type (value) == 13)
#else
#  define SWIG_ADA_IS_AN_OBJECT(value)   (sizeof (value) > sizeof (void *))
#endif

SWIGINTERN void swig_ada_take (void *taken, void *given, size_t size, int is_an_object)
{
  if (is_an_object)   memcpy (taken,  given, size);     /* The address is that of an object. */
  else                memcpy (taken, &given, size);     /* The address holds the value itself. */
}

SWIGINTERN void *swig_ada_give (const void *returned, size_t size, int is_an_object)
{
  void *given = 0;

  if (is_an_object)
  {
    given = malloc (size);     /* A copy of the result, which the caller owns. */

    if (given != 0)
    {
      memcpy (given, returned, size);
    }
  }
  else
  {
    memcpy (&given, returned, size);     /* An address which holds the value, and nothing else. */
  }

  return given;
}

SWIGINTERN void swig_ada_free_copy (void *given, int is_an_object)
{
  if (is_an_object)   free (given);     /* The copy which 'swig_ada_give' made. A handle is no copy. */
}
#endif
%}

/* -----------------------------------------------------------------------------
 * The checks of the types which the interface file alone declares, where the binding has one by value as an address
 * and no function of the wrapper stands between Ada and C++ to ask what it is (a fragment, as above, which the Ada
 * module has written where it writes such a check: 'handle_Checks' of its source generator).
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaHandleChecks", "header") %{
/* What a pointer to a function takes or returns by value, Ada passes as an address, with no function of this file
   between the two; and a variable or a member is read as one. Each is right for a handle of the size of an address,
   and for nothing else: a structure is passed otherwise, and a smaller number is read with what stands after it.
   The checks ask the compiler, of C++11 or of C11. Defining SWIG_ADA_NO_HANDLE_CHECKS leaves them out. */
#if !defined (SWIG_ADA_NO_HANDLE_CHECKS)
#if defined (__cplusplus)
#if __cplusplus >= 201103L
#include <type_traits>

template <typename T, typename = void>
struct swig_ada_is_defined : std::false_type {};     /* Whether the compiler has the definition of a type. */

template <typename T>
struct swig_ada_is_defined<T, decltype (void (sizeof (T)))> : std::true_type {};

/* What C++ passes and returns as it does an address: a number, an enumeration or a pointer, of the size of one. A
   type which is not defined is a class, and is none. */
template <typename T, bool = swig_ada_is_defined<T>::value>
struct swig_ada_is_passed_as_an_address
{
  enum { value = 0 };
};

template <typename T>
struct swig_ada_is_passed_as_an_address<T, true>
{
  enum { value =    (std::is_integral<T>::value || std::is_enum<T>::value || std::is_pointer<T>::value)
                 && sizeof (T) == sizeof (void *) };
};

/* What takes the room of an address, and is no class, union or array. */
template <typename T, bool = swig_ada_is_defined<T>::value>
struct swig_ada_is_held_as_an_address
{
  enum { value = 0 };
};

template <typename T>
struct swig_ada_is_held_as_an_address<T, true>
{
  enum { value = std::is_scalar<T>::value && sizeof (T) == sizeof (void *) };
};

#  define SWIG_ADA_IS_PASSED_AS_AN_ADDRESS(Type)      swig_ada_is_passed_as_an_address< Type >::value
#  define SWIG_ADA_IS_HELD_AS_AN_ADDRESS(Type)        swig_ada_is_held_as_an_address< Type >::value
#  define SWIG_ADA_HANDLE_CHECK(Condition, Message)   static_assert (Condition, Message);
#endif
#elif defined (__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
/* GCC and Clang say of what kind a type is: 1 is an integer, 2 a character, 3 an enumeration, 4 a truth value and
   5 a pointer, and 12 is a structure and 13 a union. Another compiler is asked for the size alone. A type which is
   not defined has no size, and the compiler says that in place of the message of the check. */
#  if defined (__GNUC__)
#    define SWIG_ADA_KIND_OF(Type)                    __builtin_classify_type (*(Type *) 0)
#    define SWIG_ADA_IS_PASSED_AS_AN_ADDRESS(Type)    (   sizeof (Type) == sizeof (void *)                               \
                                                       && SWIG_ADA_KIND_OF (Type) >= 1 && SWIG_ADA_KIND_OF (Type) <= 5)
#    define SWIG_ADA_IS_HELD_AS_AN_ADDRESS(Type)      (   sizeof (Type) == sizeof (void *)                               \
                                                       && SWIG_ADA_KIND_OF (Type) != 12 && SWIG_ADA_KIND_OF (Type) != 13)
#  else
#    define SWIG_ADA_IS_PASSED_AS_AN_ADDRESS(Type)    (sizeof (Type) == sizeof (void *))
#    define SWIG_ADA_IS_HELD_AS_AN_ADDRESS(Type)      (sizeof (Type) == sizeof (void *))
#  endif
#  define SWIG_ADA_HANDLE_CHECK(Condition, Message)   _Static_assert (Condition, Message);
#endif
#endif
%}

/* -----------------------------------------------------------------------------
 * How an object is made by its default constructor, where the compiler is asked (a fragment, as above).
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaNewByDefault", "header") %{
#ifdef __cplusplus
/* Makes an object of a class by its default constructor, where C++ gives it one. The compiler says whether it does, as
   it alone knows of a class which is derived from, or holds, what the interface does not show. Where it does not, no
   object is made: an exception is pending (see 'swig.Exceptions'), and the pointer is null. */
#if __cplusplus >= 201103L
template <typename T, typename Made = decltype (new T ())>
static T *swig_ada_made_by_default (int)
{
  return new T ();
}

template <typename T>
static T *swig_ada_made_by_default (...)
{
  SWIG_AdaThrowException (SWIG_AdaException, "C++ gives this class no default constructor, so 'new_Item' makes no object of it.");
  return 0;
}

template <typename T>
static T *swig_ada_new_by_default ()
{
  return swig_ada_made_by_default<T> (0);
}
#else
template <typename T>
static T *swig_ada_new_by_default ()
{
  return new T ();
}
#endif
#endif
%}

/* -----------------------------------------------------------------------------
 * How an object is made by a constructor which its class declares, where the compiler is asked (a fragment, as above):
 * a class which is derived from what the interface does not show may be abstract by that base, which has a pure
 * function that the class does not define, or that base may not let it be made by 'new' (an 'operator new' which is
 * deleted). The call is written within '#if __cplusplus >= 201103L', and as 'new T (...)' otherwise.
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaNewAsked", "header") %{
#if defined (__cplusplus) && __cplusplus >= 201103L
#include <utility>
/* Makes an object of a class by one of its constructors, where C++ lets it. Where it does not, no object is made: an
   exception is pending (see 'swig.Exceptions'), and the pointer is null. */
template <typename T, typename... A>
static auto swig_ada_made_asked (int, A&&... a) -> decltype (new T (std::forward<A> (a)...))
{
  return new T (std::forward<A> (a)...);
}

template <typename T, typename... A>
static T *swig_ada_made_asked (long, A&&...)
{
  SWIG_AdaThrowException (SWIG_AdaException, "C++ makes no object of this class by this constructor, so 'new_Item' makes none: a base which the interface does not show makes it abstract, or does not let it be made by 'new'.");
  return 0;
}

template <typename T, typename... A>
static T *swig_ada_new_asked (A&&... a)
{
  return swig_ada_made_asked<T> (0, std::forward<A> (a)...);
}
#endif
%}

/* -----------------------------------------------------------------------------
 * How an object is made of a class which has no name but that of a typedef which states an alignment (two fragments,
 * as above): 'typedef struct { long kept [13]; } T __attribute__ ((aligned (16)));' is of 104 bytes and is aligned to
 * sixteen, so its size is no multiple of its alignment, as that of no other type is. G++ 16 does not compile a 'new'
 * of such a type from C++20 ("size of array element is not a multiple of its alignment"), where G++ compiled it until
 * then and Clang does. The wrapper asks the storage of the operator which 'new T' asks, so that 'delete' gives it back
 * to the one which it asks, and makes the object in it: such a class declares no 'operator new' of its own, as a class
 * with no name declares no function. The size and the alignment are asked where the class is named, and never of the
 * parameter of a template, which Clang gives the class without the alignment of its typedef. The function of the
 * wrapper is written so within '#if __cplusplus >= 201103L', and with 'new' otherwise.
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaStorage", "header") %{
#if defined (__cplusplus) && __cplusplus >= 201103L
#include <new>
/* The storage of an object of a class of this size and alignment: that of the aligned operator, where the class is
   aligned to more than 'new' gives by itself and the compiler has that operator, as 'new' and 'delete' of the class
   then ask it. It is given back where it is not kept, as it is not where the constructor of a member throws. */
struct swig_ada_storage
{
  void  *place;
  size_t alignment;     /* That which the aligned operator was asked, or 0. */

#if defined (__cpp_aligned_new)
  swig_ada_storage (size_t the_Size, size_t the_Alignment)
    : place     (the_Alignment > __STDCPP_DEFAULT_NEW_ALIGNMENT__ ? ::operator new (the_Size, std::align_val_t (the_Alignment))
                                                                  : ::operator new (the_Size)),
      alignment (the_Alignment > __STDCPP_DEFAULT_NEW_ALIGNMENT__ ? the_Alignment : 0) {}

  ~swig_ada_storage ()
  {
    if      (place == 0)       return;
    else if (alignment != 0)   ::operator delete (place, std::align_val_t (alignment));
    else                       ::operator delete (place);
  }
#else
  swig_ada_storage (size_t the_Size, size_t)
    : place (::operator new (the_Size)), alignment (0) {}

  ~swig_ada_storage ()
  {
    if (place != 0)   ::operator delete (place);
  }
#endif

  void *kept ()
  {
    void *the_Place = place;

    place = 0;
    return the_Place;
  }

  swig_ada_storage (const swig_ada_storage &)            = delete;
  swig_ada_storage &operator= (const swig_ada_storage &) = delete;
};
#endif
%}

%fragment ("SwigAdaStoredByDefault", "header", fragment="SwigAdaStorage") %{
#if defined (__cplusplus) && __cplusplus >= 201103L
/* Makes an object of a class in that storage by its default constructor, where C++ gives it one, as
   'swig_ada_new_by_default' does of another class: where it does not, no object is made, an exception is pending
   (see 'swig.Exceptions'), and the pointer is null. */
template <typename T, typename Made = decltype (::new ((void *) 0) T ())>
static T *swig_ada_stored_by_default (swig_ada_storage &the_Storage, int)
{
  ::new (the_Storage.place) T ();
  return static_cast<T *> (the_Storage.kept ());
}

template <typename T>
static T *swig_ada_stored_by_default (swig_ada_storage &, long)
{
  SWIG_AdaThrowException (SWIG_AdaException, "C++ gives this class no default constructor, so 'new_Item' makes no object of it.");
  return 0;
}
#endif
%}

/* -----------------------------------------------------------------------------
 * How the function of a class is called with no dispatching, where the wrapper cannot name it: one which the class
 * declares private or protected, or which is of a class that is not public (a fragment, as above). Such a function
 * overrides one which Ada inherits by its name, and a type of Ada which overrides it in turn may call that of its parent:
 * a virtual call would find the function of Ada again, with no end. C++ lets a call name no function which is not
 * accessible, but an explicit instantiation may name any ('& ::Shaded::glow'), and G++ gives the address of a function
 * which is so named ('-Wpmf-conversions', which is why the instantiation stands between pragmas), from which it is called.
 *
 * - 'swig_ada_name' is what is instantiated, for a tag which the wrapper declares for the function. It defines the friend
 *   of that tag, 'swig_ada_address', which gives the address as a function which takes the object first, and then what
 *   the function of the parent takes ('Wanted', which the wrapper states by the types of that function).
 * - The function of the class may return a pointer or a reference to a class which is derived from the one that the
 *   function of the parent returns. The compiler says what it returns ('its_Result'), and where that is another type,
 *   the address is that of 'call', which calls the function and converts its result as C++ does.
 * - 'swig_ada_taking' tells one of several functions of a name from the others, by what it takes and by whether it is
 *   constant: what it returns is left to the compiler.
 *
 * Where the compiler is not G++ (another may define '__GNUC__', and does not give the address), or the standard is earlier
 * than C++11, 'SWIG_ADA_DIRECT' is not defined, and the wrapper makes the virtual call, as it did until 2026-12-25.
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaDirect", "header") %{
#if defined (__cplusplus) && __cplusplus >= 201103L && defined (__GNUC__) && !defined (__clang__) && !defined (__INTEL_COMPILER) && !defined (__NVCOMPILER)
#define SWIG_ADA_DIRECT

template <class Member>       struct swig_ada_class_of;
template <class T, class C>   struct swig_ada_class_of <T C::*> { typedef C type; };

template <class R, class... A> struct swig_ada_plain_function { typedef R (*pointer) (A...); };

template <class C, class... A> struct swig_ada_taking
{
  template <class R> static R (C::*plain    (R (C::*) (A...)))       (A...);
  template <class R> static R (C::*constant (R (C::*) (A...) const)) (A...) const;
};

template <class Tag, class Wanted, class Member, Member the_Member> struct swig_ada_name;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-template-friend"
template <class Tag, class R, class... A, class Member, Member the_Member>
struct swig_ada_name <Tag, R (*) (const void *, A...), Member, the_Member>
{
  template <class T> static T && value ();

  typedef R (*Wanted) (const void *, A...);
  typedef typename swig_ada_class_of <Member>::type                            its_Class;
  typedef decltype ((value <its_Class &> ().*the_Member) (value <A> ()...))    its_Result;
  typedef its_Result (*its_Function) (const void *, A...);

  static R call (const void * self, A... a)
  {
    return ((its_Function) the_Member) (self, static_cast <A &&> (a)...);
  }

  template <class Function>
  static Wanted chosen (Function, Wanted converting) { return converting; }
  static Wanted chosen (Wanted itself, Wanted)       { return itself; }

  friend Wanted swig_ada_address (Tag) { return chosen ((its_Function) the_Member, &call); }
};
#pragma GCC diagnostic pop
#endif
%}

/* -----------------------------------------------------------------------------
 * How a virtual function which a type of Ada overrides is reached by a table of its object that the type does not
 * replace (a fragment, as above). A type of Ada replaces one table of an object, the first; a base class which does not
 * share it has a table of its own, which C++ fills for the class that it constructs. So the wrapper constructs, in the
 * place of a class with such a base, a class which is derived from it, its stand-in, and which overrides each such
 * function by one that hands the call on to whatever the first table of the object has for the function: that of a type
 * of Ada, where one has put its own there, and else the function of the class.
 *
 * - 'swig_ada_place_of' gives the place of a virtual function in the first table of its class, in bytes, from a pointer
 *   to the member: the first of its two words, less its lowest bits, as the C++ ABI of GCC and of Clang has it (the
 *   mark of a virtual function is the lowest bit of that word, or of the other on ARM).
 * - 'swig_ada_entry_of' gives what the first table of an object has at a place.
 *
 * A stand-in notes, as it is constructed, what its own table has at the place of each such function, and hands a call on
 * only where the table of the object has another: GNAT gives the table of a type which overrides nothing what the table
 * of the object which was constructed has, so the tables differ where the functions do not.
 *
 * The stand-in of a class which is not abstract takes whatever a constructor of its class does, for which it needs
 * C++11: 'SWIG_ADA_RELAY' is defined where it is written, and it is the class itself otherwise.
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaRelay", "header") %{
#ifdef __cplusplus
#include <cstring>
#include <cstddef>
#if __cplusplus >= 201103L
#include <utility>
#define SWIG_ADA_RELAY
#endif

template <typename Member>
static inline std::ptrdiff_t swig_ada_place_of (Member the_Member)
{
  std::ptrdiff_t parts [2];

  (void) sizeof (char [sizeof (Member) == sizeof (parts) ? 1 : -1]);     /* A pointer to a member function is two words. */
  std::memcpy (parts, &the_Member, sizeof parts);
  return parts [0] & ~(std::ptrdiff_t) (sizeof (void *) - 1);
}

static inline const void *swig_ada_entry_of (const void *the_Object, std::ptrdiff_t the_Place)
{
  const char *the_Table;
  const void *the_Entry;

  std::memcpy (&the_Table, the_Object,            sizeof the_Table);     /* Each is read as bytes, as neither is of the type */
  std::memcpy (&the_Entry, the_Table + the_Place, sizeof the_Entry);     /* which the compiler gave it.                     */
  return the_Entry;
}
#endif
%}

/* -----------------------------------------------------------------------------
 * What a constructor which an interface file adds ('%extend') has made with 'new', held while the object of the caller
 * is made as a copy of it in the place which Ada gives, and deleted then, whether the copy is made or throws (a
 * fragment, as above). The function of such a constructor is so one which makes its object in its place, as that of
 * every other constructor is, and returns nothing.
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaMadeByNew", "header") %{
#ifdef __cplusplus
template <class T>
struct swig_ada_made_by_new
{
  T *object;

  explicit swig_ada_made_by_new (T *the_Object) : object (the_Object) {}
  ~swig_ada_made_by_new () { delete object; }

private:
  swig_ada_made_by_new (const swig_ada_made_by_new &);
  swig_ada_made_by_new &operator= (const swig_ada_made_by_new &);
};
#endif
%}

/* -----------------------------------------------------------------------------
 * The local of a wrapper which is of a type that an alias within a scope gives, where the alias is a reference, an array
 * or a constant of a type which the interface does not show ('namespace a { using R = inner::J &; }'): the core cannot
 * name that type from outside the scope ('a::inner::J' or '::inner::J'), and names the local through the alias, by these
 * templates (SwigType_ltype_traits of the core, which the Ada module sets), whose fragment the core emits where it does.
 * ----------------------------------------------------------------------------- */

%fragment ("swig_ada_ltype", "header") %{
#ifdef __cplusplus
#include <cstddef>
/* What the core declares the local as: what a reference refers to, or what an array holds ('element', the local being a
   pointer to it), and a constant less its qualifiers ('unqualified'), as the core takes them off a local. */
template <typename T> struct swig_ada_unqualified                         { typedef T type; };
template <typename T> struct swig_ada_unqualified<const T>                { typedef T type; };
template <typename T> struct swig_ada_unqualified<volatile T>             { typedef T type; };
template <typename T> struct swig_ada_unqualified<const volatile T>       { typedef T type; };

template <typename T> struct swig_ada_element;
template <typename T> struct swig_ada_element<T &>                        { typedef typename swig_ada_unqualified<T>::type type; };
#if __cplusplus >= 201103L
template <typename T> struct swig_ada_element<T &&>                       { typedef typename swig_ada_unqualified<T>::type type; };
#endif
template <typename T, std::size_t N> struct swig_ada_element<T [N]>       { typedef typename swig_ada_unqualified<T>::type type; };
template <typename T> struct swig_ada_element<T []>                       { typedef typename swig_ada_unqualified<T>::type type; };
#endif
%}

/* -----------------------------------------------------------------------------
 * How the storage of an object is freed, where the compiler is asked which 'operator delete' its class has (a fragment,
 * which the Ada module asks for where it writes a use of the function, so that a wrapper which has none is as it was).
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaFree", "header") %{
#ifdef __cplusplus
/* Frees the storage of an object which has been destructed, as 'delete' of an object of its class does: by the
   'operator delete' of the class, where it or a base class declares one (which is given the size of the class, and
   its alignment, where it is declared to take them: the form which takes the object alone is sought first, as C++
   seeks it for a class of no greater alignment than 'new' gives), and else by the global one. The compiler says which.

   'swig_ada_free_by_its_class' is for a class which the Ada module sees to have one: it names no other, so that it
   does not compile where the operator cannot be reached. The class is asked as from within itself, as the destructor
   of C++ which frees an object asks it, so where its operator is not public the wrapper is compiled with access
   opened, as it is for any member which is not public. 'swig_ada_free' is for a class with a base class which the
   interface does not show, which may have one or none: it takes the global one where the class has none.

   'swig_ada_destructor_is_virtual' says whether the destructor of such a class is virtual, which the Ada module
   does not see where a base class may make it so: the function which destructs an object and frees it frees only
   where it is, as the destructor of C++ which frees is that of a virtual destructor alone. */
#include <new>
#include <cstddef>

#if __cplusplus >= 201103L
#  include <type_traits>
#  define swig_ada_destructor_is_virtual(Class) (std::has_virtual_destructor<Class>::value)

template <int Rank> struct swig_ada_rank : swig_ada_rank<Rank - 1> {};
template <>         struct swig_ada_rank<0> {};

template <typename T>
static auto swig_ada_class_free (T* object, swig_ada_rank<3>) -> decltype (T::operator delete ((void*) object), void ())
{
  T::operator delete ((void*) object);
}

template <typename T>
static auto swig_ada_class_free (T* object, swig_ada_rank<2>) -> decltype (T::operator delete ((void*) object, sizeof (T)), void ())
{
  T::operator delete ((void*) object, sizeof (T));
}

#  if defined (__cpp_aligned_new)     /* The forms which are told the alignment, where the class declares no other. */
template <typename T>
static auto swig_ada_class_free (T* object, swig_ada_rank<1>) -> decltype (T::operator delete ((void*) object, std::align_val_t (alignof (T))), void ())
{
  T::operator delete ((void*) object, std::align_val_t (alignof (T)));
}

template <typename T>
static auto swig_ada_class_free (T* object, swig_ada_rank<0>) -> decltype (T::operator delete ((void*) object, sizeof (T), std::align_val_t (alignof (T))), void ())
{
  T::operator delete ((void*) object, sizeof (T), std::align_val_t (alignof (T)));
}
#  endif

template <typename T>
static auto swig_ada_any_free (T* object, swig_ada_rank<1>) -> decltype (swig_ada_class_free (object, swig_ada_rank<3> ()), void ())
{
  swig_ada_class_free (object, swig_ada_rank<3> ());
}

template <typename T>
static void swig_ada_any_free (T* object, swig_ada_rank<0>)
{
  ::operator delete ((void*) object);
}

#  define swig_ada_free_by_its_class(object) swig_ada_class_free (object, swig_ada_rank<3> ())
#  define swig_ada_free(object)              swig_ada_any_free   (object, swig_ada_rank<1> ())
#else   /* Before C++11 the compiler cannot be asked, and the global one is taken, as it was until 2026-11-28. */
#  define swig_ada_free_by_its_class(object) ::operator delete ((void*) (object))
#  define swig_ada_free(object)              ::operator delete ((void*) (object))
#  define swig_ada_destructor_is_virtual(Class) (true)     /* Nor of this: the object is freed, as it was until 2026-12-27. */
#endif
#endif
%}

/* -----------------------------------------------------------------------------
 * How an object is deleted, where the compiler is asked whether C++ lets it be (a fragment, as above): a class which is
 * derived from what the interface does not show may have, by that base, an 'operator delete' which is deleted, or one
 * in forms of its own alone, none of which 'delete' calls. C++ then refuses a 'delete' of an object of the class.
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaDeleteAsked", "header") %{
#ifdef __cplusplus
/* Deletes an object of a class, where C++ lets one be deleted. Where it does not, the object is left as it is,
   neither destructed nor freed: an exception is pending (see 'swig.Exceptions'). The compiler says which, as it
   alone knows of a class which is derived from what the interface does not show. */
#if __cplusplus >= 201103L
template <typename T>
static auto swig_ada_deleted_asked (T *object, int) -> decltype (delete object, void ())
{
  delete object;
}

template <typename T>
static void swig_ada_deleted_asked (T *, long)
{
  SWIG_AdaThrowException (SWIG_AdaException, "C++ refuses a 'delete' of an object of this class, by the 'operator delete' of a base class which the interface does not show, so nothing is destructed or freed.");
}

template <typename T>
static void swig_ada_delete_asked (T *object)
{
  swig_ada_deleted_asked (object, 0);
}
#else   /* Before C++11 the compiler cannot be asked, and the object is deleted, as it was until 2026-12-28. */
#  define swig_ada_delete_asked(object) delete (object)
#endif
#endif
%}

/* -----------------------------------------------------------------------------
 * How an argument or a result is held by value, of a class whose own 'operator new' or 'operator delete' the wrapper
 * may not use (a fragment, as above). The core holds one in its 'SwigValueWrapper' (see 'swig.swg'), which makes the
 * object by 'new' and frees it by 'delete': C++ refuses those of a class whose operator is deleted, or declared in
 * forms of its own alone, as that of a class which is made only in a pool is, and one which is declared and never
 * defined, as that of a class which is made only on the stack is, does not link. This holder does what the core's
 * does, and makes its object in its own storage, where it destructs it: no operator of the class is named, and
 * nothing is allocated. The storage is aligned as the class is, at any standard. The core names the holder in the
 * place of its own for a class which the Ada module has flagged ('SwigType_alttype' of 'Source/Swig/typesys.c'), and
 * asks for this fragment there.
 *
 * It is assigned a second time by way of an object of its own, as what it is given may be what it holds. Before C++11
 * storage cannot be aligned as a type is, so the object is made and freed by the global operators, which no class
 * closes.
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaValueWrapper", "header") %{
#ifdef __cplusplus
#include <new>
/* 'SwigValueWrapper' for a class whose own 'new' or 'delete' may not be used: the object is made in its place. */
#if __cplusplus >= 201103L
template<typename T> class SwigAdaValueWrapper {
  alignas (T) unsigned char storage [sizeof (T)];
  T *ptr;
  void drop () { T *old = ptr; ptr = 0; if (old) old->~T (); }
  SwigAdaValueWrapper& operator=(const SwigAdaValueWrapper<T>& rhs);
  SwigAdaValueWrapper(const SwigAdaValueWrapper<T>& rhs);
public:
  SwigAdaValueWrapper() : ptr (0) { }
  ~SwigAdaValueWrapper() { drop (); }
  SwigAdaValueWrapper& operator=(const T& t) {
    if (ptr) { T kept (t); drop (); ptr = ::new ((void *) storage) T (std::move (kept)); }
    else     { ptr = ::new ((void *) storage) T (t); }
    return *this;
  }
  SwigAdaValueWrapper& operator=(T&& t) {
    if (ptr) { T kept (std::move (t)); drop (); ptr = ::new ((void *) storage) T (std::move (kept)); }
    else     { ptr = ::new ((void *) storage) T (std::move (t)); }
    return *this;
  }
  operator T&&() const { return std::move (*ptr); }
  T *operator&() const { return ptr; }
};
#else
template<typename T> class SwigAdaValueWrapper {
  struct SwigSmartPointer {
    T *ptr;
    SwigSmartPointer(T *p) : ptr(p) { }
    ~SwigSmartPointer() { ::delete ptr; }
    SwigSmartPointer& operator=(SwigSmartPointer& rhs) { T* oldptr = ptr; ptr = 0; ::delete oldptr; ptr = rhs.ptr; rhs.ptr = 0; return *this; }
  } pointer;
  SwigAdaValueWrapper& operator=(const SwigAdaValueWrapper<T>& rhs);
  SwigAdaValueWrapper(const SwigAdaValueWrapper<T>& rhs);
public:
  SwigAdaValueWrapper() : pointer(0) { }
  SwigAdaValueWrapper& operator=(const T& t) { SwigSmartPointer tmp(::new T(t)); pointer = tmp; return *this; }
  operator T&() const { return *pointer.ptr; }
  T *operator&() const { return pointer.ptr; }
};
#endif
#endif
%}

/* -----------------------------------------------------------------------------
 * How Ada throws an object of a class, where the exceptions of C++ reach Ada ('-cpp-exceptions', which alone has this
 * fragment; the Ada module asks for it where it writes a use of the function).
 * ----------------------------------------------------------------------------- */

#ifdef SWIG_ADA_CPP_EXCEPTIONS
%fragment ("SwigAdaThrow", "header") %{
/* Throws a copy of an object of a class, as 'throw *self;' does, where C++ can make one. The compiler says whether it
   can, as it alone knows of a class which holds, or is derived from, what the interface does not show; where it
   cannot, an error which says so is thrown, as any other error of the wrapper is. So it never returns. */
#if __cplusplus >= 201103L
#  include <type_traits>

template <typename T>
static void swig_ada_throw_copy (T *self, std::true_type)
{
  throw *self;
}

template <typename T>
static void swig_ada_throw_copy (T *, std::false_type)
{
  SWIG_AdaThrowException (SWIG_AdaException, "C++ cannot copy an object of this class, so 'throw' throws none of it.");
}

template <typename T>
static void swig_ada_throw (T *self)
{
  swig_ada_throw_copy (self, typename std::is_constructible<T, T&>::type ());
}
#else   /* Before C++11 the compiler cannot be asked. */
template <typename T>
static void swig_ada_throw (T *self)
{
  throw *self;
}
#endif
%}
#endif

/* -----------------------------------------------------------------------------
 * What builds, in the object of the caller, a result which a function returns by
 * value. It is added to the wrapper where a function has such a result (the Ada
 * module asks for it), so that a wrapper which has none is as it was.
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaBuild", "header") %{
#ifdef __cplusplus
/* Builds a result in the object of the caller, from the call which gives it ('SWIG_ADA_BUILD (target, call)', where
   'swig_ada_result_type' names the type). The call is made first, and its result then takes the place of the object,
   so that the object is as it was should the call raise. A class which can be neither moved nor copied (C++17 lets a
   function return one, as the result is constructed where it is wanted) cannot be so replaced: its object is
   destructed first, and the result constructed in its place by the call itself. Which of the two is done, the compiler
   says, as it alone knows of every class whether it can be moved. */
#if __cplusplus >= 201103L
#  include <type_traits>

template <typename T, typename Call> static void swig_ada_build (T* target, const Call& call, std::true_type)
{
  T value = call ();
  swig_ada_replace (target, value);
}

template <typename T, typename Call> static void swig_ada_build (T* target, const Call& call, std::false_type)
{
  target->~T ();
  ::new (target) T (call ());
}

#  define SWIG_ADA_BUILD(Target, ...)  swig_ada_build (Target, [&] () -> swig_ada_result_type { return __VA_ARGS__; }, std::is_move_constructible<swig_ada_result_type> ())
#else
#  define SWIG_ADA_BUILD(Target, ...)  do { swig_ada_result_type swig_ada_result = __VA_ARGS__;  swig_ada_replace (Target, swig_ada_result); } while (0)
#endif
#endif
%}


/* -----------------------------------------------------------------------------
 * The functions which the support package 'swig.std_Strings' imports. They are
 * added to the wrapper where 'std_string.i' is included, or where a spec of the
 * module needs that package (a class with a member which is a 'std::string').
 * ----------------------------------------------------------------------------- */

%fragment ("SwigAdaStdString", "header") %{
#include <string>

/* One copy of each function is shared by all of the wrapper files of a program. Those which construct a string
   return it by value: C++ then takes the address of the new object as a hidden first argument, which is where a
   constructor takes it, so Ada may import them as constructors. */

#if defined(__GNUC__)
#  define SWIG_ADA_STRING_SHARED __attribute__ ((weak))
#else
#  define SWIG_ADA_STRING_SHARED
#endif

/* 'swig.std_Strings.std_String' is a record with the layout which GNU libstdc++ gives a 'std::string': a pointer, a
   length, and a buffer of sixteen characters. Another library lays a string out otherwise, and Ada would then
   declare an object which is no string. That is found here, when the wrapper is compiled, as the layout of every
   other record is (until 2026-11-28 it was the one layout which nothing checked). Defining
   SWIG_ADA_NO_LAYOUT_CHECKS leaves the check out. */

#if !defined (SWIG_ADA_NO_LAYOUT_CHECKS) && __cplusplus >= 201103L
struct swig_ada_std_string_layout { void* data;  size_t length;  char buffer [16]; };

static_assert (   sizeof  (std::string) == sizeof  (swig_ada_std_string_layout)
               && alignof (std::string) == alignof (swig_ada_std_string_layout),
               "swig4ada: the Ada record 'swig.std_Strings.std_String' has not the layout of 'std::string' on this machine.");
#endif

extern "C" {

SWIG_ADA_STRING_SHARED std::string  swig_ada_std_string_construct ()                         { return std::string ();           }
SWIG_ADA_STRING_SHARED std::string  swig_ada_std_string_construct_from_chars (const char* s) { return std::string (s ? s : ""); }

SWIG_ADA_STRING_SHARED const char*  swig_ada_std_string_c_str    (const std::string* s)          { return s->c_str ();    }
SWIG_ADA_STRING_SHARED size_t       swig_ada_std_string_length   (const std::string* s)          { return s->length ();   }
SWIG_ADA_STRING_SHARED void         swig_ada_std_string_assign   (std::string* s, const char* v) { s->assign (v ? v : ""); }
SWIG_ADA_STRING_SHARED void         swig_ada_std_string_destruct (std::string* s)                { typedef std::string T;   s->~T (); }

/* A string of as many characters as are counted, a nul among them too (2026-12-26): a string is its characters
   and their number, so what a string of Ada holds is given whole by these, where the two above end at a nul. */

SWIG_ADA_STRING_SHARED std::string  swig_ada_std_string_construct_counted (const char* s, size_t n)             { return n ? std::string (s, n) : std::string (); }
SWIG_ADA_STRING_SHARED void         swig_ada_std_string_assign_counted (std::string* s, const char* v, size_t n) { if (n) s->assign (v, n); else s->clear (); }

}
%}
