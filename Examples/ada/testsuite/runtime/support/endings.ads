package Endings
--
-- How the tester itself ends where it is run again with an argument: what it wrote, and the status which the shell
-- had of it. It is for what a program does where nothing handles an exception, which a tester cannot do and go on.
--
is
   procedure run_again (Argument : in String);
   --
   -- Runs this program again, with the argument, and keeps what it wrote and how it ended. No core file is left.

   function Status return Integer;
   --
   -- The status of that run, as the shell has it: 128 and the number of the signal, where a signal ended it (134 for
   -- that of 'abort', 139 for an access to memory which is not the program's).

   function Lines_with (Text : in String) return Natural;
   --
   -- How many of the lines which that run wrote hold the text.

   function Lines return Natural;
   --
   -- How many lines it wrote.

end Endings;
