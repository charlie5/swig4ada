with
     c_library.ledger,
     c_library.reader,

     swig,
     interfaces.C;

package Callbacks
--
-- An Ada function which C calls. It is at library level, as its address is given to C.
--
is
   use interfaces.C;

   function add_to (Value : in int;   Context : in swig.void_ptr) return int
     with Convention => C;
   --
   -- Returns the value plus the 'int' which the context points to.


   the_Reader : aliased c_library.reader.Item;     -- Which 'open_it' gives.

   function open_it (the_Ledger : access c_library.ledger.Item;
                     Into       : in     c_library.reader.Pointer_Pointer) return int
     with Convention => C;
   --
   -- A function of a table of functions which Ada makes: it gives 'the_Reader', at the place 42, through the
   -- pointer to a pointer which C hands it.

end Callbacks;
