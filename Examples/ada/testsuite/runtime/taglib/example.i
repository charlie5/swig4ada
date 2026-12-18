/* A binding to TagLib, from all of its headers: a hierarchy of files and tags, one class of each for every format
   of sound which it reads, behind a handle which is a value. */

%module taglib

%include <std_string.i>
%include <std_wstring.i>
%include <std_pair.i>
%include <sys_types.i>     // 'off_t', which the offsets of a file are of ('using offset_t = off_t;').

%{
#include <taglib/taglib.h>
#include <taglib/tbytevector.h>
#include <taglib/tstring.h>
#include <taglib/tlist.h>
#include <taglib/tmap.h>
#include <taglib/tbytevectorlist.h>
#include <taglib/tstringlist.h>
#include <taglib/tvariant.h>
#include <taglib/tpropertymap.h>
#include <taglib/tiostream.h>
#include <taglib/tag.h>
#include <taglib/audioproperties.h>
#include <taglib/tfile.h>
#include <taglib/fileref.h>
#include <taglib/rifffile.h>
#include <taglib/id3v2.h>
#include <taglib/id3v2frame.h>
#include <taglib/id3v2header.h>
#include <taglib/id3v2framefactory.h>
#include <taglib/id3v2tag.h>
#include <taglib/aiffproperties.h>
#include <taglib/aifffile.h>
#include <taglib/apeproperties.h>
#include <taglib/apefile.h>
#include <taglib/apefooter.h>
#include <taglib/apeitem.h>
#include <taglib/apetag.h>
#include <taglib/tpicturetype.h>
#include <taglib/asfpicture.h>
#include <taglib/asfattribute.h>
#include <taglib/asfproperties.h>
#include <taglib/asftag.h>
#include <taglib/asffile.h>
#include <taglib/attachedpictureframe.h>
#include <taglib/chapterframe.h>
#include <taglib/commentsframe.h>
#include <taglib/dsdiffdiintag.h>
#include <taglib/dsdiffproperties.h>
#include <taglib/dsdifffile.h>
#include <taglib/dsfproperties.h>
#include <taglib/dsffile.h>
#include <taglib/eventtimingcodesframe.h>
#include <taglib/flacmetadatablock.h>
#include <taglib/flacpicture.h>
#include <taglib/flacproperties.h>
#include <taglib/flacfile.h>
#include <taglib/generalencapsulatedobjectframe.h>
#include <taglib/id3v1genres.h>
#include <taglib/id3v1tag.h>
#include <taglib/id3v2extendedheader.h>
#include <taglib/id3v2footer.h>
#include <taglib/id3v2synchdata.h>
#include <taglib/infotag.h>
#include <taglib/modfilebase.h>
#include <taglib/modtag.h>
#include <taglib/itproperties.h>
#include <taglib/itfile.h>
#include <taglib/matroskaattachedfile.h>
#include <taglib/matroskawritestyle.h>
#include <taglib/matroskaelement.h>
#include <taglib/matroskaattachments.h>
#include <taglib/matroskachapter.h>
#include <taglib/matroskachapteredition.h>
#include <taglib/matroskachapters.h>
#include <taglib/matroskaproperties.h>
#include <taglib/matroskafile.h>
#include <taglib/matroskasimpletag.h>
#include <taglib/matroskatag.h>
#include <taglib/modproperties.h>
#include <taglib/modfile.h>
#include <taglib/mp4atom.h>
#include <taglib/mp4chapter.h>
#include <taglib/mp4chapterholder.h>
#include <taglib/mp4coverart.h>
#include <taglib/mp4stem.h>
#include <taglib/mp4item.h>
#include <taglib/mp4tag.h>
#include <taglib/mp4properties.h>
#include <taglib/mp4file.h>
#include <taglib/mp4itemfactory.h>
#include <taglib/mp4nerochapterlist.h>
#include <taglib/mp4qtchapterlist.h>
#include <taglib/mpcproperties.h>
#include <taglib/mpcfile.h>
#include <taglib/mpegheader.h>
#include <taglib/mpegproperties.h>
#include <taglib/mpegfile.h>
#include <taglib/oggfile.h>
#include <taglib/xiphcomment.h>
#include <taglib/oggflacfile.h>
#include <taglib/oggpage.h>
#include <taglib/oggpageheader.h>
#include <taglib/opusproperties.h>
#include <taglib/opusfile.h>
#include <taglib/ownershipframe.h>
#include <taglib/podcastframe.h>
#include <taglib/popularimeterframe.h>
#include <taglib/privateframe.h>
#include <taglib/relativevolumeframe.h>
#include <taglib/s3mproperties.h>
#include <taglib/s3mfile.h>
#include <taglib/shortenproperties.h>
#include <taglib/shortentag.h>
#include <taglib/shortenfile.h>
#include <taglib/speexproperties.h>
#include <taglib/speexfile.h>
#include <taglib/synchronizedlyricsframe.h>
#include <taglib/tableofcontentsframe.h>
#include <taglib/tbytevectorstream.h>
#include <taglib/tdebuglistener.h>
#include <taglib/textidentificationframe.h>
#include <taglib/tfilestream.h>
#include <taglib/trueaudioproperties.h>
#include <taglib/trueaudiofile.h>
#include <taglib/tversionnumber.h>
#include <taglib/uniquefileidentifierframe.h>
#include <taglib/unknownframe.h>
#include <taglib/unsynchronizedlyricsframe.h>
#include <taglib/urllinkframe.h>
#include <taglib/vorbisproperties.h>
#include <taglib/vorbisfile.h>
#include <taglib/wavproperties.h>
#include <taglib/wavfile.h>
#include <taglib/wavpackproperties.h>
#include <taglib/wavpackfile.h>
#include <taglib/xingheader.h>
#include <taglib/xmproperties.h>
#include <taglib/xmfile.h>
#include "example.h"
%}

