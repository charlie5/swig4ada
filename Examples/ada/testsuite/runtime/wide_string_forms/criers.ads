with
     wide_string_forms.Herald,
     swig.Pointers,
     interfaces.C;

package Criers
--
--  A type which is declared in Ada and derived from a class of C++, and overrides virtual functions which take and
--  return a string of wide characters. It is at library level, as C++ calls its functions.
--
is
   use wide_string_forms,
       interfaces.C;

   --  It overrides the functions themselves, which take and return a pointer to the characters. The forms which take
   --  and return a 'Wide_String' are of the class-wide type, and reach these by the calls which they make.
   --
   type Crier is new Herald.Item with null record;

   overriding
   function motto (Self : access Crier) return swig.Pointers.wchar_t_Pointer;                                    -- "cried", and a euro.
   pragma Convention (CPP, motto);

   overriding
   function weigh (Self : access Crier;   words : in swig.Pointers.wchar_t_Pointer) return int;                  -- Twice what the class has.
   pragma Convention (CPP, weigh);

   overriding
   function seal  (Self : access Crier) return swig.Pointers.char32_t_Pointer;                                   -- "wax", and a character beyond 16 bits.
   pragma Convention (CPP, seal);

end Criers;
