with
     handles.Watcher,
     interfaces.C;

package Watchers
--
--  A type which is declared in Ada and derived from a class of C++, one of whose virtual functions takes a type
--  that the interface file alone declares. That one is called through its function of the wrapper, and is C++'s
--  alone; Ada overrides the other.
--
is
   use handles,
       interfaces.C;

   type Item is new Watcher.Item with null record;

   overriding
   function count (Self : access Item) return int;

   pragma Convention (CPP, count);

end Watchers;
