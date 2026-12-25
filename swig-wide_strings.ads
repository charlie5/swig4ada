with
     swig.Pointers;

package swig.wide_Strings
--
-- The strings of wide characters of C, read as the strings of Ada which are their equivalents.
--
-- A string of 'wchar_t' or of 'char16_t' is a 'Wide_String', and one of 'char32_t' a 'Wide_Wide_String', as
-- 'interfaces.C' has them. Each function gives the characters which a pointer points to, up to their nul, and
-- the empty string for a null pointer.
--
-- A 'wchar_t' is of 32 bits on most platforms, where a 'Wide_Character' is of 16: a string which holds a
-- character beyond those of a 'Wide_Character' (L"\U0001F600") has no 'Wide_String', and 'Constraint_Error'
-- is raised for it. ('interfaces.C.to_Ada' gives another character in its place, with nothing said.) So it is
-- with a 'char32_t' which is beyond the characters of a 'Wide_Wide_Character'. A string of 'char16_t' is given
-- unit for unit: a character beyond 16 bits is the two units of its surrogate pair.
--
-- The package bodies which the tool writes with its option '-thicken' call these.
--
is

   function to_Ada (the_Text : in swig.Pointers.wchar_t_Pointer)  return Wide_String;
   function to_Ada (the_Text : in swig.Pointers.char16_t_Pointer) return Wide_String;
   function to_Ada (the_Text : in swig.Pointers.char32_t_Pointer) return Wide_Wide_String;

end swig.wide_Strings;
