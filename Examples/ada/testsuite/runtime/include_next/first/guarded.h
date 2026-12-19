/* A header which is guarded by a conditional, and is included twice. */
#if !defined (GUARDED_H)   // Its guard.
#define GUARDED_H

struct guarded { int held; };

#endif /* GUARDED_H */