//  A list sorts and searches its elements, which only some classes of the library can be: the functions which do
//  so are left out of a list of the others, as C++ has none of them for it.
//
%define not_ordered(ELEMENT...)
%ignore TagLib::List<ELEMENT >::sort;
%ignore TagLib::List<ELEMENT >::sortedInsert;
%enddef

%define not_compared(ELEMENT...)
not_ordered(ELEMENT)
%ignore TagLib::List<ELEMENT >::find;
%ignore TagLib::List<ELEMENT >::cfind;
%ignore TagLib::List<ELEMENT >::contains;
%ignore TagLib::List<ELEMENT >::operator==;
%ignore TagLib::List<ELEMENT >::operator!=;
%enddef

not_ordered(TagLib::Variant)
not_ordered(TagLib::VariantMap)
not_ordered(TagLib::MP4::CoverArt)
not_ordered(TagLib::MP4::Chapter)
not_compared(TagLib::MP4::AtomData)
not_compared(TagLib::ASF::Attribute)
not_compared(TagLib::Matroska::SimpleTag)
not_compared(TagLib::Matroska::AttachedFile)
not_compared(TagLib::Matroska::Chapter)
not_compared(TagLib::Matroska::Chapter::Display)
not_compared(TagLib::Matroska::ChapterEdition)
not_compared(TagLib::ID3v2::EventTimingCodesFrame::SynchedEvent)
not_compared(TagLib::ID3v2::SynchronizedLyricsFrame::SynchedText)

#define TAGLIB_EXPORT
#define TAGLIB_MSVC_SUPPRESS_WARNING_NEEDS_TO_HAVE_DLL_INTERFACE

%include <taglib/taglib.h>
%include <taglib/tbytevector.h>
%include <taglib/tstring.h>
%include <taglib/tlist.h>
%include <taglib/tmap.h>

%template (StringList_base) TagLib::List<TagLib::String>;
%template (ByteVectorList_base) TagLib::List<TagLib::ByteVector>;

%include <taglib/tbytevectorlist.h>
%include <taglib/tstringlist.h>
namespace TagLib { class Variant; }

%template (VariantMap) TagLib::Map<TagLib::String, TagLib::Variant>;     // Ahead of the header which has a name for each, so that the name is that of the class alone.
%template (VariantList) TagLib::List<TagLib::Variant>;

%include <taglib/tvariant.h>
%template (SimplePropertyMap) TagLib::Map<TagLib::String, TagLib::StringList>;

%include <taglib/tpropertymap.h>
%include <taglib/tiostream.h>
%template (VariantMapList) TagLib::List<TagLib::VariantMap>;

