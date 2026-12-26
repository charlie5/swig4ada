%module commented

%{
#include "example.h"
#include "odd.h"
#include "plain.h"
#include "notice.h"
#include "licence.h"
#include "included.h"
#include "included_too.h"
%}

%include "example.h"
%include "odd.h"
%include "plain.h"
%include "notice.h"
%include "licence.h"

/** A remark of the interface file, in the form which Doxygen reads. It stands ahead of an '%include', so it is of that
    directive, as a comment ahead of any other directive is, and of no declaration of the file which is read. */
%include "included.h"

//  A remark of the interface file, a plain one, which stands ahead of an '%include' too: a tool which drafts an
//  interface file writes such rows ahead of the headers which it names.
//
%include "included_too.h"          // A remark of the interface file, after the directive on its line: of that directive.
#define OF_THE_INTERFACE 1

//  A file of the tool's library, whose comments say what the file does for the tool: one of them stands against a
//  function which it declares, and is the comment of no declaration.
//
%include <cdata.i>
