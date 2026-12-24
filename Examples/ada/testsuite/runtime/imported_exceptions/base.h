/* The module which is imported: classes which C++ throws, each said to be so in another way, and one of which
   nothing of this module says so. */

#ifndef IMPORTED_EXCEPTIONS_BASE_H
#define IMPORTED_EXCEPTIONS_BASE_H

#include <stdexcept>

namespace lower {

  class Marked {                         /* '%exceptionclass' says that it is thrown. */
  public:
    Marked (int the_Code) : code (the_Code) {}
    virtual ~Marked () {}

    virtual int rank () const   { return 1; }

    int code;
  };

  class Caught {                         /* '%catches' of a function of this module names it. */
  public:
    Caught (int the_Code) : code (the_Code) {}
    virtual ~Caught () {}

    int code;
  };

  class Declared {                       /* The throw specification of a function of this module names it. */
  public:
    Declared (int the_Code) : code (the_Code) {}
    virtual ~Declared () {}

    int code;
  };

  class Unmarked {                       /* Nothing of this module says that it is thrown. */
  public:
    Unmarked (int the_Code) : code (the_Code) {}
    virtual ~Unmarked () {}

    int code;
  };

  class Fault : public std::runtime_error {     /* A standard exception, which the library file says is thrown. */
  public:
    Fault (const char* the_Reason, int the_Code) : std::runtime_error (the_Reason), code (the_Code) {}

    int code;
  };

  inline void throw_marked   (int the_Code)   { throw Marked   (the_Code); }
  inline void throw_caught   (int the_Code)   { throw Caught   (the_Code); }
  inline void throw_unmarked (int the_Code)   { throw Unmarked (the_Code); }
  inline void throw_fault (int the_Code)   { throw Fault ("of the base", the_Code); }

#ifdef SWIG
  void throw_declared (int the_Code) throw (Declared);     /* Which C++17 has no more: the compiler is not shown it. */
#else
  inline void throw_declared (int the_Code)   { throw Declared (the_Code); }
#endif
}

#endif
