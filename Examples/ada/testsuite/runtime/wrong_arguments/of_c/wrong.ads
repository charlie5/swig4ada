with
     interfaces.C,
     system;

package Wrong
--
-- A spec which is written by hand, for './check_arguments' to find what differs from the wrapper beside it
-- ('example_wrap.c'). Each subprogram whose name has 'same' is as the wrapper has it, and each other is not.
--
is
   use interfaces;

   type Pair is
      record
         a : aliased C.int;
         b : aliased C.int;
      end record;

   pragma Convention (C, Pair);

   type    Handle   is new system.Address;
   subtype Count    is C.int;
   type    Callback is access function (a : in C.int;   b : in C.int) return C.int;
   type    Numbers  is array (C.size_t range 0 .. 3) of aliased C.int;

   pragma Convention (C, Callback);
   pragma Convention (C, Numbers);


   -- As the wrapper has them.
   --
   function  same_number   (a : in Count)    return C.int;
   function  same_address  (a : in Handle)   return system.Address;
   procedure same_nothing;
   function  same_several  (a : in     C.int;
                            b : access C.double;
                            l : in     C.char;
                            d : in     Pair) return C.double;
   procedure same_callback (a : in Callback);
   procedure same_array    (a : in Numbers);
   procedure same_out      (a :    out C.int;
                            b : in out Pair);
   function  same_record                     return Pair;
   function  same_access                     return access C.int;
   function  same_aspect   (a : in C.C_float) return C.C_float
     with Import, Convention => C, External_Name => "Ada_same_aspect";


   -- Otherwise than the wrapper has them.
   --
   procedure number_as_address (a : in C.int);
   procedure address_as_number (a : in Handle);
   procedure record_by_value   (a : in C.long);
   function  result_a_number                 return system.Address;
   function  result_an_address               return C.long;
   function  result_none                     return C.int;
   procedure result_given;
   function  result_a_record                 return Handle;
   procedure one_more          (a : in C.int);
   procedure one_fewer         (a : in C.int;
                                b : in C.int);
   procedure aspect_differs    (a : in C.double)
     with Import, Convention => C, External_Name => "Ada_aspect_differs";


private

   pragma Import (C, same_number,       "Ada_same_number");
   pragma Import (C, same_address,      "Ada_same_address");
   pragma Import (C, same_nothing,      "Ada_same_nothing");
   pragma Import (C, same_several,      "Ada_same_several");
   pragma Import (C, same_callback,     "Ada_same_callback");
   pragma Import (C, same_array,        "Ada_same_array");
   pragma Import (C, same_out,          "Ada_same_out");
   pragma Import (C, same_record,       "Ada_same_record");
   pragma Import (C, same_access,       "Ada_same_access");

   pragma Import (C, number_as_address, "Ada_number_as_address");
   pragma Import (C, address_as_number, "Ada_address_as_number");
   pragma Import (C, record_by_value,   "Ada_record_by_value");
   pragma Import (C, result_a_number,   "Ada_result_a_number");
   pragma Import (C, result_an_address, "Ada_result_an_address");
   pragma Import (C, result_none,       "Ada_result_none");
   pragma Import (C, result_given,      "Ada_result_given");
   pragma Import (C, result_a_record,   "Ada_result_a_record");
   pragma Import (C, one_more,          "Ada_one_more");
   pragma Import (C, one_fewer,         "Ada_one_fewer");

end Wrong;
