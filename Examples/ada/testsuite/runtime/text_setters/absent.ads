with
     text_setters.Guarded;

package Absent
--
--  What the binding must not have: a function which reads, and a procedure which sets, each private member of
--  'Guarded' as a string, each declared here with the profile which it would have in the package 'Text' of the class.
--  The tester calls each by its simple name, with this package and that one both made visible by a use clause: a call
--  is then of the subprogram which is declared here, where the binding has none; and where the binding has one the
--  call is ambiguous, and the tester does not compile.
--
is
   use text_setters;

   Nothing      : constant String      := "absent";     -- What each function returns.
   wide_Nothing : constant Wide_String := "absent";

   Sets         : Natural := 0;                         -- How often a procedure was called.

   function  pass_key     (Self : in     Guarded.Item) return String;          -- Of a pointer to characters.
   function  pin          (Self : in     Guarded.Item) return String;          -- Of an array of characters.
   function  secret       (Self : in     Guarded.Item) return String;          -- Of a string of C++.
   function  wide_pin     (Self : in     Guarded.Item) return Wide_String;     -- Of an array of wide characters.

   procedure set_pin      (Self : in out Guarded.Item;   to : in String);
   procedure set_secret   (Self : in out Guarded.Item;   to : in String);
   procedure set_wide_pin (Self : in out Guarded.Item;   to : in Wide_String);

end Absent;