%include <taglib/tag.h>
%include <taglib/audioproperties.h>
%include <taglib/tfile.h>
%include <taglib/fileref.h>


//  The rest of the library, in the order in which the compiler finishes its headers: the files, the tags and the
//  properties of each format, and the frames of a tag of ID3.
//
//  The classes which an instance is made of ahead of the header that defines them: an instance is named ahead of the
//  header which has a name for it, so that the name is that of the class alone.
//
namespace TagLib {
  namespace ID3v2    { class Frame; }
  namespace APE      { class Item; }
  namespace ASF      { class Attribute; }
  namespace FLAC     { class Picture; }
  namespace Ogg      { class Page; }
  namespace MP4      { class Item;   class Atom;   struct AtomData;   class Chapter;   class CoverArt; }
  namespace Matroska { class Element;   class SimpleTag;   class AttachedFile;   class Chapter;   class ChapterEdition; }
}

%include <taglib/rifffile.h>
%include <taglib/id3v2.h>
%include <taglib/id3v2frame.h>
%include <taglib/id3v2header.h>

%template (Header_and_Flag) std::pair<TagLib::ID3v2::Frame::Header *, bool>;
%include <taglib/id3v2framefactory.h>

%template (FrameList) TagLib::List<TagLib::ID3v2::Frame *>;
%template (FrameListMap) TagLib::Map<TagLib::ByteVector, TagLib::List<TagLib::ID3v2::Frame *> >;
%include <taglib/id3v2tag.h>
%include <taglib/aiffproperties.h>
%include <taglib/aifffile.h>
%include <taglib/apeproperties.h>
%include <taglib/apefile.h>
%include <taglib/apefooter.h>
%include <taglib/apeitem.h>

%template (ItemListMap) TagLib::Map<const TagLib::String, TagLib::APE::Item>;
%include <taglib/apetag.h>
%include <taglib/tpicturetype.h>
%include <taglib/asfpicture.h>
%include <taglib/asfattribute.h>
%include <taglib/asfproperties.h>

%template (AttributeList) TagLib::List<TagLib::ASF::Attribute>;
%template (AttributeListMap) TagLib::Map<TagLib::String, TagLib::List<TagLib::ASF::Attribute> >;
%include <taglib/asftag.h>
%include <taglib/asffile.h>
%include <taglib/attachedpictureframe.h>
%include <taglib/chapterframe.h>
%include <taglib/commentsframe.h>
%include <taglib/dsdiffdiintag.h>
%include <taglib/dsdiffproperties.h>
%include <taglib/dsdifffile.h>
%include <taglib/dsfproperties.h>
%include <taglib/dsffile.h>
%include <taglib/eventtimingcodesframe.h>
%template (SynchedEventList) TagLib::List<TagLib::ID3v2::EventTimingCodesFrame::SynchedEvent>;

%include <taglib/flacmetadatablock.h>
%include <taglib/flacpicture.h>
%include <taglib/flacproperties.h>

%template (PicturePointers) TagLib::List<TagLib::FLAC::Picture *>;
%include <taglib/flacfile.h>
%include <taglib/generalencapsulatedobjectframe.h>

%template (GenreMap) TagLib::Map<TagLib::String, int>;
%include <taglib/id3v1genres.h>
%include <taglib/id3v1tag.h>
%include <taglib/id3v2extendedheader.h>
%include <taglib/id3v2footer.h>
%include <taglib/id3v2synchdata.h>

%template (Info_FieldListMap) TagLib::Map<TagLib::ByteVector, TagLib::String>;
%include <taglib/infotag.h>
%include <taglib/modfilebase.h>
%include <taglib/modtag.h>
%include <taglib/itproperties.h>
%include <taglib/itfile.h>
%include <taglib/matroskaattachedfile.h>
%include <taglib/matroskawritestyle.h>

%template (ElementList) TagLib::List<TagLib::Matroska::Element *>;
%include <taglib/matroskaelement.h>

%template (AttachedFileList) TagLib::List<TagLib::Matroska::AttachedFile>;
%include <taglib/matroskaattachments.h>
%include <taglib/matroskachapter.h>
%template (DisplayList) TagLib::List<TagLib::Matroska::Chapter::Display>;


