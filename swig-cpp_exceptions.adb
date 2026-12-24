with
     GNAT.CPP_Exceptions,
     ada.unchecked_Conversion,
     System;


package body swig.cpp_Exceptions
is

   function thrown_Object (From : in ada.Exceptions.Exception_Occurrence) return Pointer
   is
      use type ada.Exceptions.Exception_Id;

      function to_Pointer is new ada.unchecked_Conversion (System.Address, Pointer);
   begin
      --  The address which the run-time gives is of the object as the class of the handler: that of the base which
      --  the handler names, where a derived class was thrown. So it is this class only where the handler named it.
      --
      if ada.Exceptions.Exception_Identity (From) /= Caught_as
      then
         raise Constraint_Error with   "the occurrence was not caught as "
                                     & ada.Exceptions.Exception_Name (Caught_as);
      end if;

      return to_Pointer (GNAT.CPP_Exceptions.get_Object_Address (From));
   end thrown_Object;

end swig.cpp_Exceptions;
