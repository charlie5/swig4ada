with
     rename_scope.Binding,
     rename_scope.Natural_UP,
     rename_scope.Natural_BP,
     rename_scope.Bucket,

     swig,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'rename_scope' of upstream's suite, after its Python test: a member function of two instances of a template
--  in a namespace, whose argument is a value of an enumeration, renamed in the scope of the namespace, once by the name
--  of the value and once by its qualified name, and a friend operator renamed in its namespace.
--
is
   use rename_scope,
       rename_scope.Binding,
       interfaces.C,
       Checks;

   the_UP : constant Natural_UP.Item := Natural_UP.construct;
   the_BP : constant Natural_BP.Item := Natural_BP.construct;

   one_Bucket   : aliased Bucket.Item := Bucket.construct;
   other_Bucket : aliased Bucket.Item := Bucket.construct;
begin
   check (Natural_UP.rtest (the_UP) = 1,                                "a function renamed in the scope of a namespace");
   check (Natural_BP.rtest (the_BP) = 1,                                "and by a qualified argument");

   check (equals (one_Bucket'unchecked_Access, other_Bucket'unchecked_Access) = swig.bool'Val (1),   "a friend operator, renamed");

   finish;
end Tester;
