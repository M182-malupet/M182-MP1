# 0001. Split modules into separate files

- **Status**: Proposed
- **Date**: <!-- YYYY-MM-DD -->
- **Deciders**: <!-- the whole group -->
- **Related**: issue "Project skeleton"

## Context
Five to six people implement nine modules at the same time. If everything is in one `.c` file,
almost every pull request edits the same file and we get merge conflicts constantly. The spec
allows submitting multiple `.c` and `.h` files as long as the main working file is named
`M182_MP1_<lastnames>.c`.

## Options considered
1. **One file**: everything in `M182_MP1_<lastnames>.c`.
2. **Header + one file per module**: `src/student.h` with the struct, globals and prototypes;
   `src/<module>.c` per module; `main()` and the menu in `M182_MP1_<lastnames>.c`.

## Decision
<!-- The group fills this in when the skeleton PR is reviewed. -->

## Consequences
- **Good:** each person mostly edits their own file; reviews are smaller; fewer conflicts.
- **Trade-off:** must compile all files together (`gcc ... src/*.c M182_MP1_*.c`); changes to
  `student.h` affect everyone and need the group's agreement.
