/* A module with a 'std::string', whose layout the wrapper asserts: the suite compiles its wrapper with a string of
   another layout (that which GNU libstdc++ had before C++11), which the assertion must refuse. */

%module wrong_string

%include <std_string.i>

%inline %{
inline std::string same (std::string text)   { return text; }
%}
