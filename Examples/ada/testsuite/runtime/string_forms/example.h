/* Functions which take and return strings of C. With '-thicken' each has a form which takes and returns a 'String'. */

#ifndef STRING_FORMS_H
#define STRING_FORMS_H

#include <cctype>
#include <cstring>
#include <string>

#ifndef SWIG

/* What a call made last, which lasts until the next; and the results which are made and not yet freed. */

inline std::string& kept ()     { static std::string the_Text;      return the_Text;  }
inline std::string& said ()     { static std::string the_Text;      return the_Text;  }
inline std::string& the_Note () { static std::string the_Text;      return the_Text;  }
inline int&         live ()     { static int         the_Count = 0; return the_Count; }

inline char* new_text (const std::string& the_Text)
{
  char* Result = new char [the_Text.size () + 1];

  std::strcpy (Result, the_Text.c_str ());
  live () += 1;

  return Result;
}

inline void release_text (char* the_Text)
{
  if (the_Text)   live () -= 1;

  delete [] the_Text;
}

#endif


/* A string is given and one returned. */

inline const char* greet (const char* name)     { kept () = std::string ("hello ") + name;   return kept ().c_str (); }


/* A pointer to characters which are not constant is a string all the same. */

inline char* shout (char* text)
{
  kept () = text;

  for (std::string::size_type Each = 0;   Each < kept ().size ();   Each++)
    kept () [Each] = (char) std::toupper ((unsigned char) kept () [Each]);

  return &kept () [0];
}


/* A result which its caller owns ('%newobject'). */

inline char* make_name  (const char* first, const char* last)     { return new_text (std::string (first) + " " + last); }
inline int   live_names ()                                        { return live (); }


/* A procedure, a function which returns no string, one which returns no characters and one which returns none at all. */

inline void        note    (const char* text)                              { the_Note () = text; }
inline const char* noted   ()                                              { return the_Note ().c_str (); }
inline int         count   (const char* text, const char* other, int from) { return from + (int) std::strlen (text) + (int) std::strlen (other); }
inline const char* blank   ()                                              { return ""; }
inline const char* nothing ()                                              { return 0; }


/* A default argument which is no string, and a typedef of a string. */

inline int padded (const char* text, int width = 10)     { int Length = (int) std::strlen (text);   return Length > width ? Length : width; }

typedef const char* text_t;

inline text_t echo (text_t text)     { kept () = text;   return kept ().c_str (); }


/* Parameters which have the names of what the body of a form names. */

inline const char* odd_names (const char* standard, const char* interfaces, const char* result, const char* the_Result, int the_Text)
{
  kept () = std::string (standard) + "/" + interfaces + "/" + result + "/" + the_Result + "/" + std::to_string (the_Text);
  return kept ().c_str ();
}


/* Overloads, of which two take a string. */

inline const char* pick (const char* text)            { kept () = std::string ("one ") + text;                         return kept ().c_str (); }
inline const char* pick (const char* text, int times) { kept () = std::string ("two ") + text + std::to_string (times);   return kept ().c_str (); }
inline int         pick (int times)                   { return times + 1; }


/* What C has of the characters which it is given. */

inline int length_of (const char* text)             { return (int) std::strlen (text); }
inline int byte_of   (const char* text, int place)  { return (unsigned char) text [place]; }


/* A class with virtual functions. The forms of its functions are no primitives of its type: the virtual functions
   which are declared after them keep their places. */

struct Named
{
  virtual ~Named () {}

  virtual const char* title    () const = 0;
  virtual const char* speak    (const char* word)             { said () = std::string (title ()) + " says " + word;   return said ().c_str (); }
          const char* describe (const char* prefix) const     { kept () = std::string (prefix) + title ();            return kept ().c_str (); }
  virtual bool        take     (const char* word)             { return word [0] == 'y'; }
  static  bool        Take     (Named* who, const char* word) { return who->take (word); }     /* Of the name of the one above, to Ada. */
  static  const char* kind     ()                             { return "named"; }
          char*       copy_title () const                     { return new_text (title ()); }  /* Its caller owns the result. */
  virtual int         loudness () const                       { return 1; }
  virtual const char* echoed   (const char* word, int times)
  {
    said () = "";

    for (int Each = 0;   Each < times;   Each++)   said () += word;

    return said ().c_str ();
  }
};


struct Person : Named
{
  char name [32];

  Person (const char* the_name)                         { rename (the_name); }

  virtual const char* title    () const                 { return name; }
  virtual int         loudness () const                 { return 2; }
  virtual const char* motto    (const char* about)      { said () = std::string (name) + " on " + about;   return said ().c_str (); }
          void        rename   (const char* the_name)   { std::strncpy (name, the_name, 31);   name [31] = 0; }
};


/* C++ calls the functions of an object, which may be of a type of Ada. */

inline const char* have_speak  (Named* who, const char* word)     { return who->speak (word); }
inline int         have_volume (Named* who)                       { return who->loudness (); }


/* Two classes, each of which returns the other by value: the package of one sees the other through a limited view. */

struct Edge;

struct Node
{
  int   id;

  Edge  to (const char* label) const;
};

struct Edge
{
  int   from;
  int   weight;

  Node  far_end (const char* label) const;
};

inline Edge Node::to      (const char* label) const     { Edge the_Edge;   the_Edge.from = id;   the_Edge.weight = (int) std::strlen (label);   return the_Edge; }
inline Node Edge::far_end (const char* label) const     { Node the_Node;   the_Node.id = from + weight + (int) std::strlen (label);         return the_Node; }


/* Two functions of one name which take a string, and differ as a 'double' and a 'long double' do, or as a 'wchar_t' and a
   'char16_t' do: Ada tells the two apart, so each has its form. (Until 2026-12-29 the later of each two was not bound at all, as
   the model has each pair as subtypes of one type, and its form would have been taken for that of the first.) */

inline int weighed (const char* text, double)          { return (int) std::strlen (text) + 200; }
inline int weighed (const char* text, long double)     { return (int) std::strlen (text) + 300; }

inline int flagged (const char* text, wchar_t)         { return (int) std::strlen (text) + 400; }
inline int flagged (const char* text, char16_t)        { return (int) std::strlen (text) + 500; }

inline const char* grade (double)                      { return "double"; }
inline const char* grade (long double)                 { return "long double"; }

#endif
