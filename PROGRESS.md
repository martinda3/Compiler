# ToyC Compiler — C++ Rewrite

Goal: rebuild the EGRE 591 ToyC compiler (ToyC → Jasmin JVM assembly → .class)
from scratch in modern C++, as a C++ learning vehicle. Old implementation lives
on `master` (tag `legacy-toyc`); browse it with `git show master:src/TClexer.cpp`
or `git checkout master -- <path>`.

Pipeline target (same as the original):

    .tc source → Lexer → tokens → Parser → AST → Semantic checks (symbol table)
              → JVM code generator → .j file → tools/jasmin.jar → .class → java

## Phase 0 — Project skeleton
- [ ] Pick C++ standard (recommend C++17 or C++20) and enable -Wall -Wextra -Werror
- [ ] Choose build system: CMake (recommended for learning) or Make
- [ ] Directory layout: src/, include/, tests/, samples/, tools/
- [ ] Copy tools/jasmin.jar and old .tc/.j golden tests from master
- [ ] Test runner script: compile .tc → jasmin → java → diff against expected output
- [ ] CI-ish habit: run tests after every phase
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
- Old-code reference points: lexer src/TClexer.cpp, grammar src/TCparser.cpp
  (rule comments match the course grammar), codegen src/JVM/, golden tests
  test/JVMpassed/ and new_tests/.

## Progress log
- 2026-12-17: Branch created, tree wiped, checklist started. Nothing implemented yet.
