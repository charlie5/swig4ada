package body Reports
is

   procedure note (Message : in swig.std_Strings.std_string_Pointer;
                   Closure : in swig.void_ptr)
   is
      Count : Natural
        with Import,
             Address => Closure;     -- The closure is the address of a count, which the tester gave.
   begin
      Count := Count + 1;
      Last  := ada.Strings.unbounded.to_unbounded_String (swig.std_Strings.to_Ada (Message.all));
   end note;

end Reports;
