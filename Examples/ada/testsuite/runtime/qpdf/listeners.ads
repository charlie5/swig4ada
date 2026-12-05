with
     qpdf.ParserCallbacks,
     qpdf.ProgressReporter,
     qpdf.QPDFObjectHandle,
     interfaces.C;


package Listeners
--
--  Two classes which are declared in Ada and derived from classes of the library, which calls their functions: one
--  is told of each object of the contents of a page, which it is given as a handle by value, and the other of how
--  far the writing of a document has come.
--
is
   use qpdf,
       interfaces.C;

   type Counter is new ParserCallbacks.Item with
      record
         Objects   : Natural := 0;
         Operators : Natural := 0;
         Ended     : Boolean := False;
      end record;

   overriding
   procedure handleObject (Self : in out Counter;   the_Object : in QPDFObjectHandle.Item;
                                                    Offset     : in size_t;
                                                    Length     : in size_t);
   overriding
   procedure handleEOF    (Self : in out Counter);

   pragma Convention (CPP, handleObject);
   pragma Convention (CPP, handleEOF);


   type Reporter is new ProgressReporter.Item with
      record
         Calls : Natural := 0;
         Last  : int     := -1;
      end record;

   overriding
   procedure reportProgress (Self : in out Reporter;   Percent : in int);

   pragma Convention (CPP, reportProgress);


   --  A procedure which the library is given in a 'std::function', and what it was last told.
   --
   Noted : int := -1;

   procedure note (Percent : in int)
     with Convention => C;

end Listeners;
