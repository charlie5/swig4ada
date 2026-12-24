# The parser and the preprocessor (4)

Part of the design record of the Ada module (index: `Doc/Ada/design/README.md`): what follows `parser-and-preprocessor-3.md`, which is full.

## 40. A raw string whose text ends in a `)`

`R"(x))"` and `R"d(x))d"` gave "Unterminated string", at the end of the file, where g++ reads `x)`; and where a later `)"` ended the string, as in Qt's `QtCore/qstringview.h:191` (`R"(Use u"~~~" or QStringView(u"~~~") instead of QStringViewLiteral("~~~"))"`), the run ended at a syntax error further on (the GUI's seventeenth round, 2026-12-25: 2 of its 2,000 drafts, both of QtTextToSpeech; 18 headers of `/usr/include` have such a string). Upstream's 4.5.1 gives the same, in every language.

- **The cause** (`Source/Swig/scanner.c`, state 20): at a `)` within a raw string, the scanner read on to the next quote, and took what it read for the closing delimiter. Where it was not that, it gave back one character less than it had read, so the first `)` after the bracket was never looked at as the start of the end (`x))"`). `R"(x)))"` was read, as the third bracket ended it.
- **Now** it reads after the bracket as many characters as the delimiter has, and then the quote, and gives back all it read where they are not those. A delimiter has no blank, so only the last character which is given back may end a line: `retract` counts no more than that one, and the lines after a string whose false endings span lines (`R"x(a)"`, `)y"`, `))x"`) are right.
- The preprocessor's own reader (`raw_string_end` of `cpp.c`) tries each `)` in turn, and was right.
- Held by `runtime/macro_forms` (three checks, 51 in all): the two forms and one over three lines, each constant held against what C++ has of it.
