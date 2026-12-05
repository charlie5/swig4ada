/* A binding to libxml2, from its own headers, all of them: a large library of C whose documents are trees of structures
   which point to one another and which a program reads and builds, with a path language over them, a reader and a
   writer of streams, a parser which calls functions of the program, tables, and errors which come as a structure. */

%module xml2

%{
#include <libxml/parser.h>
#include <libxml/parserInternals.h>
#include <libxml/xmlautomata.h>
#include <libxml/list.h>
#include <libxml/uri.h>
#include <libxml/xpath.h>
#include <libxml/xpathInternals.h>
#include <libxml/xpointer.h>
#include <libxml/xmlsave.h>
#include <libxml/xmlwriter.h>
#include <libxml/relaxng.h>
#include <libxml/xmlschemas.h>
#include <libxml/xmlschemastypes.h>
#include <libxml/schemasInternals.h>
#include <libxml/schematron.h>
#include <libxml/xmlreader.h>
#include <libxml/HTMLparser.h>
#include <libxml/HTMLtree.h>
#include <libxml/xinclude.h>
#include <libxml/c14n.h>
#include <libxml/catalog.h>
#include <libxml/pattern.h>
#include <libxml/xmlmodule.h>
#include <libxml/chvalid.h>
#include <libxml/xmlunicode.h>
#include <libxml/threads.h>
#include <libxml/debugXML.h>
#include <libxml/xlink.h>
%}

%include <sys_types.i>
%include <limits.i>
%include <file.i>

/* The headers, each by name, and each after those whose types it uses, as the library includes them itself. */

%include <libxml/xmlversion.h>
%include <libxml/xmlexports.h>
%include <libxml/xmlstring.h>
%include <libxml/xmlmemory.h>
%include <libxml/xmlerror.h>
%include <libxml/xmlregexp.h>
%include <libxml/dict.h>
%include <libxml/hash.h>
%include <libxml/list.h>
%include <libxml/xmlautomata.h>

#define XML_TREE_INTERNALS          // Which the library defines where it includes this header itself: without it the header is empty.
%include <libxml/tree.h>
#undef  XML_TREE_INTERNALS

%include <libxml/encoding.h>
%include <libxml/valid.h>
%include <libxml/entities.h>
%include <libxml/xmlIO.h>
%include <libxml/threads.h>
%include <libxml/parser.h>
%include <libxml/SAX2.h>
%include <libxml/chvalid.h>
%include <libxml/parserInternals.h>
%include <libxml/uri.h>
%include <libxml/xpath.h>
%include <libxml/xpathInternals.h>
%include <libxml/xpointer.h>
%include <libxml/xmlsave.h>
%include <libxml/xmlwriter.h>
%include <libxml/relaxng.h>
%include <libxml/xmlschemas.h>
%include <libxml/schemasInternals.h>
%include <libxml/xmlschemastypes.h>
%include <libxml/schematron.h>
%include <libxml/xmlreader.h>
%include <libxml/HTMLparser.h>
%include <libxml/HTMLtree.h>
%include <libxml/xinclude.h>
%include <libxml/c14n.h>
%include <libxml/catalog.h>
%include <libxml/pattern.h>
%include <libxml/xmlmodule.h>
%include <libxml/xmlunicode.h>
%include <libxml/debugXML.h>
%include <libxml/xlink.h>
