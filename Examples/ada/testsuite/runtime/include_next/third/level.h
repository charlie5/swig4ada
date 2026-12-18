/* The third, which no header of its name follows: the directive within a conditional that does not hold is passed
   over. */

#ifndef THIRD_LEVEL_H
#define THIRD_LEVEL_H

#define FROM_THIRD 300

#if 0
#include_next <level.h>
#endif

static int third_level (void)    { return FROM_THIRD; }

#endif
