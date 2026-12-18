/* The first of three headers of one name. */

#ifndef FIRST_LEVEL_H
#define FIRST_LEVEL_H

#define FROM_FIRST 1

# include_next <level.h>

static int first_level (void)    { return FROM_FIRST + second_level (); }

#endif
