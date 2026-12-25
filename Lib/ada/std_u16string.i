/* -----------------------------------------------------------------------------
 * std_u16string.i
 *
 * std::u16string and std::u32string for Ada: the strings of UTF-16 and of UTF-32.
 *
 * Each is an instance of 'std::basic_string', and is declared as one, so that it is known by that name too: a library
 * may derive a class from 'std::basic_string<char16_t>' (the string of Poppler), which then has the layout of its
 * base, and the types which it has from it ('size_type', 'value_type').
 * ----------------------------------------------------------------------------- */

%{
#include <string>
%}

// Each is a string of wide characters of the standard library: with '-thicken' a subprogram which takes or returns
// one has a form which takes and returns a 'Wide_String' or a 'Wide_Wide_String'.
%feature ("ada:wide_string") std::basic_string<char16_t>;
%feature ("ada:wide_string") std::basic_string<char32_t>;

namespace std {

    template <class Character> class basic_string;

    %define %swig_ada_basic_string(Character)
    template <> class basic_string<Character> {
      public:
        typedef size_t     size_type;
        typedef Character  value_type;

        // The data members are those of the GNU libstdc++ implementation, so that the Ada record has the layout
        // of the C++ object: a pointer to the characters, their number, and sixteen bytes which hold a short
        // string or the capacity of a long one.
        void*   impl_M_dataplus__M_p;
        size_t  impl_M_string_length;
        size_t  impl_M_local_buf[2];

        basic_string();
        basic_string(const Character* s);
        basic_string(const basic_string& other);

        // As many characters as are counted, a nul among them too: a string is its characters and their number.
        // With '-thicken' the form of a subprogram makes its string of all that a string of Ada holds by this one,
        // and reads one by 'c_str' and 'size'.
        basic_string(const Character* s, size_t n);
        ~basic_string();

        // The types are named themselves, as a typedef nested in the class is not resolved.
        size_t size() const;
        size_t length() const;
        bool empty() const;
        void clear();
        const Character* c_str() const;

        // The characters up to a nul become those of the string, as 'assign' of 'swig.std_Strings' has it.
        void assign(const Character* s);

        // And as many as are counted: with '-thicken' a variable or a member which is such a string is set by it.
        void assign(const Character* s, size_t n);
    };
    %enddef

    %swig_ada_basic_string(char16_t)
    %swig_ada_basic_string(char32_t)

    %template (u16string) basic_string<char16_t>;
    %template (u32string) basic_string<char32_t>;

    typedef basic_string<char16_t> u16string;
    typedef basic_string<char32_t> u32string;
}
