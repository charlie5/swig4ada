with
     interfaces.C,
     System;

package Swig
--
-- Contains Swig related C type definitions not available in the 'interfaces.C' package family.
--
is
   pragma Pure;

   use Interfaces;

   ---------------------
   --  Elementary types.
   --

   subtype void                is System.Address;
   subtype void_ptr            is System.Address;

   subtype opaque_structure    is System.Address;
   subtype incomplete_class    is System.Address;


   subtype long_Long           is long_long_Integer;
   type    unsigned_long_Long  is mod 2 ** 64;

   type    intptr_t            is range -(2 ** (Standard'Address_Size - Integer'(1))) .. +(2 ** (Standard'Address_Size - Integer'(1)) - 1);
   type   uintptr_t            is mod 2 ** Standard'Address_Size;


   subtype int8_t              is interfaces.Integer_8;
   subtype int16_t             is interfaces.Integer_16;
   subtype int32_t             is interfaces.Integer_32;
   subtype int64_t             is interfaces.Integer_64;

   subtype uint8_t             is interfaces.unSigned_8;
   subtype uint16_t            is interfaces.unSigned_16;
   subtype uint32_t            is interfaces.unSigned_32;
   subtype uint64_t            is interfaces.unSigned_64;

   subtype int128              is interfaces.Integer_128;      -- '__int128' of GCC and Clang, which a machine of 64 bits has.
   subtype unsigned_int128     is interfaces.unSigned_128;

   subtype bool                is C.C_bool;                    -- The 'bool' of C and of C++: a Boolean of the convention of C, of one byte, whose
                                                               -- values are 'interfaces.C.True' and 'interfaces.C.False'. (Until 2026-12-28 it was
                                                               -- a number, 'C.plain_char', which a program held against 0.)

   --  A C++ 'std::string' is declared in 'swig.std_Strings'.


   ---------------------
   --  Elementary Arrays
   --

   type void_ptr_Array           is array (C.size_t range <>) of aliased swig.void_ptr;
   type size_t_Array             is array (C.size_t range <>) of aliased C.Size_t;
   type bool_Array               is array (C.size_t range <>) of aliased swig.bool;

   type signed_char_Array        is array (C.size_t range <>) of aliased C.signed_Char;
   type unsigned_char_Array      is array (C.size_t range <>) of aliased C.unsigned_Char;

   type short_Array              is array (C.size_t range <>) of aliased C.Short;
   type int_Array                is array (C.size_t range <>) of aliased C.Int;
   type long_Array               is array (C.size_t range <>) of aliased C.Long;
   type long_long_Array          is array (C.size_t range <>) of aliased swig.long_Long;

   type unsigned_short_Array     is array (C.size_t range <>) of aliased C.unsigned_Short;
   type unsigned_Array           is array (C.size_t range <>) of aliased C.Unsigned;
   type unsigned_long_Array      is array (C.size_t range <>) of aliased C.unsigned_Long;
   type unsigned_long_long_Array is array (C.size_t range <>) of aliased swig.unsigned_long_Long;


   type int8_t_Array             is array (C.size_t range <>) of aliased swig.int8_t;
   type int16_t_Array            is array (C.size_t range <>) of aliased swig.int16_t;
   type int32_t_Array            is array (C.size_t range <>) of aliased swig.int32_t;
   type int64_t_Array            is array (C.size_t range <>) of aliased swig.int64_t;

   type uint8_t_Array            is array (C.size_t range <>) of aliased swig.uint8_t;
   type uint16_t_Array           is array (C.size_t range <>) of aliased swig.uint16_t;
   type uint32_t_Array           is array (C.size_t range <>) of aliased swig.uint32_t;
   type uint64_t_Array           is array (C.size_t range <>) of aliased swig.uint64_t;

   type int128_Array             is array (C.size_t range <>) of aliased swig.int128;
   type unsigned_int128_Array    is array (C.size_t range <>) of aliased swig.unsigned_int128;

   type intptr_t_Array           is array (C.size_t range <>) of aliased swig.intptr_t;
   type uintptr_t_Array          is array (C.size_t range <>) of aliased swig.uintptr_t;
   type ptrdiff_t_Array          is array (C.size_t range <>) of aliased C.ptrdiff_t;


   type float_Array              is array (C.size_t range <>) of aliased C.c_Float;
   type double_Array             is array (C.size_t range <>) of aliased C.Double;
   type long_double_Array        is array (C.size_t range <>) of aliased C.long_Double;


   ------------------------------
   --  Pointers to class members.
   --
   --  As the Itanium C++ ABI lays them out (GCC and Clang, on each machine but Windows): a pointer to a member
   --  function is the address of the function, or one more than the place of a virtual function in the vtable,
   --  and the adjustment of 'this'; a pointer to a member variable is its offset in the object, or -1 for none.
   --  Neither is of use in Ada but to be given back to C++.
   --

   type member_function_Pointer is
      record
         Code       : System.Address;
         Adjustment : C.ptrdiff_t;
      end record;

   pragma Convention (C, member_function_Pointer);


   type member_data_Pointer is
      record
         Offset : C.ptrdiff_t;
      end record;

   pragma Convention (C, member_data_Pointer);




end Swig;
