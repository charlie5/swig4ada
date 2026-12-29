/* Macros of a header which the tool is not shown: the interface file includes 'example.h' alone, and the tool
   follows no '#include' of it. The compiler reads this file, so each macro is what it says here to the wrapper,
   and a name which the tool knows nothing of in the header. */

#ifndef VALUE_LENGTHS_C_UNSEEN_H
#define VALUE_LENGTHS_C_UNSEEN_H

#define UNSEEN_LIST    7, 8, 9     /* Three elements. */
#define UNSEEN_ROW(x)  x, x        /* Two for each use. */
#define UNSEEN_ONE     5           /* One, which the tool cannot know either. */

#endif
