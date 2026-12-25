/* Views of strings of C++ ('std::string_view') in the parameters and the results of functions. With '-thicken' each
   such function has a form beside it which takes and returns a 'String' of Ada, where the function reads what it is
   given (a view by value, or by a reference to a constant) and returns a view by value or by a reference. A view is
   a pointer to its characters and their number: the characters need end in no nul, and may have one among them. */

#ifndef STRING_VIEW_FORMS_H
#define STRING_VIEW_FORMS_H

#include <string>
#include <string_view>
#include <cstddef>

#ifndef SWIG

/* Each block which C++ allocates in the program is counted, so that the tester sees that a form leaves none. */

#include <cstdlib>
#include <new>

inline long& blocks ()   { static long the_Count = 0;   return the_Count; }

void* operator new       (std::size_t size)                   { void* p = std::malloc (size ? size : 1);   if (!p) throw std::bad_alloc ();   blocks () += 1;   return p; }
void* operator new []    (std::size_t size)                   { return operator new (size); }
void  operator delete    (void* p) noexcept                   { if (p) blocks () -= 1;   std::free (p); }
void  operator delete [] (void* p) noexcept                   { operator delete (p); }
void  operator delete    (void* p, std::size_t) noexcept      { operator delete (p); }
void  operator delete [] (void* p, std::size_t) noexcept      { operator delete (p); }

#endif

inline int live_blocks ()   { return (int) blocks (); }


/* Functions which take a view by value and by a reference to a constant. 'nuls_in' counts the nuls among the
   characters which it is given, 'sum_of' adds them as numbers with no sign, and 'ends_in_a_nul' says whether the
   character after the last is a nul, which the copy that a form makes ends in. */

inline int   length_of     (std::string_view text)            { return (int) text.size (); }
inline int   length_at     (const std::string_view& text)     { return (int) text.size (); }
inline int   nuls_in       (std::string_view text)            { int n = 0;  for (char c : text) if (c == '\0') n++;  return n; }
inline int   sum_of        (const std::string_view& text)     { int n = 0;  for (char c : text) n += (unsigned char) c;  return n; }
inline bool  is_empty      (std::string_view text)            { return text.empty (); }
inline bool  has_its_place (std::string_view text)            { return text.data () != nullptr; }


/* Functions which return a view by value. That of 'first_word' and of 'tail_of' is a part of the characters which
   the function was given. 'unterminated' returns three of four letters which no nul follows, 'with_a_nul' a view
   with a nul among its characters, and 'nothing' the view of no characters, whose pointer is null. */

inline std::string_view first_word   (std::string_view text)              { return text.substr (0, text.find (' ')); }
inline std::string_view tail_of      (const std::string_view& text, int from)   { return text.substr (from); }
inline std::string_view motto        ()                                   { return "festina lente"; }
inline std::string_view nothing      ()                                   { return std::string_view (); }
inline std::string_view with_a_nul   ()                                   { return std::string_view ("ab\0cd", 5); }
inline std::string_view unterminated ()                                   { static const char letters [4] = {'a', 'b', 'c', 'd'};  return std::string_view (letters, 3); }
inline std::string_view above_127    ()                                   { return "\xE9t\xE9"; }


/* A view which the library holds: a reference to it gives its text, and a pointer the view itself. */

inline std::string_view&       title      ()                              { static std::string_view the_title = "untitled";  return the_title; }
inline const std::string_view& fixed      ()                              { static const std::string_view the_fixed ("fixed text, of which this is the first part", 10);  return the_fixed; }
inline std::string_view*       title_at   ()                              { return &title (); }


/* What a function may change, or keep the address of, is a pointer in its form too. */

inline void  shorten       (std::string_view& text, int by)               { text.remove_suffix (by); }
inline int   size_at       (const std::string_view* text)                 { return text ? (int) text->size () : -1; }


/* A function which keeps a copy of what it is shown may be called by its form: the view which that gives it
   lasts for the call alone. */

inline std::string& the_kept ()                                           { static std::string the_Kept;  return the_Kept; }
inline void         keep     (std::string_view text)                      { the_kept () = std::string (text); }
inline int          kept_length ()                                        { return (int) the_kept ().size (); }
inline void         forget   ()                                           { std::string ().swap (the_kept ()); }


/* Views beside strings of C and of C++, each of which is a 'String' in the form. */

inline std::string joined    (std::string_view left, const std::string& right, const char* last)                  { return std::string (left) + "+" + right + "+" + last; }
inline int         measured  (std::string_view a, const std::string_view& b, const char* c, const std::string& d) { return (int) (a.size () + 10 * b.size () + 100 * std::string (c).size () + 1000 * d.size ()); }
inline std::string as_string (const std::string_view& text)                                                       { return std::string (text); }
inline std::string_view as_view (const std::string& text)                                                         { return text; }


/* The other names of the view. */

using std::string_view;

typedef std::string_view         Label;
typedef const std::string_view&  read_view;

inline Label       labelled  (Label text)                                 { return text.substr (0, 3); }
inline int         counted   (read_view text)                             { return (int) text.size (); }
inline string_view outermost (::std::string_view text)                    { return text; }
inline const Label& the_label ()                                          { static const Label the_Label ("label");  return the_Label; }


/* Functions of one name: a string of C, a view and a string of C++ are each a 'String', so the first alone has
   a form which takes one, and that which takes a number has its own. */

inline int which (const char* text)             { return text ? 1 : 0; }
inline int which (std::string_view text)        { return 2 + 0 * (int) text.size (); }
inline int which (const std::string& text)      { return 3 + 0 * (int) text.size (); }
inline int which (int number)                   { return 4 + 0 * number; }


/* A class with no virtual function. Its constructor takes a view, and has no form. */

class Tag
{
public:
   Tag (std::string_view name) : my_name (name) {}

   std::string_view        name     () const                              { return my_name; }
   void                    rename   (std::string_view to)                 { my_name = std::string (to); }
   bool                    is_named (const std::string_view& name) const  { return name == my_name; }
   static std::string_view kind     ()                                    { return "tag"; }

private:
   std::string my_name;
};


/* Classes with virtual functions, one derived from the other. A function which takes a view by a reference is
   called through the table, and one of Ada overrides it. */

class Speaker
{
public:
   virtual ~Speaker () {}

   virtual int             weigh  (const std::string_view& words)         { return (int) words.size (); }
   virtual const std::string_view& motto () const                         { static const std::string_view the_motto ("speak");  return the_motto; }

   int                     heard  (std::string_view words)                { return weigh (words); }
   std::string_view        spoken () const                                { return motto (); }
};

class Shouter : public Speaker
{
public:
   int                     weigh  (const std::string_view& words) override   { return 2 * (int) words.size (); }
   const std::string_view& motto  () const override                          { static const std::string_view the_motto ("SHOUT");  return the_motto; }
};

inline int              weighed  (Speaker& by, std::string_view words)    { return by.weigh (words); }
inline std::string_view motto_of (const Speaker& of)                      { return of.motto (); }


/* A reference to a new view, which its caller owns: the form of 'minted' frees it once it has the text, and
   'coined' has no form, as nothing says how its view is freed. 'uncoined' frees one. */

inline std::string_view& minted   (std::string_view of)                   { return *new std::string_view (of); }
inline std::string_view& coined   (std::string_view of)                   { return *new std::string_view (of); }
inline void              uncoined (std::string_view* coin)                { delete coin; }

#endif
