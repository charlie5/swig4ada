with
     nested_in_template.AbstractBase,
     nested_in_template.ConcreteDerived,

     swig,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'nested_in_template' of upstream's suite, after its Python test: classes nested in an explicit specialisation
--  of a class template, an abstract one and one derived from it, whose member is reached by functions, as it is a
--  member of a type extension, and whose virtual function is called through the vtable.
--
is
   use nested_in_template,
       interfaces.C,
       Checks;

   use type swig.bool;

   True  : constant swig.bool := swig.bool'Val (1);
   False : constant swig.bool := swig.bool'Val (0);

   the_Derived : aliased ConcreteDerived.Item := ConcreteDerived.Item (ConcreteDerived.construct (88));
   same_One    : aliased ConcreteDerived.Item := ConcreteDerived.Item (ConcreteDerived.construct (88));
   other_One   : aliased ConcreteDerived.Item := ConcreteDerived.Item (ConcreteDerived.construct);

   as_Base     : constant AbstractBase.Pointer := the_Derived'unchecked_Access;
begin
   check (ConcreteDerived.m_value (the_Derived'Access) = 88,            "a class nested in a specialisation, made by its constructor");
   check (ConcreteDerived.m_value (other_One'Access)   = 0,             "and by its default constructor");

   check (ConcreteDerived.IsSameAs (the_Derived'Access, same_One'unchecked_Access)  = True,     "its virtual function");
   check (ConcreteDerived.IsSameAs (the_Derived'Access, other_One'unchecked_Access) = False,    "of another value");
   check (AbstractBase.IsSameAs (as_Base, same_One'unchecked_Access) = True,             "called through the vtable of the abstract base");

   ConcreteDerived.set_m_value (other_One, 88);
   check (AbstractBase.IsSameAs (as_Base, other_One'unchecked_Access) = True,            "once its member is set");

   ConcreteDerived.destruct_0 (other_One);
   ConcreteDerived.destruct_0 (same_One);
   ConcreteDerived.destruct_0 (the_Derived);

   finish;
end Tester;
