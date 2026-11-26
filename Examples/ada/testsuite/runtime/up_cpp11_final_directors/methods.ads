with
     cpp11_final_directors.Derived,
     interfaces.C;

package Methods
--
--  A class which is declared in Ada and derived from 'Derived', whose virtual function follows one which is 'final'
--  in the vtable, and is overridden here.
--
is
   use cpp11_final_directors,
       interfaces.C;

   type Derived2 is new Derived.Item with null record;

   overriding
   function meth (Self : access Derived2) return int;

   pragma Convention (CPP, meth);

end Methods;
