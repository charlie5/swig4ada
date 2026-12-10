%module podofo

//  A binding to PoDoFo 1.1, made from all of its headers but one: a library of C++ which makes, reads and changes PDF
//  documents. Its classes are derived from one another, with static members of their own class; its enumerations name
//  the operators of a page, which differ by case alone; what it returns may be absent ('nullable'); and its errors are exceptions.

%include <std_string.i>
%include <std_string_view.i>
%include <std_vector.i>
%include <std_shared_ptr.i>
%include <stdint.i>
%include <std_except.i>

%{
#include <podofo/podofo.h>
#include <podofo/main/PdfEncryptSession.h>
#include <podofo/main/PdfFontCIDCFF.h>
#include <podofo/main/PdfFontObject.h>
#include <podofo/optional/PdfConvert.h>
#include <podofo/optional/PdfUtils.h>
using namespace PoDoFo;
%}

//  An exception of the library does not leave a wrapper: it is recorded, and 'swig.Exceptions' tells of it.
//
%exception {
  try { $action }
  catch (const std::exception& the_error) { SWIG_exception (SWIG_RuntimeError, the_error.what ()); }
}

//  What the headers declare and the library keeps to itself, which a program cannot link with: the classes which are
//  declared with no mark of what is exported, the constructor of a structure, and a function which a header declares
//  inline and does not define.
//
%ignore PoDoFo::PdfEncryptMD5Base;
%ignore PoDoFo::PdfEncryptRC4;
%ignore PoDoFo::PdfEncryptAESV2;
%ignore PoDoFo::PdfEncryptAESV3;
%ignore PoDoFo::PdfCIDToGIDMap;
%ignore PoDoFo::PdfSignatureBeacons::PdfSignatureBeacons;
%ignore PoDoFo::PdfFont::GetSubsetPrefix;

//  A structure which a member of its own name hides ('struct Data Data;'): C++ takes its name, where the wrapper
//  writes it, for the member. It is left out, with the two operators which give it.
//
%ignore PoDoFo::PdfContent::Data;
%ignore PoDoFo::PdfContent::operator*;
%ignore PoDoFo::PdfContent::operator->;

%include <podofo/auxiliary/basecompat.h>
%include <podofo/auxiliary/podofo_config.h>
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
%include <podofo/auxiliary/span.h>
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
%include <podofo/auxiliary/Corners.h>
%include <podofo/auxiliary/Rect.h>
%include <podofo/auxiliary/nullable.h>

//  The form of 'nullable' for a reference, which the header chooses by 'std::enable_if' and SWIG does not follow:
//  it would take a reference which may be absent for the template itself, whose members and size are others.
//
namespace PoDoFo
{
  template <typename T>
  class nullable<T&> final
  {
  public:
    nullable ();
    nullable (T&   value);
    nullable (T*   value);
    nullable (const nullable&   value) = default;

    T&     value ();
    bool   has_value () const;

  private:
    T*   m_value;
  };
}

%include <podofo/auxiliary/baseincludes.h>
%include <podofo/auxiliary/Version.h>
%include <podofo/main/PdfDeclarations.h>
%include <podofo/main/PdfError.h>
%include <podofo/main/PdfCommon.h>
%include <podofo/main/PdfMath.h>
%include <podofo/main/PdfBaseDataTypes.h>

//  The base which gives a datum its text, a template which each class that is derived from it names itself to.
//
%template (Provider_of_Reference)  PoDoFo::PdfDataProvider<PoDoFo::PdfReference>;
%template (Provider_of_Name)       PoDoFo::PdfDataProvider<PoDoFo::PdfName>;
%template (Provider_of_String)     PoDoFo::PdfDataProvider<PoDoFo::PdfString>;
%template (Provider_of_Container)  PoDoFo::PdfDataProvider<PoDoFo::PdfDataContainer>;
%template (Provider_of_Data)       PoDoFo::PdfDataProvider<PoDoFo::PdfData>;

%include <podofo/main/PdfReference.h>
%include <podofo/main/PdfName.h>
%include <podofo/main/PdfString.h>

//  A string which may be absent, as the library returns it, and a reference to one which may be, as it takes it.
//
%template (nullable_String)      PoDoFo::nullable<PoDoFo::PdfString>;
%template (nullable_String_ref)  PoDoFo::nullable<const PoDoFo::PdfString&>;


