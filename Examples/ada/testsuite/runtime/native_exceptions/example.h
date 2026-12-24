/* Exceptions of C++ which reach Ada: classes which are thrown, and functions which throw them. */

#include <stdexcept>
#include <vector>

/* Classes which are derived from the standard exceptions, as those of most libraries are. */

class Failure : public std::runtime_error {
public:
  Failure (const char* why, int code) : std::runtime_error (why), code_ (code) {}
  int code () const          { return code_; }
  virtual int level () const { return 2; }
private:
  int code_;
};

class Refusal : public Failure {
public:
  Refusal (const char* why) : Failure (why, 99) {}
  int level () const override { return 3; }
};

class Misuse : public std::logic_error {
public:
  Misuse (const char* why) : std::logic_error (why) {}
};

/* Classes in namespaces, one of them nested. */

namespace parsing {

  class parse_error : public std::runtime_error {
  public:
    parse_error (const char* why, int line) : std::runtime_error (why), line_ (line) {}
    int line () const { return line_; }
  private:
    int line_;
  };

  namespace detail {
    class token_error : public parse_error {
    public:
      token_error (int line, int column) : parse_error ("a token is not known", line), column_ (column) {}
      int column () const { return column_; }
    private:
      int column_;
    };
  }
}

/* A class with no virtual function, which is derived from nothing: a structure which is thrown by value. */

struct Status {
  int code;
  int detail;
};

/* A class which the interface file does not say is thrown: a function which is said to throw it tells of it. */

struct Oddity {
  int number;
};

/* An instance of a template. */

template <typename T>
class Carrier {
public:
  Carrier (T the_Value) : value (the_Value) {}
  T value;
};

/* A class which is nested in another. */

class Machine {
public:
  class Fault {
  public:
    Fault (int the_Number) : number (the_Number) {}
    int number;
  };

  void run (int the_Number) { throw Fault (the_Number); }
};

/* A class of two bases: an object which is caught as the second is at an offset in what was thrown. */

class Located {
public:
  Located (int the_Line) : line (the_Line) {}
  virtual ~Located () {}
  virtual int where () const { return line; }
  int line;
};

class Coded {
public:
  Coded (int the_Code) : code (the_Code) {}
  virtual ~Coded () {}
  virtual int which () const { return code; }
  int code;
};

class Located_and_coded : public Located, public Coded {
public:
  Located_and_coded (int the_Line, int the_Code) : Located (the_Line), Coded (the_Code) {}
  int which () const override { return code + 1000; }
};

/* A class whose constructor and whose virtual function throw: Ada calls the first where it declares an object, and
   the second through the vtable, with no wrapper between. */

class Reader {
public:
  Reader (int the_Limit) : limit (the_Limit)
  {
    if (the_Limit < 0)  throw std::invalid_argument ("the limit is negative");
  }

  virtual ~Reader () {}

  virtual int read (int the_Line)
  {
    if (the_Line > limit)  throw parsing::parse_error ("past the last line", the_Line);
    return the_Line * 2;
  }

  int limit;
};

/* Objects of C++ which are alive: each function below which throws has one, which the exception destructs. */

inline int& guard_count ()
{
  static int the_Count = 0;
  return the_Count;
}

struct Guard {
  Guard ()  { ++guard_count (); }
  ~Guard () { --guard_count (); }
};

inline int guards_alive ()   { return guard_count (); }

/* The functions which throw. */

inline void throw_failure     (const char* why, int code)   { Guard the_Guard;   throw Failure (why, code); }
inline void throw_refusal     (const char* why)             { Guard the_Guard;   throw Refusal (why); }
inline void throw_misuse      (const char* why)             { Guard the_Guard;   throw Misuse (why); }
inline void throw_parse_error (int line)                    { Guard the_Guard;   throw parsing::parse_error ("the text is not read", line); }
inline void throw_token_error (int line, int column)        { Guard the_Guard;   throw parsing::detail::token_error (line, column); }
inline void throw_status      (int code, int detail)        { Guard the_Guard;   throw Status { code, detail }; }
inline void throw_oddity      (int number)                  { Guard the_Guard;   throw Oddity { number }; }
inline void throw_carrier     (int value)                   { Guard the_Guard;   throw Carrier <int> (value); }
inline void throw_located     (int line, int code)          { Guard the_Guard;   throw Located_and_coded (line, code); }
inline void throw_an_integer  (int value)                   { Guard the_Guard;   throw value; }

