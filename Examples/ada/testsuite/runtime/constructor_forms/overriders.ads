with
     constructor_forms.Named,
     constructor_forms.Ranked,
     interfaces.C;

package Overriders
--
--  Types which are declared in Ada and derived from classes of C++ whose constructors take a string. An object of
--  one is an aggregate, whose parent is what a form of the constructor gives. They are at library level, as C++
--  calls their functions.
--
--  'Heavy' adds a component and overrides no function which returns its parent: were the form of a constructor a
--  primitive of that parent, and not a function of a package within its package, Ada would require the type to
--  override it, and this would not compile.
--
is
   use constructor_forms,
       interfaces.C;

   type Heavy is new Named.Item with
      record
         Load : int := 7;
      end record;

   overriding
   function weight (Self : access Heavy) return int;     -- Its load.
   pragma Convention (CPP, weight);


   type Raised is new Ranked.Item with null record;

   overriding
   function rank (Self : access Raised) return int;      -- Ten more than the class has.
   pragma Convention (CPP, rank);

end Overriders;
