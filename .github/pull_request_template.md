<!-- PR title = Conventional Commit, e.g.  feat(delete): delete a record by ID and shrink the array -->

Closes #<!-- issue number -->

## What
<!-- 1–3 bullets: the behaviour a user sees. Not the code. -->
-

## How
<!-- The design choice a reviewer should know (and the ADR, if you wrote one). -->
-

## Acceptance criteria
<!-- Copy the checklist from the issue. Tick what is done; explain anything that is not. -->
- [ ]

## How to test
<!-- Exact steps and inputs a reviewer can type. -->
1. `gcc -Wall -Wextra -Isrc src/*.c M182_MP1_*.c -o mp1 && ./mp1`
2.

## Output
<!-- Paste the terminal output of your test run. -->
```
```

## Checklist
- [ ] Compiles with zero warnings locally, and the CI `build` check is green
- [ ] Branch is up to date with `main` (`git merge main`)
- [ ] Every `malloc`/`calloc`/`realloc`/`fopen` I added is checked
- [ ] I updated my module's section in `docs/SDD.md` (and added an ADR if I made a design choice)
- [ ] I only changed files for this issue (or explained why below)

## Notes for the reviewer
<!-- What are you unsure about? -->
