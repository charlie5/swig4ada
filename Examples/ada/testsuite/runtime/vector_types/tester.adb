with
     vector_types.Binding,
     vector_types.Vt_holder,
     vector_types.Vt_scoped,
     vector_types.Vt_pointed,
     vector_types.Vt_simple,
     vector_types.Vt_made,

     interfaces.C,
     swig.pointers,

     Checks;


procedure Tester
--
--  A header with vector types of the compiler ('__attribute__ ((vector_size (16)))'): what is of one is left out, each with
--  a warning which the case expects, and what stands beside it is bound and is right.
--
is
   use vector_types,
       vector_types.Binding,
       interfaces.C,
       Checks;

   use type swig.pointers.int_Pointer;
begin
   What_stands_beside_a_Vector :
   begin
      check (vt_kept (7) = 7,                                              "the second name of a typedef whose first is a vector is the type which it names");
      check (vt_sum (1.0, 2.0, 3.0, 4.0) = 20.0,                           "a function of plain numbers, whose body is of vectors, is bound");
      check (vt_last (1) = 2,                                              "and what follows the last of them is bound");
   end What_stands_beside_a_Vector;


   A_class_which_holds_one :
   declare
      the_Holder : constant Vt_holder.Pointer := vt_new_holder (6);
      the_Scoped : constant Vt_scoped.Pointer := Vt_scoped.new_Item;
   begin
      check (Vt_holder.after (the_Holder).all = 6,                         "a class which holds a vector is made by C++, and its other member is reached by a function");

      Vt_holder.after (the_Holder).all := 9;

      check (vt_holder_sum (the_Holder) = 1.0 + 4.0 + 9.0,                 "which C++ reads as Ada set it, beside the vector");
      vt_free_holder (the_Holder);

      check (Vt_scoped.count (the_Scoped.all) = 5
             and Vt_scoped.n (the_Scoped).all = 5,                         "so is one whose vector type a typedef of its own declares");
      Vt_scoped.delete (the_Scoped);
   end A_class_which_holds_one;


   A_class_which_points_to_one :
   declare
      the_Pointed : aliased Vt_pointed.Item;
      the_Simple  : aliased Vt_simple .Item := (before => 3,  after => 4.0);
   begin
      the_Pointed.after := 8;

      check (Vt_pointed.Item'Object_Size / 8 = Integer (vt_size_of_pointed),
                                                                           "a class which holds a pointer to a vector keeps its record, of the size of its class");
      check (vt_pointed_after (the_Pointed'unchecked_Access) = 8,          "and C++ reads its member where Ada wrote it");
      check (Vt_simple.Item'Object_Size / 8 = Integer (vt_size_of_simple)
             and vt_simple_sum (the_Simple'unchecked_Access) = 7.0,        "a class of plain members beside them is as ever");
   end A_class_which_points_to_one;


   A_constructor_beside_one_of_a_Vector :
   declare
      the_Made : aliased Vt_made.Item := Vt_made.construct (21);
   begin
      check (the_Made.n = 21 and Vt_made.twice (the_Made) = 42,            "a constructor beside one which takes a vector is bound, and the member after them is a plain one");
   end A_constructor_beside_one_of_a_Vector;


   Checks.finish;
end Tester;
