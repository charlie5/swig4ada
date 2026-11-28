/* Mutually dependent classes. */

%module mutual_classes

%{
#include "example.h"
Posting Ledger::opening;
%}

%include "example.h"
