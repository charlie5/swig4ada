/* Strings of the C++ standard library: as parameters, results, references and members. */

#include <string>

inline std::string        greet      (const std::string& name)        { return "hello " + name; }
inline int                length_of  (std::string text)               { return (int) text.size (); }
inline void               append_to  (std::string& text, const std::string& more)   { text += more; }
inline void               clear_it   (std::string* text)              { text->clear (); }
inline const std::string& longest    (const std::string& a, const std::string& b)   { return a.size () >= b.size () ? a : b; }
inline std::string        repeat     (const std::string& text, int times)           { std::string r;  for (int i = 0; i < times; i++) r += text;  return r; }

static std::string the_title = "untitled";
inline std::string&       title      ()                               { return the_title; }
inline std::string*       title_at   ()                               { return &the_title; }

class Person {
public:
  std::string name;
  int         age;
  std::string city;

  Person (const std::string& n, int a) : name (n), age (a), city ("nowhere")   {}

  std::string        describe  () const                   { return name + " of " + city; }
  const std::string& get_name  () const                   { return name; }
  void               move_to   (const std::string& c)     { city = c; }
  int                name_size () const                   { return (int) name.size (); }
};

inline int   total_length (Person* p)                     { return (int) (p->name.size () + p->city.size ()); }

/* A string which is named through a 'using' declaration and through a typedef is the same type. */
using std::string;
typedef std::string Label;

inline string shout   (const string& text)   { return text + "!"; }
inline Label  labelled (int number)          { return "label " + std::to_string (number); }

/* A pointer to a typedef of 'char' is a C string, as a 'char*' is. One to a typedef of 'unsigned char' is a
   pointer to bytes. */
typedef char          text_t;
typedef unsigned char byte_t;

inline const text_t* motto      ()                      { return "ada"; }
inline int           count_of   (const text_t* text)    { return (int) std::char_traits<char>::length (text); }
inline int           first_byte (const byte_t* bytes)   { return bytes [0]; }

/* Views of strings (C++17): the pointer to some characters and their number, which owns nothing. A view is passed
   and returned by value, as a plain structure is, fills an array, and is a member. */

#include <string_view>

inline int              view_length (std::string_view text)                              { return (int) text.size (); }
inline std::string_view first_word  (std::string_view text)                              { return text.substr (0, text.find (' ')); }
inline bool             begins_with (std::string_view text, std::string_view start)      { return text.substr (0, start.size ()) == start; }

inline int words_of (std::string_view text, std::string_view* words, int room)
{
  int count = 0;

  while (count < room  &&  !text.empty ())
    {
      std::string_view::size_type end = text.find (' ');

      words [count++] = text.substr (0, end);
      text            = (end == std::string_view::npos ? std::string_view () : text.substr (end + 1));
    }

  return count;
}

struct Token { std::string_view text;   int line; };

inline Token token_of (std::string_view text, int line)   { Token t = { text, line };   return t; }


/* A string which is named from the outermost scope ('::std::string', as the headers of some libraries write every
   name) is the string: one which is returned by value is given through 'Result', as any is, and a typedef of one is
   a typedef of the string. (Until 2026-12-11 a function which returns one by value returned it as a plain record,
   and the typedef was a structure which is declared and not defined.) */

typedef ::std::string     outer_text_t;

inline ::std::string      outer_greet   (const ::std::string& name)    { return "hello " + name + ", from the outermost scope"; }
inline outer_text_t       outer_shout   (const outer_text_t& text)     { return text + "!"; }
inline int                outer_length  (::std::string text)           { return (int) text.size (); }


/* An instance of a variable whose symbol is not made: it is left out, with a warning. */

template <class T> T kept_text = T ();
