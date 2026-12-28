with
     interfaces.C.Pointers,
     interfaces.C.Strings,
     ada.Finalization;

package swig.std_Strings
--
-- The C++ 'std::string'.
--
-- C++ passes and returns a string through a hidden pointer, and only C++ can construct one, so the type is
-- limited and of convention CPP. An object declared with no initial value is an empty string.
--
-- The subprograms are imported from functions which are part of a wrapper file whose interface file includes
-- 'std_string.i'. A program which uses this package must therefore be linked with such a wrapper.
--
is
   use Interfaces;

   --  The layout is that of GNU libstdc++ since its C++11 ABI (GCC 5): a pointer to the characters,
   --  the length, and a buffer which holds a short string or else the capacity.
   --
   type std_String is limited
      record
         M_dataplus      : swig.void_ptr;
         M_string_length : C.size_t;
         M_local_buf     : C.char_array (0 .. 15);
      end record;

   pragma Import (CPP, Entity => std_String);

   function  to_std_String return std_String;
   pragma CPP_Constructor (to_std_String, "swig_ada_std_string_construct");

   function  to_std_String (From : in C.char_array) return std_String;     -- 'From' is nul terminated, as 'interfaces.C.to_C' gives.
   pragma CPP_Constructor (to_std_String, "swig_ada_std_string_construct_from_chars");

   function  to_std_String (From : in C.char_array;   Count : in C.size_t) return std_String;
   pragma CPP_Constructor (to_std_String, "swig_ada_std_string_construct_counted");
   --
   -- A string of the first 'Count' characters of 'From', a nul among them too: a string of C++ is its characters
   -- and their number, and need end at no nul. (2026-12-26; a wrapper which an earlier tool wrote has no such
   -- function, and a program which calls this one is then not linked.)
   --
   --    the_Bytes : constant C.char_array := C.to_C (the_Text);                              -- With a nul after them.
   --    the_Name  : aliased  std_String   := to_std_String (the_Bytes, the_Text'Length);     -- All of 'the_Text'.


   type std_string_Array         is array (C.size_t range <>) of aliased std_String;

   type std_string_Pointer       is access all std_String;                 -- A limited type cannot be the element of an 'interfaces.C.Pointers'.
   pragma Convention (C, std_string_Pointer);

   type std_string_pointer_Array is array (C.size_t range <>) of aliased std_string_Pointer;

   package c_std_string_pointer_Pointers is new C.Pointers (Index              => C.size_t,
                                                            Element            => std_string_Pointer,
                                                            element_Array      => std_string_pointer_Array,
                                                            default_Terminator => null);
   subtype std_string_pointer_Pointer    is c_std_string_pointer_Pointers.Pointer;


   --------------
   --  Operations
   --

   function  c_str    (Self : in     std_String) return C.Strings.chars_ptr;     -- The characters remain the property of 'Self'.
   function  Length   (Self : in     std_String) return C.size_t;

   function  to_Ada   (Self : in     std_String) return String;
   --
   -- Every character of the string, as many as 'Length' counts, a nul among them too. (Until 2026-12-26 it gave
   -- those ahead of the first nul.)

   procedure assign   (Self : in out std_String;   From : in C.char_array)       -- 'From' is nul terminated.
     with Import        => True,
          Convention    => C,
          External_Name => "swig_ada_std_string_assign";

   procedure assign   (Self : in out std_String;   From : in C.char_array;   Count : in C.size_t)
     with Import        => True,
          Convention    => C,
          External_Name => "swig_ada_std_string_assign_counted";
   --
   -- The first 'Count' characters of 'From' become those of the string, a nul among them too (2026-12-26, as the
   -- constructor which is given a count).

   procedure destruct (Self : in out std_String);
   --
   -- Ada does not call the destructor of a C++ object, so a string which has been constructed
   -- is destructed by this call, or else by a guard.


   ----------
   --  Guards
   --

   type Guard (Target : not null access std_String) is new ada.Finalization.limited_Controlled with private;
   --
   -- A guard which is declared after a string destructs it when the guard leaves its own scope, however that is left.
   --
   --    the_Name  : aliased std_String := to_std_String (to_C ("abc"));
   --    the_Guard : Guard (the_Name'Access);
   --
   -- (The generic 'swig.Guards' is for a class which is a tagged type, which this string is not.)



private

   pragma Import (C, c_str,    "swig_ada_std_string_c_str");
   pragma Import (C, Length,   "swig_ada_std_string_length");
   pragma Import (C, destruct, "swig_ada_std_string_destruct");


   type Guard (Target : not null access std_String) is new ada.Finalization.limited_Controlled with null record;

   overriding
   procedure finalize (Self : in out Guard);

end swig.std_Strings;
