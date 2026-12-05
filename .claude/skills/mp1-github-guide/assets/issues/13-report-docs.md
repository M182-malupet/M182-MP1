## Context
Project Guidelines (b): a brief report on the program's structure, design decisions (especially pointers and memory management), compile & use instructions, and each member's contributions. We build it from `docs/PRD.md`, `docs/SDD.md`, and `docs/adr/`.

## Acceptance criteria
- [ ] `docs/PRD.md`: goal, users, the 9 modules with their acceptance criteria (link the issues), out of scope.
- [ ] `docs/SDD.md`: file/module structure, the `Student` struct and globals, memory lifecycle (`calloc` → `realloc` on add/delete → `free`), CSV format and when it is written, error-handling strategy.
- [ ] At least 3 ADRs for real decisions the group made (e.g. file split, sort algorithm, write-through vs save-on-exit, missing-file behaviour).
- [ ] Compile and run instructions that a classmate can follow on Windows and macOS.
- [ ] Contributions table per member, backed by the repo history (`git shortlog -sn`, issues closed, PRs reviewed).
- [ ] Exported as the report file the instructor expects (PDF/DOCX), placed in the submission zip.

## Dependencies
Drafts can start any time; final version after the functionality milestone.
