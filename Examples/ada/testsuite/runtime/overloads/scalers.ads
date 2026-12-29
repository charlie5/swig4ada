with
     overloads.Scaler,
     interfaces.C;

package Scalers
--
--  A type which is declared in Ada and derived from a class of C++ whose virtual functions are overloaded for types
--  which Ada tells apart and the model has as subtypes of one type: a 'double' and a 'long double', a 'wchar_t' and a
--  'char16_t'. It overrides each, and is at library level, as C++ calls its functions.
--
is
   use overloads,
       interfaces.C;

   type Item is new Scaler.item with null record;

   overriding
   function scale (Self : access Item;   arg_1 : in double)      return int;     -- 22.
   overriding
   function scale (Self : access Item;   arg_1 : in long_double) return int;     -- 23.
   overriding
   function mark  (Self : access Item;   arg_1 : in wchar_t)     return int;     -- 24.
   overriding
   function mark  (Self : access Item;   arg_1 : in char16_t)    return int;     -- 25.

   pragma Convention (CPP, scale);
   pragma Convention (CPP, mark);

end Scalers;
