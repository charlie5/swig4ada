package body Traces
is

   procedure note (Userdata : in swig.void_ptr;
                   Depth    : in interfaces.C.int;
                   Line     : in interfaces.C.Strings.chars_ptr)
   is
      pragma Unreferenced (Depth, Line);

      Count : Natural
        with Import,
             Address => Userdata;     -- The address of a count, which the tester gave.
   begin
      Count := Count + 1;
   end note;

end Traces;
