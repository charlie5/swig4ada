with
     GNAT.CPP_Exceptions,
     interfaces.C.Strings,
     ada.unchecked_Conversion,
     System;

pragma Warnings (Off, "* is an internal GNAT unit");
pragma Warnings (Off, "use of this unit is non-portable and version-dependent");
with
     GNAT.CPP.Std;     -- The type of what 'GNAT.CPP_Exceptions' gives is declared there, and GNAT warns of its use.
pragma Warnings (On,  "use of this unit is non-portable and version-dependent");
pragma Warnings (On,  "* is an internal GNAT unit");


package body swig.cpp_Exceptions
is
   use GNAT.CPP.Std;

   use type interfaces.C.Strings.chars_ptr;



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



   package std_Exceptions
   --
   -- The class 'std::exception' of C++, as far as a call of its 'what' needs it: its virtual functions, each in its
   -- place. No object of it is made here, and none is destructed.
   --
   is
      type Item is abstract tagged limited private;
      pragma Import (CPP, Item);

      pragma Warnings (Off, "CPP constructor required for type");

      procedure destruct_0 (Self : access          Item);
      procedure destruct   (Self : access          Item);
      function  what       (Self : access constant Item) return interfaces.C.Strings.chars_ptr;

      pragma Import (CPP, destruct_0, "_ZNSt9exceptionD1Ev");
      pragma Import (CPP, destruct,   "_ZNSt9exceptionD0Ev");
      pragma Import (CPP, what,       "_ZNKSt9exception4whatEv");

      type View is access constant Item'Class;

   private
      type Item is abstract tagged limited null record;
   end std_Exceptions;

   pragma Warnings (On, "CPP constructor required for type");


   a_std_Exception : exception;
   pragma Import (Cpp, a_std_Exception, "_ZTISt9exception'Class");
   --
   -- Stands for 'std::exception' and for each class which is derived from it.



   function type_Info_of (the_Occurrence : in ada.Exceptions.Exception_Occurrence) return Type_Info_Ptr
   --
   -- The type information of what C++ threw, or none: the run-time refuses an occurrence which is of no exception
   -- of C++, and one with which nothing of the unwinder is kept.
   --
   is
   begin
      return GNAT.CPP_Exceptions.get_Type_Info (the_Occurrence);
   exception
      when Constraint_Error =>
         return No_Type_Info;
   end type_Info_of;



   function thrown_Name (From : in ada.Exceptions.Exception_Occurrence) return String
   is
      use interfaces.C,
          interfaces.C.Strings;

      function demangled (the_Name : in     char_array;
                          Buffer   : in     System.Address;
                          Length   : in     System.Address;
                          Status   : access int) return chars_ptr;
      pragma Import (C, demangled, "__cxa_demangle");
      --
      -- Of the ABI of C++, in the library of C++: the name as C++ writes it, in storage which the caller frees where
      -- no buffer is given, or null where the name is none which it reads.

      procedure free (the_Text : in chars_ptr);
      pragma Import (C, free, "free");

      the_Info : constant Type_Info_Ptr := type_Info_of (From);
   begin
      if the_Info = No_Type_Info
      then
         return "";
      end if;

      declare
         Mangled  : constant String    := GNAT.CPP.Std.Name (the_Info);
         Status   : aliased  int;
         the_Text : constant chars_ptr := demangled (to_C (Mangled),
                                                     System.null_Address,
                                                     System.null_Address,
                                                     Status'Access);
      begin
         if the_Text = null_Ptr
         then
            return Mangled;
         end if;

         declare
            the_Name : constant String := Value (the_Text);
         begin
            free (the_Text);
            return the_Name;
         end;
      end;
   end thrown_Name;



   function thrown_Message (From : in ada.Exceptions.Exception_Occurrence) return String
   is
      use interfaces.C.Strings;

      function to_View is new ada.unchecked_Conversion (System.Address, std_Exceptions.View);
   begin
      if type_Info_of (From) = No_Type_Info
      then
         return "";
      end if;

      --  The occurrence is raised again and handled below, by the exception which stands for 'std::exception': the
      --  run-time then gives the object as that class, whatever the handler which has the occurrence named, as a
      --  handler of C++ would have it. What was thrown stays with that handler: the run-time releases it when the
      --  outermost handler of it is left, and not when one within it is.
      --
      ada.Exceptions.reraise_Occurrence (From);
      return "";

   exception
      when the_Occurrence : a_std_Exception =>
         declare
            the_Object : constant std_Exceptions.View := to_View (GNAT.CPP_Exceptions.get_Object_Address (the_Occurrence));
            the_Text   : constant chars_ptr           := std_Exceptions.what (the_Object);
         begin
            if the_Text = null_Ptr
            then
               return "";
            end if;

            return Value (the_Text);
         end;

      when others =>     -- It is not derived from 'std::exception', or is so that C++ would not catch it as one.
         return "";
   end thrown_Message;

end swig.cpp_Exceptions;
