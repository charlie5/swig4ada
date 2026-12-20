with
     callbacks.Sample,
     callbacks.Listener,
     callbacks.Link,
     callbacks.Budget,
     callbacks.Hop,
     callbacks.Operation,
     callbacks.Hop_Pointer,

     swig,
     interfaces.C.Strings;

package ada_Functions
--
-- Functions of Ada which C++ calls. They are at library level, as their addresses are given to C++.
--
is
   use callbacks,
       interfaces.C;

   function  weigh     (the_Sample : in Sample.Pointer)                    return double        with Convention => C;
   procedure collect   (Value      : in int;   Context : in swig.void_ptr)                      with Convention => C;
   function  length_of (Name       : in Strings.chars_ptr)                 return int           with Convention => C;
   function  make      (Id         : in int)                               return Sample.Item   with Convention => C;
   procedure tell      (To         : in Listener.Pointer;   What : in int)                      with Convention => C;
   procedure reset     (the_Sample : in Sample.Pointer)                                         with Convention => C;
   function  weight_of (the_Link   : in Link.Pointer)                      return int           with Convention => C;
   procedure note_what (was_spent  : in Budget.Pointer)                                         with Convention => C;
   function  twice     (Number     : in int)                               return int           with Convention => C;

   Spent : long := 0;     -- What 'note_what' was last told.

   procedure count_up  (By         : in int)                                                    with Convention => C;
   function  add       (Left       : in int;   Right : in int)             return int           with Convention => C;

   Counted : int := 0;    -- The sum of what 'count_up' was told.

   function  hop_back  (the_Hop    : access Hop.Item;   By : in int)       return Hop_Pointer.Pointer   with Convention => C;

   function  perform   (the_Operation : access Operation.Item;   How : in Operation.speed;   By : in int)   return Operation.status   with Convention => C;
   function  choose    (Width : in Operation.wide;   State : in Operation.status)                           return Operation.speed    with Convention => C;
   function  widen     (How   : in Operation.speed)                                                         return Operation.wide     with Convention => C;

end ada_Functions;
