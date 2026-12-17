## Context
Spec 1(iii) `sortRecords`: sorts the array by **lastName** or **GWA** (Selection Sort, Bubble Sort, or a built-in like `qsort`) and displays the result.

## Acceptance criteria
- [ ] User chooses the key: last name or GWA.
- [ ] Sort by last name is alphabetical (A→Z); the group decides and documents how ties and upper/lower case are handled.
- [ ] Sort by GWA puts the best (lowest number, e.g. 1.03) first.
- [ ] Whole `Student` records move together (no mixing one student's name with another's GWA).
- [ ] The sorted list is displayed right after sorting.
- [ ] User is asked whether to save the sorted records to a NEW file or APPEND to an existing file (spec Note), using the shared writer from #{{10}}.
- [ ] The algorithm used is named in the code comment and in an ADR (why this one).

## Dependencies
Depends on #{{1}}, #{{2}}. Save option depends on #{{10}}.
