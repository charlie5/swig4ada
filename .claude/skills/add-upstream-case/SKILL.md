---
name: add-upstream-case
description: Make a case of upstream SWIG's test suite a run-time case of the swig4ada suite, with an Ada tester written after upstream's Python test.
---

# Add a case of upstream's suite as a run-time case

1. Choose a case which has `Examples/test-suite/python/<case>_runme.py`, and which is in neither the `run_Upstream` lines of `Examples/ada/testsuite/source/launch_testsuite.adb` nor a folder `runtime/up_<case>`. Prefer one with substance over one whose test is a few lines; swap a thin one for a case which exercises a recent fix.
2. Generate it into the scratchpad and read the specs and the warnings:

   ```sh
   swig4ada -ada -c++ -outdir <scratch> -o <scratch>/<case>_wrap.cxx Examples/test-suite/<case>.i
   ```

3. Write `runtime/up_<case>/tester.adb` after the Python test, with the `Checks` package of `runtime/support`, ending with `finish`. Check what the input sets up besides what upstream checks: a call through the vtable of the base, the overload which a derived class adds, each value against what C++ gives. A check which no fault of the binding could fail is not a check.
   - Anything which C++ calls back (a callback, a class derived in Ada) is declared at library level, not inside the tester.
   - A local object given to a named pointer type needs `'unchecked_Access`; `Value (...)` of `interfaces.C.Strings` in a comparison is qualified as `String'(...)`.
   - Do not silence the leak check (`__lsan_disable`) but for a leak of the input itself, around the one call, with a comment which says so.
4. Where the case warns from 861 on, the lines go in `runtime/up_<case>/expected-warnings`. A warning which shows a gap of the tool is a fault to fix or to report, not a line to accept.
5. Add `run_Upstream ("<case>");` at the end of the upstream cases of the launcher (`use_CPP => False` for C; `Cxx_Options` where the wrapper needs a standard).
6. Try it with the skill `single-case`, then run the whole suite (`run-testsuite`).
7. A fault of the tool which the case shows is fixed in the tool, described in the file of `Doc/Ada/design` which it belongs to and in `Doc/Manual/Ada.html`, and the batch is noted in `Doc/Ada/design/testsuite-history.md`.
