with
     director_pass_by_value.Caller,
     director_pass_by_value.Counter,

     Receivers,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'director_pass_by_value' of upstream's suite, after its Python test: a pure virtual function which takes,
--  by value, a class which C++ constructs (and so passes by a pointer to it), overridden in Ada and called by C++
--  through the vtable. As no director is between, the object is neither copied nor moved.
--
is
   use director_pass_by_value,
       interfaces.C,
       Checks;

   the_Caller   : constant Caller.Item := Caller.construct;
   the_Receiver : aliased  Receivers.Receiver;
begin
   Caller.call_virtualMethod (the_Caller, the_Receiver'unchecked_Access);
   check (Receivers.Received = 16#1234_5678#,                           "C++ calls the function of Ada, with the object which it passes by value");

   check (Counter.normal_constructor = 1 and Counter.destructor = 1,    "which is made and destructed once");
   check (Counter.copy_constructor = 0 and Counter.move_constructor = 0
      and Counter.copy_assignment  = 0 and Counter.move_assignment  = 0,     "and neither copied nor moved");

   finish;
end Tester;
