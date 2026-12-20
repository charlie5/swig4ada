with
     system.Address_to_Access_Conversions;

package body ada_Functions
is
   package int_Conversions is new system.Address_to_Access_Conversions (int);


   function weigh (the_Sample : in Sample.Pointer) return double
   is
   begin
      return the_Sample.value * 10.0;
   end weigh;



   procedure collect (Value : in int;   Context : in swig.void_ptr)
   is
      Total : constant int_Conversions.Object_Pointer := int_Conversions.to_Pointer (Context);
   begin
      Total.all := Total.all + Value;
   end collect;



   function length_of (Name : in Strings.chars_ptr) return int
   is
   begin
      return int (Strings.Strlen (Name));
   end length_of;



   function make (Id : in int) return Sample.Item
   is
   begin
      return (id    => Id,
              value => 0.5);
   end make;



   procedure tell (To : in Listener.Pointer;   What : in int)
   is
   begin
      To.hear (What);
   end tell;



   procedure reset (the_Sample : in Sample.Pointer)
   is
   begin
      the_Sample.id    := 0;
      the_Sample.value := 0.0;
   end reset;

   function weight_of (the_Link : in Link.Pointer) return int
   is
   begin
      return the_Link.weight;
   end weight_of;



   procedure note_what (was_spent : in Budget.Pointer)
   is
   begin
      Spent := was_spent.room + long (was_spent.states);
   end note_what;



   function twice (Number : in int) return int
   is
   begin
      return 2 * Number;
   end twice;



   procedure count_up (By : in int)
   is
   begin
      Counted := Counted + By;
   end count_up;



   function add (Left : in int;   Right : in int) return int
   is
   begin
      return Left + Right;
   end add;



   function hop_back (the_Hop : access Hop.Item;   By : in int) return Hop_Pointer.Pointer
   is
   begin
      the_Hop.tag := the_Hop.tag - By;
      return Hop_Pointer.Pointer (the_Hop);
   end hop_back;



   function perform (the_Operation : access Operation.Item;   How : in Operation.speed;   By : in int) return Operation.status
   is
      use type Operation.speed;
   begin
      the_Operation.times := (if How = Operation.fast then 200 else 100) + By;
      return Operation.not_done;
   end perform;



   function choose (Width : in Operation.wide;   State : in Operation.status) return Operation.speed
   is
      use type Operation.wide,
               Operation.status;
   begin
      return (if Width = Operation.low and State = Operation.done then Operation.fast
                                                                  else Operation.slow);
   end choose;



   function widen (How : in Operation.speed) return Operation.wide
   is
      use type Operation.speed;
   begin
      return (if How = Operation.slow then Operation.big
                                      else Operation.low);
   end widen;


end ada_Functions;
