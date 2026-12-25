with
     standard_wide_string_forms.Speaker,
     standard_wide_string_forms.wstring,
     interfaces.C;

package Overriders
--
--  A type which is declared in Ada and derived from a class of C++, and overrides virtual functions which take and
--  return a string of wide characters of C++ by a reference. It is at library level, as C++ calls its functions.
--
is
   use standard_wide_string_forms,
       interfaces.C;

   --  It overrides the functions themselves, which take and return a pointer to the string. The forms which take and
   --  return a 'Wide_String' are of the class-wide type, and reach these by the calls which they make.
   --
   type Whisperer is new Speaker.Item with null record;

   overriding
   function  motto (Self : access Whisperer) return wstring.Pointer;                     -- "hushed".
   pragma Convention (CPP, motto);

   overriding
   procedure hear  (Self : in out Whisperer;   words : in wstring.Pointer);              -- Keeps the words in lower case (see 'last_Heard').
   pragma Convention (CPP, hear);

   overriding
   function  weigh (Self : access Whisperer;   words : in wstring.Pointer) return int;   -- Half of what the class has.
   pragma Convention (CPP, weigh);


   function last_Heard return Wide_String;
   --
   --  What a whisperer heard last.

end Overriders;
