%module commented

%{
#include "example.h"
#include "odd.h"
#include "plain.h"
#include "notice.h"
#include "licence.h"
%}

%include "example.h"
%include "odd.h"
%include "plain.h"
%include "notice.h"
%include "licence.h"

//  A file of the tool's library, whose comments say what the file does for the tool: one of them stands against a
//  function which it declares, and is the comment of no declaration.
//
%include <cdata.i>
