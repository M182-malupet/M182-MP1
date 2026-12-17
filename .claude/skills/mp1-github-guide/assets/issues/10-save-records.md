## Context
Spec 1(ix) `saveRecords`: save all records from memory, clean up to prevent leaks, signal successful termination. Also the Note: the user can write to a NEW file or APPEND to an existing one.

This issue owns the shared writer that edit/add/delete/sort use, so **merge the writer early** (a first small PR) and finish the menu option after.

## Acceptance criteria
- [ ] A shared helper, e.g. `int writeRecordsToFile(const char *path, const char *mode)` (`"w"` or `"a"`), prototyped in `student.h`, writes records in the same CSV format `loadRecords` reads (header row only when creating a new file).
- [ ] `fopen` result checked; on failure prints a file error and returns an error code instead of crashing.
- [ ] Save and Exit: saves to `students.csv`, lets the user optionally also save to a NEW file name or APPEND to an existing file, then calls `free(studentList)`, sets it to `NULL`, and prints a success message.
- [ ] Program exits with status 0 after Save and Exit.
- [ ] Round trip: load → save → restart → display shows the same records.

## Dependencies
Depends on #{{1}}. Unblocks #{{6}}, #{{7}}, #{{8}} (and save options in #{{4}}, #{{9}}).
