with
     parser_forms_7.Encoded,
     interfaces.C;

package Encoders
--
--  A class of Ada which is derived from an abstract class of C++.
--
is
   type Item is new parser_forms_7.Encoded.item with null record;

   overriding
   function encode (Self : access Item;   arg_1 : in interfaces.C.int) return interfaces.C.int;

end Encoders;
