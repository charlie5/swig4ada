with
     interfaces.C;


package parser_forms_2_Callbacks
--
--  Functions of Ada which C++ calls.
--
is
   function doubled (Value : in interfaces.C.int) return interfaces.C.int
     with Convention => C;

   function squared (Value : in interfaces.C.int) return interfaces.C.int
     with Convention => C;

end parser_forms_2_Callbacks;
