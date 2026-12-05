with
     swig.std_Strings,
     ada.Strings.unbounded;


package Reports
--
--  What the library says of a document which it cannot read: a procedure of Ada which the library calls, with the
--  text as a string of C++ and the address which was given with the procedure.
--
is
   Last : ada.Strings.unbounded.unbounded_String;     -- The text of the last report.

   procedure note (Message : in swig.std_Strings.std_string_Pointer;
                   Closure : in swig.void_ptr)
     with Convention => C;

end Reports;
