with
     ada.Exceptions;


package swig.cpp_Exceptions
--
-- Gives the handler of an exception which stands for a class of C++ the object which C++ threw.
--
-- A binding which is generated with '-cpp-exceptions' declares, in the package of each class which C++ throws, an
-- exception which GNAT raises where an object of the class is thrown through code of Ada, and an instance of the
-- function below. It is of GNAT alone, whose run-time handles the exceptions of C++, and a program which uses it
-- is linked with the shared library of GCC's unwinder ('-shared-libgcc'), which that of C++ uses too.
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

end swig.cpp_Exceptions;
