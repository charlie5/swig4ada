with
     standard_string_forms.Speaker,
     swig.std_Strings,
     interfaces.C;

package Overriders
--
--  A type which is declared in Ada and derived from a class of C++, and overrides virtual functions which take and
--  return a string of C++ by a reference. It is at library level, as C++ calls its functions.
--
is
   use standard_string_forms,
       interfaces.C;

   --  It overrides the functions themselves, which take and return a pointer to the string. The forms which take and
   --  return a 'String' are of the class-wide type, and reach these by the calls which they make.
   --
   type Whisperer is new Speaker.Item with null record;

   overriding
   function  motto (Self : access Whisperer) return swig.std_Strings.std_string_Pointer;                     -- "hushed".
   pragma Convention (CPP, motto);

   overriding
   procedure hear  (Self : in out Whisperer;   words : in swig.std_Strings.std_string_Pointer);              -- Keeps the words in lower case (see 'last_Heard').
   pragma Convention (CPP, hear);

   overriding
   function  weigh (Self : access Whisperer;   words : in swig.std_Strings.std_string_Pointer) return int;   -- Half of what the class has.
   pragma Convention (CPP, weigh);


   function last_Heard return String;
   --
   --  What a whisperer heard last.

end Overriders;
