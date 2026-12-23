/* Classes and an enumeration whose name another declaration of their scope hides: each is named with its keyword in
   the wrapper. */

%module hidden_names

%include <std_vector.i>
%include <std_deque.i>
%include <std_map.i>
%include <std_multimap.i>
%include <std_shared_ptr.i>

%{
#include "example.h"
%}

%include "example.h"

// An instance of a template of the library, of a structure whose name a function hides. The code which the library
// file adds to the instance names the structure too.

%template (Points) std::vector<point>;
%template (point_Crowd) Crowd<struct point>;

// Instances of the templates of functions which hide a type of their name.

%template (scale_int)        scale<int>;
%template (scale_double)     scale<double>;
%template (scale_int_double) scale<int, double>;
%template (depth_long)       depth<long>;
%template (grade_int)        grade<int>;
%template (rate_int)         trade::rate<int>;

%extend Works { %template (Piece_int) Piece<int>; }

// Instances of the templates of the library, of a structure which the tool is shown declared alone, and whose name a function
// hides: the code which each library file adds names the instance by '$parentclassname'.

%template (Spots)       std::vector<spot*>;
%template (spot_Deque)  std::deque<spot*>;
%template (spot_Map)    std::map<int, spot*>;
%template (spot_Multi)  std::multimap<int, spot*>;
%template (spot_Shared) std::shared_ptr<spot>;
