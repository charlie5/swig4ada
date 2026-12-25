/* -----------------------------------------------------------------------------
 * std_wstring.i
 *
 * std::wstring for Ada.
 * ----------------------------------------------------------------------------- */

%{
#include <string>
%}

// The class is a string of wide characters of the standard library: with '-thicken' a subprogram which takes or
// returns one has a form which takes and returns a 'Wide_String'.
%feature ("ada:wide_string") std::wstring;

namespace std {

    class wstring {
      public:
        // The data members are those of the GNU libstdc++ implementation, so that
        // the Ada record has the layout of the C++ object.
        void*        impl_M_dataplus__M_p;
        size_t       impl_M_string_length;
        wchar_t      impl_M_local_buf[4];

        wstring();
        wstring(const wchar_t* s);
        wstring(const wstring& other);

        // As many characters as are counted, a nul among them too: a string is its characters and their number.
        // With '-thicken' the form of a subprogram makes its string of all that a string of Ada holds by this one,
        // and reads one by 'c_str' and 'size'.
        wstring(const wchar_t* s, size_t n);
        ~wstring();

        // The types are named themselves, as a typedef nested in the class is not resolved.
        size_t size() const;
        size_t length() const;
        bool empty() const;
        void clear();
        const wchar_t* c_str() const;

        // The characters up to a nul become those of the string, as 'assign' of 'swig.std_Strings' has it.
        void assign(const wchar_t* s);

        // And as many as are counted: with '-thicken' a variable or a member which is such a string is set by it.
        void assign(const wchar_t* s, size_t n);
    };
}
