package body parser_forms_3_Callbacks
is
   use type interfaces.C.int;

   function trebled (Value : in interfaces.C.int) return interfaces.C.int is (3 * Value);

end parser_forms_3_Callbacks;
