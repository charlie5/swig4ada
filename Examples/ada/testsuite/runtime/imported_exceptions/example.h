/* The module which imports: classes which are derived from those of the other module, and functions which throw
   them, and those of the other module too. */

#include "base.h"

namespace upper {

  class From_marked : public lower::Marked {
  public:
    From_marked (int the_Code) : lower::Marked (the_Code), more (1) {}

    virtual int rank () const   { return 2; }

    int more;
  };

  class From_caught : public lower::Caught {
  public:
    From_caught (int the_Code) : lower::Caught (the_Code), more (2) {}

    int more;
  };

  class From_declared : public lower::Declared {
  public:
    From_declared (int the_Code) : lower::Declared (the_Code), more (3) {}

    int more;
  };

  class From_unmarked : public lower::Unmarked {     /* Whose base has no exception: it has none either. */
  public:
    From_unmarked (int the_Code) : lower::Unmarked (the_Code), more (4) {}

    int more;
  };

  class From_fault : public lower::Fault {
  public:
    From_fault (int the_Code) : lower::Fault ("of the importer", the_Code), more (5) {}

    int more;
  };

  class Own {                                        /* '%exceptionclass' of this module says that it is thrown. */
  public:
    Own (int the_Code) : code (the_Code) {}
    virtual ~Own () {}

    int code;
  };

  class Marked_here : public lower::Unmarked {       /* Of which this module says so: its base has none, and it has. */
  public:
    Marked_here (int the_Code) : lower::Unmarked (the_Code), more (6) {}

    int more;
  };

  inline void throw_from_marked   (int the_Code)   { throw From_marked   (the_Code); }
  inline void throw_from_caught   (int the_Code)   { throw From_caught   (the_Code); }
  inline void throw_from_declared (int the_Code)   { throw From_declared (the_Code); }
  inline void throw_from_unmarked (int the_Code)   { throw From_unmarked (the_Code); }
  inline void throw_from_fault (int the_Code)   { throw From_fault (the_Code); }
  inline void throw_own           (int the_Code)   { throw Own           (the_Code); }
  inline void throw_marked_here   (int the_Code)   { throw Marked_here   (the_Code); }

  /* Classes of the other module, which this one throws. */

  inline void throw_the_marked    (int the_Code)   { throw lower::Marked   (the_Code); }
  inline void throw_the_caught    (int the_Code)   { throw lower::Caught   (the_Code); }
  inline void throw_the_unmarked  (int the_Code)   { throw lower::Unmarked (the_Code); }     /* '%catches' of this module names it. */

  /* What Ada throws, caught by C++ as a class of the other module. */

  typedef void (*Thrower) (int the_Code);

  inline int caught_as_marked (Thrower the_Thrower, int the_Code)
  {
    try
    {
      the_Thrower (the_Code);
    }
    catch (const lower::Marked& the_Marked)
    {
      return the_Marked.code * 10 + the_Marked.rank ();
    }
    catch (...)
    {
      return -1;
    }

    return 0;
  }
}
