with
     ada.Exceptions;


package swig.cpp_Exceptions
--
-- Gives the handler of an exception which stands for a class of C++ the object which C++ threw, and any handler
-- of an exception of C++, that of 'others' among them, the name of what was thrown and what it says of itself.
--
-- A binding which is generated with '-cpp-exceptions' declares, in the package of each class which C++ throws, an
-- exception which GNAT raises where an object of the class is thrown through code of Ada, and an instance of the
-- function below. It is of GNAT alone, whose run-time handles the exceptions of C++, and a program which uses it
-- is linked with the shared library of GCC's unwinder ('-shared-libgcc'), which that of C++ uses too.
--
-- It needs GNAT 15 or later: an earlier one has not the units of the run-time which the body uses
-- ('file "g-cpp.ads" not found'), and does not match an exception of C++ by a base class.
--
is

   generic
      type Pointer is private;                           -- The pointer type of the class.
      Caught_as : in ada.Exceptions.Exception_Id;        -- The exception which stands for the class.
   function thrown_Object (From : in ada.Exceptions.Exception_Occurrence) return Pointer;
   --
   -- The object which was thrown, as the class which the handler names: an object of a class which is derived from
   -- that one is given as its base. It is there until the handler is left, and is not to be kept.
   --
   -- Raises Constraint_Error where the occurrence is not one which was caught as 'Caught_as': one of another
   -- exception, or of a handler which names another class (a base of this one, or 'others').



   function thrown_Name (From : in ada.Exceptions.Exception_Occurrence) return String;
   --
   -- The name of the type of what C++ threw, as C++ writes it ("std::out_of_range", "shapes::Failure", "int"): that
   -- of the object itself, whichever handler has the occurrence. To a handler of 'others' an exception of C++ has
   -- neither a name nor a message of Ada, and this is how it learns what it has caught.
   --
   -- Gives "" where the occurrence is of no exception which C++ threw, and where it is one which was saved
   -- ('Save_Occurrence'), with which nothing of what was thrown is kept. It raises nothing.


   function thrown_Message (From : in ada.Exceptions.Exception_Occurrence) return String;
   --
   -- What the object which C++ threw says of itself: the text which its 'what' gives, where its class is derived
   -- from 'std::exception' so that a handler of C++ which names 'std::exception' would catch it (publicly, and
   -- by one path).
   --
   -- Gives "" of anything else which C++ threw, and where 'thrown_Name' does. It raises nothing.

end swig.cpp_Exceptions;
