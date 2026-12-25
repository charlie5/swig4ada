with
     changed_string_forms.Editor,
     swig.std_Strings,
     interfaces.C;

package Overriders
--
--  A type which is declared in Ada and derived from a class of C++, and overrides virtual functions which change a
--  string of C++ that they are given. It is at library level, as C++ calls its functions.
--
is
   use changed_string_forms,
       interfaces.C;

   --  It overrides the functions themselves, which take a pointer to the string. The forms which take an unbounded
   --  string are of the class-wide type, and reach these by the calls which they make.
   --
   type Reverser is new Editor.Item with null record;

   overriding
   procedure edit   (Self : in out Reverser;   text : in swig.std_Strings.std_string_Pointer);                -- Leaves the text backwards.
   pragma Convention (CPP, edit);

   overriding
   function  revise (Self : access Reverser;   text  : in swig.std_Strings.std_string_Pointer;
                                               times : in int) return int;                                    -- Leaves the text 'times' times over, and returns twice its length.
   pragma Convention (CPP, revise);

end Overriders;
