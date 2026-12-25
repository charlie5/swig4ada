#ifndef TEXT_CONSTANTS_BASE_H
#define TEXT_CONSTANTS_BASE_H

/* A module which is imported. It has a class of the name which the package of its strings would have: the package of
   that class is a child of the module's, so the package of the strings is 'the_Text'. */

#define TITLE       "of the module which is imported"
#define WIDE_TITLE  L"wide, of the module which is imported"

struct Text
{
  static constexpr const char* note = "in a class of the name";

  int number;
};


/* What the compiler has of each. */

inline const char* base_compiled (int number)
{
  static const char* const all [] =
  {
    TITLE,             /* 0 */
    Text::note         /* 1 */
  };

  return all [number];
}

inline const wchar_t* base_compiled_wide ()   { return WIDE_TITLE; }

#endif
