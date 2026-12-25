/* Strings of C++ which a function may change in their place: one which it takes by a pointer, or by a reference to
   what is no constant. With '-thicken' the form of such a function takes an unbounded string of Ada, of mode 'in
   out': it gives the function a string of C++ of its characters, and gives its caller what the function leaves. */

#ifndef CHANGED_STRING_FORMS_H
#define CHANGED_STRING_FORMS_H

#include <string>
#include <string_view>
#include <cstring>

#ifndef SWIG

/* Each block which C++ allocates in the program is counted, so that the tester sees that a form leaves none: a
   string of C++ which is longer than it holds within itself has its characters in such a block. (The sanitizer does
   not always report a string which is left, as a frame which was left may still point to its characters.) */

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


/* Procedures which change a string: by a reference and by a pointer, to a longer string and to none, beside the
   strings which a function reads, and two at once. 'halved' puts a nul among the characters, and 'left' changes
   nothing. */

inline void trimmed    (std::string& text)                              { while (!text.empty () && text.back () == ' ')  text.pop_back (); }
inline void shouted    (std::string* text)                              { for (char& c : *text)  if (c >= 'a' && c <= 'z')  c = char (c - 32); }
inline void filled     (std::string& text, int count, char with)        { text.assign (std::string::size_type (count), with); }
inline void emptied    (std::string* text)                              { text->clear (); }
inline void halved     (std::string& text)                              { text.insert (text.size () / 2, 1, '\0'); }
inline void left       (std::string& text)                              { (void) text; }
inline void extended   (std::string& text, const std::string& by)       { text += by; }
inline void exchanged  (std::string& one, std::string* other)           { one.swap (*other); }
inline void gathered   (std::string* into, const char* first, std::string second, const std::string& third)   { *into += std::string (first) + second + third; }


/* Functions which change a string, and return a number, a truth value, a string of C, a null one, a string of C++ by
   value, and a reference to one: to another string, and to the very string which they were given. */

inline int                counted   (std::string& text)                            { int n = (int) text.size ();  text.clear ();  return n; }
inline bool               next_word (std::string& rest, std::string& word)
{
  std::string::size_type end = rest.find (' ');

  if (rest.empty ())   { word.clear ();  return false; }

  word = rest.substr (0, end);
  rest = (end == std::string::npos) ? std::string () : rest.substr (end + 1);

  return true;
}
inline const char*        marked    (std::string& text)                            { text += "!";  return "marked"; }
inline const char*        unmarked  (std::string& text)                            { text += "?";  return nullptr; }
inline std::string        replaced  (std::string& text, const std::string& by)     { std::string old = text;  text = by;  return old; }
inline const std::string& remembered (std::string* text)                           { static std::string the_last;  the_last = *text;  *text = "remembered";  return the_last; }
inline std::string&       grown     (std::string& text, const char* by)            { text += by;  return text; }


/* A result which the caller owns, and which the form frees once it has its text. */

inline char* drafted (std::string& text)
{
  char* the_draft = new char [text.size () + 8];

  std::strcpy (the_draft, "draft: ");
  std::strcat (the_draft, text.c_str ());
  text = "drafted";

  return the_draft;
}

inline void release_text (char* the_Text)   { delete [] the_Text; }


/* The other names of the string, and of the pointer and the reference to it. */

typedef std::string  Text;
typedef std::string* text_pointer;
typedef std::string& text_reference;

inline void doubled      (Text& text)             { text += text; }
inline void doubled_at   (text_pointer text)      { *text += *text; }
inline void doubled_by   (text_reference text)    { text += text; }
inline void outermost    (::std::string& text)    { text = "::" + text; }


/* Strings of wide characters, of each kind. 'widened' leaves a character which no 'Wide_String' holds where it is
   given "beyond", and 'paired' changes the first of two so, and the second not. */

inline void          wide_trimmed (std::wstring& text)                     { while (!text.empty () && text.back () == L' ')  text.pop_back (); }
inline void          twice_16     (std::u16string* text)                   { *text += *text; }
inline void          twice_32     (std::u32string& text)                   { text += text;  text += U'\U0001F600'; }
inline std::wstring  wide_replaced (std::wstring& text, const wchar_t* by) { std::wstring old = text;  text = by;  return old; }
inline int           widened      (std::wstring& text)                     { int n = (int) text.size ();  text = (text == L"beyond") ? L"beyond \U0001F600" : L"wide " + text;  return n; }
inline bool          both         (std::string& plain, std::wstring& wide) { plain += "+";  wide += L"+";  return plain.size () < wide.size (); }
inline void          paired       (std::string& first, std::wstring& second, std::string& third)
{
  first  = "first";
  second = L"second \U0001F600";
  third  = "third";
}

