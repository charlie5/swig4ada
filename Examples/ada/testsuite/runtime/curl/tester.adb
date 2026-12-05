with
     curl.Binding,
     curl.Pointers,
     curl.curl_slist,
     curl.curl_version_info_data,
     curl.CURLMsg_2,

     Transfers,

     swig.Pointers,
     interfaces.C.Strings,
     System,
     ada.Directories,
     ada.Text_IO,
     ada.unchecked_Conversion,

     Checks;


procedure Tester
--
--  A binding to libcurl, made from its own headers. A file is fetched by its address ('file://...'), so that nothing
--  is asked of a network: once by a handle alone, and once by a handle among several, with a function of Ada which
--  libcurl calls with what it reads. An address is taken apart, a text is escaped, and a list is made and walked.
--
is
   use curl,
       curl.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type curl.Pointers.CURL_2_Pointer,
            curl.Pointers.CURLM_Pointer,
            curl.Pointers.CURLU_Pointer,
            curl.curl_slist.Pointer,
            curl.CURLMsg_2.Pointer,
            curl.curl_off_t,
            System.Address;

   function to_Address is new ada.unchecked_Conversion (chars_ptr, System.Address);

   the_File_name : constant String := ada.Directories.current_Directory & "/fetched.txt";
   the_Line      : constant String := "what libcurl reads, and gives to Ada";
   the_Content   : constant String := the_Line & ASCII.LF;     -- As the file holds it.

   the_Address   : aliased char_array := to_C ("file://" & the_File_name);
   No_Protocol   : aliased char_array := to_C ("nosuch://nowhere/");
   Full_Address  : aliased char_array := to_C ("https://user@example.com:8080/a/path?with=query");
   Spaced        : aliased char_array := to_C ("a b&c");
   First_Line    : aliased char_array := to_C ("Accept: text/plain");
   Second_Line   : aliased char_array := to_C ("X-Tester: Ada");

   function "+" (the_Text : access char_array) return chars_ptr
   is (to_chars_ptr (the_Text.all'unchecked_Access));

   the_Handle : curl.Pointers.CURL_2_Pointer;

begin
   declare
      the_File : ada.Text_IO.File_type;
   begin
      ada.Text_IO.create (the_File, ada.Text_IO.out_File, the_File_name);
      ada.Text_IO.put_Line (the_File, the_Line);
      ada.Text_IO.close  (the_File);
   end;

   check (curl_global_init (CURL_GLOBAL_DEFAULT) = CURLE_OK,        "the library is begun, with a constant which is made of others");

   --  What the library says of itself: a string, and a structure which it returns a pointer to.
   --
   declare
      the_Version : constant String := Value (curl_version);
      --  'CURLVERSION_NOW', the name which a program is meant to give, is a '#define' of a literal of the enumeration,
      --  and so a constant of it. (Until 2026-12-05 the core dropped it, and a program gave the literal itself.)
      --
      the_Info    : constant curl.curl_version_info_data.Pointer := curl_version_info (CURLVERSION_NOW);
   begin
      check (the_Version'Length > 8 and then the_Version (1 .. 8) = "libcurl/",
                                                                    "the version of the library is a string");
      check (String'(Value (the_Info.version)) = String'(Value (LIBCURL_VERSION)),
                                                                    "a structure which it returns has the version of the header, a constant which is a string");
      check (the_Info.version_num = LIBCURL_VERSION_NUM,            "and its number, in the member after it");
   end;

   --  'CURL_ZERO_TERMINATED' is '#define CURL_ZERO_TERMINATED ((size_t)-1)', the length which a program gives for a
   --  string that a nul ends. (Until 2026-12-05 a macro which casts a number to a typedef was no constant.)
   --
   check (CURL_ZERO_TERMINATED = size_t'Last,                        "a macro which casts a number to 'size_t' is a constant of it");

   --  A list, which a function makes and adds to: a structure which points to the next.
   --
   declare
      the_List : curl.curl_slist.Pointer := curl_slist_append (null, +First_Line'Access);
   begin
      the_List := curl_slist_append (the_List, +Second_Line'Access);

      check (the_List /= null and then String'(Value (the_List.data)) = "Accept: text/plain",
                                                                    "a list is made, whose first is read");
      check (the_List.next /= null and then String'(Value (the_List.next.data)) = "X-Tester: Ada" and then the_List.next.next = null,
                                                                    "and its second, which is its last");
      curl_slist_free_all (the_List);
   end;

   --  An address, which is taken apart: a handle which is declared and never shown, and parts which are given through
   --  a pointer to a string that the library allocates.
   --
   declare
      the_URL  : constant curl.Pointers.CURLU_Pointer := curl_url;
      the_Host : aliased  chars_ptr;
      the_Port : aliased  chars_ptr;
   begin
      check (the_URL /= null and then curl_url_set (the_URL, CURLUPART_URL, +Full_Address'Access, 0) = CURLUE_OK,
                                                                    "an address is read");
      check (         curl_url_get (the_URL, CURLUPART_HOST, the_Host'unchecked_Access, 0) = CURLUE_OK
             and then String'(Value (the_Host)) = "example.com",    "its host is given, through a pointer to a string");
      check (         curl_url_get (the_URL, CURLUPART_PORT, the_Port'unchecked_Access, 0) = CURLUE_OK
             and then String'(Value (the_Port)) = "8080",           "and its port");

      curl_free (to_Address (the_Host));
      curl_free (to_Address (the_Port));
      curl_url_cleanup (the_URL);
   end;

   --  A transfer by one handle. 'CURL' is a typedef of nothing, and has the name of the module: it is 'curl.CURL_2',
   --  and a handle is a pointer to one. (Until 2026-12-05 the type was 'curl.CURL', which hid the package from itself
   --  and from every package of the binding: none of its specs compiled.)
   --
   the_Handle := curl_easy_init;
   check (the_Handle /= null,                                       "a handle is made, which is a pointer to a type of the name of the module");

   declare
      the_Escaped : constant chars_ptr := curl_easy_escape (the_Handle, +Spaced'Access, 0);
   begin
      check (String'(Value (the_Escaped)) = "a%20b%26c",            "a text is escaped, by a function whose parameter has the name of the module");
      curl_free (to_Address (the_Escaped));
   end;

   check (    curl_easy_setopt_string  (the_Handle, CURLOPT_URL,           +the_Address'Access)             = CURLE_OK
          and curl_easy_setopt_writer  (the_Handle, CURLOPT_WRITEFUNCTION, Transfers.receive'Access) = CURLE_OK
          and curl_easy_setopt_pointer (the_Handle, CURLOPT_WRITEDATA,     System.null_Address)      = CURLE_OK
          and curl_easy_setopt_long    (the_Handle, CURLOPT_NOPROGRESS,    1)                        = CURLE_OK,
                                                                    "its options are set: a string, a function of Ada, an address and a number");
   check (curl_easy_perform (the_Handle) = CURLE_OK,                "the transfer is made");
   check (Transfers.Calls >= 1 and Transfers.Received (1 .. Transfers.Length) = the_Content,
                                                                    "and libcurl has called the function of Ada with what it read");
   declare
      the_Size : aliased curl.curl_off_t := 0;
   begin
      check (         curl_easy_getinfo_size (the_Handle, CURLINFO_SIZE_DOWNLOAD_T, the_Size'unchecked_Access) = CURLE_OK
             and then the_Size = the_Content'Length,                "its size is read, a number of 64 bits");
   end;

   --  A transfer which cannot be made.
   --
   check (curl_easy_setopt_string (the_Handle, CURLOPT_URL, +No_Protocol'Access) = CURLE_OK and curl_easy_perform (the_Handle) = CURLE_UNSUPPORTED_PROTOCOL,
                                                                    "an address of no protocol is refused, with a literal of an enumeration of some hundred");
   check (String'(Value (curl_easy_strerror (CURLE_UNSUPPORTED_PROTOCOL))) = "Unsupported protocol",
                                                                    "which the library names");

   --  The same transfer, by a handle among several: what is done is told by a structure with a union.
   --
   declare
      the_Several : constant curl.Pointers.CURLM_Pointer := curl_multi_init;
      Running     : aliased  int := 1;
      Waiting     : aliased  int := 0;
      Polled      : aliased  int := 0;
   begin
      Transfers.Length := 0;

      check (the_Several /= null and then curl_easy_setopt_string (the_Handle, CURLOPT_URL, +the_Address'Access) = CURLE_OK
                                 and then curl_multi_add_handle (the_Several, the_Handle) = CURLM_OK,
                                                                    "the handle is given to one which drives several");
      while Running > 0
      loop
         exit when curl_multi_perform (the_Several, Running'unchecked_Access) /= CURLM_OK;
         exit when Running > 0 and then curl_multi_poll (the_Several, null, 0, 100, Polled'unchecked_Access) /= CURLM_OK;
      end loop;

      check (Running = 0 and Transfers.Received (1 .. Transfers.Length) = the_Content,
                                                                    "which makes the transfer, through pointers to numbers");
      declare
         the_Message : constant curl.CURLMsg_2.Pointer := curl_multi_info_read (the_Several, Waiting'unchecked_Access);
      begin
         check (the_Message /= null and then the_Message.msg = CURLMSG_DONE,
                                                                    "what was done is told by a structure, whose type has the name of an enumeration but for its case");
         check (the_Message.data.result = CURLE_OK,                 "with its result, in a union");
      end;

      check (    curl_multi_remove_handle (the_Several, the_Handle) = CURLM_OK
             and curl_multi_cleanup (the_Several) = CURLM_OK,       "the handles are parted and freed");
   end;

   curl_easy_cleanup   (the_Handle);
   curl_global_cleanup;

   ada.Directories.delete_File (the_File_name);

   finish;
end Tester;
