with
     refcount.Binding,
     refcount.A,
     refcount.B,
     refcount.Factory,
     refcount.RCObj,
     refcount.RCObjBase,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'refcount' of upstream's suite, after its Python test: objects which are counted
--  ('%refobject', '%unrefobject'), and functions which give a new one ('%newobject').
--
--  Python holds an object by a proxy, which takes a reference when it is made and gives it back
--  when it is dropped. Ada has no proxy: a function which gives a new object takes the reference
--  for its caller, and 'free_<function>' gives it back, which deletes the object where it was
--  the last. So the counts here are those of upstream's test less its proxies.
--
is
   use refcount,
       refcount.Binding,
       interfaces.C,
       Checks;

   use type A.Pointer;

   function Count (the_Object : access RCObj.Item'Class) return int
   is (RCObjBase.ref_count (RCObj.as_RCObjBase (the_Object)));

   the_A       : aliased A.Item       := A.Item (A.construct);
   an_A        : constant A.Pointer   := the_A'unchecked_Access;
   the_Factory : aliased Factory.Item := Factory.construct;

   Held        : int with Unreferenced;
   b1, b2, b4,
   b5, b6, b7  : B.Pointer;
begin
   check (Count (the_A'Access) = 0,                       "an object which nothing refers to");

   --  The tester holds a reference of its own, so that the object, which Ada declared, is not deleted
   --  when the last of the others is given back.
   --
   Held := RCObjBase.addref (RCObj.as_RCObjBase (the_A'Access));
   check (Count (the_A'Access) = 1,                       "is counted once it is referred to");

   b1 := B.create (an_A);
   b2 := B.create (an_A);

   check (Count (the_A'Access) = 3,                       "each object which keeps it refers to it");
   check (Count (b1) = 1 and Count (b2) = 1,              "and a new object is referred to by its caller");
   check (B.get_a (b2) = an_A,                            "the object which is kept is the one which was given");

   --  The functions which give a new object.
   --
   b4 := B.cloner (b2);
   check (Count (b4) = 1,                                 "a member function gives a new object, with a reference");

   b5 := global_create (an_A);
   check (Count (b5) = 1,                                 "so does a function of no class");

   b6 := Factory.create (an_A);
   check (Count (b6) = 1,                                 "and a static one");

   b7 := Factory.create2 (the_Factory, an_A);
   check (Count (b7) = 1,                                 "and one of another class");

   check (Count (the_A'Access) = 7,                       "each of them refers to the object which it keeps");

   --  Giving back the reference of the caller deletes each, which gives back its own.
   --
   B      .free_cloner        (b4);
   free_global_create         (b5);
   Factory.free_create        (b6);
   Factory.free_create2       (b7);

   check (Count (the_A'Access) = 3,                       "an object which is freed gives back the reference which it kept");

   B.free_create (b2);
   B.free_create (b1);

   check (Count (the_A'Access) = 1,                       "and the last of them leaves that of the tester alone");

   A.destruct_0 (the_A);
   finish;
end Tester;
