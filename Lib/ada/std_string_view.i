/* -----------------------------------------------------------------------------
 * std_string_view.i
 *
 * std::string_view for Ada (C++17).
 *
 * A view is a plain record: the pointer to its characters and their number. It
 * owns nothing, so it is copied, passed and returned as a structure of C is, and
 * needs no destructing. The characters are those of the string which it was made
 * of, and must outlast it; they need end with no nul.
 * ----------------------------------------------------------------------------- */

%{
#include <string_view>
%}

// The class is the view of a string of the standard library: with '-thicken' a subprogram which takes or returns
// one has a form which takes and returns a 'String', of as many characters as the view counts.
%feature ("ada:string_view") std::string_view;

namespace std {

    class string_view {
      public:
        // The data members are those of the GNU libstdc++ implementation, so that
        // the Ada record has the layout of the C++ object: the length is the first.
        size_t       impl_M_len;
        const char*  impl_M_str;

        // Neither a copy constructor nor a destructor is declared: those of a view
        // are trivial, and declaring one here would have it bound as a class which
        // C++ constructs.

        string_view();
        string_view(const char* s);                   // Of a string which ends with a nul.
        string_view(const char* s, size_t count);

        // The types are named themselves, as a typedef nested in the class is not resolved.
        size_t size() const;
        size_t length() const;
        bool empty() const;
        const char* data() const;                     // Which need end with no nul.
    };
}
