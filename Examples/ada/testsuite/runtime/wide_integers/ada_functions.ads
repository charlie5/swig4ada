with
     swig;

package ada_Functions
--
-- A function of Ada which C++ calls. It is at library level, as its address is given to C++.
--
is
   function tripled (v : in swig.int128) return swig.int128   with Convention => C;

end ada_Functions;
