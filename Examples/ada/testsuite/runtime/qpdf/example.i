%module qpdf

//  A binding to qpdf, made from its own headers: a library of C++ which reads, changes and writes PDF documents. An
//  object of a document is a handle, which is passed and returned by value throughout; what the library gives away
//  is in shared pointers; a program derives from its classes to be told of what it reads and writes; and its errors
//  are exceptions.

%include <std_string.i>
%include <std_vector.i>
%include <std_map.i>
%include <std_set.i>
%include <std_shared_ptr.i>
%include <std_function.i>
%include <stdint.i>
%include <std_except.i>

%{
#include <qpdf/QPDF.hh>
#include <qpdf/QPDFWriter.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFPageObjectHelper.hh>
#include <qpdf/Buffer.hh>
#include <qpdf/BufferInputSource.hh>
#include <qpdf/Pl_Buffer.hh>
#include <qpdf/QPDFExc.hh>
%}

//  An exception of the library does not leave a wrapper: it is recorded, and 'swig.Exceptions' tells of it.
//
%exception {
  try { $action }
  catch (const std::exception& the_error) { SWIG_exception (SWIG_RuntimeError, the_error.what ()); }
}


//  Three functions return a class which the headers declare and do not define, so that C++ cannot call them.
//
%ignore QPDFObjectHandle::as_array;
%ignore QPDFObjectHandle::as_dictionary;
%ignore QPDFObjectHandle::as_stream;

//  What the headers declare and the library keeps to itself, which a program cannot link with: the functions of the
//  base class of a handle (its constructors and its member are kept, as they say how a handle is copied and what
//  room it takes), and a few functions and a class of the others.
//
%rename ("$ignore", regextarget=1, fullname=1) "^qpdf::BaseHandle::(?!obj$)[a-z_]+$";

%ignore InputSource::read (std::string& str, size_t count, qpdf_offset_t at = -1);     // With its default, so that each of its forms is ignored.
%ignore InputSource::read (size_t count, qpdf_offset_t at = -1);
%ignore InputSource::read_line;
%ignore InputSource::fastTell;
%ignore InputSource::fastRead;
%ignore InputSource::fastUnread;
%ignore InputSource::loadBuffer;

%ignore QPDF::EncryptionData;
%ignore QPDF::doc;
%ignore QPDF::test_json_validators;
%ignore QPDFObjectHandle::writeJSON (int json_version, JSON::Writer& p, bool dereference_indirect = false) const;

//  The shared pointers and the containers which the library takes and returns, each ahead of the header which
//  names it.
//
class Buffer;
class QPDFObjectHandle;
class QPDFPageObjectHelper;

%template (Buffer_shared)  std::shared_ptr<Buffer>;
%template (Handles)        std::vector<QPDFObjectHandle>;
%template (Page_helpers)   std::vector<QPDFPageObjectHelper>;
%template (Names)          std::set<std::string>;
%template (Progress)       std::function<void (int)>;

%include <qpdf/DLL.h>
%include <qpdf/Types.h>
%include <qpdf/Constants.h>
%include <qpdf/PointerHolder.hh>
%include <qpdf/Buffer.hh>
%include <qpdf/InputSource.hh>
%include <qpdf/BufferInputSource.hh>
%include <qpdf/Pipeline.hh>
%include <qpdf/Pl_Buffer.hh>
%include <qpdf/QPDFObjGen.hh>
%include <qpdf/QPDFExc.hh>
%include <qpdf/QPDFTokenizer.hh>
%include <qpdf/ObjectHandle.hh>
%include <qpdf/QPDFObjectHandle.hh>
%include <qpdf/QPDF.hh>

%template (Reporter_shared)  std::shared_ptr<QPDFWriter::ProgressReporter>;

%include <qpdf/QPDFWriter.hh>
%include <qpdf/QPDFObjectHelper.hh>
%include <qpdf/QPDFDocumentHelper.hh>
%include <qpdf/QPDFPageObjectHelper.hh>
%include <qpdf/QPDFPageDocumentHelper.hh>
