with
     parser_forms_4.Container,
     interfaces.C;

package containers_4
--
--  A type which is declared in Ada, and derived from an abstract C++ class of whose pure virtual functions three take or
--  return a class which is only declared. Place holders have the places of those, which are overridden here as the one
--  which is bound is, so that an object of the type can be made.
--
is
   use parser_forms_4,
       interfaces.C;

   type Crate is new Container.Item with null record;

   overriding
   function  add               (Self : access Crate;   n : in int) return int;

   overriding
   procedure unbound_virtual_1 (Self : in out Crate) is null;

   overriding
   procedure unbound_virtual_2 (Self : in out Crate) is null;

   overriding
   procedure unbound_virtual_3 (Self : in out Crate) is null;

   pragma Convention (CPP, add);
   pragma Convention (CPP, unbound_virtual_1);
   pragma Convention (CPP, unbound_virtual_2);
   pragma Convention (CPP, unbound_virtual_3);

end containers_4;
