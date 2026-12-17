## Context
Spec 1(v) `editRecord`: locate a record by ID with the search logic, allow modifying its data, and the CSV must reflect the update.

## Acceptance criteria
- [ ] Locates the record using the helper from #{{5}} (not a copy-pasted loop).
- [ ] Not found: clear message, nothing changes.
- [ ] Lets the user pick which field to change (or step through fields keeping current values on Enter — document which).
- [ ] New values are validated with the same rules as add (age > 0, GWA 1.00–5.00, safe string lengths) — use #{{11}}'s helpers once merged.
- [ ] Editing the ID is either blocked or checked for uniqueness (document which).
- [ ] After a successful edit, `students.csv` contains the updated values (check by opening the file).
- [ ] The edited record is displayed after saving.

## Dependencies
Depends on #{{5}} and #{{10}} (`writeRecordsToFile`); validation from #{{11}}.
