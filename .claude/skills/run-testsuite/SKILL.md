---
name: run-testsuite
description: Run the full swig4ada test suite, read its reports, accept the baseline and commit. Use after any change to the Ada module, the SWIG core or Lib/ada.
---

# Run the test suite

1. Build the tool: `./build_ada_swig.sh` at the repository root. Never rebuild it while a run is under way. Nor edit a source of `Source/Modules/ada` while one is: the unit tests compile those sources, so an unfinished edit fails them (on 2026-12-18 one of `ada_dependence.adb` failed `layout` and `dependence`).
2. If the launcher was edited: `cd Examples/ada/testsuite && gprbuild -q -P testsuite.gpr`.
3. Start the run in the background (the harness's own background mechanism, not `&`, so that its end is notified), from `Examples/ada/testsuite`:

   ```sh
   SWIG_LIB=/eden/forge/applet/tool/swig/swig4ada/Lib ./launch_testsuite > <scratch>/full.log 2>&1
   ```

   It takes some three minutes (the cases and the checks are done several at a time, as many as there are processors; `TESTSUITE_JOBS=<n>` says otherwise).
4. Read the counts at the end of the log. A failure leaves a log in `generated/`: `<case>-generator.log`, `-pretty_print.log`, `-wrapper.log`, `-compile.log`, `<case>-runtime.log`, `<unit>-unit.log`, `<example>-example.log`. After a whole run every such log is of that run, and where nothing differs from the baseline there is no `generated/baseline-report.log`.
5. Where the baseline differs, read **all** of:
   - `generated/baseline-report.log` (what may break a program which uses a binding);
   - `generated/baseline-changes.log` (every file which changed): look at each spec and wrapper which was not expected to change;
   - `generated/cbound-changes.log` (what a commit to cBound will hold).
6. Report to the user, and ask before accepting. Then, with `SWIG_LIB` as it was for the run:

   ```sh
   SWIG_LIB=/eden/forge/applet/tool/swig/swig4ada/Lib ./launch_testsuite accept
   ```

   `accept` does not run the suite again, and refuses after a partial run, a run which failed in more than its differences, or a run of another tool or library.
7. Commit on `master`, never pushing, after checking that nothing else is staged (`git diff --cached --quiet`): first the tool with `baseline.sha`, then the tests and the documentation (`Doc/Ada/design`, `Doc/Manual/Ada.html`). Message form: `<unit or area>: <Sentence>.`
8. The installed tool is the user's to replace (`sudo ./install_ada_swig.sh`). Afterwards check: `cmp ada-build/swig4ada /usr/local/bin/swig4ada`, `diff -rq Lib /usr/local/share/swig/4.5.1`, and `git -C /eden/forge/component/cBound status --short`.
