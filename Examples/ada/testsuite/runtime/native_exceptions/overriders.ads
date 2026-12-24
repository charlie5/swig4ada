with
     native_exceptions.Visitor,
     native_exceptions.Weigher.Director,
     native_exceptions.Status,
     interfaces.C;

package Overriders
--
--  Types which are declared in Ada and derived from classes of C++, each of which overrides a virtual function that
--  C++ calls, and throws an object of a class of C++ from it. They are at library level, as C++ calls their functions.
--
is
   use native_exceptions,
       interfaces.C;

   --  Derived from the class itself: C++ calls the override through the vtable which GNAT makes.
   --
   type Refuser is new Visitor.Item with null record;

   overriding
   function visit (Self : access Refuser;   the_Value : in int) return int;     -- Throws a 'Failure' of that code, less its sign, where the value is negative.
   pragma Convention (CPP, visit);


   --  Derived from the director of its class, as the function takes a structure by value: C++ calls the override
   --  through the class of the wrapper which is the director.
   --
   type Balance is new Weigher.Director.Item with null record;

   overriding
   function weigh (Self : access Balance;   the_Status : in Status.Item) return int;     -- Throws likewise, where the code is negative.
   pragma Convention (CPP, weigh);

end Overriders;
