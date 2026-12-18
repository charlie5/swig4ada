---
name: single-case
description: Run one case, or a few, of the swig4ada test suite without a full run. Use to try a new run-time case or to reproduce one failure.
---

# Run a single case of the suite

Work in `Examples/ada/testsuite`.

1. Check that `source/launch_testsuite.adb` is not already in this state (`git diff source/launch_testsuite.adb`). If it holds a permanent edit which is not committed, copy it to the scratchpad first.
2. Put the call, followed by `return;`, after the block which ends `accept_the_Baseline; return; end if;` at the top of the main body:

   ```ada
   run_Upstream ("x");   return;          --  or   generate ("x.i", use_CPP => True);   or   run ("x");
   ```

3. `gprbuild -q -P testsuite.gpr && SWIG_LIB=/eden/forge/applet/tool/swig/swig4ada/Lib ./launch_testsuite`
4. A failure leaves `generated/<case>-runtime.log` (or `-generator.log`, `-wrapper.log`, `-compile.log`); a case which passes leaves none, as the log of an earlier failure is taken away when the case is run again. The built tester is `runtime-build/<case>/tester`; run it to count its checks.
5. Restore the launcher (`git checkout source/launch_testsuite.adb`, or the copy) and rebuild it. A partial run is noted in `generated/last-run`, and `accept` refuses after one.

To try the generator alone on an input of the tree, always give it somewhere else to write:

```sh
swig4ada -ada -c++ -outdir <scratch> -o <scratch>/x_wrap.cxx Examples/test-suite/x.i
```
