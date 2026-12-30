with
     interfaces.C,
     system;

package Wrong
--
-- A spec which is written by hand, for './check_arguments' to find what differs from the wrapper beside it
-- ('example_wrap.cxx'). Each subprogram whose name has 'same' is as the wrapper has it, and each other is not.
--
is
   use interfaces;

   type Plain is
      record
         a : aliased C.int;
         b : aliased C.int;
      end record;

   pragma Convention (C, Plain);

   type Made is limited
      record
         a : aliased C.int;
      end record;

   pragma Import (CPP, Entity => Made);

   type Made_view is access all Made;
   type Handle    is new system.Address;


   -- As the wrapper has them.
   --
   function  same_number    (a : in C.int)   return C.int;
   function  same_address   (a : in Handle)  return system.Address;
   procedure same_reference (a : in out C.int;
                             b : in     Plain);
   procedure same_string    (a : in Handle);
   function  same_plain                      return Plain;
   function  same_made                       return Made;
   procedure same_quiet     (a : in C.int);
   procedure destruct       (Self : in out Made);

   function  construct                       return Made;
   pragma    CPP_Constructor (construct, "ada_new_same_made_0");

   function  construct      (a : in C.int;
                             b : in Made_view) return Made;
   pragma    CPP_Constructor (construct, "ada_new_same_made_1");

   function  construct      (a : in C.int)   return Made;
   pragma    CPP_Constructor (construct, "ada_new_same_shape");


   -- Otherwise than the wrapper has them.
   --
   procedure number_as_address   (a : in C.int);
   procedure number_as_reference (a : in C.int);
   procedure number_as_string    (a : in C.int);
   procedure address_as_number   (a : in Handle);
   procedure address_as_plain    (a : in Plain);
   function  result_a_number                 return system.Address;
   function  result_an_address               return C.long;
   function  result_none                     return Plain;
   procedure one_more            (a : in C.int);

   function  construct           (a : in C.long)  return Made;
   pragma    CPP_Constructor (construct, "ada_new_wrong_no_place");

   function  construct           (a : in C.short) return Made;
   pragma    CPP_Constructor (construct, "ada_new_wrong_plain");

   function  construct           (a : in C.char)  return Made;
   pragma    CPP_Constructor (construct, "ada_new_wrong_pointer");

   function  construct           (a : in Handle)  return Made;
   pragma    CPP_Constructor (construct, "ada_new_wrong_argument");

   function  construct           (a : in C.double) return Made;
   pragma    CPP_Constructor (construct, "ada_new_wrong_count");

   function  construct           (a : in C.unsigned) return Made;
   pragma    CPP_Constructor (construct, "ada_new_wrong_returned");


private

   pragma Import (C,   same_number,         "Ada_same_number");
   pragma Import (C,   same_address,        "Ada_same_address");
   pragma Import (C,   same_reference,      "Ada_same_reference");
   pragma Import (C,   same_string,         "Ada_same_string");
   pragma Import (C,   same_plain,          "Ada_same_plain");
   pragma Import (CPP, same_made,           "Ada_same_made");
   pragma Import (C,   same_quiet,          "Ada_same_quiet");
   pragma Import (CPP, destruct,            "ada_destruct_made");

   pragma Import (C,   number_as_address,   "Ada_number_as_address");
   pragma Import (C,   number_as_reference, "Ada_number_as_reference");
   pragma Import (C,   number_as_string,    "Ada_number_as_string");
   pragma Import (C,   address_as_number,   "Ada_address_as_number");
   pragma Import (C,   address_as_plain,    "Ada_address_as_plain");
   pragma Import (C,   result_a_number,     "Ada_result_a_number");
   pragma Import (C,   result_an_address,   "Ada_result_an_address");
   pragma Import (C,   result_none,         "Ada_result_none");
   pragma Import (C,   one_more,            "Ada_one_more");

end Wrong;
