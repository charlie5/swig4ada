with
     exceptions_base.Marked.Guards,
     imported_exceptions.From_marked.Guards,
     imported_exceptions.Own.Guards;

package body ada_Functions
is

   procedure throws_a_Marked (the_Code : in int)
   is
      use exceptions_base;

      the_Marked : aliased Marked.Item := Marked.construct (the_Code);
      the_Guard  :         Marked.Guards.Guard (the_Marked'Access) with Unreferenced;
   begin
      Marked.throw (the_Marked);
   end throws_a_Marked;



   procedure throws_a_From_marked (the_Code : in int)
   is
      use imported_exceptions;

      the_Marked : aliased From_marked.Item := From_marked.construct (the_Code);
      the_Guard  :         From_marked.Guards.Guard (the_Marked'Access) with Unreferenced;
   begin
      From_marked.throw (the_Marked);
   end throws_a_From_marked;



   procedure throws_an_Own (the_Code : in int)
   is
      use imported_exceptions;

      the_Own   : aliased Own.Item := Own.construct (the_Code);
      the_Guard :         Own.Guards.Guard (the_Own'Access) with Unreferenced;
   begin
      Own.throw (the_Own);
   end throws_an_Own;

end ada_Functions;
