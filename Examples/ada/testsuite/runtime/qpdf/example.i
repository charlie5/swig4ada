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
#include <qpdf/DLL.h>
#include <qpdf/Buffer.hh>
#include <qpdf/Types.h>
#include <qpdf/InputSource.hh>
#include <qpdf/BufferInputSource.hh>
#include <qpdf/ClosedFileInputSource.hh>
#include <qpdf/Constants.h>
#include <qpdf/FileInputSource.hh>
#include <qpdf/QUtil.hh>
#include <qpdf/qpdflogger-c.h>
#include <qpdf/PDFVersion.hh>
#include <qpdf/QPDFExc.hh>
#include <qpdf/QPDFObjGen.hh>
#include <qpdf/JSON.hh>
#include <qpdf/ObjectHandle.hh>
#include <qpdf/QPDFTokenizer.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/Pipeline.hh>
#include <qpdf/QPDFStreamFilter.hh>
#include <qpdf/Pl_Buffer.hh>
#include <qpdf/QPDFXRefEntry.hh>
#include <qpdf/QPDFWriter.hh>
#include <qpdf/QPDF.hh>
#include <qpdf/qpdf-c.h>
#include <qpdf/global.hh>
#include <qpdf/Pl_Concatenate.hh>
#include <qpdf/Pl_Count.hh>
#include <qpdf/Pl_DCT.hh>
#include <qpdf/Pl_Discard.hh>
#include <qpdf/QPDFLogger.hh>
#include <qpdf/Pl_Flate.hh>
#include <qpdf/Pl_Function.hh>
#include <qpdf/Pl_OStream.hh>
#include <qpdf/Pl_QPDFTokenizer.hh>
#include <qpdf/Pl_RunLength.hh>
#include <qpdf/Pl_StdioFile.hh>
#include <qpdf/Pl_String.hh>
#include <qpdf/PointerHolder.hh>
#include <qpdf/QIntC.hh>
#include <qpdf/QPDFDocumentHelper.hh>
#include <qpdf/QPDFObjectHelper.hh>
#include <qpdf/QPDFAnnotationObjectHelper.hh>
#include <qpdf/QPDFFormFieldObjectHelper.hh>
#include <qpdf/QPDFMatrix.hh>
#include <qpdf/QPDFPageObjectHelper.hh>
#include <qpdf/QPDFAcroFormDocumentHelper.hh>
#include <qpdf/QPDFCryptoImpl.hh>
#include <qpdf/QPDFCryptoProvider.hh>
#include <qpdf/QPDFEFStreamObjectHelper.hh>
#include <qpdf/QPDFFileSpecObjectHelper.hh>
#include <qpdf/QPDFNameTreeObjectHelper.hh>
#include <qpdf/QPDFEmbeddedFileDocumentHelper.hh>
#include <qpdf/qpdfjob-c.h>
#include <qpdf/QPDFOutlineObjectHelper.hh>
#include <qpdf/QPDFJob.hh>
#include <qpdf/QPDFNumberTreeObjectHelper.hh>
#include <qpdf/QPDFOutlineDocumentHelper.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFPageLabelDocumentHelper.hh>
#include <qpdf/QPDFSystemError.hh>
#include <qpdf/QPDFUsage.hh>
#include <qpdf/QTC.hh>
#include <qpdf/RandomDataProvider.hh>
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

%ignore QPDFJob::Config::jsonOutput ();     // Declared within its class by a file which 'QPDFJob.hh' includes there.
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

%rename ("$ignore", regextarget=1, fullname=1) "^JSON::JSON_[a-z]+::write$";     // Of the private structures of a value of JSON.

%ignore QPDFJob::EncConfig::file;
%ignore QPDFJob::GlobalConfig::GlobalConfig;
%ignore QUtil::pdf_time_to_iso8601;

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
%include <qpdf/Buffer.hh>
%include <qpdf/Types.h>
%include <qpdf/InputSource.hh>
%include <qpdf/BufferInputSource.hh>
%include <qpdf/ClosedFileInputSource.hh>
%include <qpdf/Constants.h>
%include <qpdf/FileInputSource.hh>
%include <qpdf/QUtil.hh>
%include <qpdf/qpdflogger-c.h>
%include <qpdf/PDFVersion.hh>
%include <qpdf/QPDFExc.hh>
%include <qpdf/QPDFObjGen.hh>
%include <qpdf/JSON.hh>
%include <qpdf/ObjectHandle.hh>
%include <qpdf/QPDFTokenizer.hh>
%include <qpdf/QPDFObjectHandle.hh>
%include <qpdf/Pipeline.hh>
%include <qpdf/QPDFStreamFilter.hh>
%include <qpdf/Pl_Buffer.hh>
%include <qpdf/QPDFXRefEntry.hh>

%template (Reporter_shared)  std::shared_ptr<QPDFWriter::ProgressReporter>;

%include <qpdf/QPDFWriter.hh>
%include <qpdf/QPDF.hh>
%include <qpdf/qpdf-c.h>
%include <qpdf/global.hh>
%include <qpdf/Pl_Concatenate.hh>
%include <qpdf/Pl_Count.hh>
%include <qpdf/Pl_DCT.hh>
%include <qpdf/Pl_Discard.hh>
%include <qpdf/QPDFLogger.hh>
%include <qpdf/Pl_Flate.hh>
%include <qpdf/Pl_Function.hh>
%include <qpdf/Pl_OStream.hh>
%include <qpdf/Pl_QPDFTokenizer.hh>
%include <qpdf/Pl_RunLength.hh>
%include <qpdf/Pl_StdioFile.hh>
%include <qpdf/Pl_String.hh>
%include <qpdf/PointerHolder.hh>
%include <qpdf/QIntC.hh>
%include <qpdf/QPDFDocumentHelper.hh>
%include <qpdf/QPDFObjectHelper.hh>
%include <qpdf/QPDFAnnotationObjectHelper.hh>
%include <qpdf/QPDFFormFieldObjectHelper.hh>
%include <qpdf/QPDFMatrix.hh>
%include <qpdf/QPDFPageObjectHelper.hh>
%include <qpdf/QPDFAcroFormDocumentHelper.hh>
%include <qpdf/QPDFCryptoImpl.hh>
%include <qpdf/QPDFCryptoProvider.hh>
%include <qpdf/QPDFEFStreamObjectHelper.hh>
%include <qpdf/QPDFFileSpecObjectHelper.hh>
%include <qpdf/QPDFNameTreeObjectHelper.hh>
%include <qpdf/QPDFEmbeddedFileDocumentHelper.hh>
%include <qpdf/qpdfjob-c.h>
%include <qpdf/QPDFOutlineObjectHelper.hh>
%include <qpdf/QPDFJob.hh>
%include <qpdf/QPDFNumberTreeObjectHelper.hh>
%include <qpdf/QPDFOutlineDocumentHelper.hh>
%include <qpdf/QPDFPageDocumentHelper.hh>
%include <qpdf/QPDFPageLabelDocumentHelper.hh>
%include <qpdf/QPDFSystemError.hh>
%include <qpdf/QPDFUsage.hh>
%include <qpdf/QTC.hh>
%include <qpdf/RandomDataProvider.hh>
