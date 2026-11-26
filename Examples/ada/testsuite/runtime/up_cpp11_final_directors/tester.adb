with
     cpp11_final_directors.Base,
     cpp11_final_directors.Derived,
     cpp11_final_directors.BaseFinalDestructor,
     cpp11_final_directors.BaseFinalDestructor2,

     Methods,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp11_final_directors' of upstream's suite, after its Python test: virtual functions which are 'final',
--  among them a destructor, each of which keeps its place in the vtable, so that a function after one is overridden
--  in Ada and reached through it.
--
is
   use cpp11_final_directors,
       interfaces.C,
       Checks;

   the_Derived  : aliased Derived.Item := Derived.Item (Derived.construct);
   the_Derived2 : aliased Methods.Derived2;

   as_Derived   : constant access Derived.Item'Class := the_Derived2'Access;

   the_Final    : aliased BaseFinalDestructor .Item := BaseFinalDestructor .Item (BaseFinalDestructor .construct);
   the_Final2   : aliased BaseFinalDestructor2.Item := BaseFinalDestructor2.Item (BaseFinalDestructor2.construct);
begin
   check (Derived.meth (the_Derived'Access) = 2,                        "a virtual function after one which is final");
   check (Derived.meth (as_Derived) = 3,                                "and the function of Ada which overrides it, by the vtable");
   check (Derived.derivedmeth (as_Derived) = 1,                         "the final function, in its place");

   Base.basemeth (Base.Item'Class (the_Derived2));
   BaseFinalDestructor .basefinalmeth (the_Final);
   BaseFinalDestructor2.basefinalmeth (the_Final2);
   check (True,                                                         "the final functions of classes whose destructor is final");

   Derived.destruct_0 (Derived.Item (the_Derived2));
   Derived.destruct_0 (the_Derived);
   finish;
end Tester;
