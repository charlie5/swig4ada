with
     ada.Calendar,
     ada.Command_Line,
     ada.Containers.indefinite_Vectors,
     ada.Containers.Vectors,
     ada.Directories,
     ada.Environment_Variables,
     ada.Exceptions,
     ada.Finalization,
     ada.Strings.fixed,
     ada.Strings.unbounded,
     ada.Text_IO,
     gnat.OS_Lib,
     system.Multiprocessors;


procedure launch_testsuite
--
--  Runs the generator over the SWIG test suite and checks, for each case, that
--
--    - the generator ends without an error,
--    - the generated specs have no syntax errors (found by 'gnatpp', which also tidies them),
--    - the generated C or C++ wrapper compiles,
--    - the generated specs compile.
--
--  The specs are compiled once every case has been generated, as a case which imports another
--  module needs the specs of that module. A failure leaves a log in the 'generated' folder,
--  named '<case>-generator.log', '-pretty_print.log', '-wrapper.log' or '-compile.log'. Such a log is that of the
--  last time its step was done: it is taken away as the step is done again, and a whole run leaves none which it
--  did not keep itself.
--
--  It then runs the run-time cases of the 'runtime' folder. Each has a C++ header, an interface file
--  and an Ada tester, which is built with the address sanitizer and run. A failure leaves a log
--  named 'generated/<case>-runtime.log'.
--
--  The cases are done several at a time, as many as the machine has processors (or as the environment
--  variable 'TESTSUITE_JOBS' says), and are reported in the order in which they are named below, so that
--  what is printed does not depend on how many were done at once (see 'do_what_is_Pending').
--
is
   use ada.Strings.fixed,
       ada.Strings.unbounded,
       ada.Text_IO;

   do_C                : constant Boolean := True;
   do_Cxx              : constant Boolean := True;
   do_uncompilable_C   : constant Boolean := True;
   do_uncompilable_Cxx : constant Boolean := True;
   do_broken_C         : constant Boolean := True;
   do_broken_Cxx       : constant Boolean := True;
   do_Newer            : constant Boolean := True;     -- The cases which were added with SWIG 4.5.1.
   do_Older            : constant Boolean := True;     -- The cases of SWIG 4.0.0 which had not been added until 2026-11-22.

   check_Wrappers      : constant Boolean := True;     -- Compile each generated wrapper.
   check_Specs         : constant Boolean := True;     -- Compile each generated spec.
   check_Baseline      : constant Boolean := True;     -- Say which of the generated specs and wrappers differ from those of the baseline.
   do_Runtime          : constant Boolean := True;     -- Build and run the run-time cases.
   do_Examples         : constant Boolean := True;     -- Build each example of 'Examples/ada' and run its tester.
   do_cBound           : constant Boolean := True;     -- Try the tool on a copy of cBound, the bindings which are made with it, where it is present.
   do_Units            : constant Boolean := True;     -- Build and run the tests of single units of the Ada module.

   Root                : constant String  := "../../../..";     -- The repository root, as seen from the 'generated' folder.


   --  The specs which each case generates, kept for the compile check.
   --
   type a_Case (name_Length, specs_Length : Natural) is
      record
         Name  : String (1 .. name_Length);
         Specs : String (1 .. specs_Length);     -- The file names, separated by spaces.
      end record;

   package case_Vectors is new ada.Containers.indefinite_Vectors (Positive, a_Case);

   the_Cases          : case_Vectors.Vector;

   generator_Failures  : Natural := 0;
   syntax_Failures     : Natural := 0;
   wrapper_Failures    : Natural := 0;
   compile_Failures    : Natural := 0;
   runtime_Cases       : Natural := 0;
   runtime_Failures    : Natural := 0;
   runtime_passed_Over : Natural := 0;     -- The run-time cases of libraries which are not installed.
   example_Count       : Natural := 0;
   example_Failures    : Natural := 0;
   unit_Count          : Natural := 0;
   unit_Failures       : Natural := 0;
   unexpected_Passes   : Natural := 0;
   baseline_Changes    : Natural := 0;
   has_Baseline        : Boolean := False;



   function run (Command : in String;   Log : in String) return Boolean
   --
   --  Runs the command in a shell, with its output sent to the 'Log' file. Returns True if the command succeeds.
   --
   --  The shell is given the log as its name ('$0'), and sends its own output there. (Until 2026-11-28 the launcher
   --  did so, by 'Spawn' with an output file, which points the output of the launcher itself at the file for the
   --  time of the command: two commands at once would then each write into the log of the other.)
   --
   --  Several tasks run commands at once (see 'for_each'). The run-time library advises against that in general, as
   --  what a new process inherits differs from one system to another. Here it is sound: on Linux the new process
   --  has the one thread which made it, and does nothing but become the shell, and the launcher redirects nothing
   --  of its own and waits for that process alone.
   --
   is
      use gnat.OS_Lib;

      Arguments : Argument_List := [new String'("-c"),
                                    new String'("exec > ""$0"" 2>&1; " & Command),
                                    new String'(Log)];
      Status    : Integer;
   begin
      Status := Spawn (program_Name => "/bin/sh",
                       Args         => Arguments);

      for Each of Arguments
      loop
         Free (Each);
      end loop;

      return Status = 0;
   end run;



   function Contents (of_File : in String) return String;


   --  What the tool is made of when a run is made: a checksum of the tool and of each file of its library.
   --
   --  Each case is generated with the tool asked to say which class of C++ each package binds, in a file beside the
   --  wrapper ('<case>_wrap.classes'): the checks which ask the compiler about a class ('./check_vtables',
   --  './check_calls') know it by that name. (Until 2026-11-29 they sought the name in the text of the wrapper.)
   --
   Naming : constant String := "SWIG4ADA_CLASS_NAMES=1 ";

   Tool_checksum : constant String :=   "{ sha256sum ../../../ada-build/swig4ada;"
                                      & " find ""$(../../../ada-build/swig4ada -swiglib)"" -type f | sort | xargs sha256sum; }"
                                      & " | sha256sum | cut -d' ' -f1";


   procedure forget (the_Log : in String)
   --
   --  Takes away the log which an earlier run kept of a step that failed, as the step is done again: the log of a
   --  step is then that of the last time it was done, and there is none where it passed. (Until 2026-12-18 such a
   --  log stayed after its case passed, and looked like a failure of the run at hand: 159 of them, of up to four
   --  weeks before, were in the folder.)
   --
   is
   begin
      if ada.Directories.exists (the_Log)
      then
         ada.Directories.delete_File (the_Log);
      end if;
   end forget;



   run_Began : constant ada.Calendar.Time := ada.Calendar.Clock;


   procedure forget_the_Logs_of_earlier_Runs
   --
   --  Takes away the logs of failures which this run did not keep: after a whole run, which does every step, such a
   --  log is that of a case which the launcher runs no more, as the log of a step which is done is taken away as the
   --  step begins ('forget').
   --
   is
      use ada.Directories;
      use type ada.Calendar.Time;

      package name_Vectors is new ada.Containers.indefinite_Vectors (Positive, String);

      procedure forget_those_of (Kind : in String)
      is
         the_Search : search_Type;
         the_Entry  : directory_entry_Type;
         the_Stale  : name_Vectors.Vector;
      begin
         start_Search (the_Search, "generated", "*-" & Kind & ".log", [ordinary_File => True, others => False]);

         while more_Entries (the_Search)
         loop
            get_next_Entry (the_Search, the_Entry);

            if modification_Time (the_Entry) < run_Began
            then
               the_Stale.append (full_Name (the_Entry));
            end if;
         end loop;

         end_Search (the_Search);

         for Each of the_Stale
         loop
            delete_File (Each);
         end loop;
      end forget_those_of;

   begin
      forget_those_of ("generator");
      forget_those_of ("pretty_print");
      forget_those_of ("wrapper");
      forget_those_of ("compile");
      forget_those_of ("runtime");
      forget_those_of ("example");
      forget_those_of ("unit");
      forget_those_of ("check");
   end forget_the_Logs_of_earlier_Runs;



   procedure note_the_Run (Failures : in Natural;   is_Whole : in Boolean)
   --
   --  Notes how a run ended, and with which tool, so that its specs and wrappers may be accepted as the baseline.
   --
   is
      the_Note : File_Type;
   begin
      create   (the_Note, out_File, "generated/last-run");
      put_Line (the_Note, (if not is_Whole then "partial" elsif Failures = 0 then "passed" else "failed"));
      close    (the_Note);

      if not run (Tool_checksum & " > generated/last-run.tool", "/dev/null")
      then
         raise Program_Error with "Unable to take the checksum of the tool.";
      end if;
   end note_the_Run;



   procedure accept_the_Baseline
   --
   --  Makes the specs and wrappers of the last run the baseline ('./launch_testsuite accept'), without running the suite
   --  again. The run must have been of the whole suite, must have failed in nothing but its differences from the
   --  baseline, and must have been made with the tool and library as they are now.
   --
   is
      procedure refuse (Reason : in String)
      is
      begin
         put_Line ("The baseline is not changed: " & Reason);
         ada.Command_Line.set_exit_Status (ada.Command_Line.Failure);
      end refuse;

   begin
      if        not ada.Directories.exists ("generated/last-run")
        or else not ada.Directories.exists ("generated/last-run.tool")
        or else not ada.Directories.exists ("generated/specs.sha")
      then
         refuse ("there is no run of the suite to accept. Run './launch_testsuite' first.");

      elsif Index (Contents ("generated/last-run"), "partial") /= 0
      then
         refuse ("the last run was of a part of the suite.");

      elsif Index (Contents ("generated/last-run"), "passed") = 0
      then
         refuse ("the last run failed in more than its differences from the baseline.");

      elsif not run ("[ ""$(" & Tool_checksum & ")"" = ""$(cat generated/last-run.tool)"" ]", "/dev/null")
      then
         refuse ("the tool or its library has changed since the last run (or 'SWIG_LIB' names another library). Run './launch_testsuite' again.");

      elsif not run (  "cp generated/specs.sha baseline.sha"
                     & " && rm -rf baseline && mkdir baseline && cp generated/*.ads generated/*_wrap.c generated/*_wrap.cxx baseline/",
                     "/dev/null")
      then
         refuse ("the generated specs could not be copied.");

      else
         put_Line ("The specs and wrappers of the last run are now the baseline.");
      end if;
   end accept_the_Baseline;



   procedure check_against_Baseline
   --
   --  A spec or a wrapper may change and still compile, so each is compared with the one which was last accepted as right.
   --
   --  'baseline.sha' holds a checksum of each spec of the baseline, and is kept with the sources. The specs themselves
   --  are kept in the 'baseline' folder, which is not: where it is present, 'generated/baseline-changes.log' shows how
   --  each changed spec differs. Both are made anew by './launch_testsuite accept' ('accept_the_Baseline'), once the
   --  changes have been looked at and are as they should be. (The specs are pretty printed, so another version of
   --  'gnatpp' may change them all.)
   --
   is
      Step_Log : constant String := "generated/baseline-step.log";
   begin
      --  The report of the differences which may break a program is written where something differs: that of an
      --  earlier run is taken away, so that the one which is there is of this run. (Until 2026-12-18 it stayed
      --  where nothing differed, beside the list of the changes, which was empty.)
      --
      forget ("generated/baseline-report.log");
      forget ("generated/baseline-report.txt");

      if not run ("cd generated && sha256sum *.ads *_wrap.c *_wrap.cxx > specs.sha", Step_Log)
      then
         raise Program_Error with "Unable to take the checksums of the generated specs.";
      end if;

      if not ada.Directories.exists ("baseline.sha")
      then
         new_Line;
         put_Line ("There is no baseline of the specs to compare with ('./launch_testsuite accept' makes one).");
         return;
      end if;

      has_Baseline := True;

      --  The names of the specs which are changed, added or gone.
      --
      if not run (  "diff baseline.sha generated/specs.sha | grep '^[<>]' | awk '{print $3}' | sort -u > generated/baseline-changes.lst;"
                  & " : > generated/baseline-changes.log;"
                  & " for Each in $(cat generated/baseline-changes.lst); do"
                  & "   if   [ ! -f generated/$Each ];  then echo ""=== $Each is no longer generated."";"
                  & "   elif ! grep -q ""  $Each$"" baseline.sha;  then echo ""=== $Each is new."";"
                  & "   elif [ -f baseline/$Each ];  then echo ""=== $Each differs:"";  diff baseline/$Each generated/$Each;"
                  & "   else echo ""=== $Each differs (there is no 'baseline' folder to show how)."";"
                  & "   fi;"
                  & " done >> generated/baseline-changes.log;"
                  & " true",
                  Step_Log)
      then
         raise Program_Error with "Unable to compare the generated specs with the baseline.";
      end if;

      declare
         the_Changes : File_Type;
      begin
         open (the_Changes, in_File, "generated/baseline-changes.lst");

         while not end_of_File (the_Changes)
         loop
            skip_Line (the_Changes);
            baseline_Changes := baseline_Changes + 1;
         end loop;

         close (the_Changes);
      end;

      if baseline_Changes > 0
      then
         new_Line;
         put_Line (baseline_Changes'Image & " specs or wrappers differ from the baseline: see 'generated/baseline-changes.log'.");
         put_Line ("If they are as they should be, './launch_testsuite accept' makes them the baseline.");

         --  Most of the differences of a run break nothing. Those which may break a program that uses
         --  a binding are picked out, as they are the ones to read before the baseline is accepted.
         --
         if         ada.Directories.exists ("baseline")
           and then run ("./baseline_report > generated/baseline-report.txt 2>&1", Step_Log)
         then
            new_Line;
            put_Line ("Of these, the changes which may break a program that uses a binding:");
            put      (Contents ("generated/baseline-report.txt"));
         end if;
      end if;
   end check_against_Baseline;



   function Contents (of_File : in String) return String
   is
      use ada.Directories;
      the_File : File_Type;
      Result   : String (1 .. Natural (Size (of_File)));
      Last     : Natural := 0;
   begin
      open (the_File, in_File, of_File);

      while not end_of_File (the_File)
      loop
         declare
            the_Line : constant String := get_Line (the_File);
         begin
            Result (Last + 1 .. Last + the_Line'Length) := the_Line;
            Last                                        := Last + the_Line'Length + 1;
            Result (Last)                               := ' ';
         end;
      end loop;

      close (the_File);
      return Result (1 .. Natural'Min (Last, Result'Last));
   end Contents;



   procedure keep (Log : in String;   as_Log : in String)
   --
   --  Keeps the log of a failed step.
   --
   is
   begin
      ada.Directories.copy_File (Log, as_Log);
   end keep;



   function "+" (the_Text : in String) return unbounded_String
     renames to_unbounded_String;



   ---------
   --- Jobs
   --
   --  A case is not done where it is named: it is noted, with what it is given, and the cases which are pending are
   --  done together, several at a time ('do_what_is_Pending'). Each works in a folder of its own and writes logs of
   --  its own, and says how it ended in an outcome, which nothing else touches. The outcomes are then reported, by
   --  the launcher itself, in the order in which the cases were named: what is printed and what is counted is as it
   --  would be were they done one after another. A line which is printed between cases is noted among them, so that
   --  it keeps its place. (Until 2026-11-28 each case was done where it was named, and a run took nineteen minutes
   --  on a machine with thirty-two processors.)
   --
   type job_Kind is (a_Note, a_generated_Case, a_runtime_Case, an_Example, a_Unit, a_Step);

   type a_Job (Kind : job_Kind := a_Note) is
      record
         Name : unbounded_String;     -- That of the case or the example, or the line which is to be printed.

         case Kind is
            when a_generated_Case =>
               generates_CPP    : Boolean;
               wrapper_Compiles : Boolean;
               check_Layout     : Boolean;
               check_Handles    : Boolean;
               generate_Options : unbounded_String;

            when a_runtime_Case =>
               binds_CPP       : Boolean;
               check_Classes   : Boolean;
               check_Arguments : Boolean;
               Imported        : unbounded_String;
               Options         : unbounded_String;
               Input           : unbounded_String;
               Library         : unbounded_String;
               Also_Link       : unbounded_String;
               Cxx_Options     : unbounded_String;
               Ada_Options     : unbounded_String;

            when a_Step =>
               Command : unbounded_String;
               After   : unbounded_String;     -- The step which must be done first, as this one uses what it makes; none, as a rule.

            when an_Example =>
               Also_with : unbounded_String;     -- An option which its builder is run with too, ahead of the run with none; none, as a rule.

            when a_Note | a_Unit =>
               null;
         end case;
      end record;

   package job_Vectors is new ada.Containers.Vectors (Positive, a_Job);

   Pending : job_Vectors.Vector;     -- The cases which are named and not yet done, and the lines between them.


   type an_Outcome is     -- How a job ended. Each is written by the task which does its job, and read once that is done.
      record
         Said                : unbounded_String;     -- What is printed of it, after the line which names it.
         Specs               : unbounded_String;     -- The specs which a case generated, by spaces.

         generator_Failed    : Boolean := False;
         has_a_syntax_Error  : Boolean := False;
         wrapper_Failed      : Boolean := False;
         wrapper_now_Passes  : Boolean := False;
         has_Failed          : Boolean := False;     -- A run-time case, an example, a unit test or a step.

         Error               : unbounded_String;     -- Of an exception which ended the job, which the launcher then raises.
      end record;

   procedure say (Outcome : in out an_Outcome;   the_Line : in String)
   is
   begin
      append (Outcome.Said, the_Line & ASCII.LF);
   end say;



   function job_Count return Positive
   --
   --  How many jobs are done at once: as many as there are processors, or as 'TESTSUITE_JOBS' says.
   --
   is
      use ada.Environment_Variables;
   begin
      if exists ("TESTSUITE_JOBS")
      then
         return Positive'Value (Value ("TESTSUITE_JOBS"));
      end if;

      return Positive (system.Multiprocessors.Number_of_CPUs);
   end job_Count;



   procedure name_the_support_Project
   --
   --  Puts the folder of the project of the support packages, 'swig4ada_support' of this repository, ahead on the
   --  project path of whatever the launcher runs. cBound's bindings name that project ('with "swig4ada_support";'),
   --  and the unit tests are built with one of them ('gmp'): with this the suite needs no setting of the user's.
   --
   is
      use ada.Environment_Variables;

      the_Folder : constant String := ada.Directories.full_Name ("../../../swig4ada_support");
   begin
      if exists ("GPR_PROJECT_PATH")
      then
         set ("GPR_PROJECT_PATH", the_Folder & ":" & Value ("GPR_PROJECT_PATH"));
      else
         set ("GPR_PROJECT_PATH", the_Folder);
      end if;
   end name_the_support_Project;



   procedure for_each (Count  : in Natural;
                       Work   : not null access procedure (Index : in Positive);
                       Report : not null access procedure (Index : in Positive);
                       Needs  : access function (Index : in Positive) return Natural := null;
                       First  : access function (Index : in Positive) return Boolean := null)
   --
   --  Does the work of each index, several at a time, and reports each in the order of the indices, as soon as it and
   --  all before it are done. The work of an index is done by one task, and the reports are made by the caller.
   --
   --  'First' says which are begun ahead of the others: those whose work is long, so that the others are done beside
   --  them, and not before them. 'Needs' gives the index whose work must be done before that of another is begun,
   --  or 0: one which is begun before it (an earlier index, and among the first where this one is), so that it has
   --  been taken when it is waited for.
   --
   is
      type Flags  is array (Positive range <>) of Boolean;
      type Places is array (Positive range <>) of Positive;

      function in_the_Order_of_Work return Places
      is
         Result : Places (1 .. Count);
         Last   : Natural := 0;
      begin
         for Wanted in reverse Boolean     -- Those which are begun first, and then the others.
         loop
            for Index in 1 .. Count
            loop
               if (First /= null and then First (Index)) = Wanted
               then
                  Last          := Last + 1;
                  Result (Last) := Index;
               end if;
            end loop;
         end loop;

         return Result;
      end in_the_Order_of_Work;

      Order : constant Places := in_the_Order_of_Work;

      protected Progress
      is
         procedure take (Index : out Natural);                 -- The next index to be worked on; 0 where none is left.
         procedure note_Done (Index : in Positive);
         entry     await (1 .. Count);                         -- Until the work of the index is done.
         entry     await_the_next (Index : out Positive);      -- The next in order, once its work is done.
      private
         Taken    : Natural := 0;
         Reported : Natural := 0;
         is_Done  : Flags (1 .. Count) := [others => False];
      end Progress;

      protected body Progress
      is
         procedure take (Index : out Natural)
         is
         begin
            if Taken < Count
            then
               Taken := Taken + 1;
               Index := Order (Taken);
            else
               Index := 0;
            end if;
         end take;

         procedure note_Done (Index : in Positive)
         is
         begin
            is_Done (Index) := True;
         end note_Done;

         entry await (for Index in 1 .. Count)
           when is_Done (Index)
         is
         begin
            null;
         end await;

         entry await_the_next (Index : out Positive)
           when Reported < Count and then is_Done (Reported + 1)
         is
         begin
            Reported := Reported + 1;
            Index    := Reported;
         end await_the_next;
      end Progress;


      task type Worker
        with Storage_Size => 32 * 1024 * 1024;     -- A command and the contents of a log are strings, of any length.

      task body Worker
      is
         Index : Natural;
      begin
         loop
            Progress.take (Index);
            exit when Index = 0;

            begin
               if         Needs /= null
                 and then Needs (Index) in 1 .. Count
               then
                  Progress.await (Needs (Index));
               end if;

               Work (Index);
            exception
               when others =>
                  null;     -- The work notes what ends it ('do_what_is_Pending'); the index is done all the same, so that the launcher goes on.
            end;

            Progress.note_Done (Index);
         end loop;
      end Worker;

   begin
      if Count = 0
      then
         return;
      end if;

      declare
         Workers : array (1 .. Natural'Min (Count, job_Count)) of Worker with Unreferenced;
         Index   : Positive;
      begin
         for Each in 1 .. Count
         loop
            Progress.await_the_next (Index);
            Report (Index);
         end loop;
      end;
   end for_each;



   procedure note (the_Line : in String)
   --
   --  Prints a line in its place among the cases which are pending.
   --
   is
   begin
      Pending.append (a_Job'(Kind => a_Note, Name => +the_Line));
   end note;



   procedure generate (swig_Module      : in String;
                       use_CPP          : in Boolean := False;
                       wrapper_Compiles : in Boolean := True;
                       check_Layout     : in Boolean := True;
                       check_Handles    : in Boolean := True;
                       Options          : in String  := "")
   --
   --  Notes a case of upstream's suite, to be generated.
   --
   --  'Options' are further options of the generator, which the input of a few cases requires ('-DFOO', '-std=c23').
   --
   --  'wrapper_Compiles' is False for a case whose wrapper is known not to compile. Its wrapper
   --  is still compiled, so that the launcher can say when it has begun to.
   --
   --  The wrapper checks the layout of every class, so that a record which does not match its class fails
   --  to compile. 'check_Layout' is False for a case whose input is made so that one cannot ('-no-check-layout').
   --
   --  The wrapper checks too that a type which the interface file alone declares is a handle, where the binding has it
   --  by value and no function of the wrapper asks. 'check_Handles' is False for a case whose input hides a class and
   --  has a variable of it ('-no-check-handles'). No case is so now: the two of upstream which hide a class hold it in
   --  a member, which is reached by its address and is not checked since 2026-12-27.
   --
   is
   begin
      Pending.append (a_Job'(Kind             => a_generated_Case,
                             Name             => +swig_Module,
                             generates_CPP    => use_CPP,
                             wrapper_Compiles => wrapper_Compiles,
                             check_Layout     => check_Layout,
                             check_Handles    => check_Handles,
                             generate_Options => +Options));
   end generate;



   Raw : constant String := "work/as_generated";     -- The specs of every case, as they were generated, until they are tidied.
   Up  : constant String := "../../";                -- From that folder, or from that of a case, to the 'generated' folder.


   procedure generate (the_Case : in a_Job;   Outcome : in out an_Outcome)
   --
   --  Generates a case and compiles its wrapper. The case writes into a folder of its own
   --  ('generated/work/<case>'), so that what it has written is known (until 2026-11-28 that was whatever was newer
   --  than a marker, which holds only while one case is generated at a time), and so that it shares no file with a
   --  case which is done at the same time. What it wrote is then moved to the 'generated' folder.
   --
   is
      swig_Module : constant String := to_String (the_Case.Name);
      use_CPP     : constant Boolean := the_Case.generates_CPP;
      Options     : constant String := to_String (the_Case.generate_Options);

      Stem      : constant String := swig_Module (swig_Module'First .. swig_Module'Last - 2);     -- Less the '.i'.
      Wrapper   : constant String := Stem & "_wrap." & (if use_CPP then "cxx" else "c");
      Work      : constant String := "work/" & Stem;                               -- As seen from the 'generated' folder.
      Step_Log  : constant String := "generated/work/" & Stem & ".step.log";      -- Beside the folder of the case, which
      Specs_Log : constant String := "generated/work/" & Stem & ".specs.log";     -- holds what the case writes alone.
   begin
      forget ("generated/" & swig_Module & "-generator.log");
      forget ("generated/" & swig_Module & "-wrapper.log");

      if not run ("cd generated && rm -rf " & Work & " && mkdir " & Work, Step_Log)
      then
         raise Program_Error with "Unable to write into the 'generated' folder.";
      end if;

      --  Generate, from the 'generated' folder, as the paths of the options of a case are written for it.
      --
      if not run (  "cd generated && " & Naming
                  & Root & "/ada-build/swig4ada -ada" & (if the_Case.check_Layout  then "" else " -no-check-layout")
                                                      & (if the_Case.check_Handles then "" else " -no-check-handles")
                  & (if use_CPP then " -c++" else "")
                  & (if Options = "" then "" else " " & Options)
                  & " -outdir " & Work & " -o " & Work & "/" & Wrapper
                  & " -I/usr/include "
                  & "../../../test-suite/" & swig_Module,
                  Step_Log)
      then
         keep (Step_Log, as_Log => "generated/" & swig_Module & "-generator.log");
         Outcome.generator_Failed := True;
         say (Outcome, "   The generator failed !");
      end if;

      --  Find the specs which were generated.
      --
      if not run ("cd generated/" & Work & " && find . -maxdepth 1 -name '*.ads' | sort", Specs_Log)
      then
         raise Program_Error with "Unable to list the generated specs.";
      end if;

      Outcome.Specs := +Contents (of_File => Specs_Log);

      --  Compile the wrapper.
      --
      if         check_Wrappers
        and then ada.Directories.exists ("generated/" & Work & "/" & Wrapper)
      then
         declare
            --  The Ada module wraps the protected members of a class, and such a wrapper needs access to them.
            --
            Compiles : constant Boolean := run (  "cd generated/" & Work & " && "
                                                & (if use_CPP then "g++ -fno-access-control" else "gcc -std=gnu17")
                                                & " -fsyntax-only -w -I" & Up & "../../../test-suite -I. " & Wrapper,
                                                Step_Log);
         begin
            if         the_Case.wrapper_Compiles
              and then not Compiles
            then
               keep (Step_Log, as_Log => "generated/" & swig_Module & "-wrapper.log");
               Outcome.wrapper_Failed := True;
               say (Outcome, "   The wrapper does not compile !");

            elsif      Compiles
              and then not the_Case.wrapper_Compiles
            then
               Outcome.wrapper_now_Passes := True;
               say (Outcome, "   The wrapper now compiles, and need no longer be marked as failing to.");
            end if;
         end;
      end if;

      --  What the case wrote joins that of the other cases: its specs those which are yet to be tidied ('tidy'), and
      --  the rest the 'generated' folder.
      --
      if not run (  "cd generated"
                  & " && find " & Work & " -mindepth 1 -maxdepth 1     -name '*.ads' -exec mv -t " & Raw & " {} +"
                  & " && find " & Work & " -mindepth 1 -maxdepth 1 -not -name '*.ads' -exec mv -t . {} +"
                  & " && rmdir " & Work
                  & " && rm -f " & Work & ".specs.log",
                  Step_Log)
      then
         raise Program_Error with "Unable to move what '" & swig_Module & "' generated to the 'generated' folder.";
      end if;

      ada.Directories.delete_File (Step_Log);
   end generate;



   procedure tidy (the_Case : in a_Job;   Outcome : in out an_Outcome)
   --
   --  Tidies the specs of a case and checks their syntax, once every case has been generated. The pretty printer
   --  writes a name as it is declared, where it finds the spec which declares it, so what it writes of a case which
   --  imports another module depends on what it can see. It reads the specs as they were generated, of every case,
   --  from a folder which nothing writes into meanwhile, and writes the tidied ones into the 'generated' folder. (Until
   --  2026-11-28 it tidied each case in place as it was generated, and saw of the other cases those which came before
   --  it in the launcher.)
   --
   is
      swig_Module : constant String := to_String (the_Case.Name);
      Specs       : constant String := to_String (Outcome.Specs);
      Stem        : constant String := swig_Module (swig_Module'First .. swig_Module'Last - 2);
      Step_Log    : constant String := "generated/work/" & Stem & ".tidy.log";
   begin
      forget ("generated/" & swig_Module & "-pretty_print.log");

      if Specs = ""
      then
         return;
      end if;

      if        not run (  "cd generated/" & Raw
                         & " && gnatpp --output-dir=" & Up
                         & " --layout=default"
                         & " --max-line-length=120"
                         & " --based-grouping=3"
                         & " --decimal-grouping=3"
                         & " --par-threshold=2"
                         & " --call-threshold=2"
                         & " -I" & Up & Root & " "
                         & Specs,
                         Step_Log)
        or else Index (Contents (of_File => Step_Log), "Syntax errors in") /= 0
      then
         keep (Step_Log, as_Log => "generated/" & swig_Module & "-pretty_print.log");
         Outcome.has_a_syntax_Error := True;
         say (Outcome, "   A spec has a syntax error !");
      end if;

      --  A spec which could not be tidied is kept as it was generated, to be compiled and compared as the others are.
      --
      if not run ("cd generated/" & Raw & " && for Each in " & Specs & "; do [ -f " & Up & "$Each ] || cp $Each " & Up & "; done", Step_Log)
      then
         raise Program_Error with "Unable to keep the specs of '" & swig_Module & "' which could not be tidied.";
      end if;

      ada.Directories.delete_File (Step_Log);
   end tidy;



   procedure run (the_Case : in String;   use_CPP       : in Boolean := True;
                                          Imported      : in String  := "";
                                          Options       : in String  := "";
                                          Input         : in String  := "";
                                          Library       : in String  := "";
                                          Also_Link     : in String  := "";
                                          Cxx_Options   : in String  := "";
                                          Ada_Options   : in String  := "";
                                          check_Classes : in Boolean := True)
   --
   --  Notes a run-time case, to be run: its binding is generated, and its tester built and run. 'Imported' names an
   --  interface file of the case ('base' for 'base.i') whose module the case imports, and which is
   --  generated first. 'Options' are further options of the generator. 'Input' is the interface file, as it is
   --  named from the folder in which the case is built, where it is not the 'example.i' of the case.
   --  'Library' names a library of the system which the case binds, and with which its tester is linked.
   --  'Also_Link' names the further libraries of one which is several ('BulletCollision,LinearMath'), by commas.
   --  'Cxx_Options' are further switches of the compiler for the wrapper, C++ or C, by commas ('-I/usr/include/bullet').
   --  'Ada_Options' are further switches of the compiler for the specs and the tester, by commas: a file of pragmas for
   --  the whole of the case ('-gnatec=<file>'), named from the folder of its objects, 'runtime-build/<case>/obj'.
   --
   --  The warnings which the Ada module gives (those numbered from 861), the preprocessor's of a macro which is
   --  defined again (207, an error of upstream's), the core's of a 'using' declaration which names what it does
   --  not know (315, which it gave at each lookup of the name until 2026-12-18, and of a name which the module
   --  binds), and the core's of a form of a function which it leaves out as one that cannot be told from another
   --  (516, since 2026-12-29: its two lines tell which function of a binding is bound and which is not, and until
   --  then it was given of a function which is declared twice too, with nothing to show it; of a header of the
   --  case alone, as those of a library's headers are many, and change with its version), must be those of the
   --  file 'expected-warnings' of the case, each less the folder of its file. A case with no such file must give
   --  none.
   --  A warning of a header of the system (one which is named from the root) is compared less its line too, which
   --  is that of the version which is installed (until 2026-11-28 it was kept, and a later version of a library
   --  failed its case for nothing).
   --
   --  The classes of a case which binds C++ are then checked against the compiler, as those of the cases which are
   --  generated are ('./check_vtables', './check_calls'): the order of the virtual functions of each, whether
   --  C++ constructs it, and whether it is abstract. 'check_Classes' is False for a case of upstream's suite, whose
   --  classes are checked there.
   --  (Until 2026-11-28 the classes of the run-time cases and of the libraries were checked by hand, when at all.)
   --
   --  The functions of its wrapper, of a case which binds C or C++, are checked likewise ('./check_arguments'): each
   --  must take its arguments, and give its result, as the spec which imports it passes and takes them. Those of a
   --  case of upstream's suite are checked there too.
   --
   is
   begin
      Pending.append (a_Job'(Kind            => a_runtime_Case,
                             Name            => +the_Case,
                             binds_CPP       => use_CPP,
                             check_Classes   => check_Classes and use_CPP,
                             check_Arguments => check_Classes,
                             Imported        => +Imported,
                             Options         => +Options,
                             Input           => +Input,
                             Library         => +Library,
                             Also_Link       => +Also_Link,
                             Cxx_Options     => +Cxx_Options,
                             Ada_Options     => +Ada_Options));
   end run;



   procedure run (the_Job : in a_Job;   Outcome : in out an_Outcome)
   --
   --  Generates the binding of a run-time case, builds its tester and runs it, in the folder of the case
   --  ('runtime-build/<case>').
   --
   is
      the_Case    : constant String  := to_String (the_Job.Name);
      use_CPP     : constant Boolean := the_Job.binds_CPP;
      Imported    : constant String  := to_String (the_Job.Imported);
      Options     : constant String  := to_String (the_Job.Options);
      Input       : constant String  := to_String (the_Job.Input);
      Library     : constant String  := to_String (the_Job.Library);
      Also_Link   : constant String  := to_String (the_Job.Also_Link);
      Cxx_Options : constant String  := to_String (the_Job.Cxx_Options);
      Ada_Options : constant String  := to_String (the_Job.Ada_Options);

      Generator : constant String :=   Naming & "../../../../../ada-build/swig4ada -ada" & (if use_CPP then " -c++" else "")
                                     & (if Options = "" then "" else " " & Options) & " -outdir .";
      Expected  : constant String := "../../runtime/" & the_Case & "/expected-warnings";
      Extension : constant String := (if use_CPP then "cxx" else "c");

      Build : constant String := "runtime-build/" & the_Case;
      Log   : constant String := "runtime-build/" & the_Case & ".log";

      function as_Words (the_Options : in String) return String
      --
      --  Options which are given by commas, as a command takes them.
      --
      is
         Result : String := the_Options;
      begin
         for Each of Result
         loop
            if Each = ','
            then
               Each := ' ';
            end if;
         end loop;

         return Result;
      end as_Words;

      function as_Switches (Names : in String) return String
      --
      --  The switches of the linker for libraries named by commas ('-lBulletCollision,-lLinearMath'), as the
      --  project takes them ('LINK').
      --
      is
         Comma : constant Natural := ada.Strings.fixed.Index (Names, ",");
      begin
         return (if Comma = 0 then "-l" & Names
                              else "-l" & Names (Names'First .. Comma - 1) & "," & as_Switches (Names (Comma + 1 .. Names'Last)));
      end as_Switches;

   begin
      forget ("generated/" & the_Case & "-runtime.log");

      if not run (  "mkdir -p " & Build
                  & " && cd " & Build
                  & " && rm -rf obj tester *.ads *.adb *_wrap.cxx *_wrap.c *_wrap.classes"     -- A body is of a case which is generated with '-thicken'.
                  & " && echo 'Generating.'"
                  & " && { true"
                  & (if Imported = "" then ""
                     else   " && " & Generator & " -o ./" & Imported & "_wrap." & Extension
                          & " -I../../runtime/" & the_Case & " ../../runtime/" & the_Case & "/" & Imported & ".i")
                  & " && " & Generator & " -o ./example_wrap." & Extension
                  &          " -I../../runtime/" & the_Case & " " & (if Input = "" then "../../runtime/" & the_Case & "/example.i" else Input)
                  & "; } > generate.log 2>&1 || { cat generate.log; false; }"
                  & " && cat generate.log"
                  & " && echo 'Checking the warnings.'"
                  & " && { grep -E 'Warning (86|207|315|516)' generate.log | grep -v -E '^/.*Warning 516' || true; }"
                  &    " | sed -E 's|^(/[^ :]*):[0-9]+:|\1:|; s|^[^ ]*/||' > warnings.txt"
                  & " && if [ -f " & Expected & " ]; then diff " & Expected & " warnings.txt;"
                  &    " elif [ -s warnings.txt ]; then echo 'These warnings are not expected:'; cat warnings.txt; false; fi"
                  & " && echo 'Building.'"
                  & " && gprbuild -q -p -P ../../runtime/runtime_test.gpr -XCASE=" & the_Case & (if use_CPP then "" else " -XBOUND_LANGUAGE=C")
                  &          (if Library = "" then "" else " -XLIBRARY=" & Library)
                  &          (if Also_Link   = "" then "" else " -XLINK="        & as_Switches (Also_Link))
                  &          (if Cxx_Options = "" then "" else " -XCXX_OPTIONS=" & Cxx_Options)
                  &          (if Ada_Options = "" then "" else " -XADA_OPTIONS=" & Ada_Options)
                  & " && echo 'Running.'"
                  & " && ./tester"
                  & (if not the_Job.check_Classes then ""
                     else   " && echo 'Checking the classes against the compiler.'"
                          & " && ../../check_vtables . -I../../runtime/" & the_Case & " " & as_Words (Cxx_Options)
                          & " && ../../check_calls   . -I../../runtime/" & the_Case & " " & as_Words (Cxx_Options))
                  & (if not the_Job.check_Arguments then ""
                     else   " && echo 'Checking the functions of the wrapper against the compilers.'"
                          & " && ../../check_arguments . -I../../runtime/" & the_Case & " " & as_Words (Cxx_Options)),
                  Log)
      then
         keep (Log, as_Log => "generated/" & the_Case & "-runtime.log");
         Outcome.has_Failed := True;
         say (Outcome, "   The run-time case failed !");
      end if;
   end run;



   procedure pass_over (the_Case : in String;   absent : in String)
   --
   --  Says, in its place, that a run-time case is not run, as the library which it binds is not installed, and
   --  counts it: a run which passes over a case has not checked what that case checks.
   --
   is
   begin
      note (absent & " is not installed, so the run-time case '" & the_Case & "' is passed over.");
      runtime_passed_Over := runtime_passed_Over + 1;
   end pass_over;



   procedure run_Upstream (the_Case    : in String;
                           use_CPP     : in Boolean := True;
                           Cxx_Options : in String  := "")
   --
   --  Runs a case of upstream's suite as a run-time case. Its input is 'Examples/test-suite/<case>.i', and its
   --  tester, which is written after the test which upstream has for another language, is in 'runtime/up_<case>'.
   --  'Cxx_Options' are further switches of the C++ compiler for the wrapper ('-std=c++20').
   --
   is
   begin
      run ("up_" & the_Case,
           use_CPP       => use_CPP,
           Options       => "-I../../../../test-suite",
           Input         => "../../../../test-suite/" & the_Case & ".i",
           Cxx_Options   => Cxx_Options,
           check_Classes => False);     -- They are those of a case which is generated, and are checked with it.
   end run_Upstream;



   procedure run_Example (the_Example : in String;   Also_with : in String := "")
   --
   --  Notes an example of 'Examples/ada', to be run: its builder with no argument, and where an option is named
   --  with that one first, so that the example is left as its builder leaves it when it is given none.
   --
   is
   begin
      Pending.append (a_Job'(Kind => an_Example, Name => +the_Example, Also_with => +Also_with));
   end run_Example;



   procedure run_Example (the_Job : in a_Job;   Outcome : in out an_Outcome)
   --
   --  Runs the builder of an example of 'Examples/ada', which regenerates its binding, builds its tester and runs it.
   --
   is
      the_Example : constant String := to_String (the_Job.Name);
      Also_with   : constant String := to_String (the_Job.Also_with);
      Log         : constant String := "runtime-build/" & the_Example & "-example.log";
   begin
      forget ("generated/" & the_Example & "-example.log");

      if not run (  "cd ../" & the_Example
                  & (if Also_with = "" then "" else " && ./builder " & Also_with)
                  & " && ./builder",
                  Log)
      then
         keep (Log, as_Log => "generated/" & the_Example & "-example.log");
         Outcome.has_Failed := True;
         say (Outcome, "   The example failed !");
      end if;
   end run_Example;



   procedure run_Unit (the_Unit : in String)
   --
   --  Notes the test of one unit of the Ada module, to be built and run.
   --
   is
   begin
      Pending.append (a_Job'(Kind => a_Unit, Name => +the_Unit));
   end run_Unit;



   procedure run_Unit (the_Job : in a_Job;   Outcome : in out an_Outcome)
   --
   --  Builds and runs the test of one unit of the Ada module, which is tested apart from the tool: 'unit/<unit>'
   --  holds '<unit>_test.gpr' and its main program, which makes its checks through the 'Checks' package.
   --
   is
      the_Unit : constant String := to_String (the_Job.Name);
      Log      : constant String := "unit-build/" & the_Unit & ".log";
   begin
      forget ("generated/" & the_Unit & "-unit.log");

      if not run (  "gprbuild -q -p -P unit/" & the_Unit & "/" & the_Unit & "_test.gpr"
                  & " && unit-build/" & the_Unit & "/" & the_Unit & "_test",
                  Log)
      then
         keep (Log, as_Log => "generated/" & the_Unit & "-unit.log");
         Outcome.has_Failed := True;
         say (Outcome, "   The unit test failed !");
      end if;
   end run_Unit;



   procedure run_Step (Name : in String;   Command : in String;
                                           After   : in String := "")
   --
   --  Notes a check which is a command of its own, counted with the unit tests. 'After' names the step which it
   --  must follow, where it uses what that one makes.
   --
   is
   begin
      Pending.append (a_Job'(Kind    => a_Step,
                             Name    => +Name,
                             Command => +Command,
                             After   => +After));
   end run_Step;



   procedure run_Step (the_Job : in a_Job;   Outcome : in out an_Outcome)
   is
      Name : constant String := to_String (the_Job.Name);
      Log  : constant String := "unit-build/" & Name & ".log";
   begin
      forget ("generated/" & Name & "-check.log");

      if not run (to_String (the_Job.Command), Log)
      then
         keep (Log, as_Log => "generated/" & Name & "-check.log");
         Outcome.has_Failed := True;
         say (Outcome, "   The check failed !");
      end if;
   end run_Step;



   procedure do_what_is_Pending
   --
   --  Does the cases which have been named and are not yet done, several at a time, and reports each in its place.
   --
   is
      type job_Array is array (Positive range <>) of a_Job;

      the_Jobs : job_Array (1 .. Natural (Pending.Length));     -- An array, as the tasks read it: a container is not theirs to share.
      Outcomes : array (the_Jobs'Range) of an_Outcome;

      procedure work (Index : in Positive)
      is
         the_Job : a_Job renames the_Jobs (Index);
      begin
         case the_Job.Kind
         is
            when a_Note           => null;
            when a_generated_Case => generate    (the_Job, Outcomes (Index));
            when a_runtime_Case   => run         (the_Job, Outcomes (Index));
            when an_Example       => run_Example (the_Job, Outcomes (Index));
            when a_Unit           => run_Unit    (the_Job, Outcomes (Index));
            when a_Step           => run_Step    (the_Job, Outcomes (Index));
         end case;

      exception
         when Error : others =>
            Outcomes (Index).Error := +ada.Exceptions.Exception_Information (Error);
      end work;

      procedure tidy (Index : in Positive)
      is
      begin
         if         the_Jobs (Index).Kind = a_generated_Case
           and then Outcomes (Index).Error = ""
         then
            tidy (the_Jobs (Index), Outcomes (Index));
         end if;

      exception
         when Error : others =>
            Outcomes (Index).Error := +ada.Exceptions.Exception_Information (Error);
      end tidy;

      function needs (Index : in Positive) return Natural
      --
      --  The job which must be done before this one: the step which a step is said to follow, where it is pending too.
      --
      is
      begin
         if         the_Jobs (Index).Kind = a_Step
           and then the_Jobs (Index).After /= ""
         then
            for Each in 1 .. Index - 1
            loop
               if         the_Jobs (Each).Kind = a_Step
                 and then the_Jobs (Each).Name = the_Jobs (Index).After
               then
                  return Each;
               end if;
            end loop;
         end if;

         return 0;
      end needs;

      function is_Long (Index : in Positive) return Boolean
      --
      --  A step is begun ahead of the cases: it is a check of every case, or of cBound, and takes as long as many of
      --  them. (Left to its place, the check of cBound was begun when most of the run-time cases were done, and the
      --  run waited for it alone for a minute.)
      --
      is (the_Jobs (Index).Kind = a_Step);

      procedure report_Nothing (Index : in Positive) is null;

      procedure report (Index : in Positive)
      is
         the_Job : a_Job      renames the_Jobs (Index);
         Outcome : an_Outcome renames Outcomes (Index);
         Name    : constant String := to_String (the_Job.Name);
      begin
         case the_Job.Kind
         is
            when a_Note =>
               put_Line (Name);

            when a_generated_Case =>
               put_Line ("Generating swig module '" & Name & "'.");

               the_Cases.append (a_Case'(name_Length  => Name'Length,
                                         specs_Length => Length (Outcome.Specs),
                                         Name         => Name,
                                         Specs        => to_String (Outcome.Specs)));

               generator_Failures := generator_Failures + Boolean'Pos (Outcome.generator_Failed);
               syntax_Failures    := syntax_Failures    + Boolean'Pos (Outcome.has_a_syntax_Error);
               wrapper_Failures   := wrapper_Failures   + Boolean'Pos (Outcome.wrapper_Failed);
               unexpected_Passes  := unexpected_Passes  + Boolean'Pos (Outcome.wrapper_now_Passes);

            when a_runtime_Case =>
               put_Line ("Running the run-time case '" & Name & "'.");

               runtime_Cases    := runtime_Cases    + 1;
               runtime_Failures := runtime_Failures + Boolean'Pos (Outcome.has_Failed);

            when an_Example =>
               put_Line ("Running the example '" & Name & "'.");

               example_Count    := example_Count    + 1;
               example_Failures := example_Failures + Boolean'Pos (Outcome.has_Failed);

            when a_Unit =>
               put_Line ("Running the unit test '" & Name & "'.");

               unit_Count    := unit_Count    + 1;
               unit_Failures := unit_Failures + Boolean'Pos (Outcome.has_Failed);

            when a_Step =>
               put_Line ("Checking " & Name & ".");

               unit_Count    := unit_Count    + 1;
               unit_Failures := unit_Failures + Boolean'Pos (Outcome.has_Failed);
         end case;

         put (to_String (Outcome.Said));

         if Outcome.Error /= ""
         then
            raise Program_Error with "The job of '" & Name & "' ended on an exception: " & to_String (Outcome.Error);
         end if;
      end report;

   begin
      for Each in the_Jobs'Range
      loop
         the_Jobs (Each) := Pending (Each);
      end loop;

      Pending.clear;     -- Ahead of the doing of them, so that what ends the launcher meanwhile does not have them done again.

      if the_Jobs'Length = 0
      then
         return;
      end if;

      --  The folders which the jobs share are made once, here.
      --
      if not run ("rm -rf generated/work && mkdir -p generated/" & Raw & " runtime-build unit-build", "/dev/null")
      then
         raise Program_Error with "Unable to make the folders in which the cases work.";
      end if;

      if (for some Each of the_Jobs => Each.Kind = a_generated_Case)
      then   -- The specs are tidied once every case is generated (see 'tidy'), and a case is reported once its own are.
         for_each (Count  => the_Jobs'Length,
                   Work   => work          'Access,
                   Report => report_Nothing'Access);

         for_each (Count  => the_Jobs'Length,
                   Work   => tidy  'Access,
                   Report => report'Access);
      else
         for_each (Count  => the_Jobs'Length,
                   Work   => work   'Access,
                   Report => report 'Access,
                   Needs  => needs  'Access,
                   First  => is_Long'Access);
      end if;

      if not run ("rm -rf generated/work", "/dev/null")
      then
         raise Program_Error with "Unable to remove the folders in which the cases worked.";
      end if;
   end do_what_is_Pending;



   type Flusher is new ada.Finalization.Limited_Controlled with null record;
   --
   --  Has the cases which are still pending done when the launcher ends, however it ends: a case which is named ahead
   --  of a 'return', to be run alone, is then run.

   overriding
   procedure Finalize (Self : in out Flusher)
   is
   begin
      do_what_is_Pending;
   end Finalize;



   procedure check_the_layout_Assertions
   --
   --  Every other case shows that the layout checks of a wrapper pass. This shows that they can fail: 'runtime/wrong_layout'
   --  hides a member of a structure from SWIG, so the record does not match, and its wrapper must not compile. It must
   --  compile once the checks are turned off. It hides the alignment of another structure too, which the check of the
   --  alignment alone finds (2026-12-22).
   --
   is
      Tool   : constant String := "../../../../../ada-build/swig4ada -ada -c++ -outdir . -o ./example_wrap.cxx";
      Source : constant String := "../../runtime/wrong_layout";
   begin
      run_Step ("that a layout check can fail",
                  "mkdir -p unit-build/wrong_layout && cd unit-build/wrong_layout"
                & " && " & Tool & " -I" & Source & " " & Source & "/example.i"
                & " && if g++ -fsyntax-only -I" & Source & " example_wrap.cxx > compile.log 2>&1;"
                &    " then echo 'The wrapper of a record which does not match its structure compiles.'; false; fi"
                & " && grep 'swig4ada: the Ada record' compile.log"
                & " && grep ""swig4ada: the member 'last'"" compile.log"
                & " && grep ""swig4ada: the Ada record of 'Aligned_sample' has not the alignment of its class"" compile.log"
                & " && ! grep ""swig4ada: the Ada record of 'Aligned_sample' has not the size"" compile.log"
                & " && g++ -fsyntax-only -DSWIG_ADA_NO_LAYOUT_CHECKS -I" & Source & " example_wrap.cxx");

      --  Likewise the assertion of the layout of 'std::string', which the wrapper makes where a spec has a string
      --  (2026-11-29; until then it had been tried by hand alone). The record of 'swig.std_Strings' is the string of
      --  GNU libstdc++; the string which that library had before C++11, and still has where it is asked for
      --  ('_GLIBCXX_USE_CXX11_ABI=0'), is a pointer alone, so a wrapper which is compiled with it must not compile,
      --  and must once the checks are turned off.
      --
      run_Step ("that the layout check of a string can fail",
                  "mkdir -p unit-build/wrong_string && cd unit-build/wrong_string"
                & " && ../../../../../ada-build/swig4ada -ada -c++ -outdir . -o ./string_wrap.cxx " & Source & "/string.i"
                & " && g++ -fsyntax-only string_wrap.cxx"
                & " && if g++ -fsyntax-only -D_GLIBCXX_USE_CXX11_ABI=0 string_wrap.cxx > compile.log 2>&1;"
                &    " then echo 'The wrapper of a string of another layout compiles.'; false; fi"
                & " && grep ""swig4ada: the Ada record 'swig.std_Strings.std_String'"" compile.log"
                & " && g++ -fsyntax-only -D_GLIBCXX_USE_CXX11_ABI=0 -DSWIG_ADA_NO_LAYOUT_CHECKS string_wrap.cxx");
   end check_the_layout_Assertions;



   procedure check_the_handle_Assertions
   --
   --  A type which an interface file alone declares is an address to Ada, and where no function of the wrapper stands
   --  between Ada and C++ (in what a pointer to a function takes or returns, and in a variable) the wrapper holds
   --  that it is a handle of the size of an address. The cases 'handles' and 'handles_c' show that those checks
   --  pass. This shows that they can fail: 'runtime/wrong_handles' has each such use of a structure, of one of the
   --  size of an address, of a smaller number, of a real number and of a class which nothing defines, beside those
   --  of a handle, in C++ and in C. Each wrapper must not compile, with the message of each use which is wrong and of
   --  no other ('expected-messages', 'expected-messages-c'), and must compile once the checks are turned off, by the
   --  macro where it is compiled and by the option '-no-check-handles' where it is generated: the wrapper then has no
   --  check, and is otherwise what it was.
   --
   --  A member is reached by its address, which a function of the wrapper returns and which is right whatever the
   --  type is: no message is of a member (2026-12-27, by the user's decision; until then each member of 'Holder'
   --  which is no handle had one), and a type which a member alone holds ('Lone') is warned of in words of its own,
   --  which are the same with the checks and without them.
   --
   --  A message names the type which nothing that the tool is shown defines, and not a typedef of it which the
   --  interface file has: each has a typedef of a name which nothing declares, and a typedef of that one. And the
   --  tool itself warns of each such type, once, where the binding is generated ('expected-warnings',
   --  'expected-warnings-c'), with the checks and, in other words at its end, without them.
   --
   is
      Source : constant String := "../../runtime/wrong_handles";

      function refused (Interface_file, Wrapper, Compiler, Expected, Warned : in String;   use_CPP : in Boolean) return String
      is
         With_the_Checks    : constant String := ", and the wrapper does not compile where the type is anything else\. Show the tool the definition of the type\.$";
         Without_the_Checks : constant String := ", and nothing checks that the type is one, as the checks of the wrapper are left out (.-no-check-handles.)\. Show the tool the definition of the type\.$";
      begin
         return   "../../../../../ada-build/swig4ada -ada" & (if use_CPP then " -c++" else "") & " -outdir . -o ./" & Wrapper
                &    " -I" & Source & " " & Source & "/" & Interface_file & " > generate.log 2>&1"
                & " && grep -o '[^/]*: Warning 865: .*' generate.log > warnings.txt"
                & " && diff " & Source & "/" & Warned & " warnings.txt"
                & " && if " & Compiler & " -fsyntax-only -I" & Source & " " & Wrapper & " > compile.log 2>&1;"
                &    " then echo 'The wrapper of a type which is no handle, where the binding has it as one, compiles.'; false; fi"
                & " && grep -o 'swig4ada: .*of the type\.' compile.log | tr -d '\\' | LC_ALL=C sort -u > messages.txt"
                & " && diff " & Source & "/" & Expected & " messages.txt"
                & " && " & Compiler & " -fsyntax-only -DSWIG_ADA_NO_HANDLE_CHECKS -I" & Source & " " & Wrapper
                & " && mkdir -p unchecked"
                & " && ../../../../../ada-build/swig4ada -ada -no-check-handles" & (if use_CPP then " -c++" else "")
                &    " -outdir unchecked -o unchecked/" & Wrapper & " -I" & Source & " " & Source & "/" & Interface_file
                &    " > generate-unchecked.log 2>&1"
                & " && grep -o '[^/]*: Warning 865: .*' generate-unchecked.log | sed 's/" & Without_the_Checks & "//' > warnings-unchecked.txt"
                & " && sed 's/" & With_the_Checks & "//' " & Source & "/" & Warned & " | diff - warnings-unchecked.txt"
                & " && if grep -q 'SWIG_ADA_HANDLE_CHECK\|swig_ada_asked' unchecked/" & Wrapper & ";"
                &    " then echo 'The wrapper has a check of a handle, though it is generated with the option which leaves them out.'; false; fi"
                & " && " & Compiler & " -fsyntax-only -I" & Source & " unchecked/" & Wrapper
                & " && for Spec in *.ads; do cmp $Spec unchecked/$Spec || exit 1; done";
      end refused;

   begin
      run_Step ("that a check of a handle can fail",
                  "mkdir -p unit-build/wrong_handles unit-build/wrong_handles_c && cd unit-build/wrong_handles"
                & " && " & refused ("example.i",   "example_wrap.cxx", "g++",            "expected-messages",   "expected-warnings",   use_CPP => True)
                & " && cd ../wrong_handles_c"
                & " && " & refused ("example_c.i", "example_c_wrap.c", "gcc -std=gnu17", "expected-messages-c", "expected-warnings-c", use_CPP => False));
   end check_the_handle_Assertions;



   procedure check_the_library_Assertions
   --
   --  A file of the tool's library which declares the integer types of a header of the system takes each as the
   --  standard type which the C library has it as here, and has the wrapper assert that the compiler has it so. The
   --  cases 'c_library' and 'arrays' show that the assertions pass. This shows that those of 'sys_socket.i' can
   --  fail: 'runtime/wrong_library_types' has an interface file which includes the file, and a header by the name of
   --  the system's ('other/sys/socket.h') which declares the two types as another platform has them, 'socklen_t' with
   --  a sign and 'sa_family_t' of another size. The wrapper must compile with the header of the system, and must not
   --  with the other, with the message of each type and of no other ('expected-messages'), in C and in C++.
   --
   is
      Source : constant String := "../../runtime/wrong_library_types";

      function refused (Wrapper, Compiler : in String;   use_CPP : in Boolean) return String
      is
      begin
         return   "../../../../../ada-build/swig4ada -ada" & (if use_CPP then " -c++" else "") & " -outdir . -o ./" & Wrapper
                &    " " & Source & "/example.i > generate.log 2>&1"
                & " && " & Compiler & " -fsyntax-only " & Wrapper
                & " && if " & Compiler & " -fsyntax-only -I" & Source & "/other " & Wrapper & " > compile.log 2>&1;"
                &    " then echo 'The wrapper compiles where the types of the sockets are not as the library file takes them.'; false; fi"
                & " && grep -o 'swig4ada: .*takes it for\.' compile.log | tr -d '\\' | LC_ALL=C sort -u > messages.txt"
                & " && diff " & Source & "/expected-messages messages.txt";
      end refused;

   begin
      run_Step ("that an assertion of a library file of the system's types can fail",
                  "mkdir -p unit-build/wrong_library_types unit-build/wrong_library_types_c && cd unit-build/wrong_library_types"
                & " && " & refused ("example_wrap.cxx", "g++",            use_CPP => True)
                & " && cd ../wrong_library_types_c"
                & " && " & refused ("example_wrap.c",   "gcc -std=gnu17", use_CPP => False));
   end check_the_library_Assertions;



   procedure check_where_the_Library_is_found
   --
   --  The tool reads its library from the folder which the variable SWIG_LIB names, or else from where it stands
   --  beside the tool itself: '../share/swig/<version>' from the folder of the executable, where an installation
   --  puts it, or '../Lib', where the repository and the crate have it; and only then from the folder which is
   --  compiled in, that of an installation under '/usr/local'. (Until 2026-12-28 it was the variable or the folder
   --  which is compiled in, so a tool which Alire installed under its own prefix found no library, or that of
   --  another installation.) This copies the tool under a prefix of its own with the library beside it, and alone
   --  under another, and holds where each says that it seeks the library ('-swiglib'), with the tool of the tree
   --  and with the variable set; and that a run of the first reads every file of the library from its own prefix,
   --  by the dependencies which it lists.
   --
   is
      Root : constant String := "../../../../..";     -- The repository, from the folder of the step.
   begin
      run_Step ("where the library is found",
                  "mkdir -p unit-build/relocated && cd unit-build/relocated"
                & " && rm -rf prefix alone *.ads *_wrap.* *.log example.i"
                & " && mkdir -p prefix/bin prefix/share/swig alone/bin"
                & " && Tool=" & Root & "/ada-build/swig4ada"
                & " && Version=$($Tool -version | sed -n 's/^SWIG Version //p')"
                & " && test -n ""$Version"""
                & " && cp $Tool prefix/bin/ && cp $Tool alone/bin/ && cp -r " & Root & "/Lib prefix/share/swig/$Version"
                & " && Here=$(pwd -P) && Tree=$(cd " & Root & " && pwd -P)"
                & " && sought () { test ""$2"" = ""$3"" || { echo ""$1 seeks the library in '$2', and not in '$3'.""; false; }; }"
                & " && sought 'A tool under a prefix of its own' ""$(env -u SWIG_LIB prefix/bin/swig4ada -swiglib)"" ""$Here/prefix/share/swig/$Version"""
                & " && sought 'The tool of the tree'             ""$(env -u SWIG_LIB $Tool -swiglib)""                ""$Tree/Lib"""
                & " && sought 'A tool with no library beside it' ""$(env -u SWIG_LIB alone/bin/swig4ada -swiglib)""  ""/usr/local/share/swig/$Version"""
                & " && sought 'A tool which the variable tells'  ""$(SWIG_LIB=/named/by/the/variable prefix/bin/swig4ada -swiglib)"" /named/by/the/variable"
                & " && printf '%%module relocated\n%%include <std_string.i>\n' > example.i"
                & " && env -u SWIG_LIB prefix/bin/swig4ada -ada -c++ -M -outdir . -o ./example_wrap.cxx example.i > generate.log 2>&1"
                & " && grep -q ""$Here/prefix/share/swig/$Version/ada/std_string.i"" example_wrap.d"
                & " && if grep -q -e ""$Tree/Lib/"" -e /usr/local/share example_wrap.d;"
                &    " then echo 'A tool under a prefix of its own reads a file of the library from elsewhere:'; cat example_wrap.d; false; fi");
   end check_where_the_Library_is_found;



   procedure check_the_Terminators
   --
   --  The default terminator of the pointers of a record is the zero of the record: an aggregate which names each of
   --  its components, with the zero of what that is declared as. Until 2026-12-27 it was '(others => <>)', which gives
   --  no component a value, and GNAT warned of it: of each component, with no switch, and of a record with none,
   --  with '-gnatwa'. The case 'terminators' shows that an array is read to its element of zeros. This compiles its
   --  specs, and those of 'classes.i' beside it, which is of C++, with every warning, and requires none of those
   --  (each spec must compile, so an aggregate which took a component for another kind fails here too). It then
   --  compiles 'boxed/boxed.ads', which has the terminator as it was, and requires the warnings ('expected-messages'):
   --  so GNAT words them as the step looks for them.
   --
   is
      Source : constant String := "../../runtime/terminators";
      Tool   : constant String := "../../../../../ada-build/swig4ada -ada";

      function quiet (Folder, Language, Wrapper, Input : in String) return String
      is
      begin
         return   "mkdir -p " & Folder & " && cd " & Folder & " && rm -f *.ads *.ali compile.log"
                & " && " & Tool & Language & " -outdir . -o ./" & Wrapper & " " & Source & "/" & Input & " > generate.log 2>&1"
                & " && for Each in *.ads; do gcc -c -gnatc -gnatwa -I../../../../.. $Each >> compile.log 2>&1"
                &    " || { echo ""The spec '$Each' does not compile.""; grep -m 3 error compile.log; exit 1; }; done"
                & " && if grep 'is uninitialized\|choice is redundant\|previous choices cover' compile.log;"
                &    " then echo 'A terminator draws a warning.'; false; fi";
      end quiet;

   begin
      run_Step ("that a terminator draws no warning",
                  "cd unit-build && " & quiet ("terminators", "", "example_wrap.c", "example.i")
                & " && cd .. && "     & quiet ("terminators_cxx", " -c++", "classes_wrap.cxx", "classes.i")
                & " && gcc -c -gnatc -gnatwa " & Source & "/boxed/boxed.ads > boxed.log 2>&1"
                & " && grep -o 'warning: .*' boxed.log | sed 's/^warning: //; s/ \[.*//' | LC_ALL=C sort > messages.txt"
                & " && diff " & Source & "/boxed/expected-messages messages.txt");
   end check_the_Terminators;



   procedure check_that_Arguments_can_differ
   --
   --  Every case shows that './check_arguments' finds the functions of a wrapper to be as the specs have them. This
   --  shows that it can find otherwise: 'runtime/wrong_arguments' has a wrapper of C and one of C++, each written by
   --  hand beside a spec which has some of its functions otherwise (a number for an address, another result, one
   --  argument more, a constructor which is not given the place of its object), and the check must report those,
   --  each with what differs, and no other ('expected-report').
   --
   is
      Source : constant String := "runtime/wrong_arguments/";

      function found (Folder : in String) return String
      is
      begin
         return   "if ./check_arguments " & Source & Folder & " > unit-build/arguments-" & Folder & ".log 2>&1;"
                &    " then echo 'A wrapper which differs from its spec is found to be as the spec has it.'; false; fi"
                & " && diff " & Source & Folder & "/expected-report unit-build/arguments-" & Folder & "/report.txt";
      end found;

   begin
      run_Step ("that a function which differs from its spec is found",
                found ("of_c") & " && " & found ("of_cxx"));
   end check_that_Arguments_can_differ;



   procedure check_that_a_held_pure_Function_is_asked_for
   --
   --  A pure virtual function which Ada cannot define (one which is called through its wrapper, one to which no
   --  object of the caller can be given, an overload which Ada cannot tell from another, a private one, one which the
   --  interface file ignores, one which cannot be bound) has its place among those of its class held, by a place
   --  holder which is abstract. The case 'pure_places' shows that a type of Ada which is derived from a class that
   --  defines such a function is taken, and that C++ then calls its own definition. This shows that one which is
   --  derived from the class where the function is pure is not: each spec of 'runtime/pure_places/refused' declares
   --  such a type, with every function which the package of its class shows defined, and the compiler must refuse
   --  it, as its place holder is not overridden. (Until 2026-12-27 it took most of them, and C++'s call of the
   --  function ended the program: "pure virtual method called".)
   --
   --  A pure function which C++ calls by the table of a base class that is not the parent of the Ada type has no
   --  place which a type of Ada could override, so the class which is abstract by it is given no construction
   --  function, and the compiler refuses a type which is derived from it for that: each spec of 'underivable'
   --  declares one. It refuses it where it compiles the type, and not where it checks the spec alone ('-gnatc'),
   --  so these are compiled. (Until 2026-12-28 it took them, and C++'s call of the function ended the program.)
   --
   is
      Source : constant String := "../../runtime/pure_places";
   begin
      run_Step ("that a type which leaves a held pure function is refused",
                  "mkdir -p unit-build/pure_places && cd unit-build/pure_places"
                & " && rm -f *.ads *.log *.ali *.o"
                & " && ../../../../../ada-build/swig4ada -ada -c++ -outdir . -o ./example_wrap.cxx -I" & Source & " " & Source & "/example.i > generate.log 2>&1"
                & " && for Each in " & Source & "/refused/*.ads; do"
                &    " Log=$(basename $Each .ads).log;"
                &    " if gcc -c -gnatc -gnat2022 -I. -I../../../../.. $Each > $Log 2>&1;"
                &    " then echo $Each: 'a type which defines nothing of a pure function whose place is held is taken.'; exit 1; fi;"
                &    " if ! grep -q 'type must be declared abstract or .[Uu]nbound_[Vv]irtual_[0-9]*. overridden' $Log;"
                &    " then echo $Each 'is refused, and not for its place holder:'; cat $Log; exit 1; fi;"
                & " done"
                & " && for Each in " & Source & "/underivable/*.ads; do"
                &    " Log=$(basename $Each .ads).log;"
                &    " if gcc -c -gnat2022 -I. -I../../../../.. $Each > $Log 2>&1;"
                &    " then echo $Each: 'a type which is derived from a class that no type of Ada can make whole is taken.'; exit 1; fi;"
                &    " if ! grep -q 'CPP constructor required for parent type' $Log;"
                &    " then echo $Each 'is refused, and not for the construction function which its parent lacks:'; cat $Log; exit 1; fi;"
                & " done");
   end check_that_a_held_pure_Function_is_asked_for;



   procedure check_the_Bootstrap
   --
   --  The tool is built with bindings to the swig core which it generated itself. This generates the
   --  three of them again, apart, and requires each file to be as it is in the sources.
   --
   is
      Source : constant String := "../../../../../../Source";     -- As seen from the folder of a binding which is generated again.
      Paths  : constant String :=   " -I" & Source & "/Include -I" & Source & "/Swig -I" & Source & "/Modules"
                                  & " -I" & Source & "/Preprocessor -I" & Source & "/DOH";

      function Regenerated (the_Binding : in String;   use_CPP : in Boolean) return String
      is
         Wrapper : constant String := the_Binding & "_wrap." & (if use_CPP then "cxx" else "c");
         Tracked : constant String := Source & "/Modules/ada/swig_binding/" & the_Binding;
      begin
         return   "mkdir -p unit-build/bootstrap/" & the_Binding & " && cd unit-build/bootstrap/" & the_Binding
                & " && rm -f *.ads *_wrap.*"
                & " && " & Naming & "../" & "../../../../../ada-build/swig4ada -ada" & (if use_CPP then " -c++" else "")
                &    Paths & " -outdir . -o ./" & Wrapper & " " & Tracked & "/" & the_Binding & ".i > generate.log 2>&1"
                & " && rm -f *-guards.ads"
                & " && gnatpp -rnb -I" & Source & " *.ads > pretty_print.log 2>&1"
                & " && for Each in " & Tracked & "/*.ads " & Tracked & "/*_wrap.*; do cmp $Each $(basename $Each) || exit 1; done"
                & " && cd ../../..";
      end Regenerated;
   begin
      run_Step ("that the tool regenerates its own bindings",
                  Regenerated ("doh",       use_CPP => False)
                & " && " & Regenerated ("swig_core", use_CPP => False)
                & " && " & Regenerated ("swigmod",   use_CPP => True));
   end check_the_Bootstrap;



   procedure check_the_imported_Symbols
   --
   --  A spec imports each entity by a symbol: a function of the wrapper file, a variable of the library, or the C++
   --  symbol of a virtual destructor, a static member variable or a variable in a namespace, which the tool makes
   --  itself. A symbol which is wrong is found only when a program is linked, and the cases are not. So each wrapper
   --  is compiled to an object (a C++ one with every inline function kept), and each symbol which a spec imports
   --  must be one which some object defines or refers to.
   --
   --  Those which are in none are compared with the file 'expected-missing-symbols': they are entities which the
   --  test inputs declare and do not define, or whose symbol cannot be told from what swig knows (see CLAUDE.md).
   --
   is
      Build    : constant String := "../unit-build/symbols";
      Includes : constant String := " -w -I../../../test-suite -I. {} -o " & Build & "/{}.o 2> /dev/null || true'";
      Imports  : constant String :=   "while (/pragma\s+(?:Import|CPP_Constructor)\s*\([^;]*?""([A-Za-z_]\w*)""\s*\)\s*;/gsi) { print ""$1\n"" }"
                                    & " while (/External_Name\s*=>\s*""([A-Za-z_]\w*)""/gs) { print ""$1\n"" }";
   begin
      run_Step ("that the symbols which the specs import exist",
                  "cd generated && rm -rf " & Build & " && mkdir -p " & Build
                & " && export LC_ALL=C"
                & " && ls *_wrap.cxx | xargs -P $(nproc) -I{} sh -c 'g++ -c -fno-access-control -fkeep-inline-functions" & Includes
                & " && ls *_wrap.c   | xargs -P $(nproc) -I{} sh -c 'gcc -c -std=gnu17" & Includes
                & " && for Each in " & Build & "/*.o; do nm $Each; done | awk '{print $NF}' | sort -u > " & Build & "/emitted.txt"
                & " && perl -0ne '" & Imports & "' *.ads | sort -u > " & Build & "/imported.txt"
                & " && comm -23 " & Build & "/imported.txt " & Build & "/emitted.txt > " & Build & "/missing.txt"
                & " && echo ""Imported: $(wc -l < " & Build & "/imported.txt), of which missing: $(wc -l < " & Build & "/missing.txt)."""
                & " && echo 'Differences from the symbols which are expected to be missing (<), if any:'"
                & " && diff ../expected-missing-symbols " & Build & "/missing.txt");
   end check_the_imported_Symbols;



   procedure compile_all_Specs
   --
   --  Compiles the specs of each case, those of several cases at a time.
   --
   is
      subtype Places is Positive range 1 .. Natural (the_Cases.Length);

      Names      : array (Places) of unbounded_String;     -- Arrays, as the tasks read them: a container is not theirs to share.
      Specs      : array (Places) of unbounded_String;
      has_Failed : array (Places) of Boolean := [others => False];

      procedure compile (Index : in Positive)
      is
         Name     : constant String := to_String (Names (Index));
         Step_Log : constant String := "generated/" & Name & "-compile-step.log";
      begin
         forget ("generated/" & Name & "-compile.log");

         if Specs (Index) /= ""
         then
            if not run ("cd generated && gcc -c -gnatc -gnat2022 -I" & Root & " " & to_String (Specs (Index)), Step_Log)
            then
               keep (Step_Log, as_Log => "generated/" & Name & "-compile.log");
               has_Failed (Index) := True;
            end if;

            ada.Directories.delete_File (Step_Log);
         end if;
      end compile;

      procedure report (Index : in Positive)
      is
      begin
         if has_Failed (Index)
         then
            compile_Failures := compile_Failures + 1;
            put_Line ("A spec of '" & to_String (Names (Index)) & "' does not compile !");
         end if;
      end report;

   begin
      for Each in Places
      loop
         Names (Each) := +the_Cases (Each).Name;
         Specs (Each) := +the_Cases (Each).Specs;
      end loop;

      new_Line;
      put_Line ("Compiling the generated specs.");
      new_Line;

      for_each (Count  => Natural (the_Cases.Length),
                Work   => compile'Access,
                Report => report 'Access);
   end compile_all_Specs;



   the_Flusher : Flusher with Unreferenced;     -- The last to be declared, and so the first to end: what it has done uses the rest.

begin
   if ada.Command_Line.Argument_Count = 1 and then ada.Command_Line.Argument (1) = "accept"
   then
      accept_the_Baseline;
      return;
   end if;

   name_the_support_Project;

   --  The specs and wrappers of an earlier run are removed, so that one which is no longer generated is seen
   --  to be gone, and is neither compiled nor counted. A run of a part of the suite leaves them.
   --
   if do_C and do_Cxx and do_Newer and do_Older
   then
      ada.Directories.create_Path ("generated");

      if not run ("rm -f generated/*.ads generated/*_wrap.c generated/*_wrap.cxx generated/*_wrap.classes", "/dev/null")
      then
         put_Line ("Unable to clear the 'generated' folder.");
      end if;
   end if;

   --------------
   --- Compilable
   --
   if do_C
   then
      -- C Tests
      --
      note ("Generating C tests.");
      note ("");
      generate ("aggregate.i");
      generate ("allowexcept.i",                    use_CPP => True);
      generate ("argout.i",                         use_CPP => True);
      generate ("array_member.i");
      --  generate ("bools.i");     -- A C++ input, which is run with the C++ tests. As C, SWIG reports a syntax error.
      generate ("char_constant.i");
      generate ("const_const.i");
      generate ("derived_byvalue.i",                use_CPP => True);
      generate ("empty.i");
      generate ("enum_plus.i");
      generate ("enums.i");
      generate ("enum_var.i",                       use_CPP => True);
      generate ("extern_declaration.i");
      generate ("fragments.i");
      generate ("ignore_parameter.i",               use_CPP => True);
      generate ("immutable_values.i");
      generate ("integers.i");
      generate ("keyword_rename.i");
      generate ("langobj.i");
      generate ("lextype.i");
      generate ("li_constraints.i");
      generate ("li_cpointer.i");
      generate ("li_cstring.i");
      generate ("li_cwstring.i");
      generate ("li_math.i");
      generate ("li_stdint.i");
      generate ("long_long.i");
      generate ("multivalue.i");
      generate ("name.i");
      generate ("naturalvar.i");
      generate ("nested.i");
      generate ("null_pointer.i",                   use_CPP => True);
      generate ("ordering.i",                       use_CPP => True);
      generate ("ret_by_value.i");
      generate ("struct_rename.i");
      generate ("struct_value.i",                   use_CPP => True);
      generate ("tag_no_clash_with_variable.i");
      generate ("typedef_mptr.i");
      generate ("typedef_reference.i",              use_CPP => True);
      generate ("typedef_sizet.i");
      generate ("typemap_numinputs.i");
      generate ("typemap_subst.i",                  use_CPP => True);
      generate ("unions.i");
      generate ("wrapmacro.i",                      use_CPP => True);
   end if;


   -- C++ Tests
   --
   if do_Cxx
   then
      note ("");
      note ("");
      note ("Generating C++ tests.");
      note ("");

      generate ("abstract_access.i",                use_CPP => True);
      generate ("abstract_inherit.i",               use_CPP => True);
      generate ("abstract_inherit_ok.i",            use_CPP => True);
      generate ("abstract_signature.i",             use_CPP => True);
      generate ("abstract_typedef.i",               use_CPP => True);
      generate ("access_change.i",                  use_CPP => True);
      generate ("bools.i",                          use_CPP => True);
      generate ("cast_operator.i",                  use_CPP => True);
      generate ("casts.i",                          use_CPP => True);
      generate ("clientdata_prop_a.i",              use_CPP => True);
      generate ("compactdefaultargs.i",             use_CPP => True);
      generate ("const_const_2.i",                  use_CPP => True);
      generate ("constover.i",                      use_CPP => True);
      generate ("constructor_copy.i",               use_CPP => True);
      generate ("constructor_exception.i",          use_CPP => True);
      generate ("constructor_explicit.i",           use_CPP => True);
      generate ("constructor_ignore.i",             use_CPP => True);
      generate ("constructor_value.i",              use_CPP => True);
      generate ("conversion.i",                     use_CPP => True);
      generate ("conversion_namespace.i",           use_CPP => True);
      generate ("conversion_ns_template.i",         use_CPP => True);
      generate ("cplusplus_throw.i",                use_CPP => True);
      generate ("cpp_nodefault.i",                  use_CPP => True);
      generate ("cpp_static.i",                     use_CPP => True);
      generate ("default_constructor.i",            use_CPP => True);
      generate ("defvalue_constructor.i",           use_CPP => True);
      generate ("derived_nested.i",                 use_CPP => True);
      generate ("destructor_reprotected.i",         use_CPP => True);
      generate ("disown.i",                         use_CPP => True);
      generate ("enum_template.i",                  use_CPP => True);
      generate ("evil_diamond.i",                   use_CPP => True);
      generate ("evil_diamond_ns.i",                use_CPP => True);
      generate ("evil_diamond_prop.i",              use_CPP => True);
      generate ("exception_order.i",                use_CPP => True);
      generate ("exception_partial_info.i",         use_CPP => True);
      generate ("extend_default.i",                 use_CPP => True);
      generate ("extend.i",                         use_CPP => True);
      generate ("extend_placement.i",               use_CPP => True);
      generate ("extend_template.i",                use_CPP => True);
      generate ("extend_template_ns.i",             use_CPP => True);
      generate ("extend_variable.i",                use_CPP => True);
      generate ("extern_namespace.i",               use_CPP => True);
      generate ("extern_throws.i",                  use_CPP => True);
      generate ("friends.i",                        use_CPP => True);
      generate ("imports_a.i",                      use_CPP => True);
      generate ("inherit.i",                        use_CPP => True);
      generate ("inherit_missing.i",                use_CPP => True);
      generate ("inherit_void_arg.i",               use_CPP => True);
      generate ("inline_initializer.i",             use_CPP => True);
      generate ("member_template.i",                use_CPP => True);
      generate ("minherit.i",                       use_CPP => True);
      generate ("mod_a.i",                          use_CPP => True);
      generate ("multi_import_b.i",                 use_CPP => True);
      generate ("multi_import_d.i",                 use_CPP => True);
      generate ("name_cxx.i",                       use_CPP => True);
      generate ("namespace_enum.i",                 use_CPP => True);
      generate ("namespace_extend.i",               use_CPP => True);
      generate ("namespace_template.i",             use_CPP => True);
      generate ("namespace_typedef_class.i",        use_CPP => True);
      generate ("newobject2.i",                     use_CPP => True);
      generate ("operator_overload_break.i",        use_CPP => True);
      generate ("overload_copy.i",                  use_CPP => True);
      --  generate ("overload_extendc.i",               use_CPP => True);     -- There is no such test file.
      generate ("overload_extend.i",                use_CPP => True);
      generate ("overload_rename.i",                use_CPP => True);
      generate ("overload_simple.i",                use_CPP => True);
      generate ("overload_subtype.i",               use_CPP => True);
      generate ("overload_template_fast.i",         use_CPP => True);
      generate ("overload_template.i",              use_CPP => True);
      generate ("packageoption_a.i",                use_CPP => True);
      generate ("packageoption_b.i",                use_CPP => True);
      generate ("profiletest.i",                    use_CPP => True);
      generate ("protected_rename.i",               use_CPP => True);
      generate ("redefined.i",                      use_CPP => True);
      generate ("rename_camel.i",                   use_CPP => True);
      generate ("rename_scope.i",                   use_CPP => True);
      generate ("restrict_cplusplus.i",             use_CPP => True);
      generate ("return_const_value.i",             use_CPP => True);
      generate ("smart_pointer_const2.i",           use_CPP => True);
      generate ("smart_pointer_const.i",            use_CPP => True);
      generate ("smart_pointer_extend.i",           use_CPP => True);
      generate ("smart_pointer_member.i",           use_CPP => True);
      generate ("smart_pointer_multi.i",            use_CPP => True);
      generate ("smart_pointer_namespace2.i",       use_CPP => True);
      generate ("smart_pointer_namespace.i",        use_CPP => True);
      generate ("smart_pointer_not.i",              use_CPP => True);
      generate ("smart_pointer_overload.i",         use_CPP => True);
      generate ("smart_pointer_rename.i",           use_CPP => True);
      generate ("smart_pointer_simple.i",           use_CPP => True);
      generate ("smart_pointer_static.i",           use_CPP => True);
      generate ("smart_pointer_typedef.i",          use_CPP => True);
      generate ("static_array_member.i",            use_CPP => True);
      generate ("static_const_member_2.i",          use_CPP => True);
      generate ("static_const_member.i",            use_CPP => True);
      generate ("sym.i",                            use_CPP => True);
      generate ("template_arg_replace.i",           use_CPP => True);
      generate ("template_array_numeric.i",         use_CPP => True);
      generate ("template_base_template.i",         use_CPP => True);
      generate ("template_construct.i",             use_CPP => True);
      generate ("template_default2.i",              use_CPP => True);
      generate ("template_default_class_parms.i",   use_CPP => True);
      generate ("template_default_qualify.i",       use_CPP => True);
      generate ("template_default_vw.i",            use_CPP => True);
      generate ("template_enum_ns_inherit.i",       use_CPP => True);
      generate ("template_expr.i",                  use_CPP => True);
      generate ("template_extend1.i",               use_CPP => True);
      generate ("template_extend2.i",               use_CPP => True);
      generate ("template_extend_overload_2.i",     use_CPP => True);
      generate ("template_inherit.i",               use_CPP => True);
      generate ("template_int_const.i",             use_CPP => True);
      generate ("template_methods.i",               use_CPP => True);
      generate ("template_ns3.i",                   use_CPP => True);
      generate ("template_ns.i",                    use_CPP => True);
      generate ("template_ns_inherit.i",            use_CPP => True);
      generate ("template_ns_scope.i",              use_CPP => True);
      generate ("template_partial_arg.i",           use_CPP => True);
      generate ("template_qualifier.i",             use_CPP => True);
      generate ("template_ref_type.i",              use_CPP => True);
      generate ("template_rename.i",                use_CPP => True);
      generate ("template_specialization_defarg.i", use_CPP => True);
      generate ("template_specialization.i",        use_CPP => True);
      generate ("template_static.i",                use_CPP => True);
      generate ("template_template_parameters.i",   use_CPP => True);
      generate ("template_typedef_ns.i",            use_CPP => True);
      generate ("template_typedef_ptr.i",           use_CPP => True);
      generate ("template_typedef_rec.i",           use_CPP => True);
      generate ("template_using.i",                 use_CPP => True);
      generate ("template_virtual.i",               use_CPP => True);
      generate ("throw_exception.i",                use_CPP => True);
      generate ("typedef_class.i",                  use_CPP => True);
      generate ("typedef_inherit.i",                use_CPP => True);
      generate ("typemap_self.i",                   use_CPP => True);
      generate ("typemap_variables.i",              use_CPP => True);
      generate ("types_directive.i",                use_CPP => True);
      generate ("union_scope.i",                    use_CPP => True);
      generate ("using_composition.i",              use_CPP => True);
      generate ("using_extend.i",                   use_CPP => True);
      generate ("using_inherit.i",                  use_CPP => True);
      generate ("using_private.i",                  use_CPP => True);
      generate ("using_protected.i",                use_CPP => True);
      generate ("valuewrapper_base.i",              use_CPP => True);
      generate ("valuewrapper_const.i",             use_CPP => True);
      generate ("valuewrapper.i",                   use_CPP => True);
      generate ("varargs.i",                        use_CPP => True);
      generate ("virtual_derivation.i",             use_CPP => True);
      generate ("virtual_destructor.i",             use_CPP => True);
      generate ("voidtest.i",                       use_CPP => True);
   end if;


   ----------------------
   --- Uncompilable tests
   --

   -- C Tests
   --
   if do_uncompilable_C
   then
      note ("");
      note ("");
      note ("Generating uncompilable C tests.");
      note ("");

      generate ("li_carrays.i");
      generate ("li_cmalloc.i");

      generate ("preproc.i");            -- Fails due to #define MASK(shift, size) (((1 << (size)) - 1) <<(shift))
                                         --              #define SOME_MASK_DEF (80*MASK(8, 10))
   end if;


   -- C++ Tests
   --
   if do_uncompilable_Cxx
   then
      note ("");
      note ("");
      note ("Generating uncompilable C++ tests.");
      note ("");

      generate ("abstract_virtual.i",               use_CPP => True);
      generate ("clientdata_prop_b.i",              use_CPP => True);
      generate ("contract.i",                       use_CPP => True);
      generate ("dynamic_cast.i",                   use_CPP => True,   wrapper_Compiles => False);     -- Wrapper: the input sets a member of a type descriptor of the swig runtime, at file scope where Ada has no initialisation function.
      generate ("features.i",                       use_CPP => True);
      generate ("fvirtual.i",                       use_CPP => True);
      generate ("import_nomodule.i",                use_CPP => True);
      generate ("imports_b.i",                      use_CPP => True);
      generate ("inherit_same_name.i",              use_CPP => True);
      generate ("li_attribute.i",                   use_CPP => True);
      generate ("minherit2.i",                      use_CPP => True);
      generate ("mod_b.i",                          use_CPP => True);
      generate ("multi_import_a.i",                 use_CPP => True);
      generate ("namespace_virtual_method.i",       use_CPP => True);
      generate ("name_warnings.i",                  use_CPP => True);
      generate ("newobject1.i",                     use_CPP => True);
      generate ("operator_overload.i",              use_CPP => True);
      generate ("private_assign.i",                 use_CPP => True);
      generate ("pure_virtual.i",                   use_CPP => True);
      generate ("rname.i",                          use_CPP => True);
      generate ("samename.i",                       use_CPP => True);
      generate ("smart_pointer_multi_typedef.i",    use_CPP => True);
      generate ("smart_pointer_protected.i",        use_CPP => True);
      generate ("template_inherit_abstract.i",      use_CPP => True);
      generate ("template_specialization_enum.i",   use_CPP => True);
      generate ("template_typedef_import.i",        use_CPP => True);
      generate ("using_pointers.i",                 use_CPP => True);
   end if;


   ----------------
   --- Broken Tests
   --

   -- C Tests
   --
   if do_broken_C
   then
      note ("");
      note ("");
      note ("Generating broken C tests.");
      note ("");

      generate ("anonymous_bitfield.i");
      generate ("apply_signed_char.i",              use_CPP => True);
      generate ("apply_strings.i",                  use_CPP => True);
      generate ("arrayref.i",                       use_CPP => True);
      generate ("arrays_dimensionless.i",           use_CPP => True);
      generate ("arrays_global.i",                  use_CPP => True);
      generate ("arrays_global_twodim.i");
      generate ("arrays.i");
      generate ("arrays_scope.i",                   use_CPP => True);
      generate ("array_typedef_memberin.i",         use_CPP => True);
      generate ("bloody_hell.i");
      generate ("char_strings.i",                   use_CPP => True);
      generate ("class_scope_weird.i",              use_CPP => True);
      generate ("default_args.i",                   use_CPP => True);
      generate ("enum_thorough_typeunsafe.i",       use_CPP => True);
      generate ("file_test.i");
      generate ("funcptr.i");
      generate ("function_typedef.i");
      generate ("global_vars.i",                    use_CPP => True);
      generate ("grouping.i");
      generate ("inctest.i");
      generate ("li_std_map.i",                     use_CPP => True);
      generate ("li_std_pair.i",                    use_CPP => True);
      generate ("li_std_set.i",                     use_CPP => True);
      generate ("li_std_vector.i",                  use_CPP => True);
      generate ("li_std_wstring.i",                 use_CPP => True);
      --  generate ("list_vector.i");     -- Not applicable: uses a library of Guile typemaps.
      generate ("li_typemaps.i",                    use_CPP => True);
      generate ("li_windows.i",                     use_CPP => True);
      generate ("long_long_apply.i",                use_CPP => True);
      generate ("nested_comment.i");
      --  generate ("pointer_in_out.i");     -- Not applicable: uses a library of Guile typemaps.
      generate ("pointer_reference.i",              use_CPP => True);
      generate ("register_par.i");
      generate ("sizeof_pointer.i");
      generate ("sizet.i",                          use_CPP => True);
      generate ("sneaky1.i");
      generate ("special_variables.i",              use_CPP => True);
      generate ("threads.i",                        use_CPP => True);
      generate ("typedef_array_member.i");
      generate ("typedef_funcptr.i",                use_CPP => True);
      generate ("typedef_struct.i",                 check_Layout => False);     -- A structure hides a member from SWIG ('#ifndef SWIG').
   end if;


   -- C++ Tests
   --
   if do_broken_Cxx
   then
      note ("");
      note ("");
      note ("Generating broken C++ tests.");
      note ("");

      generate ("add_link.i",                       use_CPP => True);
      generate ("allprotected.i",                   use_CPP => True);

      generate ("abstract_typedef2.i",              use_CPP => True);
      generate ("class_ignore.i",                   use_CPP => True);
      generate ("constant_pointers.i",              use_CPP => True);
      --  generate ("constants.i",                       use_CPP => True);     -- Error: Syntax error in input(1).
      generate ("cpp_basic.i",                      use_CPP => True);
      --  generate ("cpp_broken.i",                      use_CPP => True);     -- There is no such test file.
      generate ("cpp_enum.i",                       use_CPP => True);
      generate ("cpp_namespace.i",                  use_CPP => True);
      generate ("cpp_typedef.i",                    use_CPP => True);
      generate ("enum_scope_template.i",            use_CPP => True);
      generate ("enum_thorough.i",                  use_CPP => True);
      generate ("enum_thorough_proper.i",           use_CPP => True);
      generate ("enum_thorough_simple.i",           use_CPP => True);
      generate ("enum_thorough_typesafe.i",         use_CPP => True);
      generate ("global_ns_arg.i",                  use_CPP => True);
      generate ("ignore_template_constructor.i",    use_CPP => True);
      generate ("inherit_target_language.i",        use_CPP => True);
      generate ("intermediary_classname.i",         use_CPP => True);
      generate ("kind.i",                           use_CPP => True);
      generate ("li_boost_shared_ptr_bits.i",       use_CPP => True);
      generate ("li_boost_shared_ptr.i",            use_CPP => True);
      generate ("li_cdata_carrays.i",               use_CPP => True);
      generate ("li_cdata.i",                       use_CPP => True);
      generate ("li_factory.i",                     use_CPP => True);
      generate ("li_implicit.i",                    use_CPP => True);
      generate ("li_std_deque.i",                   use_CPP => True);
      generate ("li_std_except.i",                  use_CPP => True);
      generate ("li_std_stream.i",                  use_CPP => True);
      generate ("li_std_string.i",                  use_CPP => True);
      generate ("memberin1.i",                      use_CPP => True);
      generate ("member_pointer.i",                 use_CPP => True);
      generate ("mixed_types.i",                    use_CPP => True);
      --  generate ("multi_import_c.i",                  use_CPP => True);     -- No module name specified using %module or -module.
      generate ("multiple_inheritance.i",           use_CPP => True);
      generate ("namespace_class.i",                use_CPP => True);
      generate ("namespace_nested.i",               use_CPP => True);
      generate ("namespace_spaces.i",               use_CPP => True);
      generate ("namespace_typemap.i",              use_CPP => True);
      generate ("namespace_union.i",                use_CPP => True);
      generate ("overload_complicated.i",           use_CPP => True);
      generate ("primitive_ref.i",                  use_CPP => True);
      generate ("primitive_types.i",                use_CPP => True);
      generate ("refcount.i",                       use_CPP => True);
      generate ("reference_global_vars.i",          use_CPP => True);
      generate ("rename1.i",                        use_CPP => True);
      generate ("rename2.i",                        use_CPP => True);
      generate ("rename3.i",                        use_CPP => True);
      generate ("rename4.i",                        use_CPP => True);
      generate ("return_value_scope.i",             use_CPP => True);
      generate ("smart_pointer_inherit.i",          use_CPP => True);
      generate ("smart_pointer_templatemethods.i",  use_CPP => True);
      generate ("smart_pointer_templatevariables.i", use_CPP => True);
      generate ("std_containers.i",                 use_CPP => True);
      generate ("template_arg_scope.i",             use_CPP => True);
      generate ("template_arg_typename.i",          use_CPP => True);
      generate ("template_classes.i",               use_CPP => True);
      generate ("template_const_ref.i",             use_CPP => True);
      generate ("template_default_arg.i",           use_CPP => True);
      generate ("template_default.i",               use_CPP => True);
      generate ("template_default_inherit.i",       use_CPP => True);
      --  generate ("template_default_pointer.i",        use_CPP => True);     -- Error: Syntax error in input(1).
      generate ("template_enum.i",                  use_CPP => True);
      generate ("template_enum_typedef.i",          use_CPP => True);
      generate ("template_explicit.i",              use_CPP => True);
      generate ("template_extend_overload.i",       use_CPP => True);
      generate ("template_forward.i",               use_CPP => True);
      --  generate ("template.i",                        use_CPP => True);     -- There is no such test file.
      generate ("template_ns2.i",                   use_CPP => True);
      generate ("template_ns4.i",                   use_CPP => True);
      generate ("template_ns_enum2.i",              use_CPP => True);
      generate ("template_ns_enum.i",               use_CPP => True);
      generate ("template_opaque.i",                use_CPP => True);
      generate ("template_retvalue.i",              use_CPP => True);
      generate ("template_tbase_template.i",        use_CPP => True);
      generate ("template_typedef_cplx2.i",         use_CPP => True);
      generate ("template_typedef_cplx3.i",         use_CPP => True);
      generate ("template_typedef_cplx4.i",         use_CPP => True);
      generate ("template_typedef_cplx5.i",         use_CPP => True);
      generate ("template_typedef_cplx.i",          use_CPP => True);
      generate ("template_typedef_fnc.i",           use_CPP => True);
      generate ("template_typedef_funcptr.i",       use_CPP => True);
      generate ("template_typedef.i",               use_CPP => True);
      generate ("template_typemaps.i",              use_CPP => True);
      generate ("template_type_namespace.i",        use_CPP => True);
      generate ("template_whitespace.i",            use_CPP => True);
      generate ("typedef_scope.i",                  use_CPP => True);
      --  generate ("typemap_namespace.i",               use_CPP => True);     -- Error: Can't copy typemap (freearg) char * = Foo::Str1 *.
      generate ("typemap_ns_using.i",               use_CPP => True);
      generate ("typemap_various.i",                use_CPP => True);
      generate ("typename.i",                       use_CPP => True);
      generate ("using1.i",                         use_CPP => True);
      generate ("using2.i",                         use_CPP => True);
      generate ("using_namespace.i",                use_CPP => True);
      generate ("valuewrapper_opaque.i",            use_CPP => True);     -- 'AA' has a member of a class which SWIG is only told the name of: it is reached by its address, of which the wrapper checks nothing.
      generate ("virtual_poly.i",                   use_CPP => True);
   end if;


   ---------------------------------
   --- Cases added with SWIG 4.5.1
   --
   --  The cases which upstream added between SWIG 4.0.0 and 4.5.1, for C and for C++ up to C++20.
   --
   if do_Newer
   then
      note ("");
      note ("");
      note ("Generating the C tests which were added with SWIG 4.5.1.");
      note ("");

      generate ("charptr_fragment.i");
      generate ("command_line_define.i",                      Options => "-DFOO -DBAR=123 -DBAZ -UBAZ -UNOTSET");
      generate ("constant_expr_c.i");
      generate ("contract_c.i");
      generate ("final_c.i");
      generate ("global_immutable_vars.i");
      generate ("li_cdata_bytes.i");
      generate ("multichar_constant.i");
      generate ("not_c_keywords.i");
      generate ("preproc_expr.i");
      generate ("preproc_predefined.i");
      generate ("preproc_predefined_stdc.i",                  Options => "-std=c23");

      note ("");
      note ("");
      note ("Generating the C++ tests which were added with SWIG 4.5.1.");
      note ("");

      generate ("abstract_basecast.i",                        use_CPP => True);
      generate ("abstract_inherit_using.i",                   use_CPP => True);
      generate ("apply_typemap_typedefs.i",                   use_CPP => True);
      generate ("assign_const.i",                             use_CPP => True);
      generate ("assign_reference.i",                         use_CPP => True);
      generate ("begin_code.i",                               use_CPP => True);
      generate ("catches_strings.i",                          use_CPP => True);
      generate ("char_binary_rev_len.i",                      use_CPP => True);
      generate ("class_case.i",                               use_CPP => True);
      generate ("constructor_copy_non_const.i",               use_CPP => True);
      generate ("copyctor.i",                                 use_CPP => True);
      generate ("cpp11_alias_template_inheritance.i",         use_CPP => True);
      generate ("cpp11_alias_templates.i",                    use_CPP => True);
      generate ("cpp11_assign_delete.i",                      use_CPP => True);
      generate ("cpp11_assign_rvalue_reference.i",            use_CPP => True);
      generate ("cpp11_attribute_specifiers.i",               use_CPP => True);
      generate ("cpp11_auto_variable.i",                      use_CPP => True);
      generate ("cpp11_brackets_expression.i",                use_CPP => True);
      generate ("cpp11_constexpr_friend.i",                   use_CPP => True);
      generate ("cpp11_copyctor_delete.i",                    use_CPP => True);
      generate ("cpp11_director_using_constructor.i",         use_CPP => True);
      generate ("cpp11_final_class.i",                        use_CPP => True);
      generate ("cpp11_inheriting_constructors_typedef.i",    use_CPP => True);
      generate ("cpp11_move_only.i",                          use_CPP => True);
      generate ("cpp11_move_only_valuewrapper.i",             use_CPP => True);
      generate ("cpp11_move_typemaps.i",                      use_CPP => True);
      generate ("cpp11_rvalue_reference_move.i",              use_CPP => True);
      generate ("cpp11_shared_ptr_crtp_upcast.i",             use_CPP => True);
      generate ("cpp11_shared_ptr_template_upcast.i",         use_CPP => True);
      generate ("cpp11_std_function.i",                       use_CPP => True);
      generate ("cpp11_std_unique_ptr.i",                     use_CPP => True);
      generate ("cpp11_template_pack.i",                      use_CPP => True);
      generate ("cpp11_template_pack_specialization.i",       use_CPP => True);
      generate ("cpp11_template_parameters_decltype.i",       use_CPP => True);
      generate ("cpp11_template_templated_methods.i",         use_CPP => True);
      generate ("cpp11_template_using_base.i",                use_CPP => True);
      generate ("cpp11_using_constructor.i",                  use_CPP => True);
      generate ("cpp11_using_functor.i",                      use_CPP => True);
      generate ("cpp11_using_member_template.i",              use_CPP => True);
      generate ("cpp11_using_typedef_struct.i",               use_CPP => True);
      generate ("cpp11_using_typedef_template_member.i",      use_CPP => True);
      generate ("cpp11_variadic_function_templates.i",        use_CPP => True);
      generate ("cpp14_auto_return_type.i",                   use_CPP => True);
      generate ("cpp14_generic_lambda.i",                     use_CPP => True);
      generate ("cpp14_variable_templates.i",                 use_CPP => True);
      generate ("cpp17_class_template_argument_deduction.i",  use_CPP => True);
      generate ("cpp17_director_string_view.i",               use_CPP => True);
      generate ("cpp17_enable_if_t.i",                        use_CPP => True);
      generate ("cpp17_inheriting_constructors_pack.i",       use_CPP => True);
      generate ("cpp17_map_no_default_ctor.i",                use_CPP => True);
      generate ("cpp17_string_view.i",                        use_CPP => True);
      generate ("cpp17_using_pack_alias_template.i",          use_CPP => True);
      generate ("cpp17_using_pack_expansion.i",               use_CPP => True);
      generate ("cpp17_using_typename_pack.i",                use_CPP => True);
      generate ("cpp20_abbreviated_template.i",               use_CPP => True);
      generate ("cpp20_abbreviated_template_decorated.i",     use_CPP => True);
      generate ("cpp20_abbreviated_template_mixed.i",         use_CPP => True);
      generate ("cpp20_alias_template.i",                     use_CPP => True);
      generate ("cpp20_concepts.i",                           use_CPP => True);
      generate ("cpp20_concepts_class_methods.i",             use_CPP => True);
      generate ("cpp20_concepts_classes.i",                   use_CPP => True);
      generate ("cpp20_concepts_constrained_param.i",         use_CPP => True);
      generate ("cpp20_concepts_extra.i",                     use_CPP => True);
      generate ("cpp20_concepts_lambda.i",                    use_CPP => True);
      generate ("cpp20_concepts_overloads.i",                 use_CPP => True);
      generate ("cpp20_constexpr_destructor.i",               use_CPP => True);
      generate ("cpp20_lambda_template.i",                    use_CPP => True);
      generate ("cpp20_spaceship_operator.i",                 use_CPP => True);
      generate ("cpp20_variable_templates.i",                 use_CPP => True);
      generate ("cpp_parameters.i",                           use_CPP => True);
      generate ("director_binary_string_rev_len.i",           use_CPP => True);
      generate ("director_comparison_operators.i",            use_CPP => True);
      generate ("director_conversion_operators.i",            use_CPP => True);
      generate ("director_langobj.i",                         use_CPP => True);
      generate ("director_minimal.i",                         use_CPP => True);
      generate ("director_multiple_inheritance.i",            use_CPP => True);
      generate ("director_shared_ptr.i",                      use_CPP => True);
      generate ("director_simple.i",                          use_CPP => True);
      generate ("director_template.i",                        use_CPP => True);
      generate ("director_unwrap_result.i",                   use_CPP => True);
      generate ("director_using_member_scopes.i",             use_CPP => True);
      generate ("doxygen_autodoc_docstring.i",                use_CPP => True);
      generate ("doxygen_basic_translate_style2.i",           use_CPP => True);
      generate ("doxygen_basic_translate_style3.i",           use_CPP => True);
      generate ("doxygen_code_blocks.i",                      use_CPP => True);
      generate ("doxygen_constructors.i",                     use_CPP => True);
      generate ("doxygen_interface.i",                        use_CPP => True);
      generate ("doxygen_overloads.i",                        use_CPP => True);
      generate ("duplicate_class_name_in_ns.i",               use_CPP => True);
      generate ("duplicate_parm_names.i",                     use_CPP => True);
      generate ("exception_memory_leak.i",                    use_CPP => True);
      generate ("friends_nested.i",                           use_CPP => True);
      generate ("friends_operator_overloading.i",             use_CPP => True);
      generate ("global_immutable_vars_cpp.i",                use_CPP => True);
      generate ("injecting_base_class.i",                     use_CPP => True);
      generate ("inout_typemaps.i",                           use_CPP => True);
      generate ("li_cdata_bytes_cpp.i",                       use_CPP => True);
      generate ("li_std_containers_overload.i",               use_CPP => True);
      generate ("li_std_vector_vector.i",                     use_CPP => True);
      generate ("multiple_inheritance_overload.i",            use_CPP => True);
      generate ("namespace_struct.i",                         use_CPP => True);
      generate ("nested_inheritance_interface.i",             use_CPP => True);
      generate ("nested_scope_flat.i",                        use_CPP => True);
      generate ("nspace_interface.i",                         use_CPP => True);
      generate ("nspacemove.i",                               use_CPP => True);
      generate ("nspacemove_nested.i",                        use_CPP => True);
      generate ("nspacemove_stl.i",                           use_CPP => True);
      generate ("numeric_bounds_checking.i",                  use_CPP => True);
      generate ("preproc_cpp.i",                              use_CPP => True);
      generate ("preproc_predefined_stdcpp.i",                use_CPP => True,   Options => "-std=c++23");
      generate ("template_advanced_rename.i",                 use_CPP => True);
      generate ("template_duplicate.i",                       use_CPP => True);
      generate ("template_function_parm.i",                   use_CPP => True);
      generate ("template_nested_flat.i",                     use_CPP => True);
      generate ("template_partial_specialization_more.i",     use_CPP => True);
      generate ("template_specialization_using_declaration.i",use_CPP => True);
      generate ("template_template_template_parameters.i",    use_CPP => True);
      generate ("template_type_collapse.i",                   use_CPP => True);
      generate ("template_using_member_default_arg.i",        use_CPP => True);
      generate ("typedef_inherit_using.i",                    use_CPP => True);
      generate ("typemap_isvoid.i",                           use_CPP => True);
      generate ("typemap_string_alloc.i",                     use_CPP => True);
      generate ("using_duplicates.i",                         use_CPP => True);
      generate ("using_extend_flatten.i",                     use_CPP => True);
      generate ("using_member.i",                             use_CPP => True);
      generate ("using_member_multiple_inherit.i",            use_CPP => True);
      generate ("using_member_scopes.i",                      use_CPP => True);
      generate ("using_member_typedef.i",                     use_CPP => True);
      generate ("using_member_typedef_overload.i",            use_CPP => True);
      generate ("using_member_typedef_template.i",            use_CPP => True);
      generate ("using_method_typedefs.i",                    use_CPP => True);
      generate ("using_nested_member_typedef.i",              use_CPP => True);
   end if;


   ---------------------------------------------
   --- Older cases, which were not run until now
   --
   --  The cases of upstream's lists which were in SWIG 4.0.0, and had not been added to this launcher.
   --  One which is commented out fails, for the reason which is given with it.
   --
   if do_Older
   then
      note ("");
      note ("");
      note ("Generating the older C tests.");
      note ("");

      generate ("bom_utf8.i");
      generate ("c_delete.i");
      generate ("c_delete_function.i");
      generate ("default_args_c.i");
      generate ("empty_c.i");
      generate ("enum_forward.i");
      generate ("enum_macro.i");
      generate ("enum_missing.i");
      generate ("global_functions.i");
      generate ("infinity.i");
      generate ("keyword_rename_c.i");
      generate ("memberin_extend_c.i");
      generate ("nested_extend_c.i");
      generate ("nested_structs.i");
      generate ("overload_extend2.i");
      generate ("overload_extend_c.i");
      generate ("preproc_constants_c.i");
      generate ("preproc_defined.i");
      generate ("preproc_gcc_output.i");
      generate ("preproc_include.i");
      generate ("preproc_line_file.i");
      generate ("simple_array.i");
      generate ("string_simple.i");
      generate ("struct_initialization.i");
      generate ("typedef_classforward_same_name.i");
      generate ("union_parameter.i");

      note ("");
      note ("");
      note ("Generating the older C++ tests.");
      note ("");

      generate ("allprotected_not.i",                         use_CPP => True);
      generate ("argcargvtest.i",                             use_CPP => True);
      generate ("autodoc.i",                                  use_CPP => True);
      generate ("catches.i",                                  use_CPP => True);
      generate ("char_binary.i",                              use_CPP => True);
      generate ("chartest.i",                                 use_CPP => True);
      generate ("class_forward.i",                            use_CPP => True);
      generate ("class_scope_namespace.i",                    use_CPP => True);
      generate ("constant_directive.i",                       use_CPP => True);
      generate ("constant_expr.i",                            use_CPP => True);
      generate ("constructor_rename.i",                       use_CPP => True);
      generate ("conversion_operators.i",                     use_CPP => True);
      generate ("cpp11_alias_nested_template_scoping.i",      use_CPP => True);
      generate ("cpp11_alignment.i",                          use_CPP => True);
      generate ("cpp11_alternate_function_syntax.i",          use_CPP => True);
      generate ("cpp11_constexpr.i",                          use_CPP => True);
      generate ("cpp11_decltype.i",                           use_CPP => True);
      generate ("cpp11_default_delete.i",                     use_CPP => True);
      generate ("cpp11_delegating_constructors.i",            use_CPP => True);
      generate ("cpp11_director_enums.i",                     use_CPP => True);
      generate ("cpp11_directors.i",                          use_CPP => True);
      generate ("cpp11_explicit_conversion_operators.i",      use_CPP => True);
      generate ("cpp11_final_directors.i",                    use_CPP => True);
      generate ("cpp11_final_override.i",                     use_CPP => True);
      generate ("cpp11_function_objects.i",                   use_CPP => True);
      generate ("cpp11_inheriting_constructors.i",            use_CPP => True);
      generate ("cpp11_initializer_list.i",                   use_CPP => True);
      generate ("cpp11_initializer_list_extend.i",            use_CPP => True);
      generate ("cpp11_lambda_functions.i",                   use_CPP => True);
      generate ("cpp11_noexcept.i",                           use_CPP => True);
      generate ("cpp11_null_pointer_constant.i",              use_CPP => True);
      generate ("cpp11_raw_string_literals.i",                use_CPP => True);
      generate ("cpp11_ref_qualifiers.i",                     use_CPP => True);
      generate ("cpp11_ref_qualifiers_rvalue_unignore.i",     use_CPP => True);
      generate ("cpp11_ref_qualifiers_typemaps.i",            use_CPP => True);
      generate ("cpp11_result_of.i",                          use_CPP => True);
      generate ("cpp11_rvalue_reference.i",                   use_CPP => True);
      generate ("cpp11_rvalue_reference2.i",                  use_CPP => True);
      generate ("cpp11_rvalue_reference3.i",                  use_CPP => True);
      generate ("cpp11_shared_ptr_const.i",                   use_CPP => True);
      generate ("cpp11_shared_ptr_nullptr_in_containers.i",   use_CPP => True);
      generate ("cpp11_shared_ptr_overload.i",                use_CPP => True);
      generate ("cpp11_shared_ptr_upcast.i",                  use_CPP => True);
      generate ("cpp11_sizeof_object.i",                      use_CPP => True);
      generate ("cpp11_static_assert.i",                      use_CPP => True);
      generate ("cpp11_std_array.i",                          use_CPP => True);
      generate ("cpp11_strongly_typed_enumerations.i",        use_CPP => True);
      generate ("cpp11_template_double_brackets.i",           use_CPP => True);
      generate ("cpp11_template_explicit.i",                  use_CPP => True);
      generate ("cpp11_template_typedefs.i",                  use_CPP => True);
      generate ("cpp11_thread_local.i",                       use_CPP => True);
      generate ("cpp11_type_aliasing.i",                      use_CPP => True);
      generate ("cpp11_type_traits.i",                        use_CPP => True);
      generate ("cpp11_uniform_initialization.i",             use_CPP => True);
      generate ("cpp11_unrestricted_unions.i",                use_CPP => True);
      generate ("cpp11_userdefined_literals.i",               use_CPP => True);
      generate ("cpp11_variadic_templates.i",                 use_CPP => True);
      generate ("cpp14_binary_integer_literals.i",            use_CPP => True);
      generate ("cpp17_hex_floating_literals.i",              use_CPP => True);
      generate ("cpp17_nested_namespaces.i",                  use_CPP => True);
      generate ("cpp17_nspace_nested_namespaces.i",           use_CPP => True);
      generate ("cpp17_u8_char_literals.i",                   use_CPP => True);
      generate ("curiously_recurring_template_pattern.i",     use_CPP => True);
      generate ("default_arg_expressions.i",                  use_CPP => True);
      generate ("default_arg_values.i",                       use_CPP => True);
      generate ("destructor_methodmodifiers.i",               use_CPP => True);
      generate ("director_abstract.i",                        use_CPP => True);
      generate ("director_alternating.i",                     use_CPP => True);
      generate ("director_basic.i",                           use_CPP => True);
      generate ("director_binary_string.i",                   use_CPP => True);
      generate ("director_classes.i",                         use_CPP => True);
      generate ("director_classic.i",                         use_CPP => True);
      generate ("director_constructor.i",                     use_CPP => True);
      generate ("director_default.i",                         use_CPP => True);
      generate ("director_detect.i",                          use_CPP => True);
      generate ("director_enum.i",                            use_CPP => True);
      generate ("director_exception.i",                       use_CPP => True);
      generate ("director_exception_catches.i",               use_CPP => True);
      generate ("director_exception_nothrow.i",               use_CPP => True);
      generate ("director_extend.i",                          use_CPP => True);
      generate ("director_finalizer.i",                       use_CPP => True);
      generate ("director_frob.i",                            use_CPP => True);
      generate ("director_ignore.i",                          use_CPP => True);
      generate ("director_namespace_clash.i",                 use_CPP => True);
      generate ("director_nested.i",                          use_CPP => True);
      generate ("director_nspace.i",                          use_CPP => True);
      generate ("director_nspace_director_name_collision.i",  use_CPP => True);
      generate ("director_overload.i",                        use_CPP => True);
      generate ("director_overload2.i",                       use_CPP => True);
      generate ("director_ownership.i",                       use_CPP => True);
      generate ("director_pass_by_value.i",                   use_CPP => True);
      generate ("director_primitives.i",                      use_CPP => True);
      generate ("director_property.i",                        use_CPP => True,   check_Layout => False);     -- A class hides a member from SWIG.
      generate ("director_protected.i",                       use_CPP => True);
      generate ("director_protected_overloaded.i",            use_CPP => True);
      generate ("director_redefined.i",                       use_CPP => True);
      generate ("director_ref.i",                             use_CPP => True);
      generate ("director_string.i",                          use_CPP => True);
      generate ("director_thread.i",                          use_CPP => True);
      generate ("director_unroll.i",                          use_CPP => True);
      generate ("director_using.i",                           use_CPP => True);
      generate ("director_void.i",                            use_CPP => True);
      generate ("director_wombat.i",                          use_CPP => True);
      generate ("doxygen_alias.i",                            use_CPP => True);
      generate ("doxygen_basic_notranslate.i",                use_CPP => True);
      generate ("doxygen_basic_translate.i",                  use_CPP => True);
      generate ("doxygen_ignore.i",                           use_CPP => True);
      generate ("doxygen_misc_constructs.i",                  use_CPP => True);
      generate ("doxygen_nested_class.i",                     use_CPP => True);
      generate ("doxygen_parsing.i",                          use_CPP => True);
      generate ("doxygen_parsing_enums.i",                    use_CPP => True);
      generate ("doxygen_translate.i",                        use_CPP => True);
      generate ("doxygen_translate_all_tags.i",               use_CPP => True);
      generate ("doxygen_translate_links.i",                  use_CPP => True);
      generate ("enum_ignore.i",                              use_CPP => True);
      generate ("enum_rename.i",                              use_CPP => True);
      generate ("equality.i",                                 use_CPP => True);
      generate ("exception_classname.i",                      use_CPP => True);
      generate ("expressions.i",                              use_CPP => True);
      generate ("extend_constructor_destructor.i",            use_CPP => True);
      generate ("extend_special_variables.i",                 use_CPP => True);
      generate ("extend_template_method.i",                   use_CPP => True);
      generate ("extend_typedef_class.i",                     use_CPP => True);
      generate ("extern_c.i",                                 use_CPP => True);
      generate ("friends_template.i",                         use_CPP => True);
      generate ("funcptr_cpp.i",                              use_CPP => True);
      generate ("functors.i",                                 use_CPP => True);
      generate ("global_namespace.i",                         use_CPP => True);
      generate ("global_scope_types.i",                       use_CPP => True);
      generate ("import_fragments.i",                         use_CPP => True);
      generate ("inherit_member.i",                           use_CPP => True);
      --  generate ("insert_directive.i",                     use_CPP => True);     -- The input includes a header which the test suite makes when it is run.
      generate ("kwargs_feature.i",                           use_CPP => True);
      generate ("li_attribute_template.i",                    use_CPP => True);
      generate ("li_boost_shared_ptr_attribute.i",            use_CPP => True);
      generate ("li_boost_shared_ptr_director.i",             use_CPP => True);
      generate ("li_boost_shared_ptr_template.i",             use_CPP => True);
      generate ("li_carrays_cpp.i",                           use_CPP => True);
      generate ("li_cdata_cpp.i",                             use_CPP => True);
      generate ("li_cpointer_cpp.i",                          use_CPP => True);
      --  generate ("li_std_auto_ptr.i",                      use_CPP => True);     -- 'std::auto_ptr', which C++17 removed, is not bound: it has neither a move constructor nor a copy constructor of a constant.
      generate ("li_std_combinations.i",                      use_CPP => True);
      generate ("li_std_except_as_class.i",                   use_CPP => True);
      generate ("li_std_pair_using.i",                        use_CPP => True);
      generate ("li_std_vector_back_reference.i",             use_CPP => True);
      generate ("li_std_vector_enum.i",                       use_CPP => True);
      generate ("li_std_vector_member_var.i",                 use_CPP => True);
      generate ("li_std_vector_ptr.i",                        use_CPP => True);
      generate ("li_swigtype_inout.i",                        use_CPP => True);
      generate ("li_typemaps_apply.i",                        use_CPP => True);
      generate ("member_funcptr_galore.i",                    use_CPP => True);
      generate ("member_pointer_const.i",                     use_CPP => True);
      generate ("memberin_extend.i",                          use_CPP => True);
      generate ("multiple_inheritance_abstract.i",            use_CPP => True);
      generate ("multiple_inheritance_interfaces.i",          use_CPP => True);
      generate ("multiple_inheritance_nspace.i",              use_CPP => True);
      generate ("multiple_inheritance_shared_ptr.i",          use_CPP => True);
      generate ("namespace_chase.i",                          use_CPP => True);
      generate ("namespace_forward_declaration.i",            use_CPP => True);
      generate ("native_directive.i",                         use_CPP => True);
      generate ("naturalvar_more.i",                          use_CPP => True);     -- 'S' has a member of a structure which SWIG is only told the name of: it is reached by its address, of which the wrapper checks nothing.
      generate ("naturalvar_onoff.i",                         use_CPP => True);
      generate ("nested_class.i",                             use_CPP => True,     check_Layout => False);     -- 'Outer2' has a member which is shown to SWIG and not to the compiler.
      generate ("nested_directors.i",                         use_CPP => True);
      generate ("nested_ignore.i",                            use_CPP => True);
      generate ("nested_in_template.i",                       use_CPP => True);
      generate ("nested_scope.i",                             use_CPP => True);
      generate ("nested_template_base.i",                     use_CPP => True);
      generate ("nested_workaround.i",                        use_CPP => True);
      generate ("newobject3.i",                               use_CPP => True);
      generate ("nspace.i",                                   use_CPP => True);
      generate ("nspace_extend.i",                            use_CPP => True);
      generate ("operator_pointer_ref.i",                     use_CPP => True);
      generate ("operbool.i",                                 use_CPP => True);
      generate ("overload_arrays.i",                          use_CPP => True);
      generate ("overload_bool.i",                            use_CPP => True);
      generate ("overload_method.i",                          use_CPP => True);
      generate ("overload_null.i",                            use_CPP => True);
      generate ("overload_numeric.i",                         use_CPP => True);
      generate ("overload_polymorphic.i",                     use_CPP => True);
      generate ("overload_return_type.i",                     use_CPP => True);
      generate ("preproc_constants.i",                        use_CPP => True);
      generate ("proxycode.i",                                use_CPP => True);
      generate ("redefined_not.i",                            use_CPP => True);
      generate ("rename_pcre_encoder.i",                      use_CPP => True);
      generate ("rename_pcre_enum.i",                         use_CPP => True);
      generate ("rename_predicates.i",                        use_CPP => True);
      generate ("rename_rstrip_encoder.i",                    use_CPP => True);
      generate ("rename_simple.i",                            use_CPP => True);
      generate ("rename_strip_encoder.i",                     use_CPP => True);
      generate ("rename_wildcard.i",                          use_CPP => True);
      generate ("smart_pointer_const_overload.i",             use_CPP => True);
      generate ("smart_pointer_ignore.i",                     use_CPP => True);
      generate ("smart_pointer_template_const_overload.i",    use_CPP => True);
      generate ("smart_pointer_template_defaults_overload.i", use_CPP => True);
      generate ("special_variable_attributes.i",              use_CPP => True);
      --  generate ("special_variable_macros.i",              use_CPP => True);     -- Wrapper: a typemap of the input gives a class result the value of one of its members, and names the types for that in each typed language but Ada.
      generate ("stl_no_default_constructor.i",               use_CPP => True);
      generate ("string_constants.i",                         use_CPP => True);
      generate ("struct_initialization_cpp.i",                use_CPP => True);
      generate ("swig_exception.i",                           use_CPP => True);
      generate ("symbol_clash.i",                             use_CPP => True);
      generate ("template_basic.i",                           use_CPP => True);
      generate ("template_class_reuse_name.i",                use_CPP => True);
      generate ("template_default_arg_overloaded.i",          use_CPP => True);
      generate ("template_default_arg_overloaded_extend.i",   use_CPP => True);
      generate ("template_default_arg_virtual_destructor.i",  use_CPP => True);
      generate ("template_default_cache.i",                   use_CPP => True);
      generate ("template_default_class_parms_typedef.i",     use_CPP => True);
      generate ("template_empty_inherit.i",                   use_CPP => True);
      generate ("template_keyword_in_type.i",                 use_CPP => True);
      generate ("template_namespace_forward_declaration.i",   use_CPP => True);
      generate ("template_nested.i",                          use_CPP => True);
      generate ("template_nested_typemaps.i",                 use_CPP => True);
      generate ("template_parameters_global_scope.i",         use_CPP => True);
      generate ("template_partial_specialization.i",          use_CPP => True);
      generate ("template_partial_specialization_typedef.i",    use_CPP => True);
      generate ("template_private_assignment.i",              use_CPP => True);
      generate ("template_templated_constructors.i",          use_CPP => True);
      generate ("template_typedef_class_template.i",          use_CPP => True);
      generate ("template_typedef_inherit.i",                 use_CPP => True);
      generate ("template_typedef_typedef.i",                 use_CPP => True);
      generate ("template_typemaps_typedef.i",                use_CPP => True);
      generate ("template_typemaps_typedef2.i",               use_CPP => True);
      generate ("template_using_directive_and_declaration_forward.i",use_CPP => True);
      generate ("template_using_directive_typedef.i",         use_CPP => True);
      generate ("threads_exception.i",                        use_CPP => True);
      generate ("typedef_struct_cpp.i",                       use_CPP => True,   check_Layout => False);     -- A structure hides a member from SWIG ('#ifndef SWIG').
      generate ("typedef_typedef.i",                          use_CPP => True);
      generate ("typemap_array_qualifiers.i",                 use_CPP => True);
      generate ("typemap_arrays.i",                           use_CPP => True);
      generate ("typemap_delete.i",                           use_CPP => True);
      generate ("typemap_directorout.i",                      use_CPP => True);
      generate ("typemap_documentation.i",                    use_CPP => True);
      generate ("typemap_global_scope.i",                     use_CPP => True);
      generate ("typemap_manyargs.i",                         use_CPP => True);
      generate ("typemap_out_optimal.i",                      use_CPP => True);
      generate ("typemap_qualifier_strip.i",                  use_CPP => True);
      generate ("typemap_template.i",                         use_CPP => True);
      generate ("typemap_template_parm_typedef.i",            use_CPP => True);
      generate ("typemap_template_parms.i",                   use_CPP => True);
      generate ("typemap_template_typedef.i",                 use_CPP => True);
      generate ("unicode_strings.i",                          use_CPP => True);
      generate ("using_directive_and_declaration.i",          use_CPP => True);
      generate ("using_directive_and_declaration_forward.i",  use_CPP => True);
      generate ("using_namespace_loop.i",                     use_CPP => True);
      generate ("varargs_overload.i",                         use_CPP => True);
      generate ("variable_replacement.i",                     use_CPP => True);
      generate ("virtual_vs_nonvirtual_base.i",               use_CPP => True);
      generate ("wallkw.i",                                   use_CPP => True);

      --  The modules of the cases of several modules ('MULTI_CPP_TEST_CASES' of 'common.mk') which were not run:
      --  each imports the first of its case.
      --
      generate ("import_share_a.i",                           use_CPP => True);
      generate ("import_share_b.i",                           use_CPP => True);
      generate ("import_share_c.i",                           use_CPP => True);
      generate ("import_stl_a.i",                             use_CPP => True);
      generate ("import_stl_b.i",                             use_CPP => True);
      generate ("import_stl_c.i",                             use_CPP => True);
      generate ("packageoption_c.i",                          use_CPP => True);
   end if;


   do_what_is_Pending;     -- The cases are generated: the specs are compiled once every one is, as a case which imports
                           -- another module needs the specs of that module.


   -----------------
   --- Compile check
   --
   if check_Specs
   then
      compile_all_Specs;
   end if;


   ------------
   --- Baseline
   --
   if check_Baseline
   then
      check_against_Baseline;
   end if;


   -----------------
   --- Run-time cases
   --
   if do_Runtime
   then
      note ("");
      note ("Running the run-time cases.");
      note ("");

      run ("values",               -- References, pointers, enumerations, plain structures and callbacks.
           Cxx_Options => "-std=c++20");     -- It has characters of UTF-8, whose type is of C++20.
      run ("class_values");        -- A class which is not trivial, constructed, returned and passed by value.
      run ("virtual_classes");     -- Dispatching in both directions, a class derived in Ada, and guards.
      run ("mutual_classes");      -- Two classes, each of which uses the other.
      run ("containers");          -- The containers of the C++ standard library.
      run ("exceptions");          -- The record of a C++ exception which a wrapper has caught.
      run ("namespaces");          -- Declarations in namespaces, one of them nested.
      run ("overloads");           -- Overloading, default arguments, operators and a static member function.
      run ("second_declarations");   -- A function which is declared twice, with a type written otherwise: bound once, and nothing said of it.
      run ("kept_storage");        -- Members whose type the interface does not show and whose size is known, and classes which 'new' does not make.
      run ("refused_deletes");     -- Classes of which C++ refuses a 'delete', for the 'operator delete' which each declares or inherits: nothing frees an object of one.
      run ("destructs_in_place");  -- Classes with virtual functions whose destructor is not virtual: 'destruct' of one destructs an object where it is and frees nothing.
      run ("held_in_place");       -- Classes whose own 'operator new' or 'operator delete' a wrapper may not use, each taken and returned by value: nothing is allocated for one.
      run ("deep_chains");         -- Chains of thirty two classes, each derived from the one before: the run ends, and each class is laid out as the compiler has it.
      run ("value_lengths");       -- Arrays whose first length is not written, and which have a value: each has the length of that value, as the compiler has it.
      run ("value_lengths_c",      -- And those of C, a constant among them.
           use_CPP => False);
      run ("c_library",   use_CPP => False);     -- A binding to C: structures, a union, arrays, strings, callbacks and variables.
      run ("terminators",                        -- Arrays which C ends by an element of zeros, read to the default terminator of their pointers,
           use_CPP     => False,                  -- with each scalar which nothing gives a value begun as no value of its type: a terminator which
           Ada_Options => "-gnatec=../../../runtime/terminators/scalars.adc");     -- gave a member none would end no array.
      run ("smart_pointers");      -- A class which is used through a smart pointer.
      run ("imports",     Imported => "base");   -- A module which imports another, and derives from one of its classes.
      run ("extensions");          -- Members added with '%extend', and a function with an '%exception'.
      run ("templates");           -- Templates which a library defines, one of them with virtual functions.
      run ("multiple_inheritance");   -- Classes with more than one base class.
      run ("nested");              -- Declarations which are nested in a class.
      run ("callbacks");           -- Functions of Ada which C++ calls.
      run ("arrays");              -- Arrays and pointers, the other standard types, and variables.
      run ("constants");           -- Constants and enumerations of every kind.
      run ("static_members");      -- Static member variables of classes, and protected static functions.
      run ("template_arguments");  -- Arguments of a template which are values, in every way of writing one.
      run ("named_constants");     -- Constants, lengths and casts which name what several scopes declare by one name.
      run ("layouts");             -- Unions, bit-fields and structures within structures.
      run ("vector_types");        -- Vector types of the compiler ('vector_size'), of which what is of one is left out, and what stands beside it is bound.
      run ("strings");             -- Strings of the C++ standard library.
      run ("directives");          -- Directives which change a binding.
      run ("derived_layouts");     -- Classes whose members lie in the unused tail of a base class.
      run ("moves");               -- Objects which are moved and not copied, and a pointer which owns its object.
      run ("in_namespace",         -- The packages of a binding within another package.
           Options => "-namespace outer");
      run ("warnings");            -- The warnings of the Ada module, by number, place and filter.
      run ("library");             -- Further classes of the standard library: a multiset, a multimap, a complex number, a wide string, the streams.
      run ("library_c",            -- Further library files, in C: parameters which are input or output, the arguments of a program, a file, raw data.
           use_CPP => False);
      run ("directors");           -- Virtual functions which Ada cannot call through the vtable, overridden in Ada through a director.
      run ("virtual_bases");       -- Classes with no virtual function which inherit a base class virtually.
      run ("declaration_order");   -- Classes which are used ahead of their definition, and instances which are named after their use.
      run ("inherited");           -- What a class has from its bases: inherited constructors, places which a base holds, and rings through a base.
      run ("typed_constants",      -- Constants, literals and default arguments whose values depend on the types of C. The tool is given no standard, and so reads
           Cxx_Options => "-std=c++17");     -- the header as one before C++20, where 'u8' gives a 'char': the compiler is told so, as that of GCC 16 has C++20 by default.
      run ("hidden_names");        -- Classes and an enumeration whose name a function, a variable or a member of their scope hides.
      run ("standard_arrays");     -- Members and variables which are a 'std::array', each bound as the array which it is laid out as.
      run ("standard_array_functions");     -- Functions which take or return a 'std::array': by a pointer to its first element, and a result by a parameter.
      run ("standard_array_typedefs");      -- Typedefs of a 'std::array', each an array type of Ada: members, variables, functions and virtual functions of them.
      run ("standard_array_constants");     -- Constants which are a 'std::array', with each form of braces which C++ allows, each held against the compiler's object.
      run ("standard_numbers");             -- The numbers of the C library which C++ names in 'std', and those of the size of an address, each taken and returned by value.
      run ("platform_macros",               -- A header which lays out its types by the macros of the platform, which the tool defines where it is asked to.
           Options => "-platform-macros -D__FLOAT_WORD_ORDER__=77");
      run ("compiler_macros",               -- A header which asks whether GCC compiles it, which the tool says where it is asked to.
           Options => "-compiler-macros -D__GNUC_PATCHLEVEL__=77");
      run ("compiler_macros_c",             -- The same in C, where what GCC defines for C++ alone is not told of.
           use_CPP => False,
           Options => "-compiler-macros");
      run ("library_macros",                -- A header which asks what the C++ library of the compiler has ('__cpp_lib_...'), which the tool says at each '#include' of a header of that library.
           Options     => "-compiler-macros -std=c++17",
           Cxx_Options => "-std=c++17");
      run ("include_next",                  -- Headers of one name in three folders, each of which includes the next of its name ('#include_next', of GNU C).
           use_CPP     => False,
           Options     => "-includeall -I../../runtime/include_next/first -I../../runtime/include_next/second -I../../runtime/include_next/third",
           Cxx_Options =>    "-I" & ada.Directories.current_Directory & "/runtime/include_next/first"
                          & ",-I" & ada.Directories.current_Directory & "/runtime/include_next/second"
                          & ",-I" & ada.Directories.current_Directory & "/runtime/include_next/third");
      run ("variable_lengths",              -- Parameters of C which are arrays of variable length, whose lengths name parameters ahead of them.
           use_CPP       => False,
           check_Classes => False);          -- GCC's '-aux-info', by which the check of the arguments asks the compiler of C, ends on one.
      run ("enumeration_libraries",         -- Constant references to enumerations, of modules which include the other libraries of enumerations.
           Imported => "safe");
      run ("sized_integers",                -- The sized integers of Microsoft's compilers ('__int64'), with 'windows.i' and without it.
           Imported => "win");
      run ("macro_forms");                  -- What the preprocessor makes of macros, where upstream's is unlike a compiler.
      run ("parser_forms");                 -- Forms of C and C++ which upstream's parser does not read.
      run ("parser_forms_2");               -- And more of C++: comparisons, calls and casts in the arguments of a template, and what stands near them.
      run ("parser_forms_3");               -- And more: names in brackets, instantiations, packs of 'auto'; and overloads which C++ cannot tell apart.
      run ("parser_forms_4",                -- And more: forms on which a run did not end, and what did not compile of a wrapper and of specs.
           Cxx_Options => "-std=c++20");     -- It has a concept.
      run ("parser_forms_5",                -- And more: the constraint of a concept, packs of 'auto', folds, and functions which are qualified within brackets.
           Cxx_Options => "-std=c++20");
      run ("parser_forms_6",                -- And those which a survey of the headers of a system found.
           Cxx_Options => "-std=c++20");
      run ("parser_forms_7",                -- And more of those, of a second survey. The tool is told that they are of C++20, as the compiler is.
           Options     => "-std=c++20",
           Cxx_Options => "-std=c++20");
      run ("parser_forms_8",                -- The types of calls, as 'decltype', 'auto' and 'sizeof' have them.
           Cxx_Options => "-std=c++20");
      run ("packs");                        -- The packs of a template, expanded within expressions, base classes and members, and the count of one.
      run ("aliases");                      -- The aliases of a template: an instance of one is the type which it stands for.
      run ("wide_integers");                -- The integers of 128 bits of GCC and Clang ('__int128'), each a number of its own, taken and returned by value.
      run ("wide_integers_c",               -- The same in C.
           use_CPP => False);
      run ("handles");                      -- Types which the interface file alone declares, taken and returned by value: the handle itself, or the address of an object, as the compiler has the type.
      run ("handles_c",                     -- The same in C.
           use_CPP => False);
      run ("constraints",                   -- The constraints of the members of instances: those which do not hold are none of them.
           Options     => "-std=c++20",
           Cxx_Options => "-std=c++20");
      run ("native_exceptions",             -- Exceptions of C++ which reach Ada, each class which is thrown an exception of Ada, and what Ada throws.
           Options => "-cpp-exceptions");
      run ("imported_exceptions",           -- The same across two modules: the exceptions of the classes of a module which is imported.
           Imported => "base",
           Options  => "-cpp-exceptions");
      run ("before_cpp17",                  -- Classes which C++ constructs, of a wrapper which is compiled as C++11: each is made in its place.
           Options     => "-std=c++11",
           Cxx_Options => "-std=c++11");
      run ("private_overrides",             -- Functions which override and are private, of a wrapper which is compiled with access closed: each is called by its address.
           Cxx_Options => "-faccess-control");
      run ("covariant_places");             -- Functions whose result C++ must adjust to that of the function which they override: each has a place of its own.
      run ("pure_places");                  -- Pure functions whose place is held: a class which defines one overrides the place holder, and a type of Ada which is derived from it has the definition of C++.
      run ("further_tables");               -- Functions which C++ calls by the table of a further base class: a type of Ada overrides each for every base, by a class which the wrapper makes in the place of its class.
      run ("string_forms",                  -- Subprograms which take and return a string of C, each with a form which takes and returns a 'String', in a package body.
           Options => "-thicken");
      run ("string_forms_thrown",           -- The same with '-cpp-exceptions': an exception of C++ passes through such a form, and its message is read as a 'String'.
           Options => "-thicken -cpp-exceptions");
      run ("standard_string_forms",         -- Subprograms which take and return a string of C++, each with such a form, whose body destructs the strings which it makes.
           Options => "-thicken");
      run ("wide_string_forms",             -- Subprograms which take and return a string of wide characters of C, each with a form which takes and returns a 'Wide_String' or a 'Wide_Wide_String'.
           Options => "-thicken");
      run ("standard_wide_string_forms",    -- Subprograms which take and return a string of wide characters of C++, each with such a form, whose body destructs the strings which it makes.
           Options => "-thicken");
      run ("string_view_forms",             -- Subprograms which take and return the view of a string of C++, each with such a form, which gives and reads as many characters as the view counts.
           Options => "-thicken");
      run ("constructor_forms",             -- Constructors which take a string of C or of C++, each with a form which takes a string of Ada, in a package within that of its class, and which builds the object where it is.
           Options => "-thicken");
      run ("text_constants",                -- Constants which are strings of C, each given as a string of Ada too, in a package within that of the constant, and those of a module which is imported.
           Imported => "base",
           Options  => "-thicken");
      run ("text_constants_c",              -- The same of C, where a constant has a symbol and a string may fill its array.
           Options => "-thicken",
           use_CPP => False);
      run ("text_readers",                  -- Variables and members which hold a string, of C or of C++, each read as a string of Ada by a function of its name, in the package of strings within its own, and those of a module which is imported.
           Imported => "base",
           Options  => "-thicken");
      run ("text_readers_c",                -- The same of C, with the parts and the unions of a structure which have no name.
           Options => "-thicken",
           use_CPP => False);
      run ("text_reached",                  -- The members of a class which C++ alone makes, each reached by a function: that of a member which holds a string has a form which returns the string, as one of Ada.
           Options => "-thicken");
      run ("text_setters",                  -- The variables and the members which hold the characters of a string themselves, each set to a string of Ada by a procedure.
           Options => "-thicken");
      run ("text_derived",                  -- The members which a class adds to its base, and those which a smart pointer reaches, each read and set as a string of Ada from the member itself.
           Options => "-thicken");
      run ("changed_string_forms",          -- The strings of C++ which a function may change in their place, each an unbounded string of Ada, of mode 'in out', in the form of the function.
           Options => "-thicken");
      run ("whole_string_forms",            -- Strings of C++ with a nul among their characters, each given, read and set whole, by the number of its characters.
           Options => "-thicken");

      --  A class library which nobody wrote as a test, bound from its own headers: LevelDB, where it is installed.
      --  Its tester writes, reads and walks a database, and gives it a comparator which is declared in Ada.
      --
      if ada.Directories.exists ("/usr/include/leveldb/db.h")
      then
         run ("leveldb",
              Options => "-I/usr/include",
              Library => "leveldb");
      else
         pass_over ("leveldb", absent => "LevelDB");
      end if;

      --  Likewise pugixml, from its one header: small classes which are handles, passed and returned by value,
      --  some of which use each other in a ring. Its tester reads, searches and changes a document, and has it
      --  walked and written out by classes which are declared in Ada.
      --
      if ada.Directories.exists ("/usr/include/pugixml.hpp")
      then
         run ("pugixml",
              Options => "-I/usr/include",
              Library => "pugixml");
      else
         pass_over ("pugixml", absent => "pugixml");
      end if;

      --  Likewise TagLib, from all of its headers: classes each of which holds the pointer to its implementation,
      --  as a smart pointer of a private class, and a file, a tag and properties of one name for every format, each
      --  in a namespace of its own. Its tester writes a wave file, reads, tags and saves it, has TagLib call a
      --  resolver of the types of files which is declared in Ada, and opens the file as the class of its format.
      --
      if ada.Directories.exists ("/usr/include/taglib/fileref.h")
      then
         run ("taglib",
              Options => "-I/usr/include",
              Library => "tag");
      else
         pass_over ("taglib", absent => "TagLib");
      end if;

      --  Likewise jsoncpp: a value whose private members are of classes nested in it, read from a document by a reader
      --  which a builder makes, and written out again.
      --
      if ada.Directories.exists ("/usr/include/json/json.h")
      then
         run ("jsoncpp",
              Options => "-I/usr/include",
              Library => "jsoncpp");
      else
         pass_over ("jsoncpp", absent => "jsoncpp");
      end if;

      --  Likewise yaml-cpp: a node which holds a shared pointer, loaded from text and written out again, and a document
      --  which is refused by an exception of the library's.
      --
      if ada.Directories.exists ("/usr/include/yaml-cpp/yaml.h")
      then
         run ("yamlcpp",
              Options => "-I/usr/include",
              Library => "yaml-cpp");
      else
         pass_over ("yamlcpp", absent => "yaml-cpp");
      end if;

      --  Likewise tinyxml2, from its one header: a document which owns its nodes, which are of a hierarchy of classes
      --  with virtual functions and are reached by pointer, a printer which Ada declares, and a visitor which is
      --  derived in Ada and which tinyxml2 calls back.
      --
      if ada.Directories.exists ("/usr/include/tinyxml2.h")
      then
         run ("tinyxml2",
              Options => "-I/usr/include",
              Library => "tinyxml2");
      else
         pass_over ("tinyxml2", absent => "tinyxml2");
      end if;

      --  Likewise Bullet, from its headers: its vectors and transforms, shapes and rigid bodies of hierarchies of classes
      --  with virtual functions, and a world which steps them, all of which Ada declares, with a motion state which is
      --  derived in Ada and which Bullet calls back. Its library is three, and its headers name each other from their
      --  own folder.
      --
      if ada.Directories.exists ("/usr/include/bullet/btBulletDynamicsCommon.h")
      then
         run ("bullet",
              Options     => "-I/usr/include/bullet",
              Library     => "BulletDynamics",
              Also_Link   => "BulletCollision,LinearMath",
              Cxx_Options => "-I/usr/include/bullet");
      else
         pass_over ("bullet", absent => "Bullet");
      end if;

      --  Likewise Assimp, from its headers: an importer which reads a scene of plain structures with arrays, and a
      --  progress handler and a log stream which are derived in Ada and which Assimp calls back.
      --
      if ada.Directories.exists ("/usr/include/assimp/Importer.hpp")
      then
         run ("assimp",
              Options => "-I/usr/include",
              Library => "assimp");
      else
         pass_over ("assimp", absent => "Assimp");
      end if;

      --  Likewise RE2, from its headers: an expression which can be neither copied nor moved and holds bit-fields, its
      --  options, a set of expressions, and the views of strings which all of them take and fill. Its headers need
      --  C++17.
      --
      if ada.Directories.exists ("/usr/include/re2/re2.h")
      then
         run ("re2",
              Options     => "-I/usr/include",
              Library     => "re2",
              Also_Link   => "absl_base,absl_raw_logging_internal,absl_spinlock_wait",     -- For what the header of RE2 calls of Abseil in line.
              Cxx_Options => "-std=c++17");
      else
         pass_over ("re2", absent => "RE2");
      end if;

      --  Likewise Imath, from its headers: instances of class templates of vectors, boxes and matrices, each of which
      --  writes its own copy constructor, with operators, member templates and classes which are derived from an
      --  instance. Its headers ask for C++11 and above, which the generator is told.
      --
      if ada.Directories.exists ("/usr/include/Imath/ImathVec.h")
      then
         run ("imath",
              Options     => "-std=c++17 -I/usr/include/Imath",
              Library     => "Imath-3_2",
              Cxx_Options => "-std=c++17,-I/usr/include/Imath");
      else
         pass_over ("imath", absent => "Imath");
      end if;

      --  Likewise FLAC++, from its headers and those of the C library beneath it: an encoder and a decoder with
      --  protected virtual functions, which types that are derived in Ada override and the library calls, and the
      --  classes of the metadata of a file.
      --
      if ada.Directories.exists ("/usr/include/FLAC++/decoder.h")
      then
         run ("flac",
              Options   => "-I/usr/include",
              Library   => "FLAC++",
              Also_Link => "FLAC");
      else
         pass_over ("flac", absent => "FLAC++");
      end if;

      --  Likewise SQLite, from its header: a library of C whose handles are never shown, which calls a function of
      --  Ada for each row of a result and for each use of a function of SQL that the tester adds, and whose tables
      --  of functions are structures of callbacks.
      --
      if ada.Directories.exists ("/usr/include/sqlite3.h")
      then
         run ("sqlite",
              use_CPP => False,
              Options => "-I/usr/include",
              Library => "sqlite3");
      else
         pass_over ("sqlite", absent => "SQLite");
      end if;

      --  Likewise libcurl, from its headers: a library of C with a type of the name of its module, functions of any
      --  number of arguments, and a function of Ada which it calls with what a transfer reads. A file is fetched by
      --  its address, so nothing is asked of a network.
      --
      if ada.Directories.exists ("/usr/include/curl/curl.h")
      then
         run ("curl",
              use_CPP => False,
              Options => "-I/usr/include",
              Library => "curl");
      else
         pass_over ("curl", absent => "libcurl");
      end if;

      --  Likewise zlib, from its headers: a library of C which works in the buffers of its caller, through a
      --  structure whose members point into them, and which calls functions of Ada for what it reads and writes.
      --
      if ada.Directories.exists ("/usr/include/zlib.h")
      then
         run ("zlib",
              use_CPP => False,
              Options => "-I/usr/include",
              Library => "z");
      else
         pass_over ("zlib", absent => "zlib");
      end if;

      --  Likewise libpng, from its headers: a library of C whose header chooses its types by the limits of <limits.h>,
      --  which holds its state in structures that no header defines, and whose simpler interface works in a structure
      --  which the program declares.
      --
      if ada.Directories.exists ("/usr/include/png.h")
      then
         run ("png",
              use_CPP => False,
              Options => "-I/usr/include",
              Library => "png");
      else
         pass_over ("png", absent => "libpng");
      end if;

      --  Likewise expat, from its headers: a library of C which does all of its work by calling functions of the
      --  program, and which takes its storage from functions of the program where a structure gives them.
      --
      if ada.Directories.exists ("/usr/include/expat.h")
      then
         run ("expat",
              use_CPP => False,
              Options => "-I/usr/include",
              Library => "expat");
      else
         pass_over ("expat", absent => "expat");
      end if;

      --  Likewise libxml2, from its headers: a large library of C whose documents are trees of structures which point
      --  to one another, with a path language, a reader and a writer, a parser which calls functions of the program,
      --  tables, and errors which come as a structure. Its headers are in a folder of their own.
      --
      if ada.Directories.exists ("/usr/include/libxml2/libxml/parser.h")
      then
         run ("xml2",
              use_CPP     => False,
              Options     => "-I/usr/include/libxml2",
              Library     => "xml2",
              Cxx_Options => "-I/usr/include/libxml2");
      else
         pass_over ("xml2", absent => "libxml2");
      end if;

      --  Likewise Exiv2, from its headers: classes which are derived from one another and inherit the constructors
      --  of their base, objects which a 'std::unique_ptr' owns, overloaded assignments, and errors which are
      --  exceptions.
      --
      if ada.Directories.exists ("/usr/include/exiv2/exiv2.hpp")
      then
         run ("exiv2",
              Options     => "-I/usr/include",
              Library     => "exiv2",
              Cxx_Options => "-std=c++17");
      else
         pass_over ("exiv2", absent => "Exiv2");
      end if;

      --  Poppler, where its C++ interface is installed: a binding to it, made from its own headers. Its strings are of
      --  a class which is derived from an instance of a template of the standard library, its rectangles are instances
      --  which a typedef of the header names, and what it cannot read it reports to a procedure of Ada.
      --
      if ada.Directories.exists ("/usr/include/poppler/cpp/poppler-document.h")
      then
         run ("poppler",
              Options     => "-I/usr/include",
              Library     => "poppler-cpp",
              Cxx_Options => "-std=c++17");
      else
         pass_over ("poppler", absent => "Poppler");
      end if;

      --  hunspell, where it is installed: a binding to its class of C++ and, beside it, to its interface of C, whose
      --  functions have the names which the core gives the functions of the class. The tester writes its own dictionary.
      --
      if ada.Directories.exists ("/usr/include/hunspell/hunspell.hxx")
      then
         run ("hunspell",
              Options     => "-I/usr/include -I/usr/include/hunspell",
              Library     => "hunspell-1.7",
              Cxx_Options => "-I/usr/include/hunspell");
      else
         pass_over ("hunspell", absent => "hunspell");
      end if;

      --  qpdf, where it is installed: a binding to it, made from its own headers. An object of a document is a handle,
      --  which is passed and returned by value; what the library gives away is in shared pointers; and it calls types
      --  and a procedure of Ada.
      --
      if ada.Directories.exists ("/usr/include/qpdf/QPDF.hh")
      then
         run ("qpdf",
              Options     => "-I/usr/include",
              Library     => "qpdf",
              Cxx_Options => "-std=c++20");
      else
         pass_over ("qpdf", absent => "qpdf");
      end if;

      --  PoDoFo, where it is installed: a binding to the whole of it, made from its own headers, some 560 specs. Its
      --  classes have static members of their own class, virtual bases and second bases; its enumerations have
      --  literals which differ by case alone; and what it returns may be absent.
      --
      if ada.Directories.exists ("/usr/include/podofo/podofo.h")
      then
         run ("podofo",
              Options     => "-I/usr/include/podofo -I/usr/include",
              Library     => "podofo",
              Cxx_Options => "-std=c++20,-I/usr/include/podofo");
      else
         pass_over ("podofo", absent => "PoDoFo");
      end if;

      --  Snappy, where it is installed, from its three headers of C++ and its header of C: buffers of Ada, a string
      --  of the library, an enumeration which the functions of C return, and a sink which Ada declares, to which C++
      --  appends through its vtable.
      --
      if ada.Directories.exists ("/usr/include/snappy.h")
      then
         run ("snappy",
              Options => "-I/usr/include",
              Library => "snappy");
      else
         pass_over ("snappy", absent => "snappy");
      end if;

      --  Three of those libraries again, each bound with '-thicken' and used through the forms of its functions, which
      --  the cases above are generated without: what a form gives a library and reads of it is tried on headers which
      --  nobody wrote for the option. Snappy's bytes are compressed and expanded as strings of Ada, into unbounded
      --  ones; SQLite's statements, names and messages are strings of Ada, with what its interface file says of the
      --  texts which the header types as bytes and of the strings which the caller frees; and LevelDB's keys and
      --  values are, by its slice, which its interface file says is the view of a string.
      --
      if ada.Directories.exists ("/usr/include/snappy.h")
      then
         run ("snappy_thick",
              Options => "-thicken -I/usr/include",
              Library => "snappy");
      else
         pass_over ("snappy_thick", absent => "snappy");
      end if;

      if ada.Directories.exists ("/usr/include/sqlite3.h")
      then
         run ("sqlite_thick",
              use_CPP => False,
              Options => "-thicken -I/usr/include",
              Library => "sqlite3");
      else
         pass_over ("sqlite_thick", absent => "SQLite");
      end if;

      if ada.Directories.exists ("/usr/include/leveldb/db.h")
      then
         run ("leveldb_thick",
              Options => "-thicken -I/usr/include",
              Library => "leveldb");
      else
         pass_over ("leveldb_thick", absent => "LevelDB");
      end if;

      --  Cases of upstream's suite, each with a tester written after upstream's test of it for Python.
      --
      note ("");
      run_Upstream ("using_inherit");             -- Overloads which a derived class redefines, and those of its base.
      run_Upstream ("ret_by_value");              -- A structure which is returned by value.
      run_Upstream ("return_const_value");        -- A smart pointer which is returned by value, and as a constant.
      run_Upstream ("typedef_scope");             -- A typedef of a class with the name of one outside it.
      run_Upstream ("struct_initialization");     -- Variables which are declared with their structure.
      run_Upstream ("constover");                 -- Functions which are overloaded on what is constant.
      run_Upstream ("global_vars");               -- Global variables: a string, a reference, a pointer.
      run_Upstream ("cpp_enum");                  -- Enumerations of no name, and values which are casts.
      run_Upstream ("smart_pointer_member");      -- The members of a class, through a smart pointer.
      run_Upstream ("cpp_static");                -- Static member functions and variables.
      run_Upstream ("primitive_ref");             -- A reference to each primitive type.
      run_Upstream ("virtual_poly");              -- Virtual functions whose result is covariant.
      run_Upstream ("template_inherit");          -- A class template which is derived from another, with virtual functions.
      run_Upstream ("typedef_inherit");           -- Classes derived from a base which a typedef names.
      run_Upstream ("unions");                    -- A union which is a member of a structure.
      run_Upstream ("varargs");                   -- Functions and constructors of a variable number of arguments.
      run_Upstream ("operator_overload");         -- The operators of C++, as members and as friends.
      run_Upstream ("cpp_namespace");             -- Namespaces, and 'using' declarations and directives.
      run_Upstream ("voidtest");                  -- Functions which return nothing, and pointers to 'void'.
      run_Upstream ("friends");                   -- Friend functions, of a class, of a template and of a class in a namespace.
      run_Upstream ("li_std_pair");               -- A pair of the standard library, by value, pointer and reference.
      run_Upstream ("member_pointer");            -- Pointers to member functions, which are left out with a warning.
      run_Upstream ("namespace_class");           -- Classes and class templates in namespaces.
      run_Upstream ("overload_simple");           -- Functions and constructors which are overloaded on the type of a parameter.
      run_Upstream ("overload_subtype");          -- A function which is overloaded on a class and on one derived from it.
      run_Upstream ("smart_pointer_simple");      -- A member and a function reached through a smart pointer.
      run_Upstream ("smart_pointer_overload");    -- The overloads of a function reached through a smart pointer.
      run_Upstream ("using_extend");              -- 'using' declarations which name functions of two bases, some added by '%extend'.
      run_Upstream ("using_private");             -- Members of a private base which are made public by 'using' declarations.
      run_Upstream ("using_protected");           -- Protected members of a base which are made public by 'using' declarations.
      run_Upstream ("abstract_access");           -- A pure virtual function which is private, defined through a chain of classes.
      run_Upstream ("array_member");              -- Array members, one with the length of an enumeration value of its class.
      run_Upstream ("template_ns");               -- Instances of a class template with a constructor template.
      run_Upstream ("inherit_missing");           -- A class whose base class is declared and never defined.
      run_Upstream ("constructor_copy");          -- Copy constructors, declared and added by '%copyctor'.
      run_Upstream ("enum_template");             -- An enumeration which is also the argument of a template instance.
      run_Upstream ("typedef_class");             -- A typedef of a class which is declared in another class.
      run_Upstream ("extend_template");           -- Functions which '%extend' adds to a class template.
      run_Upstream ("smart_pointer_rename");      -- Renamed functions reached through a smart pointer.
      run_Upstream ("static_const_member_2");     -- Static members: constants, a variable, a reference and objects of their class.
      run_Upstream ("template_extend1");          -- A function which '%extend' adds to each instance of a template.
      run_Upstream ("template_rename");           -- Functions of a class template which are renamed, in every instance or in one.
      run_Upstream ("enums",                      use_CPP => False);     -- Enumerations of C with a name, a typedef or neither.
      run_Upstream ("cpp11_alternate_function_syntax");     -- Member functions with a trailing return type.
      run_Upstream ("template_default_arg");      -- Templates and functions with default arguments.
      run_Upstream ("cpp11_using_member_template");     -- A base whose member is a smart pointer of a type which is not bound, and which has no constructor in the binding.
      run_Upstream ("abstract_typedef2");         -- A pure virtual function of a template whose result is a typedef of a pointer.
      run_Upstream ("namespace_virtual_method");  -- A virtual function which takes a class of another namespace, declared and not defined.
      run_Upstream ("operbool");                  -- A conversion operator to 'bool', renamed.
      run_Upstream ("overload_copy");             -- A default constructor and a copy constructor.
      run_Upstream ("template_static");           -- Static members of the instances of a class template, and a static member function template.
      run_Upstream ("global_ns_arg");             -- A typedef named from the outermost scope.
      run_Upstream ("using1");                    -- A typedef of a class, through an alias of a namespace and a using directive.
      run_Upstream ("using2");                    -- And through a using declaration.
      run_Upstream ("typedef_typedef");           -- A typemap of a typedef which is named through a typedef of its class.
      run_Upstream ("fvirtual");                  -- An override and an overload of a virtual function, which is virtual too.
      run_Upstream ("director_default");          -- A director of a virtual function with a default argument, and constructors with one.
      run_Upstream ("director_minimal");          -- A virtual function which a class derived in Ada overrides.
      run_Upstream ("li_cdata_cpp");              -- Raw data, which 'cdata.i' reads.
      run_Upstream ("li_std_pair_using");         -- Pairs of strings named through 'using' declarations, and a typedef of what one brings in.
      run_Upstream ("typedef_inherit_using");     -- Functions of a base which 'using' names, through a typedef of the base too.
      run_Upstream ("using_nested_member_typedef");     -- A protected function of a nested class which 'using' makes public, through typedefs.
      run_Upstream ("template_default_cache");    -- Instances of one template, of the classes of two namespaces, named by typedefs of one name.
      run_Upstream ("abstract_typedef");          -- A pure virtual function defined, privately, through typedefs of its class and parameter.
      run_Upstream ("overload_rename");           -- Constructors with default arguments, one of them renamed.
      run_Upstream ("extend_template_ns");        -- Functions which '%extend' adds to an instance in a namespace.
      run_Upstream ("copyctor");                  -- '%copyctor', beside a constructor from another class and an instance of a constructor template.
      run_Upstream ("funcptr_cpp");               -- Constants which are pointers to functions of types with no typedef, called by C++.
      run_Upstream ("smart_pointer_typedef");     -- A smart pointer whose 'operator->' returns a typedef of a pointer.
      run_Upstream ("smart_pointer_multi");       -- Smart pointers which give others, by value and by reference.
      run_Upstream ("pointer_reference");         -- A reference to a constant pointer, as a parameter and a result.
      run_Upstream ("cpp17_nested_namespaces");   -- Classes and functions of nested namespaces, in the form of C++17 and the older.
      run_Upstream ("cpp11_alias_templates");     -- Functions which return instances of alias templates.
      run_Upstream ("template_extend2");          -- A function which '%extend' adds to each of two instances.
      run_Upstream ("functors");                  -- Classes with an 'operator()', which has no name in Ada.
      run_Upstream ("overload_extend");           -- Overloads which '%extend' adds, one in the place of a member.
      run_Upstream ("cpp11_inheriting_constructors");     -- Constructors which a class inherits by 'using', in a class and an instance.
      run_Upstream ("cpp11_alias_template_inheritance");  -- 'using' declarations which name a function, an overload and constructors through an alias template.
      run_Upstream ("abstract_basecast");         -- A reference to the abstract base of a class, through which it dispatches.
      run_Upstream ("director_enum");             -- Virtual functions of enumerations, one overridden in Ada.
      run_Upstream ("cpp14_auto_return_type");    -- Functions whose result is 'auto', declared again with their types.
      run_Upstream ("li_cpointer_cpp");           -- The functions and class of 'cpointer.i'.
      run_Upstream ("enum_forward",               use_CPP => False);     -- Enumerations of C declared ahead, one of them three times.
      run_Upstream ("typedef_funcptr");           -- Pointers to functions of typedefs, given functions of Ada.
      run_Upstream ("cpp11_uniform_initialization");      -- Variables and members initialised in braces, a vector among them.
      run_Upstream ("template_templated_constructors");   -- Instances of constructor templates, of a class and of instances.
      run_Upstream ("extern_c");                  -- Functions, typedefs and variables of 'extern "C"' blocks.
      run_Upstream ("typedef_classforward_same_name",     use_CPP => False);     -- Structures of C with a typedef of their name, ahead and after.
      run_Upstream ("nested_template_base");      -- A nested class derived from an instance of a template of another.
      run_Upstream ("smart_pointer_multi_typedef");       -- Smart pointers which give typedefs of others, by value and by reference.
      run_Upstream ("cpp11_template_explicit");   -- Instances of a function template, explicit and 'extern template'.
      run_Upstream ("cpp17_using_pack_alias_template");   -- Bases which are a pack through an alias template, and 'using' of a pack.
      run_Upstream ("director_pass_by_value");    -- A pure virtual function of a class which C++ constructs, by value, overridden in Ada.
      run_Upstream ("template_using_directive_typedef");  -- An instance named through 'using' declarations, a directive and typedefs.
      run_Upstream ("arrays_global");             -- Global arrays of numbers, structures, an enumeration and characters.
      run_Upstream ("cpp11_variadic_function_templates"); -- Instances of variadic function templates.
      run_Upstream ("li_carrays_cpp");            -- The classes of '%array_class', made and freed by functions as in C.
      run_Upstream ("cpp11_final_directors");     -- Virtual functions which are 'final', and one after them overridden in Ada.
      run_Upstream ("director_comparison_operators");     -- Pure virtual comparison operators defined in Ada, through a director.
      run_Upstream ("constructor_copy_non_const"); -- Copy constructors of '%copyctor' over bases which copy from references not constant.
      run_Upstream ("li_cpointer",                use_CPP => False);     -- The functions and class of 'cpointer.i', in C.
      run_Upstream ("cpp20_spaceship_operator",   Cxx_Options => "-std=c++20");     -- The three way comparison, as an operator and in values which C++ works out.
      run_Upstream ("template_default_arg_overloaded_extend");     -- Overloads with defaults, which '%extend' adds to an instance and its template.
      run_Upstream ("compactdefaultargs");        -- Default arguments of private or static members, and 'compactdefaultargs'.
      run_Upstream ("using_member");              -- 'using' declarations of renamed overloads of a base.
      run_Upstream ("cpp11_rvalue_reference");    -- A member read and set by copy, pointer, reference and rvalue reference.
      run_Upstream ("default_args_c",             use_CPP => False);     -- Default arguments in C.
      run_Upstream ("overload_extend2",           use_CPP => False);     -- Overloads which '%extend' adds, one with default arguments.
      run_Upstream ("li_carrays",                 use_CPP => False);     -- The arrays of 'carrays.i', in C.
      run_Upstream ("director_extend");           -- A virtual function which '%extend' adds to a class with a director.
      run_Upstream ("catches_strings");           -- Strings thrown, which '%catches' names.
      run_Upstream ("cpp11_null_pointer_constant");     -- 'nullptr' as a member, a default argument and a constant.
      run_Upstream ("ignore_parameter");          -- Parameters which a typemap of no inputs gives.
      run_Upstream ("li_std_vector_enum");        -- A vector of an enumeration of a class, as a member of it.
      run_Upstream ("cpp14_binary_integer_literals");   -- Binary literals.
      run_Upstream ("using_method_typedefs");     -- A protected function made public by 'using', through typedefs of its base.
      run_Upstream ("cpp20_alias_template",       Cxx_Options => "-std=c++20");     -- Alias templates constrained by concepts.
      run_Upstream ("overload_extend_c",          use_CPP => False);     -- Overloads, a constructor and a destructor which '%extend' adds, in C.
      run_Upstream ("nested",                     use_CPP => False);     -- Structures and unions nested in structures, in C.
      run_Upstream ("rename_scope");              -- A function of a template instance renamed in the scope of its namespace.
      run_Upstream ("using_duplicates");          -- A template instance of a class which 'using' brings in twice.
      run_Upstream ("cpp14_variable_templates");  -- Variable templates.
      run_Upstream ("using_member_typedef_overload");   -- 'using' through a typedef of a base, and an enumeration through one of its class.
      run_Upstream ("constant_directive");        -- '%constant' of numbers, enumerations and pointers to functions.
      run_Upstream ("cpp17_hex_floating_literals");     -- Hexadecimal floating literals.
      run_Upstream ("inout_typemaps");            -- The 'INOUT' typemaps of 'typemaps.i'.
      run_Upstream ("typename");                  -- Instances of a function template whose result is 'typename T::Number'.
      run_Upstream ("extend_variable");           -- Member variables which '%extend' adds, of an object and static.
      run_Upstream ("nested_in_template");        -- Classes nested in a specialisation of a class template.
      run_Upstream ("template_ns4");              -- A function template whose result is a typedef of a partial specialisation.
      run_Upstream ("class_ignore");              -- A class whose abstract base is ignored.
      run_Upstream ("class_scope_weird");         -- Constructors and functions declared with the qualifier of their class.
      run_Upstream ("cpp17_using_typename_pack"); -- A member type brought in from each of a pack of bases.
      run_Upstream ("final_c",                    -- A variable named 'final', in C.
                    use_CPP => False);
      run_Upstream ("memberin_extend_c",          -- A member which '%extend' adds to a structure of C.
                    use_CPP => False);
      run_Upstream ("cpp11_using_functor");       -- Operators of two bases, renamed, which 'using' declarations bring in.
      run_Upstream ("li_attribute");              -- The attributes of 'attribute.i', of numbers, pointers, structures and strings.
      run_Upstream ("refcount");                  -- Objects which are counted, and the functions which give a new one.
   end if;


   --------------
   --- Unit tests
   --
   if do_Units
   then
      note ("");
      run_Unit ("layout");          -- The layout engine: the place of each member of a class or structure.
      run_Unit ("expressions");     -- The value of a C expression, against the value which a C compiler gives.
      run_Unit ("mangling");        -- The symbol of a C++ entity, against the symbol which a C++ compiler gives.
      run_Unit ("dependence");      -- Which package needs which, and the order in which a context is written.
      run_Unit ("comments");        -- The comment of a header, made the lines of a comment of Ada.

      check_the_layout_Assertions;
      check_the_handle_Assertions;
      check_the_library_Assertions;
      check_where_the_Library_is_found;
      check_the_Terminators;
      check_that_Arguments_can_differ;
      check_that_a_held_pure_Function_is_asked_for;
      check_the_Bootstrap;

      --  What the tool writes of a module depends on what it knows of the modules which that one imports: the layout of
      --  a class which is derived from an imported one, a length which an imported constant gives, the view by which a
      --  function that overrides one of an imported class is written. './check_imports' has each case imported by a
      --  module of nothing else, and requires each spec of the case, as that run knows it, to be the one which the
      --  case's own run writes. It does so with '-cpp-exceptions' too, for each case of C++, and holds the module
      --  which a run-time case imports, as the run of that case knows it, against its own run: such a case says more
      --  of what it imports than a module of nothing does. (When that was first done, 2026-12-25, a class which the
      --  importing module alone named as thrown was known with an exception, which its own spec has not.)
      --
      run_Step ("that a module which imports a case knows it as its own run did", "./check_imports");

      --  The core reports the typemaps which are used ('-debug-tmused') with the place of each parameter list which
      --  they are sought for, and ends the run on an assertion where a list has none. One which the module makes itself,
      --  from a type, must be given a place. './check_tmused' runs each case with the option. (Until 2026-11-29 twenty
      --  of them ended so.)
      --
      run_Step ("that the typemaps which each case uses can be reported", "./check_tmused");

      --  While the module walks the tree, the core keeps what a type is in full from one lookup of a typemap to the next
      --  ('keep_answer' of 'Source/Swig/symbol.c', since 2026-12-29), where it worked the same type out for each. An
      --  answer which is kept is right only while nothing which it depends on has changed. './check_answers' generates
      --  each case with the answers kept as they were until then, and again with each kept answer which is taken worked
      --  out afresh: none may differ, and the two runs must write the same, byte for byte.
      --
      run_Step ("that what the core keeps of a type is what it works out afresh", "./check_answers");

      --  With '-cpp-exceptions' a class which C++ throws has an exception of Ada, which is imported by the symbol of
      --  the type information of the class: the tool makes that symbol from the name of the class, and a wrong one is
      --  found only when a program is linked. './check_thrown' generates each C++ case with the option, and holds each
      --  such symbol against the object of the wrapper, which names the type information of each class that is thrown.
      --  (When it was first run, 2026-12-25, it found one: that of 'std::wstring', a typedef of an instance in the
      --  library, which an interface declares as a class.) It holds the functions by which Ada throws an object of
      --  such a class too: each which a spec imports must be one which the object of the wrapper defines.
      --
      run_Step ("that the exception of each class which is thrown names its type information", "./check_thrown");

      --  With '-thicken' a subprogram which takes or returns a string of C has a form beside it which takes and returns
      --  a 'String', and its package has a body, which the tool writes. The cases are generated without the option, and
      --  a body which does not compile is found only by a program which uses its package. './check_thickened' generates
      --  each case with the option and compiles each body, and holds the wrapper and whatever else the specs declare
      --  against a run without it, as the option adds and changes nothing; and no form may be a primitive of a tagged
      --  type, which would have a place in its vtable. (When it was first run, 2026-12-25, it found two bodies: one
      --  called a subprogram which GNAT could not tell from another of its name, and one a function which returns a class
      --  that its spec sees through a limited view.)
      --
      run_Step ("that the body of each package with a form which takes a 'String' compiles", "./check_thickened");

      --  With '-doxygen' each declaration is given the comment which its header has for it, where that is one which
      --  Doxygen reads, and with '-comments' a plain one too, which stands against it. The cases are generated with
      --  neither, and a comment which ends a line of a spec that goes on, or which stands where none may, is found
      --  only by compiling the spec. './check_commented' generates each case with each option and without, and holds
      --  each against the latter: the wrapper must be the same, and each spec the same but for its comments, as an
      --  option adds those and changes nothing else; each spec which it changes must compile; and what '-doxygen'
      --  writes, '-comments' must write too. A sample of its own ('commented/example.i') holds what is written with
      --  each, and ahead of which declaration. (When it was first run, 2026-12-26, it found one: the core refused a
      --  header of Assimp for a comment which stands where its grammar takes none, ahead of the brace which closes an
      --  enumeration. With '-comments' it found two in Exiv2: the mark of a group of members, written as a plain
      --  comment, was taken for the comment of the member above it, and a form which a default argument makes of a
      --  function lost the comment ahead of it for the one after it; and in jsoncpp a fault of the core's
      --  '#pragma pack', which freed a packing that it still held, and which the option only showed.)
      --
      run_Step ("that a comment of a header adds nothing to a spec but its lines", "./check_commented");

      --  The preprocessor of the core works a conditional out with an evaluator of its own, which is upstream's with
      --  local changes. './check_conditionals' holds it against the compiler's, over conditionals which a script makes
      --  of every operator and of numbers which are signed and unsigned. (Until 2026-12-05 some 160 of each 3,000
      --  were otherwise than the compiler has them, with no warning, and a header chose its types by them.)
      --
      run_Step ("that a conditional is worked out as the compiler works it out", "./check_conditionals");

      --  An instance of a template is named by the values of its arguments, which the module works out for the core. One
      --  which is worked out otherwise than C++ has it names another class, and nothing else would say so.
      --  './check_template_values' holds them against the compiler's, over expressions which a script makes.
      --
      run_Step ("that an argument of a template is worked out as the compiler works it out", "./check_template_values");

      --  The tool is itself a class of Ada which is derived from one of C++ ('Language'), by a binding which it made.
      --  The order of the virtual functions of that binding is checked as that of any other is (see './check_vtables'):
      --  where it is wrong the core calls another function of the module than the one which it means to.
      --
      --  It is checked as the step above generates it again, which is as it is in the sources, with the names of its
      --  classes beside its wrapper.
      --
      run_Step ("that the tool's own binding has its virtual functions in the order of C++",
                  "./check_vtables unit-build/bootstrap/swigmod"
                & " -I../../../Source/Include -I../../../Source/Swig  -I../../../Source/Modules"
                & " -I../../../Source/Preprocessor -I../../../Source/DOH -I../../../Source/CParse",
                After => "that the tool regenerates its own bindings");

      --  Likewise whether C++ constructs each class of that binding, and whether it is abstract (see './check_calls').
      --
      run_Step ("that each class of the tool's own binding is of the kind which C++ takes it for",
                  "./check_calls unit-build/bootstrap/swigmod"
                & " -I../../../Source/Include -I../../../Source/Swig  -I../../../Source/Modules"
                & " -I../../../Source/Preprocessor -I../../../Source/DOH -I../../../Source/CParse",
                After => "that the tool regenerates its own bindings");

      --  And whether each function of the wrappers of those bindings takes its arguments, and gives its result, as the
      --  spec which imports it passes and takes them (see './check_arguments'): the tool calls the core through them.
      --  A binding which uses another is given the folder of that one, for its specs.
      --
      run_Step ("that each function of the tool's own bindings takes its arguments as its spec passes them",
                  "./check_arguments unit-build/bootstrap/doh"
                & " -I../../../Source/Include -I../../../Source/Swig  -I../../../Source/Modules"
                & " -I../../../Source/Preprocessor -I../../../Source/DOH -I../../../Source/CParse"
                & " && ./check_arguments unit-build/bootstrap/swig_core -Iunit-build/bootstrap/doh"
                & " -I../../../Source/Include -I../../../Source/Swig  -I../../../Source/Modules"
                & " -I../../../Source/Preprocessor -I../../../Source/DOH -I../../../Source/CParse"
                & " && ./check_arguments unit-build/bootstrap/swigmod -Iunit-build/bootstrap/doh -Iunit-build/bootstrap/swig_core"
                & " -I../../../Source/Include -I../../../Source/Swig  -I../../../Source/Modules"
                & " -I../../../Source/Preprocessor -I../../../Source/DOH -I../../../Source/CParse",
                After => "that the tool regenerates its own bindings");

      if do_C and do_Cxx     -- The symbols are those of the wrappers of the cases.
      then
         check_the_imported_Symbols;

         --  The cases are compiled, and so a spec is only checked for its meaning. './check_links' builds, links and
         --  runs a program for each case which 'with's every spec of it, with the object of its wrapper (which the
         --  check above has made): whatever a spec refers to must then be there.
         --
         run_Step ("that the specs of each case build and link", "./check_links",
                   After => "that the symbols which the specs import exist");     -- Whose objects it links.

         --  A tagged type of convention CPP has a place in its vtable for each primitive, in the order of the spec, which
         --  must be the order of the C++ vtable. Where it is not, nothing fails to compile or to link: a dispatching call
         --  reaches another function. './check_vtables' takes the layout of each vtable from the compiler and compares.
         --
         run_Step ("that the virtual functions of each class are in the order of C++", "./check_vtables");

         --  Whether C++ constructs a class decides how it is passed and returned, and so how it is bound. Where the
         --  tool takes a class for the other kind, nothing fails to compile or to link: a constructor leaves the object
         --  as it was. './check_calls' has the compiler say of each class, and compares. It has the compiler say
         --  too whether each class is abstract (2026-12-12): where the tool takes an abstract class for one which
         --  is not, a program may declare an object of it, whose pure function ends the program.
         --
         run_Step ("that each class is of the kind which C++ takes it for", "./check_calls");

         --  A function of a wrapper is declared twice, by the wrapper, with the types which the typemaps of the library
         --  give its parameters, and by the spec which imports it, with the types which the model has of them. Where
         --  the two differ, nothing fails to compile or to link: a number which Ada passes is read as an address.
         --  './check_arguments' has each compiler say its side (GNAT in the cross-references of the spec, the other
         --  by assertions which are compiled after the wrapper), and compares: each argument and the result, of each
         --  function which a spec imports. (Until 2026-12-18 a tester alone found such a difference, three times.)
         --
         run_Step ("that each function of a wrapper takes its arguments as its spec passes them", "./check_arguments");
      end if;
   end if;


   -------------
   --- Examples
   --
   if do_Examples
   then
      note ("");
      note ("Running the examples.");
      note ("");

      run_Example ("addlink");
      run_Example ("anonymous_bitfield");
      run_Example ("char_constants");
      run_Example ("class");
      run_Example ("comments", Also_with => "-doxygen");     -- Generated with '-comments', and ahead of that with '-doxygen': its tester is told which.
      run_Example ("enum");
      run_Example ("funcptr");
      run_Example ("import_tree");
      run_Example ("li_carrays");
      run_Example ("preproc");
      run_Example ("reference");
      run_Example ("simple");
      run_Example ("std_string");
      run_Example ("std_vector");
      run_Example ("template");
      run_Example ("thicken");            -- Generated with '-thicken', so its builder removes the package bodies of the run before too.
      run_Example ("typedef");
      run_Example ("variables");
   end if;

   --  cBound is the one user of the tool which is at hand, and a change which breaks one of its bindings is best seen
   --  before the tool is installed. './check_cbound' generates each binding of a copy of it again, with the tool as it
   --  is built, and runs cBound's own checks. What is then generated differently is listed, and is no failure.
   --
   if do_cBound
   then
      note ("");
      run_Step ("that cBound works with the tool", "./check_cbound");
   end if;

   do_what_is_Pending;     -- The run-time cases, the unit tests, the checks, the examples and cBound, together: each works
                           -- in a folder of its own, and none uses what another makes but the step which says so ('After').

   if do_cBound
   then
      if ada.Directories.exists ("unit-build/that cBound works with the tool.log")
      then
         declare
            the_Log : constant String  := Contents ("unit-build/that cBound works with the tool.log");
            First   : constant Natural := ada.Strings.fixed.Index (the_Log, "Files of cBound which are generated differently");
         begin
            if First /= 0
            then
               put (the_Log (First .. the_Log'Last));
               new_Line;
            end if;
         end;
      end if;
   end if;


   --------
   --- Done
   --
   new_Line;
   put_Line ("Cases:                        " & the_Cases.Length'Image);
   put_Line ("Generator failures:           " & generator_Failures'Image);
   put_Line ("Specs with a syntax error:    " & syntax_Failures   'Image);
   put_Line ("Wrappers which do not compile:" & wrapper_Failures  'Image);
   put_Line ("Specs which do not compile:   " & compile_Failures  'Image);

   if unexpected_Passes > 0
   then
      put_Line ("Wrappers which now compile:   " & unexpected_Passes'Image);
   end if;

   if has_Baseline
   then
      put_Line ("Files which differ from the baseline:" & baseline_Changes'Image);
   end if;

   put_Line ("Run-time cases:               " & runtime_Cases   'Image);
   put_Line ("Run-time cases which fail:    " & runtime_Failures'Image);

   if runtime_passed_Over > 0
   then
      put_Line ("Run-time cases passed over:   " & runtime_passed_Over'Image);
   end if;

   put_Line ("Unit tests:                   " & unit_Count      'Image);
   put_Line ("Unit tests which fail:        " & unit_Failures   'Image);
   put_Line ("Examples:                     " & example_Count   'Image);
   put_Line ("Examples which fail:          " & example_Failures'Image);

   new_Line;

   note_the_Run (Failures => generator_Failures + syntax_Failures + wrapper_Failures + compile_Failures + runtime_Failures + unit_Failures + example_Failures,
                 is_Whole => do_C and do_Cxx and do_Newer and do_Older and do_Units and do_Examples and check_Baseline);

   if do_C and do_Cxx and do_Newer and do_Older and do_Units and do_Examples and check_Baseline     -- A whole run.
   then
      forget_the_Logs_of_earlier_Runs;
   end if;

   if generator_Failures + syntax_Failures + wrapper_Failures + compile_Failures + runtime_Failures + unit_Failures + example_Failures + baseline_Changes = 0
   then
      put_Line ("Complete.");
   else
      put_Line ("Testsuite failed !");
      ada.Command_Line.set_exit_Status (ada.Command_Line.Failure);
   end if;
end launch_testsuite;
