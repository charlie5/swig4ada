with
     catches_strings.StringsThrower,

     swig.Exceptions,
     ada.Strings.fixed,

     Checks;


procedure Tester
--
--  The case 'catches_strings' of upstream's suite, after its Python test: static functions which throw a string,
--  as a 'const char *' and as a 'std::string', which '%catches' names, and which are left pending with its message.
--
is
   use catches_strings,
       Checks;

   function holds (Message : in String;   Part : in String) return Boolean
   is (ada.Strings.fixed.Index (Message, Part) /= 0);

begin
   check (not swig.Exceptions.is_Pending,                               "no exception is pending at the start");

   StringsThrower.charstring;
   check (swig.Exceptions.is_Pending,                                   "a function which throws a 'const char *' leaves an exception pending");
   check (holds (swig.Exceptions.pending_Message, "charstring message"),     "with its text");
   swig.Exceptions.clear;

   StringsThrower.stdstring;
   check (swig.Exceptions.is_Pending,                                   "and one which throws a 'std::string'");
   check (holds (swig.Exceptions.pending_Message, "stdstring message"), "with its text");
   swig.Exceptions.clear;

   check (not swig.Exceptions.is_Pending,                               "and none is left");
   finish;
end Tester;
