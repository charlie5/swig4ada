package body parser_forms_2_Callbacks
is
   use type interfaces.C.int;

   function doubled (Value : in interfaces.C.int) return interfaces.C.int is (2 * Value);
   function squared (Value : in interfaces.C.int) return interfaces.C.int is (Value * Value);

end parser_forms_2_Callbacks;
