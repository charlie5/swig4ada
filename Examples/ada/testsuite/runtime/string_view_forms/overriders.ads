with
     string_view_forms.Speaker,
     string_view_forms.string_view,
     interfaces.C;

package Overriders
--
--  A type which is declared in Ada and derived from a class of C++, and overrides virtual functions which take and
--  return a view of a string by a reference. It is at library level, as C++ calls its functions.
--
is
   use string_view_forms,
       interfaces.C;

   --  It overrides the functions themselves, which take and return a pointer to the view. The forms which take and
   --  return a 'String' are of the class-wide type, and reach these by the calls which they make.
   --
   type Whisperer is new Speaker.Item with null record;

   overriding
   function weigh (Self : access Whisperer;   words : in string_view.Pointer) return int;   -- Half of what the class has, and keeps the words (see 'last_Weighed').
   pragma Convention (CPP, weigh);

   overriding
   function motto (Self : access Whisperer) return string_view.Pointer;                     -- "hushed".
   pragma Convention (CPP, motto);


   function last_Weighed return String;
   --
   --  The words which a whisperer weighed last.

end Overriders;
