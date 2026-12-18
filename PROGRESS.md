# ToyC Compiler — C++ Rewrite

Goal: rebuild the EGRE 591 ToyC compiler (ToyC → Jasmin JVM assembly → .class)
from scratch in modern C++, as a C++ learning vehicle. Old implementation lives
on `master` (tag `legacy-toyc`); browse it with `git show master:src/TClexer.cpp`
or `git checkout master -- <path>`.

Pipeline target (same as the original):

    .tc source → Lexer → tokens → Parser → AST → Semantic checks (symbol table)
              → JVM code generator → .j file → tools/jasmin.jar → .class → java

## Phase 0 — Project skeleton
- [x] Pick C++ standard — C++20 chosen (fix stale C++26 comment; -Wall -Wextra -Werror still to add)
- [x] Choose build system — CMake with out-of-source `build/` dir; `helper` script for one-shot build
- [ ] Directory layout: src/, tests/, samples/, tools/ — src/ in use (`src/main.cpp`, `src/FileIO/`), tests/ exists with one starter `test.tc`; samples/, tools/ still missing
- [ ] Copy tools/jasmin.jar and old .tc/.j golden tests from master (`git checkout master -- tools/ test/ new_tests/`)
- [ ] Test runner script: compile .tc → jasmin → java → diff against expected output
- [ ] CI-ish habit: run tests after every phase
- [x] Housekeeping (partial): project renamed (ToyCompiler / target ToyC), .gitignore covers in-source strays
- [ ] Still open: untrack CMake-generated root Makefile, delete on-disk strays (CMakeCache.txt, CMakeFiles/, root Makefile, cmake_install.cmake), shebang + chmod +x on helper, add -Wall -Wextra -Werror, fix stale "C++26" comment in CMakeLists
- Learning focus: header/source separation, namespaces, CMake targets vs old Makefile

## Phase 1 — Lexer
- [ ] Token representation (enum class + attributes; old code used a raw enum + class)
- [ ] Keywords: int char if else while return break read write newline
- [ ] Identifiers, integer literals, char literals, string literals
- [ ] Operators: < > <= >= == != + - * / % unary- ! && ||
- [ ] Punctuation: ( ) { } [ ] , ; :
- [ ] Comments: // line and /* block */ (old lexer had edge cases — nested /* /* */ — keep tests)
- [ ] Illegal-character detection and reporting with line numbers
- [ ] Unit tests per token class (reuse intent of all_tokens.tc / illegal_tokens.tc)
- Learning focus: std::string_view for zero-copy scanning, std::optional for EOF,
  RAII file input instead of global ifstream, enum class vs enum

## Phase 2 — Parser (recursive descent)
- [ ] program → definition list
- [ ] Variable definitions (type id ;)
- [ ] Function definitions: return type, name, formal params, body
- [ ] Statements: compound {}, if/else, while, break, return, read, write, newline, null (;), assignment/expr
- [ ] Expressions: relop → simple expr → term → primary; precedence handled by rule nesting
- [ ] Function calls with actual parameters
- [ ] Syntax-error reporting with line numbers
- Learning focus: AST ownership — std::unique_ptr tree vs std::variant + visitors
  (this is the big modern-C++ design decision of the project)

## Phase 3 — Semantic analysis
- [ ] Symbol table with scopes: global, function, formals, compound blocks
- [ ] Undeclared-variable errors (read/write/expr)
- [ ] Redeclaration errors (variable vs variable, variable vs function)
- [ ] Type checking int vs char (old code parsed char but barely used it — do better)
- [ ] Return-value checking per function return type
- [ ] Break only legal inside while
- [ ] Constant divide-by-zero detection (old parser checked it)
- Learning focus: std::unordered_map, scope chains, error accumulation vs throwing

## Phase 4 — JVM code generator (Jasmin backend)
- [ ] .j file skeleton: class wrapper, main method, .limit stack/locals
- [ ] Integer constant loading, variable load/store (locals)
- [ ] Expression codegen (stack machine: push operands, apply operator)
- [ ] Assignment statements
- [ ] if/else with labels + goto/if_icmp
- [ ] while with jump-back labels
- [ ] write: integers and strings (System.out)
- [ ] read: stdin parsing to int
- [ ] newline statement
- [ ] User-defined functions as JVM methods: params, calls, return
- [ ] Output filename/class derived from input filename
- Learning focus: interface abstraction (old CGcodeGenerator/CGtargetCode split),
  virtual functions vs std::variant dispatch, ostringstream formatting

