## Context
Spec 1(viii) `summarizeRecords`: statistical overview. Output format follows the example in the spec.

## Acceptance criteria
- [ ] Total number of students.
- [ ] Number of males and number of females (decide and document how other/invalid `sex` values are handled).
- [ ] Age statistics: **mean**, **median** (correct for both odd and even counts, without reordering the main list), **mode** (document the rule when there is a tie or no repeat).
- [ ] Valedictorian: full name and GWA of the student with the best (lowest) GWA; document how a tie is shown.
- [ ] Latin honors counts: Summa cum laude GWA ≤ 1.20; Magna cum laude 1.20 < GWA ≤ 1.45; Cum laude 1.45 < GWA ≤ 1.75 (each student counted in only one tier). Float comparison near the boundary (e.g. exactly 1.20) is tested.
- [ ] With 0 records it prints a message instead of dividing by zero.
- [ ] Layout matches the spec's example block (dashed lines, section titles).
- [ ] User may save the overview to a NEW file or APPEND (spec Note). Tip: write the report to a `FILE *` so the same code prints to `stdout` or a file.

## Dependencies
Depends on #{{1}}, #{{2}}. Save option depends on #{{10}}.