/* A reference to a new string, which the form frees, of a function which changes what it is given: to a character
   which no 'Wide_String' holds, where that is "beyond". */

inline std::wstring& minted (std::wstring& metal)
{
  std::wstring& the_coin = *new std::wstring (L"minted of " + metal + L", which is longer than a string holds within itself");

  metal = (metal == L"beyond") ? L"spent \U0001F600" : L"spent";

  return the_coin;
}


/* What has no such form: a pointer to a constant, which the function reads and which may be null; an rvalue
   reference, whose string the function takes for its own; an array of strings; and a view, of which a function
   changes which characters it shows. The form of each, where another string gives it one, takes it as the function
   does. */

inline int  size_at  (const std::string* text)                   { return text ? (int) text->size () : -1; }
inline int  taken    (std::string&& text)                        { std::string mine = std::move (text);  return (int) mine.size (); }
inline int  summed   (std::string texts [2])                     { return (int) (texts [0].size () + texts [1].size ()); }
inline void shortened (std::string_view& text, int by)           { text.remove_suffix (std::string_view::size_type (by)); }
inline int  measured (const std::string* text, const char* by)   { return (text ? (int) text->size () : -1) + (int) std::strlen (by); }


/* Two functions of one name whose forms would be one declaration: the later has none. */

inline int which (std::string& text, const char* more)          { text += more;  return 1; }
inline int which (std::string& text, const std::string& more)   { text += more;  return 2; }


/* A class with no virtual function. Each of its constructors keeps the address of the string which it is given, as
   a constructor which takes such a string does more often than not: so the form of a constructor takes it as the
   constructor does, by its pointer. */

class Journal
{
public:
  Journal (const char* title, std::string& into)   : my_title (title),      my_log (&into)   {}
  Journal (std::string* into)                      : my_title ("untitled"), my_log (into)    {}

  void         note     (const char* line)              { *my_log += std::string (line) + ";"; }
  void         title_to (std::string& text) const       { text = my_title; }
  int          drained  (std::string* into)             { *into = *my_log;  my_log->clear ();  return (int) into->size (); }
  std::string  retitled (std::string& title)            { std::string old = my_title;  my_title = title;  title = old + " (was)";  return old; }
  static void  stamped  (std::string& text)             { text = "[" + text + "]"; }

private:
  std::string  my_title;
  std::string* my_log;
};


/* A class with virtual functions, and one which is derived from it. A type of Ada is derived from the first, and
   overrides what changes a string: C++ calls its functions, and so do the forms. */

class Editor
{
public:
  virtual ~Editor ()   {}

  virtual void        edit   (std::string& text)                { text += " (edited)"; }
  virtual int         revise (std::string* text, int times)     { for (int i = 0; i < times; i++)  *text += "+";  return (int) text->size (); }
  virtual std::string sign   (std::string& text) const          { text += " -- signed";  return "the editor"; }
};

class Censor : public Editor
{
public:
  virtual void        edit   (std::string& text)                { text = "(censored)"; }
};

inline void        edited_by  (Editor& by, std::string& text)                { by.edit (text); }
inline int         revised_by (Editor& by, std::string& text, int times)     { return by.revise (&text, times); }
inline std::string signed_by  (const Editor& by, std::string& text)          { return by.sign (text); }


/* A member which is a pointer to a string, of a class which adds it to its base: the function by which the core
   sets it keeps the pointer which it is given, so it has no form which takes an unbounded string. */

struct Plain
{
  virtual ~Plain ()   {}

  int number = 0;
};

struct Labelled : Plain
{
  std::string* label = nullptr;
};

inline std::string label_of (const Labelled& the_Labelled)   { return the_Labelled.label ? *the_Labelled.label : std::string ("none"); }


/* A class which C++ alone makes, as the interface does not show its base: 'new_Item' stands in the place of its
   constructor, and the class keeps the address of the string which it is constructed of, as a constructor may. So
   'new_Item' has no form which takes an unbounded string either. */

#ifndef SWIG
struct Unshown   { double weights [3] = {1.0, 2.0, 3.0}; };
#endif

class Sealed : public Unshown
{
public:
  Sealed (std::string& text)   : my_text (&text)   {}

  void stamp ()   { *my_text += " (sealed)"; }

private:
  std::string* my_text;
};

#endif
