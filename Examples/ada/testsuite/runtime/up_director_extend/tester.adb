with
     director_extend.SpObject,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'director_extend' of upstream's suite, after its Python test: a virtual function which '%extend' adds to a
--  class with a director, which is no member of it and so is a function of the wrapper, and a function which '%extend'
--  adds that names the director of the swig runtime. The copy constructor of the class is private.
--
is
   use director_extend,
       interfaces.C,
       Checks;

   the_Object : aliased SpObject.Item := SpObject.Item (SpObject.construct);
begin
   check (SpObject.dummy (the_Object'Access) = 666,                     "a virtual function which '%extend' adds");
   check (SpObject.dummy (the_Object'Access) = 666,                     "called a second time");
   check (SpObject.getFooBar (the_Object'Access) = 666,                 "the function of the class which it calls");
   check (SpObject.ExceptionMethod (the_Object'Access) > 0,             "and one which names the director of the swig runtime");

   SpObject.destruct_0 (the_Object);
   finish;
end Tester;
