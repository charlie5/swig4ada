with
     string_forms.Person,
     interfaces.C.Strings;

package Overriders
--
--  A type which is declared in Ada and derived from a class of C++, and overrides virtual functions which take and
--  return a string of C. It is at library level, as C++ calls its functions.
--
is
   use string_forms,
       interfaces.C;

   --  It overrides the functions themselves, which take and return a pointer. The forms which take and return a
   --  'String' are of the class-wide type, and reach these by the calls which they make.
   --
   type Loud is new Person.Item with null record;

   overriding
   function speak (Self : access Loud;   word : in Strings.chars_ptr) return Strings.chars_ptr;     -- The word in capitals, with a mark.
   pragma Convention (CPP, speak);

   overriding
   function loudness (Self : access Loud) return int;                                                -- 11.
   pragma Convention (CPP, loudness);

end Overriders;
