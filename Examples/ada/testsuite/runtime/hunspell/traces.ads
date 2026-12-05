with
     swig,
     interfaces.C.Strings;


package Traces
--
--  What the library says of each decision which it makes of a word: a procedure of Ada which the library calls, with
--  the address which was given with the procedure.
--
is
   procedure note (Userdata : in swig.void_ptr;
                   Depth    : in interfaces.C.int;
                   Line     : in interfaces.C.Strings.chars_ptr)
     with Convention => C;

end Traces;