inline int checked_divide (int a, int b)
{
  if (b == 0)  throw std::runtime_error ("division by zero");
  return a / b;
}

inline int element (int index)
{
  static const int values [3] = { 10, 20, 30 };

  if (index < 0 || index > 2)  throw std::out_of_range ("index is out of range");
  return values [index];
}

/* Functions whose errors the interface file reports: by a contract, and by '%exception'. */

inline int small_number (int value)   { return value; }

inline int risky (int value)
{
  if (value < 0)  throw std::runtime_error ("the value is negative");
  return value;
}

/* A function of Ada which C++ calls: an exception which it lets out passes through the function of C++ which called
   it, and is caught by C++ or by Ada. */

typedef void (*Action) (int the_Value);

inline void call_through (Action the_Action, int the_Value)
{
  Guard the_Guard;
  the_Action (the_Value);
}

inline int caught_by_cpp (Action the_Action, int the_Value)
{
  try
  {
    the_Action (the_Value);
  }
  catch (const Failure& the_Failure)
  {
    return the_Failure.code ();
  }
  catch (...)     // An exception of Ada among them.
  {
    return -1;
  }

  return 0;
}

/* Functions which let nothing out: an exception which would leave one ends the program, whether C++ throws it or a
   function of Ada which it calls raises it. */

inline void sealed_throw (const char* why, int code) noexcept
{
  throw_failure (why, code);
}

inline void sealed_call (Action the_Action, int the_Value) noexcept
{
  the_Action (the_Value);
}

/* What Ada throws: an object of a class which is thrown, of which C++ makes the copy that is thrown. The objects of
   this class are counted, and so are the copies which are made of one. */

inline int& tally_count ()
{
  static int the_Count = 0;
  return the_Count;
}

inline int& tally_copies ()
{
  static int the_Count = 0;
  return the_Count;
}

class Tally {
public:
  Tally (int the_Number) : number (the_Number)                 { ++tally_count (); }
  Tally (const Tally& the_Other) : number (the_Other.number)   { ++tally_count ();   ++tally_copies (); }
  virtual ~Tally ()                                            { --tally_count (); }

  int number;
};

inline int tallies_alive ()    { return tally_count (); }
inline int tallies_copied ()   { return tally_copies (); }

/* Classes which C++ throws and Ada cannot, as no copy can be made of an object of them: one which deletes its copy
   constructor and is moved, an abstract one, one which holds what is only moved, and one whose destructor is not
   public, which its own functions alone throw. A class which is derived from the abstract one, and is not abstract,
   is thrown by both. */

class Sealed {
public:
  Sealed (int the_Number) : number (the_Number) {}
  Sealed (const Sealed&) = delete;
  Sealed (Sealed&& the_Other) : number (the_Other.number) {}

  int number;
};

class Shapeless {
public:
  virtual ~Shapeless () {}
  virtual int sides () const = 0;
};

class Triangle : public Shapeless {
public:
  int sides () const override { return 3; }
};

struct Moved_handle {
  Moved_handle () {}
  Moved_handle (Moved_handle&&) {}
};

class Holder {
public:
  Holder (int the_Number) : number (the_Number) {}

  Moved_handle handle;
  int          number;
};

class Kept {
public:
  static Kept* make (int the_Number)      { return new Kept (the_Number); }
  static void  release (Kept* the_Kept)   { delete the_Kept; }
  static void  fail (int the_Number)      { Guard the_Guard;   throw Kept (the_Number); }

  int number;

protected:
  Kept (int the_Number) : number (the_Number) {}
  ~Kept () {}
};

inline void throw_sealed (int number)   { Guard the_Guard;   throw Sealed (number); }
inline void throw_holder (int number)   { Guard the_Guard;   throw Holder (number); }

/* A class of which the compiler alone knows that it cannot be copied: its base, which the tool is not shown, is only
   moved. The tool gives it the means to be thrown, and the wrapper throws an error in its place. */

#ifndef SWIG
class Unshown {
public:
  Unshown () {}
  Unshown (const Unshown&) = delete;
  Unshown (Unshown&&) {}
};
#endif

class Rooted : public Unshown {
public:
  Rooted (int the_Number) : number (the_Number) {}
  virtual int root () const { return number; }

