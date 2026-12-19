with
     interfaces.C;


package parser_forms_3_Callbacks
--
--  A function of Ada which C++ calls.
--
is
   function trebled (Value : in interfaces.C.int) return interfaces.C.int
     with Convention => C;

end parser_forms_3_Callbacks;