%include <podofo/main/PdfVariant.h>
%include <podofo/main/PdfEncrypt.h>
%include <podofo/main/PdfObjectStreamProvider.h>
%include <podofo/main/PdfObjectStream.h>
%include <podofo/main/PdfObject.h>
%include <podofo/main/PdfDataContainer.h>
%include <podofo/main/PdfArray.h>
%include <podofo/main/PdfElement.h>
%include <podofo/main/PdfDictionary.h>
%include <podofo/main/PdfResourceOperations.h>
%include <podofo/main/PdfResources.h>
%include <podofo/main/PdfCanvas.h>
%include <podofo/main/PdfColor.h>
%include <podofo/main/PdfColorSpaceFilter.h>
%include <podofo/main/PdfColorSpace.h>
%include <podofo/main/PdfEncodingCommon.h>
%include <podofo/main/PdfFunctionDefinition.h>
%include <podofo/main/PdfExtGStateDefinition.h>
%include <podofo/main/PdfExtGState.h>
%include <podofo/main/PdfPatternDefinition.h>
%include <podofo/main/PdfPattern.h>
%include <podofo/main/PdfFunction.h>
%include <podofo/main/PdfXObject.h>
%include <podofo/main/PdfData.h>
%include <podofo/main/PdfVariantStack.h>
%include <podofo/main/PdfStatefulEncrypt.h>
%include <podofo/main/PdfTokenizer.h>
%include <podofo/main/PdfPostScriptTokenizer.h>
%include <podofo/main/PdfContentStreamReader.h>
%include <podofo/main/PdfDate.h>
%include <podofo/main/PdfCharCodeMap.h>
%include <podofo/main/PdfCIDToGIDMap.h>
%include <podofo/main/PdfEncodingMap.h>
%include <podofo/main/PdfEncoding.h>
%include <podofo/main/PdfCMapEncoding.h>
%include <podofo/main/PdfPredefinedToUnicodeCMap.h>
%include <podofo/main/PdfEncodingFactory.h>
%include <podofo/main/PdfEncodingMapFactory.h>
%include <podofo/main/PdfDifferenceEncoding.h>
%include <podofo/main/PdfIdentityEncoding.h>
%include <podofo/main/PdfPredefinedEncoding.h>
%include <podofo/main/PdfExtension.h>
%include <podofo/main/PdfCanvasInputDevice.h>
%include <podofo/main/PdfMemoryObjectStream.h>
%include <podofo/main/PdfTrailer.h>
%include <podofo/main/PdfCatalog.h>
%include <podofo/main/PdfIndirectObjectList.h>
%include <podofo/main/PdfAnnotation.h>
%include <podofo/main/PdfAction.h>
%include <podofo/main/PdfAnnotationActionBase.h>
%include <podofo/main/PdfAnnotationWidget.h>
%include <podofo/main/PdfFieldChildrenCollection.h>
%include <podofo/main/PdfField.h>
%include <podofo/main/PdfAcroForm.h>
%include <podofo/main/PdfTextState.h>
%include <podofo/main/PdfFontMetrics.h>
%include <podofo/main/PdfFont.h>
%include <podofo/main/PdfFontConfigWrapper.h>
%include <podofo/main/PdfFontManager.h>
%include <podofo/main/PdfInfo.h>
%include <podofo/main/PdfMetadataStore.h>
%include <podofo/main/PdfXMPPacket.h>
%include <podofo/main/PdfMetadata.h>
%include <podofo/main/PdfAnnotationCollection.h>
%include <podofo/main/PdfContents.h>
%include <podofo/main/PdfPage.h>
%include <podofo/main/PdfPageCollection.h>
%include <podofo/main/PdfNameTree.h>
%include <podofo/main/PdfNameTreeOperations.h>
%include <podofo/main/PdfNameTrees.h>
%include <podofo/main/PdfXObjectForm.h>
%include <podofo/main/PdfImage.h>
%include <podofo/main/PdfOutlines.h>
%include <podofo/main/PdfDocument.h>
%include <podofo/main/PdfMemDocument.h>
%include <podofo/main/PdfSignature.h>
%include <podofo/main/PdfSigner.h>
%include <podofo/main/PdfSignerCms.h>
%include <podofo/main/PdfSigningContext.h>
%include <podofo/main/PdfFileSpec.h>
%include <podofo/main/PdfDestination.h>
%include <podofo/main/PdfAnnotation_Types.h>
%include <podofo/main/PdfTextBox.h>
%include <podofo/main/PdfButton.h>
%include <podofo/main/PdfCheckBox.h>
%include <podofo/main/PdfPushButton.h>
%include <podofo/main/PdfRadioButton.h>
%include <podofo/main/PdfChoiceField.h>
%include <podofo/main/PdfComboBox.h>
%include <podofo/main/PdfListBox.h>
%include <podofo/main/PdfFontCID.h>
%include <podofo/main/PdfFontCIDTrueType.h>
%include <podofo/main/PdfFontMetricsStandard14.h>
%include <podofo/main/PdfFontMetricsFreetype.h>
%include <podofo/main/PdfFontMetricsObject.h>
%include <podofo/main/PdfFontSimple.h>
%include <podofo/main/PdfFontTrueType.h>
%include <podofo/main/PdfFontType1.h>
%include <podofo/main/PdfFontType3.h>
%include <podofo/main/PdfStringStream.h>
%include <podofo/main/PdfPainterTextObject.h>
%include <podofo/main/PdfPainterPath.h>
%include <podofo/main/PdfGraphicsState.h>
%include <podofo/main/PdfContentStreamOperators.h>
%include <podofo/auxiliary/StateStack.h>
%include <podofo/main/PdfPainter.h>
%include <podofo/main/PdfStreamedDocument.h>
%include <podofo/main/PdfXObjectPostScript.h>
%include <podofo/main/PdfEncryptSession.h>
%include <podofo/main/PdfFontCIDCFF.h>
%include <podofo/main/PdfFontObject.h>
%include <podofo/optional/PdfConvert.h>

//  'optional/PdfNames.h' is left out: each of its names is given its value by a literal of the library's own
//  ('static inline const PdfName Contents = "Contents"_n;'), the use of which SWIG's parser does not read.
//
%include <podofo/optional/PdfUtils.h>
