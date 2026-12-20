#ifndef UNSEEN_H
#define UNSEEN_H

/* What the header of the case includes, and the interface file does not: the tool is never shown it. */

namespace plane
{
  namespace within { class Node { public: int v;  Node (int n) : v (n) {}  int operator() () const { return v; } }; }

  struct Other { int o; };
}

#endif
