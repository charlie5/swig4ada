## Builds the gnat version of Swig.
#


# build the ada binding to the swig C headers
#
#cd Source/Modules/ada/swig_binding
#./builder


# build the gnat swig executable
#
cd ada-build
gprbuild -s -P swig_applet -aP ../swig4ada_support -Xrestrictions=xgc     # '-s': what was compiled with other switches is compiled again.
                                                                          # '-aP': cBound's 'gmp' names the project of the support packages.