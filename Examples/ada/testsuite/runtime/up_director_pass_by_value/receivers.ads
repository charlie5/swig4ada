with
     director_pass_by_value.DirectorPassByValueAbstractBase,
     director_pass_by_value.PassedByValue,
     interfaces.C;

package Receivers
--
--  A class which is declared in Ada and derived from an abstract class, whose pure virtual function takes a class
--  which C++ constructs, by value, and which C++ calls through the vtable. It notes the value which it is given.
--
is
   use director_pass_by_value,
       interfaces.C;

   type Receiver is new DirectorPassByValueAbstractBase.Item with null record;

   overriding
   procedure virtualMethod (Self : in out Receiver;
                            pbv  : in     PassedByValue.Item);

   pragma Convention (CPP, virtualMethod);

   Received : int := 0;

end Receivers;
