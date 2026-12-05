## Context
Spec 1(i) `loadRecords`: startup routine; reads `students.csv`, uses `calloc` to allocate the block, `strtok` to split each line into fields.

## Acceptance criteria
- [ ] Called once at program start, before the menu appears.
- [ ] Memory for the records is allocated with `calloc`, and its return value is checked; on `NULL` it prints "Memory allocation failed!" and exits gracefully.
- [ ] `fopen` return value is checked; if the file is missing it prints a clear file error (and the group decides — and documents in an ADR — whether to exit or start with 0 records).
- [ ] Each line is split with `strtok` on the CSV delimiter; the header line (if the file has one) is skipped.
- [ ] Every field is stored in the right `Student` member with the right type (`age` as `int`, `GWA` as `float`, `sex` as one `char`).
- [ ] Strings are copied without overflowing their buffers (e.g. `strncpy` + terminator, or a width-limited `sscanf`).
- [ ] After loading, `recordCount` equals the number of data rows in the file, and `displayAllRecords` (once merged) shows all of them correctly.
- [ ] Trailing newline / `\r` from Windows line endings does not end up inside `course` or the last field.

## Dependencies
Depends on #{{1}}. Unblocks display, sort, summary.
