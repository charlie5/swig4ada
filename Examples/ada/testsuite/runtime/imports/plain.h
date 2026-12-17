/* A header which the module imports with no module name ('%import "plain.h"'). It has no binding of its own, so its
   types are bound with the module which imports it, each in full: a structure with its members, an enumeration with
   its literals, a class with its functions. Its functions and its variables of no class are not bound. */

#ifndef PLAIN_H
#define PLAIN_H

struct Reading { char unit;   long value; };

enum Scale { scale_low = 2, scale_high = 7 };

class Gauge
{
public:
  Gauge () : level (5) {}
  virtual ~Gauge () {}

  virtual int shown () const        { return level; }

  int level;
};

inline int plain_free (int v)       { return v + 1; }     /* Not bound. */

#endif