%template (Matroska_ChapterList) TagLib::List<TagLib::Matroska::Chapter>;
%include <taglib/matroskachapteredition.h>

%template (ChapterEditionList) TagLib::List<TagLib::Matroska::ChapterEdition>;
%include <taglib/matroskachapters.h>
%include <taglib/matroskaproperties.h>
%include <taglib/matroskafile.h>
%include <taglib/matroskasimpletag.h>

%template (SimpleTagsList) TagLib::List<TagLib::Matroska::SimpleTag>;
%include <taglib/matroskatag.h>
%include <taglib/modproperties.h>
%include <taglib/modfile.h>

%template (AtomList) TagLib::List<TagLib::MP4::Atom *>;
%template (AtomDataList) TagLib::List<TagLib::MP4::AtomData>;
%include <taglib/mp4atom.h>

%template (ChapterList) TagLib::List<TagLib::MP4::Chapter>;
%include <taglib/mp4chapter.h>
%include <taglib/mp4chapterholder.h>

%template (CoverArtList) TagLib::List<TagLib::MP4::CoverArt>;
%include <taglib/mp4coverart.h>
%include <taglib/mp4stem.h>

%template (ItemMap) TagLib::Map<TagLib::String, TagLib::MP4::Item>;
%include <taglib/mp4item.h>
%include <taglib/mp4tag.h>
%include <taglib/mp4properties.h>
%include <taglib/mp4file.h>

%template (Named_Item) std::pair<TagLib::String, TagLib::MP4::Item>;
%template (Keyed_Item) std::pair<TagLib::ByteVector, TagLib::MP4::Item>;
%template (Named_Strings) std::pair<TagLib::String, TagLib::StringList>;
%include <taglib/mp4itemfactory.h>
%include <taglib/mp4nerochapterlist.h>
%include <taglib/mp4qtchapterlist.h>
%include <taglib/mpcproperties.h>
%include <taglib/mpcfile.h>
%include <taglib/mpegheader.h>
%include <taglib/mpegproperties.h>
%include <taglib/mpegfile.h>
%include <taglib/oggfile.h>
%include <taglib/xiphcomment.h>
%include <taglib/oggflacfile.h>

%template (PageList) TagLib::List<TagLib::Ogg::Page *>;
%include <taglib/oggpage.h>

%template (IntList) TagLib::List<int>;
%include <taglib/oggpageheader.h>
%include <taglib/opusproperties.h>
%include <taglib/opusfile.h>
%include <taglib/ownershipframe.h>
%include <taglib/podcastframe.h>
%include <taglib/popularimeterframe.h>
%include <taglib/privateframe.h>
%include <taglib/relativevolumeframe.h>
%template (ChannelTypeList) TagLib::List<TagLib::ID3v2::RelativeVolumeFrame::ChannelType>;

%include <taglib/s3mproperties.h>
%include <taglib/s3mfile.h>
%include <taglib/shortenproperties.h>
%include <taglib/shortentag.h>
%include <taglib/shortenfile.h>
%include <taglib/speexproperties.h>
%include <taglib/speexfile.h>
%include <taglib/synchronizedlyricsframe.h>
%template (SynchedTextList) TagLib::List<TagLib::ID3v2::SynchronizedLyricsFrame::SynchedText>;

%include <taglib/tableofcontentsframe.h>
%include <taglib/tbytevectorstream.h>
%include <taglib/tdebuglistener.h>

%template (KeyConversionMap) TagLib::Map<TagLib::String, TagLib::String>;
%include <taglib/textidentificationframe.h>
%include <taglib/tfilestream.h>
%include <taglib/trueaudioproperties.h>
%include <taglib/trueaudiofile.h>
%include <taglib/tversionnumber.h>
%include <taglib/uniquefileidentifierframe.h>
%include <taglib/unknownframe.h>
%include <taglib/unsynchronizedlyricsframe.h>
%include <taglib/urllinkframe.h>
%include <taglib/vorbisproperties.h>
%include <taglib/vorbisfile.h>
%include <taglib/wavproperties.h>
%include <taglib/wavfile.h>
%include <taglib/wavpackproperties.h>
%include <taglib/wavpackfile.h>
%include <taglib/xingheader.h>
%include <taglib/xmproperties.h>
%include <taglib/xmfile.h>

%include "example.h"
