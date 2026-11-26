with
     template_using_directive_typedef.Binding,
     template_using_directive_typedef.Holder,
     template_using_directive_typedef.Vector_Obj,
     template_using_directive_typedef.NSVec,
     template_using_directive_typedef.Vec,

     Checks;


procedure Tester
--
--  The case 'template_using_directive_typedef' of upstream's suite, after its Python test: an instance of a template
--  which is named through a 'using' declaration of the template in another namespace, through typedefs of it in that
--  namespace and in a class, and through a 'using namespace' directive, each of which is the instance in Ada.
--
is
   use template_using_directive_typedef,
       template_using_directive_typedef.Binding,
       Checks;

   the_Vector : constant Vector_Obj.Item := Vector_Obj.construct;
   the_Holder : constant Holder    .Item := Holder    .construct;

   as_NSVec   : constant NSVec.Item      := the_Vector;     -- Each a subtype of the instance.
   as_Vec     : constant Vec  .Item      := the_Vector;
begin
   Holder.holder_use1 (the_Holder, the_Vector, as_NSVec, the_Vector);
   Holder.holder_use2 (the_Holder, the_Vector, as_NSVec, the_Vector);
   Holder.holder_use3 (the_Holder, as_Vec, as_Vec, as_Vec);

   tns_holder_use    (as_Vec, as_Vec);
   tns_use           (the_Vector, as_NSVec, as_NSVec);
   global_holder_use (as_Vec);
   global_use        (the_Vector, as_NSVec, the_Vector);
   ns1_holder_use    (as_Vec);
   ns2_holder_use    (as_Vec, as_Vec, as_NSVec, the_Vector);

   check (True,                                                         "the instance, by each of the names which C++ gives it");

   finish;
end Tester;
