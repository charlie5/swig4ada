#ifndef PARSER_FORMS_8_UNSEEN_H
#define PARSER_FORMS_8_UNSEEN_H

/* A type which the tool is not shown, as an '#include' of 'example.h' is not followed without '-includeall', and which the compiler of
   the wrapper is. */

struct unseen_s { int v; };
typedef struct unseen_s unseen_t;

#endif
