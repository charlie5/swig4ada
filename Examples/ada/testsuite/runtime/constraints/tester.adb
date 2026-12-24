with
     constraints.Binding,
     constraints.normal_Hook,
     constraints.safe_Hook,
     constraints.auto_Hook,
     constraints.normal_Lone,
     constraints.safe_Lone,

     interfaces.C,

     Checks;


procedure Tester
--
--  The constraints of the members of an instance of a class template, which C++ weighs for each instance: a member whose
--  constraint does not hold is none of it, and of two whose constraints are opposite the one which holds is chosen. The
--  wrapper calls no member which C++ does not give the instance (a constraint which the tool did not weigh made a wrapper
--  which did not compile), and an instance is passed as G++ passes it: 'normal_Hook', whose members which hold are all
--  defaulted, as a plain record; and 'normal_Lone', whose one copy constructor does not hold, by C++ alone.
--
is
   use constraints,
       constraints.Binding,
       Checks;

   package C renames interfaces.C;

   use type C.int;

begin
   Constructors_and_Copies :
   declare
      the_Normal : aliased normal_Hook.Item := normal_Hook.construct;
      the_Safe   : aliased safe_Hook.Item   := safe_Hook.construct;
      the_Auto   : aliased auto_Hook.Item   := auto_Hook.construct;
      the_Given  :         safe_Hook.Item   := safe_Hook.construct (5);
   begin
      check (    normal_Hook.value (the_Normal) = 10
             and safe_Hook.value   (the_Safe)   = 21
             and auto_Hook.value   (the_Auto)   = 22,                "of two default constructors of opposite constraints, the one which holds in the instance");

      check (safe_Hook.value (the_Given) = 51,                       "a constructor which one instance alone declares");

      declare
         the_normal_Copy : normal_Hook.Item := normal_Hook.construct (the_Normal'unchecked_Access);
         the_safe_Copy   : safe_Hook.Item   := safe_Hook.construct   (the_Safe'unchecked_Access);
         the_auto_Copy   : auto_Hook.Item   := auto_Hook.construct   (the_Auto'unchecked_Access);
      begin
         check (    normal_Hook.value (the_normal_Copy) = 10
                and safe_Hook.value   (the_safe_Copy)   = 31
                and auto_Hook.value   (the_auto_Copy)   = 32,        "of two copy constructors of opposite constraints, the one which holds, trivial or not");
      end;

      check (    by_value_normal (the_Normal) = 10
             and by_value_safe   (the_Safe)   = 31,                  "instances which are given by value, and copied by the constructor of each");
   end Constructors_and_Copies;


   Members_of_some_Instances :
   declare
      the_Normal : normal_Hook.Item := normal_Hook.construct;
      the_Safe   : safe_Hook.Item   := safe_Hook.construct;
      the_Auto   : auto_Hook.Item   := auto_Hook.construct;
   begin
      check (    safe_Hook.only_safe (the_Safe) = 102
             and safe_Hook.linked    (the_Safe) = 202
             and auto_Hook.linked    (the_Auto) = 202,               "members whose constraint is a comparison, or two of them joined by '||'");
      check (    safe_Hook.both      (the_Safe) = 302
             and auto_Hook.both      (the_Auto) = 302,               "and two joined by '&&', one of which names a static member of the class");
      check (    normal_Hook.sized   (the_Normal) = 401
             and safe_Hook.sized     (the_Safe)   = 402,             "and one of 'sizeof'");
      check (    normal_Hook.by_concept (the_Normal) = 501
             and safe_Hook.by_concept   (the_Safe)   = 502
             and auto_Hook.by_concept   (the_Auto)   = 502
             and normal_Hook.by_trait   (the_Normal) = 601
             and safe_Hook.by_trait     (the_Safe)   = 602
             and auto_Hook.by_trait     (the_Auto)   = 602,          "constraints which the tool does not work out are kept, in every instance");
   end Members_of_some_Instances;


   A_lone_Copy :
   declare
      the_Lone      :         constant normal_Lone.Pointer := normal_Lone.new_Item;
      the_safe_Lone : aliased          safe_Lone.Item      := safe_Lone.construct;
   begin
      normal_Lone.kept (the_Lone).all := 4;

      check (    normal_Lone.value (the_Lone.all) = 40
             and by_reference_lone (the_Lone)     = 40,              "an instance which can be neither copied nor moved, which C++ alone makes");

      made_lone (Result => the_Lone);
      check (normal_Lone.value (the_Lone.all) = 10,                  "and one which a function returns, given through 'Result'");
      normal_Lone.delete (the_Lone);

      declare
         the_Copy : safe_Lone.Item := safe_Lone.construct (the_safe_Lone'unchecked_Access);
      begin
         check (    safe_Lone.value    (the_safe_Lone) = 11
                and safe_Lone.value    (the_Copy)      = 21
                and by_value_safe_lone (the_safe_Lone) = 21,         "an instance in which the copy constructor holds");
      end;
   end A_lone_Copy;


   finish;
end Tester;
