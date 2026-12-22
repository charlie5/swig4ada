/* A structure of which SWIG is not shown the whole: its record cannot have the layout of the structure. */

struct Sample
{
  int  first;
#ifndef SWIG
  char hidden [12];     // Not seen by SWIG, so not in the record.
#endif
  int  last;
};


/* A structure whose alignment SWIG is not shown: its record is of its size, with its member in its place, and is
   aligned to eight, where the structure is aligned to sixty four. Only the check of the alignment sees it (2026-12-22;
   until then nothing did). */

struct Aligned_sample
{
#ifndef SWIG
  alignas (64)
#endif
  unsigned long long words [16];
};
