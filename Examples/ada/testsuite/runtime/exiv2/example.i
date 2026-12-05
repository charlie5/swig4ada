/* A binding to Exiv2, from its own headers: a library of C++ which reads and writes what an image says of itself. Its
   classes are derived from one another, some inherit the constructors of their base, its objects are owned by
   'std::unique_ptr', its values are assigned by overloaded operators, and its errors are exceptions. */

%module exiv2

%include <std_string.i>
%include <std_vector.i>
%include <stdint.i>
%include <std_unique_ptr.i>
%include <std_pair.i>
%include <std_except.i>          // 'std::exception', which the error of the library is derived from.

%{
#include <exiv2/exiv2.hpp>
%}

/* An exception of the library does not leave a wrapper: it is recorded, and 'swig.Exceptions' tells of it. */

%exception {
  try { $action }
  catch (const std::exception& the_error) { SWIG_exception (SWIG_RuntimeError, the_error.what ()); }
}

/* The macros by which the headers mark what the library exports, which are nothing to SWIG. */

#define EXIV2API
#define EXIV2LIB_DEPRECATED
#define EXIV2LIB_DEPRECATED_EXPORT

/* The objects which the library gives away are owned by a 'std::unique_ptr', which is named for each class ahead of
   the functions which return one. */

/* The fractions of the library are instances of a template of the standard library, which a header names by typedefs.
   They are named here, by the names of those typedefs: a function which takes or returns one is otherwise left out. */

%template (Rational)   std::pair<int32_t, int32_t>;
%template (URational)  std::pair<uint32_t, uint32_t>;

%unique_ptr (Exiv2::Image);
%unique_ptr (Exiv2::Value);
%unique_ptr (Exiv2::BasicIo);

namespace Exiv2 { class Image;   class Value;   class BasicIo; }

%template (Image_owner)    std::unique_ptr<Exiv2::Image>;
%template (Value_owner)    std::unique_ptr<Exiv2::Value>;
%template (BasicIo_owner)  std::unique_ptr<Exiv2::BasicIo>;

/* An operator is bound by the name which it is given. */

%rename (assign)   *::operator=;
%rename (element)  *::operator[];
%rename (same)     *::operator==;

/* The headers, each by name, and each after those whose types it uses. */

%include <exiv2/exv_conf.h>
%include <exiv2/config.h>
%include <exiv2/slice.hpp>
%include <exiv2/types.hpp>
%include <exiv2/error.hpp>
%include <exiv2/basicio.hpp>
%include <exiv2/value.hpp>
%include <exiv2/metadatum.hpp>
%include <exiv2/tags.hpp>
%include <exiv2/exif.hpp>
%include <exiv2/datasets.hpp>
%include <exiv2/iptc.hpp>
%include <exiv2/properties.hpp>
%include <exiv2/xmp_exiv2.hpp>
%include <exiv2/image_types.hpp>
%include <exiv2/image.hpp>
%include <exiv2/version.hpp>
