## Context
Spec 1(iv) `searchRecord`: linear search with `strcmp` on `studentID`, then display the student's record. `editRecord` and `deleteRecord` reuse this logic.

## Acceptance criteria
- [ ] Uses a linear search with `strcmp` on `studentID`.
- [ ] The search logic is a reusable helper that returns the index (or `-1` when not found), so edit/delete can call it — agree the exact prototype in `student.h`.
- [ ] Found: prints that student's full record.
- [ ] Not found: prints "Student with ID <id> not found."
- [ ] ID input is read safely (no overflow on long input; `studentID` is `char[10]`).

## Dependencies
Depends on #{{1}}. Unblocks #{{6}} and #{{8}}.
