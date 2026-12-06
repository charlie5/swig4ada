%module podofo

//  A binding to PoDoFo, made from the headers of its object model, its documents and its pages: a library of C++ which
//  makes, reads and changes PDF documents. Its classes are derived from one another, with static members of their own
//  class; its enumerations name the operators of a page, which differ by case alone; what it returns may be absent
//  ('nullable'); and its errors are exceptions.

%include <std_string.i>
%include <std_string_view.i>
%include <std_vector.i>
%include <std_shared_ptr.i>
%include <stdint.i>
%include <std_except.i>

%{
#include <podofo/podofo.h>
using namespace PoDoFo;
%}

//  An exception of the library does not leave a wrapper: it is recorded, and 'swig.Exceptions' tells of it.
//
%exception {
  try { $action }
  catch (const std::exception& the_error) { SWIG_exception (SWIG_RuntimeError, the_error.what ()); }
}

%include <podofo/auxiliary/basedefs.h>

//  The macros by which the headers mark what the library exports, which are nothing to SWIG.
//
#undef  PODOFO_API
#define PODOFO_API
#undef  PODOFO_EXPORT
#define PODOFO_EXPORT
#undef  PODOFO_IMPORT
#define PODOFO_IMPORT
#undef  PODOFO_DEPRECATED
#define PODOFO_DEPRECATED

%include <podofo/auxiliary/EnumFlags.h>
%include <podofo/auxiliary/StreamDeviceBase.h>
%include <podofo/auxiliary/InputStream.h>
%include <podofo/auxiliary/InputDevice.h>
%include <podofo/auxiliary/OutputStream.h>
%include <podofo/auxiliary/OutputDevice.h>
%include <podofo/auxiliary/basetypes.h>
%include <podofo/auxiliary/StreamDevice.h>

//  A device which writes into a string, which a header names by a typedef of a template; and the shared pointer in
//  which the library takes a device to read from.
//
%template (StringStreamDevice)  PoDoFo::ContainerStreamDevice<std::string>;
%template (Input_shared)        std::shared_ptr<PoDoFo::InputStreamDevice>;

%include <podofo/auxiliary/MathBase.h>
%include <podofo/auxiliary/Vector2.h>
%include <podofo/auxiliary/Matrix.h>
%include <podofo/auxiliary/Rect.h>
%include <podofo/auxiliary/nullable.h>
%include <podofo/auxiliary/Version.h>
%include <podofo/main/PdfDeclarations.h>
%include <podofo/main/PdfError.h>
%include <podofo/main/PdfCommon.h>
%include <podofo/main/PdfReference.h>
%include <podofo/main/PdfDataProvider.h>
%include <podofo/main/PdfName.h>
%include <podofo/main/PdfString.h>

//  A string which may be absent, as the library returns it, and a reference to one which may be, as it takes it.
//
%template (nullable_String)      PoDoFo::nullable<PoDoFo::PdfString>;
%template (nullable_String_ref)  PoDoFo::nullable<const PoDoFo::PdfString&>;

%include <podofo/main/PdfVariant.h>
%include <podofo/main/PdfObject.h>
%include <podofo/main/PdfDataContainer.h>
%include <podofo/main/PdfArray.h>
%include <podofo/main/PdfElement.h>
%include <podofo/main/PdfDictionary.h>
%include <podofo/main/PdfColor.h>
%include <podofo/main/PdfCanvas.h>
%include <podofo/main/PdfTokenizer.h>
%include <podofo/main/PdfPostScriptTokenizer.h>
%include <podofo/main/PdfDate.h>
%include <podofo/main/PdfIndirectObjectList.h>
%include <podofo/main/PdfTrailer.h>
%include <podofo/main/PdfCatalog.h>
%include <podofo/main/PdfInfo.h>
%include <podofo/main/PdfMetadata.h>
%include <podofo/main/PdfPage.h>
%include <podofo/main/PdfPageCollection.h>
%include <podofo/main/PdfDocument.h>
%include <podofo/main/PdfMemDocument.h>
%include <podofo/main/PdfContentStreamOperators.h>
