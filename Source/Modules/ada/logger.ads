with
     ada.Strings.unbounded,
     ada.Finalization;

package Logger
is
   use ada.Strings.unbounded;

   -- User log.
   --
   procedure log  (Message : in String);
   function  log  (Message : in String) return Boolean;

   procedure log  (Message : in unbounded_String);
   function  log  (Message : in unbounded_String) return Boolean;


   -- Warnings.
   --
   --  A warning is given through the swig core, as those of the core and of the other languages are: it has a
   --  number, by which it may be turned off ('-w861', '%warnfilter (861)'), and names the file and the line
   --  of the declaration which it is about.
   --
   type warning_Kind is (not_Bound,        -- 861: a declaration is left out of the binding.
                         Layout,           -- 862: a record may not have the layout of its class or structure.
                         Value,            -- 863: a value could not be worked out, and another is used.
                         Unsupported,      -- 864: a construct of C++ for which Ada has no counterpart is bound in part.
                         not_Defined);     -- 865: a type which nothing that the tool is shown defines is an address where nothing asks what it is.

   function  Number (Kind : in warning_Kind) return Positive;

   procedure locate (File : in String;   Line : in Natural;   Filter : in String := "");
   --
   --  Notes where the declaration which is now being read is. A warning is about that place, unless it names another.
   --  'Filter' holds the warnings which the interface file has turned off for that declaration ('%warnfilter').

   function  current_File   return String;
   function  current_Line   return Natural;
   function  current_Filter return String;

   procedure warn (Kind : in warning_Kind;   Message : in String);
   procedure warn (Kind : in warning_Kind;   Message : in unbounded_String);
   procedure warn (Kind : in warning_Kind;   Message : in String;
                                             File    : in String;
                                             Line    : in Natural;
                                             Filter  : in String := "");

   type Reporter is access procedure (Number  : in Positive;
                                      File    : in String;
                                      Line    : in Natural;
                                      Message : in String;
                                      Filter  : in String);
   procedure Reporter_is (Now : in Reporter);
   --
   --  The procedure which gives a warning to the swig core. Until there is one, a warning is printed.

   procedure be_Silent (Now : in Boolean);
   --
   --  While it is silent, the user's log and the warnings are written to the debug log alone: for work which is done
   --  again, to learn what it finds, and whose warnings have been given (the spec of a package of an imported module,
   --  which the source generator makes and does not write). It is silent until each which asked for silence has
   --  given it back, so one which asks within another does not end the silence of the other.

   function  is_Silent return Boolean;
   --
   --  Whether a warning which is given now goes to the debug log alone: for a warning which is to be given later than
   --  its declaration is read, and which is noted for that only where it would be said.

   procedure suspend_Silence (Depth :    out Natural);
   procedure resume_Silence  (Depth : in     Natural);
   --
   --  Ends the silence for a time, however many have asked for it, and has it again as it was: for what is to be
   --  said of a declaration which is met among those that nothing is said of.

   type Silence (Wanted : Boolean) is new ada.Finalization.Limited_Controlled with null record;
   --
   --  While an object of it is declared, the logger is silent, where that is wanted of it: silence for a scope, which
   --  ends however the scope is left ('Quiet : Logger.Silence (Wanted => is_Imported) with Unreferenced;').

   overriding
   procedure Initialize (Self : in out Silence);
   overriding
   procedure Finalize   (Self : in out Silence);


   -- Debug log.
   --
   --  A record of what the module does, written to 'swig4ada-debug.log' in the current folder. It is written
   --  only where it is asked for: by the option '-debug-log', or by the environment variable 'SWIG4ADA_DEBUG'
   --  (of any value), which also catches what is done before the options are read.
   --
   procedure open_debug_Log;

   procedure   indent_Log;
   procedure unindent_Log;

   procedure dlog (Message : in String);
   function  dlog (Message : in String) return Boolean;

   procedure dlog  (Message : in unbounded_String);
   function  dlog  (Message : in unbounded_String) return Boolean;

end Logger;
