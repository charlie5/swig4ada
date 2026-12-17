with
     imath.V3f,
     imath.Box3f,
     imath.M44f,
     imath.Quatf,
     imath.Line3f,
     imath.Plane3f,
     imath.Color3f,
     imath.Eulerf,
     imath.Frustumf,

     swig,
     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  A binding to Imath, made from its own headers: instances of class templates of vectors, boxes, matrices and
--  what is made of them. Each is a class which C++ constructs, as it writes its own copy constructor, so an object
--  is declared in Ada and constructed there, and a result is built in an object of the caller.
--
is
   use imath,
       interfaces.C,
       Checks;

   use type swig.bool,
            Quatf.Pointer,
            Eulerf.Order;

   No : constant swig.bool := swig.bool'Val (0);

   function is_near (Left, Right : in c_float) return Boolean
   is (abs (Left - Right) < 1.0e-5);

begin
   vectors :
   declare
      A      : aliased V3f.Item := V3f.construct (1.0, 2.0, 3.0);
      B      : aliased V3f.Item := V3f.construct (4.0, 5.0, 6.0);
      Sum    : aliased V3f.Item := V3f.construct;
      Across : aliased V3f.Item := V3f.construct;
      Unit   : aliased V3f.Item := V3f.construct;
   begin
      check (A.x = 1.0 and A.y = 2.0 and A.z = 3.0,                "a vector of an instance of a class template is constructed in an object of Ada's");
      check (V3f.dot (A, B'unchecked_Access) = 32.0,               "and a function of it takes another by reference");

      V3f.cross (A, B'unchecked_Access, Result => Across'unchecked_Access);
      check (Across.x = -3.0 and Across.y = 6.0 and Across.z = -3.0,
                                                                   "a function which returns a vector by value builds it in a vector of the caller");

      V3f.plus (A, B'unchecked_Access, Result => Sum'unchecked_Access);
      check (Sum.x = 5.0 and Sum.y = 7.0 and Sum.z = 9.0,          "an operator is a function of the name which the interface gives it");

      check (V3f.length2 (A) = 14.0,                               "a function which the compiler may work out is called");
      check (is_near (V3f.length (A), 3.7416575),                  "a member template with defaults is a function, once the interface names its instance");

      V3f.normalized (A, Result => Unit'unchecked_Access);
      check (is_near (V3f.length (Unit), 1.0),                     "as is one which returns a vector");
      check (V3f.equalWithAbsError (Unit, Unit'unchecked_Access, 0.0) /= No,
                                                                   "and a vector equals itself");
      check (V3f.dimensions = 3,                                   "a static function of the instance is called");
   end vectors;

   boxes :
   declare
      Low     : aliased V3f  .Item := V3f.construct (1.0, 2.0, 3.0);
      High    : aliased V3f  .Item := V3f.construct (4.0, 6.0, 8.0);
      Inside  : aliased V3f  .Item := V3f.construct (2.0, 3.0, 4.0);
      Outside : aliased V3f  .Item := V3f.construct (9.0, 9.0, 9.0);
      Extent  : aliased V3f  .Item := V3f.construct;
      the_Box : aliased Box3f.Item := Box3f.construct;
   begin
      --  The box is an instance of a template whose argument is a vector, and Imath names it through the typedef of
      --  that vector ('typedef Box<V3f> Box3f;'), ahead of the '%template' which writes the vector out. (Until
      --  2026-11-29 the typedef was a structure of its own which is not defined, and the class 'Box3f_2'.)
      --
      check (Box3f.isEmpty (the_Box) /= No,                        "a box of vectors is constructed, and is empty");

      Box3f.extendBy (the_Box, Low 'unchecked_Access);
      Box3f.extendBy (the_Box, High'unchecked_Access);

      check (the_Box.min.x = 1.0 and the_Box.max.z = 8.0,          "its members, which are vectors, are in their places once it is extended");

      Box3f.size (the_Box, Result => Extent'unchecked_Access);
      check (Extent.x = 3.0 and Extent.y = 4.0 and Extent.z = 5.0, "and it gives its size");
      check (Box3f.intersects (the_Box, Inside 'unchecked_Access) /= No,   "it holds a point which is within it");
      check (Box3f.intersects (the_Box, Outside'unchecked_Access)  = No,   "and not one which is without");
      check (Box3f.majorAxis (the_Box) = 2,                        "and knows its longest side");
   end boxes;

   matrices :
   declare
      the_Matrix : aliased M44f.Item := M44f.construct;
      Moved      : aliased V3f .Item := V3f .construct;

      type Rows is array (interfaces.C.size_t range 0 .. 3, interfaces.C.size_t range 0 .. 3) of aliased interfaces.C.c_float
        with Convention => C;

      the_Rows  : aliased  Rows                        := [[2.0, 0.0, 0.0, 0.0], [0.0, 3.0, 0.0, 0.0], [0.0, 0.0, 4.0, 0.0], [0.0, 0.0, 0.0, 5.0]];
      the_First : constant swig.Pointers.float_Pointer := the_Rows (0, 0)'unchecked_Access;
      from_Rows : aliased  M44f.Item                   := M44f.construct (the_First);
   begin
      check (the_Matrix.x (0, 0) = 1.0 and the_Matrix.x (0, 1) = 0.0 and the_Matrix.x (3, 3) = 1.0,
                                                                   "a matrix is constructed as the identity, in an array of two dimensions which Ada reads");
      check (M44f.determinant (the_Matrix) = 1.0,                  "whose determinant is one");

      the_Matrix.x (3, 0) := 5.0;
      the_Matrix.x (3, 1) := 6.0;
      the_Matrix.x (3, 2) := 7.0;

      M44f.translation (the_Matrix, Result => Moved'unchecked_Access);
      check (Moved.x = 5.0 and Moved.y = 6.0 and Moved.z = 7.0,    "C++ reads the elements which Ada wrote, where it has them");
      check (M44f.trace (the_Matrix) = 4.0,                        "and the others are as they were");

      --  'Matrix44 (const T a [4][4])'. (Until 2026-12-18 it was left out, with a warning: a pointer to an array.)
      --
      check (         M44f.trace (from_Rows) = 14.0
             and then from_Rows.x (2, 2)     = 4.0,                "a matrix is constructed from an array of arrays, by a pointer to the first of its elements");
   end matrices;

   rotations :
   declare
      Upward   : aliased V3f  .Item := V3f.construct (0.0, 0.0, 1.0);
      Eastward : aliased V3f  .Item := V3f.construct (1.0, 0.0, 0.0);
      Turned   : aliased V3f  .Item := V3f.construct;
      the_Turn : aliased Quatf.Item := Quatf.construct;
      Quarter  : constant c_float   := 1.5707963;
   begin
      check (the_Turn.r = 1.0 and the_Turn.v.x = 0.0,              "a quaternion is constructed, with a number and a vector for its members");
      check (Quatf.setAxisAngle (the_Turn, Upward'unchecked_Access, Quarter) /= null,
                                                                   "and is set to a turn about an axis, which returns the quaternion itself");

      Quatf.rotateVector (the_Turn, Eastward'unchecked_Access, Result => Turned'unchecked_Access);
      check (is_near (Turned.x, 0.0) and is_near (Turned.y, 1.0) and is_near (Turned.z, 0.0),
                                                                   "it turns a vector a quarter of the way round");
      check (is_near (Quatf.length (the_Turn), 1.0),               "and is of length one");
   end rotations;

   planes_and_lines :
   declare
      Upward    : aliased V3f    .Item := V3f.construct (0.0, 0.0, 1.0);
      Above     : aliased V3f    .Item := V3f.construct (3.0, 4.0, 10.0);
      Below     : aliased V3f    .Item := V3f.construct (3.0, 4.0, -10.0);
      Met       : aliased V3f    .Item := V3f.construct;
      the_Plane : aliased Plane3f.Item := Plane3f.construct (Upward'unchecked_Access, 2.0);
      the_Line  : aliased Line3f .Item := Line3f .construct (Above 'unchecked_Access, Below'unchecked_Access);
   begin
      check (the_Plane.normal.z = 1.0 and the_Plane.distance = 2.0,   "a plane is constructed of a vector and a number, which are its members");
      check (Plane3f.distanceTo (the_Plane, Above'unchecked_Access) = 8.0,
                                                                   "and gives its distance from a point");
      check (is_near (the_Line.dir.z, -1.0) and the_Line.pos.z = 10.0,
                                                                   "a line through two points has its direction, which C++ made of unit length");
      check (Plane3f.intersect (the_Plane, the_Line'unchecked_Access, Met'unchecked_Access) /= No,
                                                                   "the plane meets the line");
      check (is_near (Met.x, 3.0) and is_near (Met.y, 4.0) and is_near (Met.z, 2.0),
                                                                   "at a point which it writes into a vector of the caller");
   end planes_and_lines;

   what_is_derived_from_a_Vector :
   declare
      the_Colour : aliased Color3f.Item := Color3f.construct (0.5, 0.25, 1.0);
      the_Angles : aliased Eulerf .Item := Eulerf .construct (0.1, 0.2, 0.3);
   begin
      --  A colour is a vector by derivation, and so are the angles of Euler, which add bit-fields and a member of an
      --  enumeration: neither has a virtual function, so the vector is a member of the record of each.
      --
      check (the_Colour.V3f.x = 0.5 and the_Colour.V3f.z = 1.0,    "a class which is derived from an instance has the base as its first member");
      check (the_Angles.V3f.y = 0.2,                               "as has one which adds bit-fields after it");
      check (Eulerf.the_order (the_Angles) = Eulerf.XYZ,               "whose order C++ reads from them");

      Eulerf.setOrder (the_Angles, Eulerf.ZYX);
      check (Eulerf.the_order (the_Angles) = Eulerf.ZYX,               "and writes");
      check (the_Angles.V3f.x = 0.1 and the_Angles.V3f.z = 0.3,    "leaving the base as it was");

      --  Each has a function which returns a pointer to the part of an object that is its base class. (Until 2026-12-05
      --  the base class was sought by its name where that function is made, and not by its own swig type: the instance
      --  was not found so, and neither class had the function.)
      --
      check (Color3f.as_V3f (the_Colour).x = 0.5 and Eulerf.as_V3f (the_Angles).z = 0.3,
                                                                   "and the base of each is reached through the function of its class");
   end what_is_derived_from_a_Vector;

   a_class_with_a_virtual_Destructor :
   declare
      the_Frustum : aliased Frustumf.Item := Frustumf.construct;
      Projection  : aliased M44f    .Item := M44f    .construct;
   begin
      Frustumf.set (the_Frustum, nearPlane => 1.0,   farPlane => 100.0,
                                 left      => -2.0,  right    => 2.0,
                                 top       => 1.0,   bottom   => -1.0);

      check (Frustumf.nearPlane (the_Frustum'Access) = 1.0 and Frustumf.farPlane (the_Frustum'Access) = 100.0,
                                                                   "a frustum, which has a virtual destructor, is constructed and set");
      check (Frustumf.aspect (the_Frustum'Access) = 2.0,           "and gives the ratio of its sides");

      Frustumf.projectionMatrix (the_Frustum, Result => Projection'unchecked_Access);
      check (Projection.x (0, 0) = 0.5 and Projection.x (1, 1) = 1.0,
                                                                   "and its projection, a matrix which is built in one of the caller");

      Frustumf.destruct_0 (the_Frustum);
   end a_class_with_a_virtual_Destructor;

   finish;
end Tester;
