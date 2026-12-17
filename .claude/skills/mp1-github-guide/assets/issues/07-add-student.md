## Context
Spec 1(vi) `addStudent`: expand the array with `realloc`; input either one student from the keyboard or multiple records from `additionalstudents.csv`; `students.csv` must reflect the update.

## Acceptance criteria
- [ ] User chooses: keyboard (one student) or file (`additionalstudents.csv`).
- [ ] Each added record grows the array with `realloc`, assigned through a temporary pointer so the old block is not lost if `realloc` returns `NULL`; on `NULL` prints "Memory allocation failed!" and exits gracefully.
- [ ] Rejects a `studentID` that already exists (keyboard and file paths both).
- [ ] Rejects age ≤ 0 and GWA outside 1.00–5.00, and non-numeric input, re-prompting instead of crashing.
- [ ] String input cannot overflow any field (use `fgets` or width-limited `scanf`).
- [ ] `recordCount` increases by exactly the number of records added; skipped (invalid/duplicate) rows from the file are reported.
- [ ] `students.csv` contains the new records afterwards.
- [ ] User may also save the updated records to a NEW file or APPEND to an existing one (spec Note), via #{{10}}'s writer.

## Dependencies
Depends on #{{1}}, #{{10}}; validation from #{{11}}; duplicate check can reuse #{{5}}.
