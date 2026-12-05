## Context
Spec 1(vii) `deleteRecord`: shift later elements left, decrement the count, `realloc` to shrink; the CSV must reflect the update.

## Acceptance criteria
- [ ] Locates the record using the helper from #{{5}}; not found → message, nothing changes.
- [ ] Shows the record and asks for confirmation (y/n) before deleting.
- [ ] Shifts every later element one position left (works for first, middle, and last record).
- [ ] `recordCount` decreases by 1 and the array is shrunk with `realloc` through a temporary pointer; deleting the **last remaining** record is handled (document what `realloc(ptr, 0)` choice the group made).
- [ ] `students.csv` no longer contains the record afterwards.
- [ ] User may also save the updated records to a NEW file or APPEND (spec Note), via #{{10}}'s writer.

## Dependencies
Depends on #{{5}}, #{{10}}.