  int number;
};

inline void throw_rooted (int number)   { Guard the_Guard;   throw Rooted (number); }

/* Classes whose virtual function Ada overrides: what the override throws passes through the function of C++ which
   called it, and is caught by C++ or by Ada. The function of the second takes a structure by value, which Ada cannot
   override through the vtable, so its class has a director. */

class Visitor {
public:
  virtual ~Visitor () {}
  virtual int visit (int the_Value) { return the_Value; }
};

inline int visited_by_cpp (Visitor* the_Visitor, int the_Value)
{
  try
  {
    return the_Visitor->visit (the_Value);
  }
  catch (const Failure& the_Failure)
  {
    return the_Failure.code ();
  }
  catch (...)
  {
    return -1;
  }
}

inline int visit_through (Visitor* the_Visitor, int the_Value)
{
  Guard the_Guard;
  return the_Visitor->visit (the_Value);
}

class Weigher {
public:
  virtual ~Weigher () {}
  virtual int weigh (Status the_Status) { return the_Status.code + the_Status.detail; }
};

inline int weighed_by_cpp (Weigher* the_Weigher, int code, int detail)
{
  Status the_Status = { code, detail };

  try
  {
    return the_Weigher->weigh (the_Status);
  }
  catch (const Failure& the_Failure)
  {
    return the_Failure.code ();
  }
  catch (...)
  {
    return -1;
  }
}

inline int weigh_through (Weigher* the_Weigher, int code, int detail)
{
  Guard  the_Guard;
  Status the_Status = { code, detail };

  return the_Weigher->weigh (the_Status);
}

/* What any handler learns of an exception of C++, that of 'others' among them: the name of the type of what was
   thrown, and what it says of itself where it is a 'std::exception'. The classes are shown to the compiler alone,
   as nothing of them is bound. */

#ifndef SWIG
#include <exception>

namespace survey {

  namespace inner {
    template <typename T> struct Crate { T held; };
  }

  struct Mute { int number; };                              /* No 'std::exception'. */

  struct Second_base : Located, std::logic_error            /* 'std::exception' is not its first base. */
  {
    Second_base () : Located (5), std::logic_error ("its second base says this") {}
  };

  struct Shared_base : Mute, virtual std::exception         /* It is a virtual base. */
  {
    const char* what () const throw () { return "a virtual base says this"; }
  };

  struct Concealed : private std::runtime_error             /* Not public: C++ does not catch it as one. */
  {
    Concealed () : std::runtime_error ("not to be seen") {}
  };

  struct Twice_a : std::runtime_error { Twice_a () : std::runtime_error ("a") {} };
  struct Twice_b : std::runtime_error { Twice_b () : std::runtime_error ("b") {} };
  struct Twice   : Twice_a, Twice_b {};                     /* By two paths: nor is this caught as one. */

  struct Wordless : std::exception                          /* Its 'what' gives no text. */
  {
    const char* what () const throw () { return 0; }
  };
}

namespace {
  struct Unnamed_scope { int number; };                     /* Of a namespace with no name. */
}
#endif

inline void throw_for_any_handler (int which)
{
  Guard the_Guard;

  switch (which)
  {
    case  1:   throw std::out_of_range ("beyond the end");
    case  2:   throw survey::Mute ();
    case  3:   throw survey::inner::Crate <long> ();
    case  4:   throw survey::Second_base ();
    case  5:   throw survey::Shared_base ();
    case  6:   throw survey::Concealed ();
    case  7:   throw survey::Twice ();
    case  8:   throw survey::Wordless ();
    case  9:   throw 7.5;
    case 10:   throw "plain text";
    case 11:   throw Unnamed_scope ();

    case 12:                                                /* One which was kept, and is thrown again. */
    {
      std::exception_ptr the_Kept;

      try                 { throw std::range_error ("kept and thrown again"); }
      catch (...)         { the_Kept = std::current_exception (); }

      std::rethrow_exception (the_Kept);
    }

    case 13:                                                /* One which holds another. */
      try                 { throw std::runtime_error ("the inner one"); }
      catch (...)         { std::throw_with_nested (std::logic_error ("the outer one")); }

    case 14:                                                /* A pointer to an object of a class which is thrown. */
    {
      static Failure the_Held ("held", 14);
      throw &the_Held;
    }
  }
}
