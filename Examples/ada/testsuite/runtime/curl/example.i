/* A binding to libcurl, from its own headers: a library of C whose handles are pointers to nothing ('typedef void
   CURL;'), whose options are set and whose results are read by functions of any number of arguments, which calls back
   with what it receives, and which has a type of the name of the module itself. */

%module curl

%{
#include <curl/curl.h>
%}

%include <sys_types.i>       // 'time_t', which the header uses.

//  The functions of any number of arguments are bound with those which they name, which is no use here: what is set
//  or read is the argument which follows them. Each is left out, and has forms below for the types which are given.
//
%ignore curl_easy_setopt;
%ignore curl_easy_getinfo;
%ignore curl_multi_setopt;
%ignore curl_share_setopt;
%ignore curl_formadd;

%include <curl/curlver.h>
%include <curl/system.h>
%include <curl/curl.h>
%include <curl/easy.h>
%include <curl/multi.h>
%include <curl/urlapi.h>
%include <curl/options.h>
%include <curl/header.h>
%include <curl/websockets.h>

%inline %{
static CURLcode curl_easy_setopt_long    (CURL* handle, CURLoption option, long value)                 { return curl_easy_setopt (handle, option, value); }
static CURLcode curl_easy_setopt_string  (CURL* handle, CURLoption option, const char* value)          { return curl_easy_setopt (handle, option, value); }
static CURLcode curl_easy_setopt_pointer (CURL* handle, CURLoption option, void* value)                { return curl_easy_setopt (handle, option, value); }
static CURLcode curl_easy_setopt_writer  (CURL* handle, CURLoption option, curl_write_callback value)  { return curl_easy_setopt (handle, option, value); }
static CURLcode curl_easy_getinfo_long   (CURL* handle, CURLINFO info, long* value)                    { return curl_easy_getinfo (handle, info, value); }
static CURLcode curl_easy_getinfo_size   (CURL* handle, CURLINFO info, curl_off_t* value)              { return curl_easy_getinfo (handle, info, value); }
%}
