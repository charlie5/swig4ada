/* The second: it names the next within quotes, which is sought likewise. */

#ifndef SECOND_LEVEL_H
#define SECOND_LEVEL_H

#define FROM_SECOND 20

#include_next "level.h"

static int second_level (void)   { return FROM_SECOND + third_level (); }

#endif
