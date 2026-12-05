%module poppler

//  A binding to the C++ interface of Poppler, made from its own headers.

%include <std_string.i>
%include <std_u16string.i>
%include <std_vector.i>
%include <stdint.i>
%include <sys_types.i>

%{
#include <poppler/cpp/poppler-global.h>
#include <poppler/cpp/poppler-version.h>
#include <poppler/cpp/poppler-rectangle.h>
#include <poppler/cpp/poppler-destination.h>
#include <poppler/cpp/poppler-font.h>
#include <poppler/cpp/poppler-embedded-file.h>
#include <poppler/cpp/poppler-image.h>
#include <poppler/cpp/poppler-page-transition.h>
#include <poppler/cpp/poppler-page.h>
#include <poppler/cpp/poppler-toc.h>
#include <poppler/cpp/poppler-document.h>
#include <poppler/cpp/poppler-page-renderer.h>
%}

//  The macros by which the headers mark what the library exports.
//
#define POPPLER_CPP_EXPORT
#define POPPLER_CPP_LOCAL

//  The vectors which the library takes and returns. That of bytes is named ahead of the header whose typedef names
//  it, and by the name of that typedef.
//
%template (byte_array)  std::vector<char>;
%template (strings)     std::vector<std::string>;

%include <poppler/cpp/poppler-global.h>
%include <poppler/cpp/poppler-version.h>
%include <poppler/cpp/poppler-rectangle.h>

//  The rectangles, which the header names by typedefs of a template: without these a function which returns one
//  is left out.
//
%template (rect)   poppler::rectangle<int>;
%template (rectf)  poppler::rectangle<double>;

%include <poppler/cpp/poppler-destination.h>
%include <poppler/cpp/poppler-font.h>

%template (font_infos)  std::vector<poppler::font_info>;

%include <poppler/cpp/poppler-embedded-file.h>
%include <poppler/cpp/poppler-image.h>
%include <poppler/cpp/poppler-page-transition.h>
%include <poppler/cpp/poppler-page.h>
%include <poppler/cpp/poppler-toc.h>
%include <poppler/cpp/poppler-document.h>
%include <poppler/cpp/poppler-page-renderer.h>
