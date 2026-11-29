/* A binding to RE2, from its own headers: a regular expression which is compiled once and can be neither copied
   nor moved, its options, a set of expressions, and the views of strings which all of them take. */

%module re2

%include <std_string.i>
%include <std_string_view.i>
%include <std_vector.i>
%include <std_map.i>
%include <std_pair.i>

%{
#include <re2/re2.h>
#include <re2/set.h>
%}

//  What RE2 takes from Abseil, which the tool is not given: its view of a string is that of the standard library,
//  and the flag which a thing is done once by is declared for its shape, as an expression holds three.
//
namespace absl
{
   using std::string_view;

   class once_flag
   {
   public:
      once_flag ();
      once_flag (const once_flag&) = delete;
   private:
      unsigned control_;
   };
}

namespace re2 { class Regexp; }

//  The types of the standard library which the classes of RE2 hold, or give: the numbers of the expressions of a set
//  which match, the groups of an expression by their names and by their numbers, and the expressions of a set, which
//  the set names by a typedef of its own.
//
%template (int_Vector)      std::vector<int>;
%template (named_Groups)    std::map<std::string, int>;
%template (group_Names)     std::map<int, std::string>;
%template (set_Element)     std::pair<std::string, re2::Regexp*>;
%template (set_Elements)    std::vector<std::pair<std::string, re2::Regexp*> >;

//  An argument which a match fills is made from a pointer by a constructor template, of which C++ chooses the
//  instance by the type that is pointed to. Ada names the two which its tester uses.
//
%extend re2::RE2::Arg
{
   Arg (int*         to)   { return new re2::RE2::Arg (to); }
   Arg (std::string* to)   { return new re2::RE2::Arg (to); }
}

%include <re2/re2.h>
%include <re2/set.h>
