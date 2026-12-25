with
     changed_string_forms.Labelled,
     changed_string_forms.Sealed,
     ada.Strings.unbounded,
     interfaces.C;

package Absent
--
--  The forms which the binding must not have, each declared with the profile which such a form would have. The
--  tester calls each by its simple name, with this package and that of the binding both made visible by a use
--  clause: a call is then of the subprogram which is declared here, and returns what tells it apart, where the
--  binding has no such form; and where the binding has one the call is ambiguous, and the tester does not compile.
--
is
   use changed_string_forms,
       ada.Strings.unbounded,
       interfaces.C;

   Marker : constant := -77;     -- What each function returns.
   Mark   : constant String := "absent";     -- What each procedure leaves.

   function  size_at   (text  : in out unbounded_String)                       return int;     -- Of a pointer to a constant string.
   function  taken     (text  : in out unbounded_String)                       return int;     -- Of an rvalue reference.
   function  summed    (texts : in out unbounded_String)                       return int;     -- Of an array of strings.
   function  measured  (text  : in out unbounded_String;   by : in String)     return int;     -- Of a pointer to a constant string, beside a string of C.
   procedure shortened (text  : in out unbounded_String;   by : in int);                       -- Of a view.

   procedure set_label (Self  : in out Labelled.Item'Class;                                    -- Of the function by which the core sets a member that is a pointer.
                        label : in out unbounded_String);

   function  new_Item  (text  : in out unbounded_String)                       return Sealed.Pointer;     -- Of what makes an object of a class which C++ alone makes: it returns null.
end Absent;