## Phase 5 — Verification against the old compiler
- [ ] Reproduce every test/JVMpassed case on the new compiler
- [ ] Reproduce new_tests/full.tc, function.tc behavior
- [ ] Compare new .j output to old .j output semantically (not byte-identical necessarily)
- [ ] Error-case tests: bad tokens, syntax errors, undeclared vars — good messages?

## Phase 6 — Stretch goals (old compiler never finished these)
- [ ] for statement (token existed, no grammar)
- [ ] switch/case/default
- [ ] continue statement
- [ ] Arrays ([ ] tokens existed, never in grammar)
- [ ] Better diagnostics: multiple errors, caret pointing at the token

## Decisions log
- 2026-12-17: Rewrite on branch `cpp-rewrite` off `master`; old tree deleted in a
  wipe commit; `legacy-toyc` tag pins the last old-compiler state.
- 2026-12-17: C++20 via CMake (Unix Makefiles generator). Out-of-source builds
  only: `cmake -S . -B build`; clean = `rm -rf build`. Never bare `cmake .`.
- 2026-12-17: `helper` script as the one-shot configure+build entry point.
- Old-code reference points: lexer src/TClexer.cpp, grammar src/TCparser.cpp
  (rule comments match the course grammar), codegen src/JVM/, golden tests
  test/JVMpassed/ and new_tests/.

## Progress log
- 2026-12-17: Branch created, tree wiped, checklist started. Nothing implemented yet.
- 2026-12-17: Wipe committed (`Fresh start:`) and `Initial build system` commit
  landed: CMakeLists (ToyC target, C++20), main.cpp hello world, .gitignore,
  helper script. `cmake --build build && ./build/ToyC` works.
- Review findings pending: CMake-generated Makefile was committed (untrack +
  delete root in-source strays); helper needs shebang/execute bit and should
  not force a full clean every run; project name HelloWorld → ToyC; add
  -Wall -Wextra -Werror; decide src/ layout; jasmin.jar + golden tests not
  yet copied from master; commit subjects drift from own `prefix:` style.
- 2026-12-17 (later): Structure commit landed — `src/main.cpp` + `src/FileIO/`
  (file.h/file.cpp), project renamed ToyCompiler, multi-file build solved by
  listing every translation unit in `add_executable` (learned: headers declare,
  the linker needs each .cpp actually compiled).
- 2026-12-18: Two WIP commits landed on the driver/pipeline front. `main.cpp`
  now parses argv (welcome banner, usage, staged pipeline notices: Parse →
  Tokens → AST → JVM → Goodbye) and `src/FileIO/file.cpp` adds `openFile()`:
  `.tc` extension check, existence check, dump file contents. Verified
  `./build/ToyC tests/test.tc` prints the source through the stage banners.
  `tests/test.tc` (starter `int x; x = 1;`) added. Project renamed
  ToyCompiler with target ToyC.
- 2026-12-18 review, new findings:
  - `file.h`: no `#pragma once`; declares `std::string` without
    `#include <string>` (works only because includers pull it in first);
    `SUB_STR_NA` macro leaks into every includer; consider namespace ToyC.
  - `openFile()`: `find(".tc")` matches the substring anywhere — `x.tcx`
    or `notes.tc.bak` pass; check suffix instead
    (`std::filesystem::path(f).extension() == ".tc"`). Return codes
    inconsistent (-1 vs 1) and `main` ignores them entirely.
  - `main()`: bad-usage path still prints the stage banners + Goodbye
    instead of returning; all stage `case` comments say "Stage Parse Input".
  - CMakeLists still says "Enforce the C++26 standard" (it's C++20);
    no `-Wall -Wextra -Werror` yet.
- Still open from earlier review: generated root Makefile STILL TRACKED in
  git; in-source strays still on disk (CMakeCache.txt, CMakeFiles/, Makefile,
  cmake_install.cmake in root); no `target_include_directories` (the two
  include styles, `"file.h"` vs `"FileIO/file.h"`, work by includer-relative
  luck); helper still lacks shebang and execute bit.
