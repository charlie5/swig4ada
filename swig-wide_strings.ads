with
     swig.Pointers,
     ada.Finalization;

package swig.wide_Strings
--
-- The strings of wide characters of C, read as the strings of Ada which are their equivalents, and a guard for
-- a string of wide characters of C++.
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


   --  As many characters as are counted, a nul among them too: a string of wide characters of C++ is its
   --  characters and their number, and is read so (2026-12-26). The pointer of no characters may be null.
   --
   function to_Ada (the_Text : in swig.Pointers.wchar_t_Pointer;    Count : in C.size_t) return Wide_String;
   function to_Ada (the_Text : in swig.Pointers.char16_t_Pointer;   Count : in C.size_t) return Wide_String;
   function to_Ada (the_Text : in swig.Pointers.char32_t_Pointer;   Count : in C.size_t) return Wide_Wide_String;


   --  The string which an array of wide characters holds: its characters up to the first nul, or all of them
   --  where no nul ends them, as an array may be filled by its string ('wchar_t code [4] = L"abcd";'). A variable
   --  or a member which is such an array is read so.
   --
   function to_Ada (the_Text : in C.wchar_array)  return Wide_String;
   function to_Ada (the_Text : in C.char16_array) return Wide_String;
   function to_Ada (the_Text : in C.char32_array) return Wide_Wide_String;


   ----------
   --  Guards
   --
   generic
      type Item is limited private;
      with procedure destruct (Self : in Item);
   package Guards
   --
   -- A guard for a string of wide characters of C++ ('std::wstring', 'std::u16string', 'std::u32string'), each of
   -- which is a class of the binding which declares it. Ada does not call the destructor of a C++ object: a guard
   -- which is declared after a string destructs it when the guard leaves its own scope, however that is left.
   --
   --    package wstring_Guards is new swig.wide_Strings.Guards (wstring.Item, wstring.destruct);
   --
   --    the_Name  : aliased wstring.Item := wstring.construct (...);
   --    the_Guard : wstring_Guards.Guard (the_Name'Access);
   --
   -- (The generic 'swig.Guards' is for a class which is a tagged type, which these strings are not.)
   --
   is
      type Guard (Target : not null access Item) is new ada.Finalization.limited_Controlled with private;

   private
      type Guard (Target : not null access Item) is new ada.Finalization.limited_Controlled with null record;

      overriding
      procedure finalize (Self : in out Guard);
   end Guards;

end swig.wide_Strings;
